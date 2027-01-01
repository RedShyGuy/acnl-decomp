#include "Bs/dBsInsectFieldMgr.h"
#include "Bs/dBsNpcMgr.h"
#include "ssys/ma/dVec3.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcInsectFieldBase.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Bs/dBsInsectFieldMgrExtern.h"
#include "Bs/dBsSnowBallMgr.h"
#include "demo/demo_Api.h"
#include "demo/demo_Extern.h"
#include "event/event_Api.h"
#include "fgobj/dPlace.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "Item/item_Api.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "Other/dActor.h"
#include "Other/dHeapInit.h"
#include "script/dScriptExtern.h"
#include "sead/seadHeapMgr.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvTown.h"
#include "time/time_Api.h"
#include "weather/weather_Api.h"
#include <string.h>

// 0x00950530
u8 BsInsectFieldMgr::s_AntState = ANT_STATE_NONE;
// 0x00950531
bool BsInsectFieldMgr::s_IsRafflesiaSearchRequested = false;
// 0x00950532
bool BsInsectFieldMgr::s_HasRafflesia = false;
// 0x00950533
u8 BsInsectFieldMgr::s_Weather = 0;
// 0x00950534
BsInsectFieldMgr* BsInsectFieldMgr::s_pInstance = NULL;
// 0x00950538
s32 BsInsectFieldMgr::s_AntUnitX = 0;
// 0x0095053C
s32 BsInsectFieldMgr::s_AntUnitZ = 0;
// 0x00950540
f32 BsInsectFieldMgr::s_RafflesiaX = 0.0f;
// 0x00950544
f32 BsInsectFieldMgr::s_RafflesiaZ = 0.0f;
// 0x00950548
s32 BsInsectFieldMgr::s_SpawnIntervals[2] = {90, 45};
// (the intervals above are set by the static initializer of the file)
// 0x0079BB70 (static initializer)

// (filled by a static initializer of the game code)
// 0x00A19158
ProcName g_InsectProcNames[item::INSECT_ID_NUM];

// (flags of the game, owners unknown)

namespace {

// the netgame states of the net states of the insects
// 0x00847FBE
const u8 s_InsectNetStateIds[BsInsectFieldMgr::MAX_ENTRY] = {
    netgame::STATE_INSECT_FIRST + 0,
    netgame::STATE_INSECT_FIRST + 1,
    netgame::STATE_INSECT_FIRST + 2,
    netgame::STATE_INSECT_FIRST + 3,
    netgame::STATE_INSECT_FIRST + 4,
    netgame::STATE_INSECT_FIRST + 5,
    netgame::STATE_INSECT_FIRST + 6,
    netgame::STATE_INSECT_FIRST + 7,
    netgame::STATE_INSECT_FIRST + 8,
    netgame::STATE_INSECT_FIRST + 9,
    netgame::STATE_INSECT_FIRST + 10,
    netgame::STATE_INSECT_FIRST + 11,
};

// the bits of the insects of the hours until 6:00 (IsInsectOfToday) and the time (hour) they were made for
// 0x0098C290
u32 s_InsectOfTodayBits[3];
// 0x00950550
s64 s_InsectOfTodayTime;

// the most flies, the most feathers at Festivale
const u32 FLY_MAX = 4;
const u32 FEATHER_MAX = 5;
// the most insects on the island
const u32 ISLAND_INSECT_MAX = 4;
// the frames between two searches for food of the ants, two checks of the food, two flee checks
const u16 ANT_SEARCH_FRAMES = 60;
const u16 ANT_CHECK_FRAMES = 150;
const u8 FLEE_FRAMES = 10;
// the frames of the timer of an actor
const s32 ACTOR_TIMER_FRAMES = 300;

// the weather is rain / snow
inline bool IsRainWeather(u32 weather)
{
    return weather == weather::WEATHER_RAIN || weather == weather::WEATHER_HEAVY_RAIN;
}
inline bool IsSnowWeather(u32 weather)
{
    return weather == weather::WEATHER_SNOW || weather == weather::WEATHER_HEAVY_SNOW;
}

// the net state shared with netgame (the member, inline here like in the original)
inline void ShareNetStateOf(BsInsectFieldMgr* mgr, s32 index)
{
    mgr->ShareNetState(index);
}

// the net states from netgame
inline void CopyNetStates(BsInsectFieldMgr* mgr)
{
    for (u32 i = 0; i < BsInsectFieldMgr::MAX_ENTRY; i++) {
        std::memcpy(&mgr->m_NetInsectStates[i], netgame::GetState(s_InsectNetStateIds[i]),
                    sizeof(BsInsectFieldMgr::NetInsectState));
    }
}

// the index of the permanent entry / resource of an insect (the ants, else the bees)
inline u32 GetPermanentIndex(u8 id)
{
    return id == item::INSECT_ID_ANT ? 1 : 0;
}

// the insects that do not like the current weather go away (and the ants in rain)
inline void StopInsectsForWeather(BsInsectFieldMgr* mgr)
{
    BsInsectFieldMgr::s_Weather = weather::GetCurrentWeather();
    for (BsInsectFieldMgr::ListInsectEntry* entry = mgr->m_pNewest; entry != NULL; entry = entry->next) {
        AcInsectFieldBase* insect = entry->actor;
        if (insect != NULL && insect->m_InitState == AcObjectBase::INIT_STATE_DONE && !mgr->IsAllowedInWeather(insect->m_InsectId)) {
            entry->actor->GoAway();
        }
    }
    if (IsRainWeather(BsInsectFieldMgr::s_Weather)) {
        AcInsectFieldBase* ants = mgr->m_ListInsects2[1].actor;
        if (ants != NULL) {
            ants->GoAway();
        }
    }
}

// the number of the insects with the id
inline bool HasInsects(const BsInsectFieldMgr* mgr, u8 id, u32 max)
{
    u32 count = 0;
    for (BsInsectFieldMgr::ListInsectEntry* entry = mgr->m_pNewest; entry != NULL; entry = entry->next) {
        if (entry->actor != NULL && entry->actor->m_InsectId == id) {
            count++;
            if (count >= max) {
                return true;
            }
        }
    }
    return false;
}

// the process of the insect in the entry (in its heap)
inline void CreateActor(BsInsectFieldMgr* mgr, BsInsectFieldMgr::ListInsectEntry* entry, u8 id, u32 arg,
                                      const ssys::ma::Vec3* position, const math::Angle16Vec3* rotation)
{
    entry->alloc.m_pHeap->freeAll();
    sead::ScopedCurrentHeapSetter setter(entry->alloc.m_pHeap);
    entry->actor = static_cast<AcInsectFieldBase*>(Actor::Create(g_InsectProcNames[id], mgr, arg, position, rotation));
}

} // namespace

// 0x0071D85C (name is ours)
void BsInsectFieldMgr::ShareNetState(s32 index)
{
    if (index < static_cast<s32>(MAX_ENTRY)) {
        netgame::UpdateState(s_InsectNetStateIds[index], &m_NetInsectStates[index], true);
    }
}

// 0x002AAB8C
bool BsInsectFieldMgr::CreateAnts(const ssys::ma::Vec3* position)
{
    ssys::ma::Vec3 at = *position;
    math::Angle16Vec3 rotation;
    rotation.x.value = 0;
    rotation.y.value = 0;
    rotation.z.value = 0;
    if (!g_InsectPlaceFuncs[item::INSECT_ID_ANT](&at, &rotation, item::INSECT_ID_ANT)) {
        return false;
    }
    ListInsectEntry* entry = &s_pInstance->m_ListInsects2[1];
    entry->serial = s_pInstance->MakeSerial();
    const u32 arg = AcObjectBase::MakeCreateArg(item::INSECT_ID_ANT, entry->serial, entry->index, 0, 0);
    entry->alloc.m_pHeap->freeAll();
    sead::ScopedCurrentHeapSetter setter(entry->alloc.m_pHeap);
    entry->actor = static_cast<AcInsectFieldBase*>(
        Actor::Create(g_InsectProcNames[item::INSECT_ID_ANT], s_pInstance, arg, &at, &rotation));
    return true;
}

// 0x002AAC8C
bool BsInsectFieldMgr::CreateFly(const ssys::ma::Vec3* position)
{
    if (HasInsects(this, item::INSECT_ID_FLY, FLY_MAX)) {
        return false;
    }
    s32 unit[2];
    FdInfo::ToUnit(unit[0], unit[1], *position);
    if (AcObjectBase::IsUnitInView(unit, item::INSECT_ID_FLY, true)) {
        return false;
    }
    if (SpawnInsect(item::INSECT_ID_FLY, position)) {
        m_SpawnTimer = m_SpawnInterval;
    } else {
        m_SpawnTimer = 0;
    }
    return true;
}

// 0x002AAD4C
bool BsInsectFieldMgr::RequestResource(u8 id, const char* path)
{
    if (g_InsectParams[id].isPermanent) {
        InsectResource* resource = &m_Resources2[GetPermanentIndex(id)];
        resource->id = id;
        return LoadResource(resource, path);
    }
    // (the resource of the insect, else the least recently requested free one)
    InsectResource* resource;
    for (resource = m_pRes1; resource != NULL; resource = resource->next) {
        if (resource->id == id) {
            break;
        }
    }
    bool isReleased = false;
    if (resource == NULL) {
        for (resource = m_pRes2; resource != NULL; resource = resource->prev) {
            if (resource->refCount == 0) {
                break;
            }
        }
        if (resource == NULL) {
            return false;
        }
        if (resource->loader.m_SetupResult != g3d::ResourceSet::SETUP_RESULT_NONE &&
            resource->loader.m_GraphicsFile.IsValid()) {
            resource->loader.Unload();
            if (m_IsVram) {
                resource->vramBank.ReleaseSlot(0);
            } else {
                resource->bank.ReleaseSlot(0);
            }
            isReleased = true;
            resource->isLoaded = false;
        }
        resource->id = id;
    }
    // (to the front of the list)
    if (resource->prev != NULL) {
        resource->prev->next = resource->next;
        if (resource->next != NULL) {
            resource->next->prev = resource->prev;
        } else {
            m_pRes2 = resource->prev;
        }
        resource->prev = NULL;
        resource->next = m_pRes1;
        m_pRes1->prev = resource;
        m_pRes1 = resource;
    }
    if (isReleased) {
        return false;
    }
    return LoadResource(resource, path);
}

// 0x002AAEF8
void BsInsectFieldMgr::GetResource(g3d::ResourceLoader** loader, u8 id)
{
    InsectResource* resource;
    if (g_InsectParams[id].isPermanent) {
        resource = &m_Resources2[GetPermanentIndex(id)];
    } else {
        for (resource = m_pRes1; resource != NULL; resource = resource->next) {
            if (resource->id == id) {
                break;
            }
        }
        resource->refCount++;
    }
    *loader = &resource->loader;
}

// 0x002AAF80
bool BsInsectFieldMgr::CreateBees(const ssys::ma::Vec3* position)
{
    if (s_pInstance == NULL || s_pInstance->m_ListInsects2[0].actor != NULL) {
        return false;
    }
    ssys::ma::Vec3 at = *position;
    math::Angle16Vec3 rotation;
    rotation.x.value = 0;
    rotation.y.value = 0;
    rotation.z.value = 0;
    if (!g_InsectPlaceFuncs[item::INSECT_ID_BEE](&at, &rotation, item::INSECT_ID_BEE)) {
        return false;
    }
    ListInsectEntry* entry = &s_pInstance->m_ListInsects2[0];
    entry->serial = s_pInstance->MakeSerial();
    const u32 arg = AcObjectBase::MakeCreateArg(item::INSECT_ID_BEE, entry->serial, entry->index, 0, 0);
    entry->alloc.m_pHeap->freeAll();
    sead::ScopedCurrentHeapSetter setter(entry->alloc.m_pHeap);
    entry->actor = static_cast<AcInsectFieldBase*>(
        Actor::Create(g_InsectProcNames[item::INSECT_ID_BEE], s_pInstance, arg, &at, &rotation));
    return true;
}

// 0x002AB0A8
bool BsInsectFieldMgr::RollFlea()
{
    const SpawnEntry* entry = GetInsectSpawnTable(time::GetCurrentDate());
    u16 low = 0;
    while (entry->id != item::INSECT_ID_FLEA) {
        low = entry->rate;
        entry++;
        if (entry->rate >= s_SpawnRateTotal) {
            return false;
        }
    }
    const u16 value = GetRandom(s_SpawnRateTotal);
    return low <= value && value < entry->rate;
}

// 0x002AB114
BsInsectFieldMgr::ListInsectEntry* BsInsectFieldMgr::GetPermanentEntry(u8 id)
{
    return &m_ListInsects2[GetPermanentIndex(id)];
}

// 0x002AB2B4
void BsInsectFieldMgr::UpdateAnts()
{
    if (s_AntState == ANT_STATE_NONE || netgame::IsMultiPlayer() ||
        stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent()) ||
        PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false) == NULL) {
        return;
    }
    const u8 weather = s_Weather;
    if (IsRainWeather(weather)) {
        return;
    }
    switch (s_AntState) {
    case ANT_STATE_SEARCH: {
        if (++m_AntTimer <= ANT_SEARCH_FRAMES) {
            return;
        }
        m_AntTimer = 0;
        bool hasFly = false;
        // (flies come too, unless a Rafflesia has them)
        AcObjectBase::InsectUnitTest isFlyFood = NULL;
        if (!s_HasRafflesia && m_pFree != NULL && !IsSnowWeather(weather) && GetRandom(100) <= 80) {
            isFlyFood = IsFlyFood;
        }
        s32 antUnit[2];
        s32 flyUnit[2];
        if (!AcObjectBase::FindFoodUnits(antUnit, flyUnit, &hasFly, IsAntFood, isFlyFood, item::INSECT_ID_ANT, item::INSECT_ID_FLY)) {
            s_AntState = ANT_STATE_NONE;
        } else {
            s_AntUnitX = antUnit[0];
            s_AntUnitZ = antUnit[1];
            s_AntState = ANT_STATE_FOUND;
        }
        if (hasFly) {
            ssys::ma::Vec3 position;
            FdInfo::ToWorld(&position, flyUnit[0], flyUnit[1]);
            CreateFly(&position);
        }
        break;
    }
    case ANT_STATE_FOUND: {
        s32 unit[2] = {s_AntUnitX, s_AntUnitZ};
        if (AcObjectBase::IsUnitInView(unit, item::INSECT_ID_ANT, true)) {
            return;
        }
        if (++m_AntTimer <= ANT_CHECK_FRAMES) {
            return;
        }
        m_AntTimer = 0;
        // (the food is still there: the ants come)
        Field* field = FdInfo::GetCurrentField();
        s32 blockX;
        s32 blockZ;
        s32 unitX;
        s32 unitZ;
        FdInfo::ToBlockAndLocalUnit(blockX, blockZ, unitX, unitZ, s_AntUnitX, s_AntUnitZ);
        const SvFgName* item = field->GetFg(blockX, blockZ, unitX, unitZ, 0);
        if (item != NULL && IsAntFood(item, NULL, 0)) {
            ssys::ma::Vec3 position;
            FdInfo::ToCenterWorld(&position, s_AntUnitX, s_AntUnitZ);
            if (CreateAnts(&position)) {
                s_AntState = ANT_STATE_CREATED;
                return;
            }
        }
        s_AntState = ANT_STATE_SEARCH;
        break;
    }
    default:
        break;
    }
}

// 0x002AB52C
bool BsInsectFieldMgr::IsAntFood(const SvFgName* item, const s32*, u8)
{
    const u32 kind = item->GetKind();
    if (kind == item::KIND_BAD_KABU || kind == item::KIND_CANDY || kind == item::KIND_LOLLIPOP ||
        kind == item::KIND_BAD_FRUIT) {
        if (!item->IsBuried()) {
            return true;
        }
    }
    return false;
}

// 0x002AB56C
bool BsInsectFieldMgr::IsFlyFood(const SvFgName* item, const s32*, u8)
{
    const u32 kind = item->GetKind();
    if (kind == item::KIND_BAD_KABU || kind == item::KIND_DUST) {
        if (!item->IsBuried()) {
            return true;
        }
    }
    return false;
}

// 0x002AB5A0
bool BsInsectFieldMgr::CanSpawn(u8 id)
{
    if (netgame::GetNetgameType() != netgame::TYPE_DREAM) {
        return true;
    }
    if (id == item::INSECT_ID_SNOWFLAKE) {
        return false;
    }
    s32 index = 0;
    s32 kind = item::KIND_INSECT;
    GetInsectItemKind(&index, &kind, id);
    if (kind != item::KIND_INSECT) {
        return true;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return false;
    }
    const SvPlayerUnlockedItems* unlocked = &player->unlockedItems;
    const u8 period = GetInsectPeriod(time::GetCurrentDate());
    if (m_DreamListPeriod != period) {
        m_DreamListPeriod = period;
        GetFrequentInsects(m_DreamList);
        // (the listed insects the player has caught; the last of them is moved to the end of the list)
        s32 listIndex = 0;
        s32 listKind = item::KIND_INSECT;
        s32 isCaught[3] = {0, 0, 0};
        s32 count = 0;
        for (s32 j = 0; j < 3; j++) {
            if (m_DreamList[j] >= item::INSECT_ID_NUM) {
                continue;
            }
            GetInsectItemKind(&listIndex, &listKind, m_DreamList[j]);
            if (listKind != item::KIND_INSECT) {
                continue;
            }
            if (!unlocked->IsUnlockedOfKind(item::KIND_INSECT, listIndex)) {
                continue;
            }
            count++;
            isCaught[j] = true;
            if (j == 2) {
                s32 swap = 0;
                if (count != 1 && count == 2 && isCaught[0]) {
                    swap = 1;
                }
                const u8 other = m_DreamList[swap];
                m_DreamList[swap] = m_DreamList[2];
                m_DreamList[2] = other;
            }
        }
    }
    if (m_DreamList[0] == id || m_DreamList[1] == id) {
        return true;
    }
    return unlocked->IsUnlockedOfKind(item::KIND_INSECT, id);
}

// 0x002AB768
void BsInsectFieldMgr::RemoveInsect(AcInsectFieldBase* insect)
{
    ListInsectEntry* prev = NULL;
    for (ListInsectEntry* entry = m_pNewest; entry != NULL; entry = entry->next) {
        if (entry->actor == insect) {
            // (the resource is used once less)
            const u8 id = insect->m_InsectId;
            InsectResource* resource;
            for (resource = m_pRes1; resource != NULL; resource = resource->next) {
                if (resource->id == id) {
                    break;
                }
            }
            if (resource != NULL && resource->refCount != 0) {
                resource->refCount--;
            }
            entry->actor = NULL;
            if (prev != NULL) {
                prev->next = entry->next;
            } else {
                m_pNewest = entry->next;
            }
            entry->next = m_pFree;
            m_pFree = entry;
            return;
        }
        prev = entry;
    }
}

// 0x002AB80C
u8 BsInsectFieldMgr::MakeSerial()
{
    bool isUsed;
    do {
        m_Serial++;
        isUsed = false;
        for (ListInsectEntry* entry = m_pNewest; entry != NULL; entry = entry->next) {
            if (entry->actor != NULL && entry->actor->m_Serial == m_Serial) {
                isUsed = true;
                break;
            }
        }
        if (isUsed) {
            continue;
        }
        for (u32 i = 0; i < PERMANENT_ENTRY_NUM; i++) {
            if (m_ListInsects2[i].actor != NULL && m_ListInsects2[i].actor->m_Serial == m_Serial) {
                isUsed = true;
                break;
            }
        }
    } while (isUsed);
    return m_Serial;
}

// 0x002AB894
bool BsInsectFieldMgr::LoadResource(InsectResource* resource, const char* path)
{
    if (resource->isLoaded && resource->loader.m_SetupResult != g3d::ResourceSet::SETUP_RESULT_NONE &&
        resource->loader.m_GraphicsFile.IsValid()) {
        return true;
    }
    ssys::ma::HeapAllocator* alloc =
        m_IsVram ? &resource->vramBank.m_Allocators[0] : &resource->bank.m_Allocators[0];
    if (!resource->loader.LoadAsync(sead::SafeStringBase<char>(path), alloc->m_pHeap,
                                    g3d::ResourceLoader::CGFX_ALIGNMENT)) {
        return false;
    }
    if (resource->loader.IsLoadFailed()) {
        resource->loader.Unload();
        return false;
    }
    if (m_IsVram) {
        resource->loader.SetHeaps(resource->vramBank.m_pVramAHeaps[0], resource->vramBank.m_pVramBHeaps[0], NULL);
        resource->loader.Read(0x10000, 0x30000, 0x20000);
    }
    resource->loader.InitializeCgfx(alloc, NULL, true);
    resource->isLoaded = true;
    return true;
}

// 0x002AB988
void BsInsectFieldMgr::UpdateSpawn()
{
    if (m_SpawnTimer > 0) {
        m_SpawnTimer--;
        return;
    }
    // (flies at the Rafflesia)
    if (s_HasRafflesia && !stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent()) && !IsRainWeather(s_Weather) &&
        !IsSnowWeather(s_Weather) && CreateFly(&m_DefaultPosition)) {
        return;
    }
    if (SpawnInsect(item::INSECT_ID_INVALID, NULL)) {
        m_SpawnTimer = m_SpawnInterval;
    } else {
        m_SpawnTimer = 0;
    }
}

// 0x002ABA2C
bool BsInsectFieldMgr::SpawnInsect(u8 id, const ssys::ma::Vec3* position)
{
    if (m_pFree == NULL) {
        StopInsectsForWeather(this);
        return true;
    }
    if (BsNpcMgr::s_Unknown951154) {
        return true;
    }
    if (id == item::INSECT_ID_INVALID) {
        id = PickInsect();
    }
    if (id >= item::INSECT_ID_NUM) {
        return false;
    }
    // (the mosquitos, tarantulas and scorpions only after the first day)
    if (id == item::INSECT_ID_MOSQUITO || id == item::INSECT_ID_TARANTULA || id == item::INSECT_ID_SCORPION) {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && !player->playerFlags.finishedFirstDay) {
            return true;
        }
        if (BsNpcMgr::s_Unknown951153 | BsNpcMgr::s_Unknown951155) {
            return true;
        }
    }
    StopInsectsForWeather(this);
    if (stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
        u32 count = 0;
        for (ListInsectEntry* entry = m_pNewest; entry != NULL; entry = entry->next) {
            if (entry->actor != NULL) {
                count++;
                if (count >= ISLAND_INSECT_MAX) {
                    return true;
                }
            }
        }
    }
    if (g_InsectParams[id].isPermanent) {
        return true;
    }
    switch (id) {
    case item::INSECT_ID_BEE:
    case item::INSECT_ID_ANT:
    case item::INSECT_ID_WALKING_LEAF:
    case item::INSECT_ID_BAGWORM:
    case item::INSECT_ID_DUNG_BEETLE:
    case item::INSECT_ID_HERMIT_CRAB:
    case item::INSECT_ID_FLEA:
    case item::INSECT_ID_MOSQUITO:
    case item::INSECT_ID_FLY:
    case item::INSECT_ID_SPIDER:
    case item::INSECT_ID_TARANTULA:
    case item::INSECT_ID_SCORPION:
        if (netgame::IsMultiPlayer()) {
            return true;
        }
        break;
    default:
        break;
    }
    if (!IsAllowedInWeather(id)) {
        return true;
    }
    if (!CanSpawn(id)) {
        return true;
    }
    if (id == item::INSECT_ID_FLY) {
        if (HasInsects(this, item::INSECT_ID_FLY, FLY_MAX)) {
            return true;
        }
    } else if (id == item::INSECT_ID_TARANTULA || id == item::INSECT_ID_SCORPION) {
        for (ListInsectEntry* entry = m_pNewest; entry != NULL; entry = entry->next) {
            if (entry->actor != NULL) {
                const u8 other = entry->actor->m_InsectId;
                if (other == item::INSECT_ID_TARANTULA || other == item::INSECT_ID_SCORPION) {
                    return true;
                }
            }
        }
    }
    ssys::ma::Vec3 at;
    if (position != NULL) {
        at = *position;
    }
    math::Angle16Vec3 rotation;
    rotation.x.value = 0;
    rotation.y.value = 0;
    rotation.z.value = 0;
    if (g_InsectPlaceFuncs[id](&at, &rotation, id)) {
        CreateInsect(static_cast<item::InsectID>(id), at, rotation);
    }
    return true;
}

// 0x002ABE38
bool BsInsectFieldMgr::IsAllowedInWeather(u8 id)
{
    const u8 weather = s_Weather;
    switch (id) {
    case item::INSECT_ID_COMMON_BUTTERFLY:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 13:
    case 14:
    case 16:
    case item::INSECT_ID_ORCHID_MANTIS:
    case 25:
    case 26:
    case item::INSECT_ID_BANDED_DRAGONFLY:
    case 28:
    case 30:
    case 34:
    case 35:
    case 36:
    case 41:
    case item::INSECT_ID_VIOLIN_BEETLE:
    case item::INSECT_ID_LONGHORN_BEETLE:
    case item::INSECT_ID_FIREFLY:
    case item::INSECT_ID_MOSQUITO:
    case item::INSECT_ID_FLY:
    case item::INSECT_ID_TARANTULA:
    case item::INSECT_ID_SCORPION:
        // (not in rain or snow)
        if (IsRainWeather(weather) || IsSnowWeather(weather)) {
            return false;
        }
        return true;
    case item::INSECT_ID_ANT:
        // (not in rain)
        if (IsRainWeather(weather)) {
            return false;
        }
        return true;
    case 33:
        // (only in rain)
        if (IsRainWeather(weather)) {
            return true;
        }
        return false;
    case item::INSECT_ID_SNOWFLAKE: {
        // (in the snow season at a snowman, else only in snow)
        const SvSnowman* snowmen = GetGardenPlus()->data.townData.snowmen;
        for (u32 i = 0; i < 4; i++) {
            if ((snowmen[i].topSnowBallSize & 1) && snowmen[i].Func7719D0()) {
                if (weather::IsSnowCoverSeason()) {
                    return true;
                }
                break;
            }
        }
        if (IsSnowWeather(s_Weather)) {
            return true;
        }
        return false;
    }
    default:
        return true;
    }
}

// 0x002AC010
void BsInsectFieldMgr::ReleaseSnowball(u32 index)
{
    if (index < 2) {
        m_IsSnowballUsed[index] = false;
    }
}

// 0x002AC02C
const char* BsInsectFieldMgr::GetBeeGroupPath()
{
    return "Insect/ins_bee_group.bcres";
}

// 0x002AC038
bool BsInsectFieldMgr::FindSnowballForDungBeetle(ssys::ma::Vec3* position)
{
    if (BsSnowBallMgr::s_pInstance == NULL) {
        return false;
    }
    for (u32 i = 0; i < 2; i++) {
        if (m_IsSnowballUsed[i] || i >= 6) {
            continue;
        }
        Actor* snowball = g_SnowBalls[i];
        if (snowball == NULL) {
            continue;
        }
        const ssys::ma::Vec3 at = snowball->m_Position;
        s32 unit[2];
        FdInfo::ToUnit(unit[0], unit[1], at);
        if (!AcObjectBase::IsUnitInView(unit, item::INSECT_ID_DUNG_BEETLE, true)) {
            m_IsSnowballUsed[i] = true;
            *position = at;
            m_DungBeetleSnowball = i;
            return true;
        }
    }
    return false;
}

// 0x002AC134
bool BsInsectFieldMgr::ForEachInsect(bool (*func)(AcInsectFieldBase* insect, void* arg), void* arg)
{
    bool result = false;
    for (ListInsectEntry* entry = m_pNewest; entry != NULL; entry = entry->next) {
        result |= func(entry->actor, arg);
    }
    return result;
}

// 0x002AC174
void BsInsectFieldMgr::UpdateRafflesia()
{
    if (s_IsRafflesiaSearchRequested) {
        s_IsRafflesiaSearchRequested = false;
        s_HasRafflesia = false;
        if (fgobj::FindRafflesiaPosition(&m_DefaultPosition)) {
            m_DefaultPosition.y = FdInfo::GetHeight(m_DefaultPosition, FIELD_NAME_CURRENT);
            s_HasRafflesia = true;
            s_RafflesiaX = m_DefaultPosition.x;
            s_RafflesiaZ = m_DefaultPosition.z;
        }
    } else if (s_HasRafflesia) {
        m_DefaultPosition.x = s_RafflesiaX;
        m_DefaultPosition.z = s_RafflesiaZ;
        m_DefaultPosition.y = FdInfo::GetHeight(m_DefaultPosition, FIELD_NAME_CURRENT);
    }
}

// 0x002AC210
void BsInsectFieldMgr::CreateInsectFromNetState(u32 index)
{
    ListInsectEntry* entry = &m_ListInsects[index];
    const NetInsectState& state = m_NetInsectStates[index];
    // (the entry from the free list into the list of the insects)
    ListInsectEntry* found = m_pFree;
    if (found == entry) {
        m_pFree = found->next;
    } else {
        while (found != NULL) {
            ListInsectEntry* next = found->next;
            if (next == entry) {
                found->next = next->next;
                found = next;
                break;
            }
            found = next;
        }
    }
    if (found == NULL) {
        return;
    }
    found->next = m_pNewest;
    m_pNewest = found;

    math::Angle16Vec3 rotation;
    rotation.x.value = 0;
    rotation.y.value = 0;
    rotation.z.value = 0;
    ssys::ma::Vec3 position;
    position.x = static_cast<f32>(static_cast<u32>(state.posX << 2));
    position.z = static_cast<f32>(static_cast<u32>(state.posZ << 2));
    const u8 id = state.id;
    if (id >= item::INSECT_ID_NUM) {
        return;
    }
    found->serial = static_cast<u8>(state.serial);
    const u32 arg = AcObjectBase::MakeCreateArg(id, found->serial, index, 0, 0);
    g_InsectNetPlaceFuncs[id](&position, &rotation, id);
    CreateActor(this, found, id, arg, &position, &rotation);
}

// 0x002AC3C8
u8 BsInsectFieldMgr::PickInsect()
{
    SvPlayer* player = SvGetCurrentPlayer();
    // (at Festivale sometimes a feather)
    if (!stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent()) &&
        PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false) != NULL && player != NULL &&
        player->playerFlags.finishedFirstDay && !player->playerFlags.unk_0x2B_7 &&
        event::IsActive(event::EVENT_ID_FESTIVALE)) {
        u32 count = 0;
        for (ListInsectEntry* entry = m_pNewest; entry != NULL; entry = entry->next) {
            if (entry->actor != NULL && static_cast<u32>(entry->actor->m_InsectId - item::INSECT_ID_RED_FEATHER) <= 7) {
                count++;
            }
        }
        if (count < FEATHER_MAX) {
            const u32 value = GetRandom(100);
            if (value < 5) {
                return item::INSECT_ID_RAINBOW_FEATHER;
            }
            if (value < 95) {
                SvFgName feather(item::KIND_FEATHER, value % 7);
                return GetInsectId(feather);
            }
        }
    }
    const SpawnEntry* entry = GetInsectSpawnTable(time::GetCurrentDate());
    const u32 value = GetRandom(s_SpawnRateTotal);
    while (entry->rate <= value) {
        entry++;
    }
    return entry->id;
}

// 0x002AC52C
BsInsectFieldMgr::ListInsectEntry* BsInsectFieldMgr::FindEntryBySerial(u8 serial)
{
    for (ListInsectEntry* entry = m_pNewest; entry != NULL; entry = entry->next) {
        if (entry->serial == serial) {
            return entry;
        }
    }
    if (m_ListInsects2[0].actor != NULL && m_ListInsects2[0].serial == serial) {
        return &m_ListInsects2[0];
    }
    if (m_ListInsects2[1].actor != NULL && m_ListInsects2[1].serial == serial) {
        return &m_ListInsects2[1];
    }
    return NULL;
}

// 0x002AC59C
f32 BsInsectFieldMgr::Func2AC59C()
{
    return 120.0f;
}

// 0x002AC5A8
void BsInsectFieldMgr::UpdateEventStops()
{
    const bool isStopAll = BsNpcMgr::s_Unknown951154;
    if (BsNpcMgr::s_Unknown951153 | BsNpcMgr::s_Unknown951155 | isStopAll) {
        for (ListInsectEntry* entry = m_pNewest; entry != NULL; entry = entry->next) {
            AcInsectFieldBase* insect = entry->actor;
            if (insect == NULL) {
                continue;
            }
            if (BsNpcMgr::s_Unknown951154) {
                insect->Stop();
            } else if (BsNpcMgr::s_Unknown951153 | BsNpcMgr::s_Unknown951155) {
                const u8 id = insect->m_InsectId;
                if ((id == item::INSECT_ID_MOSQUITO || id == item::INSECT_ID_TARANTULA ||
                     id == item::INSECT_ID_SCORPION) &&
                    insect->m_InitState == AcObjectBase::INIT_STATE_DONE) {
                    insect->GoAway();
                }
            }
        }
        for (u32 i = 0; i < PERMANENT_ENTRY_NUM; i++) {
            AcInsectFieldBase* insect = m_ListInsects2[i].actor;
            if (insect == NULL) {
                continue;
            }
            if (BsNpcMgr::s_Unknown951154) {
                insect->Stop();
            } else if (BsNpcMgr::s_Unknown951153 | BsNpcMgr::s_Unknown951155) {
                if (!demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false) && i == 0 &&
                    insect->m_InitState == AcObjectBase::INIT_STATE_DONE) {
                    insect->GoAway();
                }
            }
        }
    }
    if (isStopAll) {
        m_IsStoppedByEvent = true;
    } else if (m_IsStoppedByEvent) {
        m_IsStoppedByEvent = false;
        RequestRafflesiaSearch();
        UpdateRafflesia();
    }
}

// 0x002AC738
void BsInsectFieldMgr::SyncNetStates()
{
    CopyNetStates(this);
    m_NeedsNetStateRefresh = true;
    for (u32 i = 0; i < MAX_ENTRY; i++) {
        AcInsectFieldBase* insect = m_ListInsects[i].actor;
        const NetInsectState& state = m_NetInsectStates[i];
        if (insect != NULL) {
            if (state.id == item::INSECT_ID_INVALID && static_cast<u8>(state.serial) == insect->m_Serial &&
                insect->IsRemovedWithNetState()) {
                insect->Stop();
            }
            if (state.id != insect->m_InsectId || static_cast<u8>(state.serial) != insect->m_Serial) {
                insect->Stop();
            }
        } else if (state.id != item::INSECT_ID_INVALID) {
            CreateInsectFromNetState(i);
        }
    }
}

// 0x002AC868
bool BsInsectFieldMgr::UpdateActorTimer(Actor* actor)
{
    if (demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false)) {
        return false;
    }
    if (m_pTimedActors.mBuffer[0] == actor) {
        if (m_ActorTimers[0] > 0) {
            m_ActorTimers[0]--;
            return false;
        }
        return true;
    }
    if (m_pTimedActors.mBuffer[1] == actor) {
        if (m_ActorTimers[1] > 0) {
            m_ActorTimers[1]--;
            return false;
        }
        return true;
    }
    return false;
}

// 0x002AC908
s8 BsInsectFieldMgr::TakeDungBeetleSnowball()
{
    const s8 index = m_DungBeetleSnowball;
    m_DungBeetleSnowball = -1;
    return index;
}

// 0x002AC924
void BsInsectFieldMgr::CreateInsect(item::InsectID id, const ssys::ma::Vec3& position,
                                    const math::Angle16Vec3& rotation)
{
    ListInsectEntry* entry = m_pFree;
    entry->serial = MakeSerial();
    const u32 arg = AcObjectBase::MakeCreateArg(id, entry->serial, entry->index, 0, 0);
    CreateActor(this, entry, id, arg, &position, &rotation);
    if (entry->actor != NULL) {
        const s32 index = m_pFree->index;
        NetInsectState& state = m_NetInsectStates[index];
        state.id = id;
        state.serial = entry->serial;
        state.state = entry->actor->GetNetStateValue();
        state.owner = netgame::GetMyPlayerNo();
        state.posX = static_cast<u32>(position.x) >> 2;
        state.posZ = static_cast<u32>(position.z) >> 2;
        state.isShown = 0;
        ShareNetStateOf(this, index);
    }
    m_pFree = entry->next;
    entry->next = m_pNewest;
    m_pNewest = entry;
}

// 0x002ACB48
u32 BsInsectFieldMgr::Func2ACB48(const nn::fnd::DateTimeParameters*, u32)
{
    return Func114D08();
}

// 0x002ACB50
void BsInsectFieldMgr::ClearPermanentEntry(Actor* actor)
{
    for (u32 i = 0; i < PERMANENT_ENTRY_NUM; i++) {
        ListInsectEntry& entry = m_ListInsects2[i];
        if (entry.actor == actor) {
            // (the ants search for food again)
            if (entry.actor->m_InsectId == item::INSECT_ID_ANT) {
                s_AntState = ANT_STATE_SEARCH;
            }
            entry.actor = NULL;
            return;
        }
    }
}

// 0x002ACB9C
s32 BsInsectFieldMgr::Func2ACB9C()
{
    return 1800;
}

// 0x002ACBA8
void BsInsectFieldMgr::UpdateFlee()
{
    if (++m_FleeTimer > FLEE_FRAMES) {
        m_FleeTimer = 0;
    } else if (m_FleeTimer != 0) {
        return;
    }
    for (s32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        const u8 player = i;
        ssys::ma::Vec3 position;
        if (!Func5C1760(&position, player)) {
            continue;
        }
        for (ListInsectEntry* entry = m_pNewest; entry != NULL; entry = entry->next) {
            AcInsectFieldBase* insect = entry->actor;
            if (insect == NULL || insect->m_InitState != AcObjectBase::INIT_STATE_DONE) {
                continue;
            }
            const f32 dx = insect->m_Position.x - position.x;
            const f32 dz = insect->m_Position.z - position.z;
            if (dx * dx + dz * dz < insect->m_Radius * insect->m_Radius) {
                insect->OnPlayerNear(&position, player);
            }
        }
    }
}

// 0x002ACC84
void BsInsectFieldMgr::UnregisterTimedActor(Actor* actor)
{
    for (u32 i = 0; i < 2; i++) {
        if (m_pTimedActors.mBuffer[i] == actor) {
            m_pTimedActors.mBuffer[i] = NULL;
            return;
        }
    }
}

// 0x002ACCB0
void BsInsectFieldMgr::ResetActorTimers()
{
    m_ActorTimers[1] = ACTOR_TIMER_FRAMES;
    m_ActorTimers[0] = ACTOR_TIMER_FRAMES;
}

// 0x002ACCC4
bool BsInsectFieldMgr::RegisterTimedActor(Actor* actor)
{
    s32 free = -1;
    for (s32 i = 0; i < 2; i++) {
        if (m_pTimedActors.mBuffer[i] == actor) {
            return true;
        }
        if (m_pTimedActors.mBuffer[i] == NULL) {
            free = i;
        }
    }
    if (free == -1) {
        return false;
    }
    m_pTimedActors[free] = actor;
    return true;
}

// 0x002ACD28
u32 BsInsectFieldMgr::CanMoleCricketAppear(const nn::fnd::DateTimeParameters* date, u32)
{
    return CanAppear(item::INSECT_ID_MOLE_CRICKET, APPEAR_MODE_ANY, date);
}

// 0x002ACD38
bool BsInsectFieldMgr::CanAppear(u8 id, u32 mode, const nn::fnd::DateTimeParameters* date)
{
    // 0x00847FB8
    static const s8 s_InsectHours[6] = {23, 4, 8, 16, 17, 19};
    for (s32 i = 0; i < 6; i++) {
        nn::fnd::DateTimeParameters at = *date;
        time::SetHour(&at, s_InsectHours[i]);
        const SpawnEntry* entry = GetInsectSpawnTable(&at);
        while (entry->id != id) {
            if (entry->rate == s_SpawnRateTotal) {
                break;
            }
            entry++;
        }
        if (entry->id != id) {
            continue;
        }
        if (mode == APPEAR_MODE_DRY) {
            const u32 weather = weather::GetWeather(at);
            if (IsRainWeather(weather) || IsSnowWeather(weather)) {
                continue;
            }
            return true;
        }
        if (mode == APPEAR_MODE_SNOW) {
            if (IsSnowWeather(weather::GetWeather(at))) {
                return true;
            }
            continue;
        }
        return true;
    }
    return false;
}

// 0x002ACE14
u32 BsInsectFieldMgr::CanTigerBeetleAppear(const nn::fnd::DateTimeParameters* date, u32)
{
    return CanAppear(item::INSECT_ID_TIGER_BEETLE, APPEAR_MODE_ANY, date);
}

// 0x002ACE28
u32 BsInsectFieldMgr::CanOrchidMantisAppear(const nn::fnd::DateTimeParameters* date, u32)
{
    return CanAppear(item::INSECT_ID_ORCHID_MANTIS, APPEAR_MODE_DRY, date) && Func114C98();
}

// 0x002ACE60
oml::framework::Result BsInsectFieldMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x002ACE68
oml::framework::Result BsInsectFieldMgr::Initialize()
{
    switch (m_InitState) {
    case INIT_STATE_HEAPS:
        if (s_pInstance != NULL) {
            return oml::framework::RESULT_FAIL;
        }
        s_pInstance = this;
        m_SpawnTimer = m_SpawnInterval = s_SpawnIntervals[stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent())];
        m_Serial = 0;
        m_DreamListPeriod = INSECT_PERIOD_NUM;
        m_DungBeetleSnowball = -1;
        m_ActorTimers[0] = ACTOR_TIMER_FRAMES;
        m_ActorTimers[1] = ACTOR_TIMER_FRAMES;
        m_Alloc.CreateExpHeap(0x9ED80, HeapInit::s_pStageHeap, sead::SafeStringBase<char>("BsInsectFieldMgr"),
                              sead::Heap::HEAP_DIRECTION_FORWARD, false);
        CreateHeaps();
        for (u32 i = 0; i < MAX_ENTRY; i++) {
            m_NetInsectStates[i].Reset();
        }
        UpdateRafflesia();
        if (!netgame::IsMultiPlayer() || netgame::IsStageControl()) {
            m_IsSpawnOnInit = true;
        } else if (netgame::IsMultiPlayer() && !netgame::IsStageControl()) {
            m_IsCreateOnInit = true;
            CopyNetStates(this);
            m_NeedsNetStateRefresh = true;
        }
        m_InitState = INIT_STATE_SPAWN;
        return oml::framework::RESULT_RETRY;
    case INIT_STATE_SPAWN:
        if (m_IsSpawnOnInit) {
            if (netgame::IsMultiPlayer() && !netgame::IsStageControl()) {
                break;
            }
            UpdateSpawn();
            m_SpawnTimer = 0;
        } else if (m_IsCreateOnInit && netgame::IsMultiPlayer() && !netgame::IsStageControl()) {
            NetInsectState* state = GetNetState(m_InitIndex);
            if (state != NULL && state->id != item::INSECT_ID_INVALID) {
                CreateInsectFromNetState(m_InitIndex);
            }
        } else {
            break;
        }
        if (++m_InitIndex < MAX_ENTRY) {
            return oml::framework::RESULT_RETRY;
        }
        break;
    default:
        return oml::framework::RESULT_SUCCESS;
    }
    m_InitState = INIT_STATE_DONE;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AD104
bool BsInsectFieldMgr::IsRainy()
{
    return IsRainWeather(s_Weather);
}

// 0x002AD124
bool BsInsectFieldMgr::IsSnowy()
{
    return IsSnowWeather(s_Weather);
}

// 0x002AD144
oml::framework::Result BsInsectFieldMgr::Calc()
{
    if (!netgame::IsMultiPlayer()) {
        UpdateEventStops();
        UpdateAnts();
        UpdateSpawn();
        UpdateFlee();
    } else if (netgame::IsStageControl()) {
        UpdateEventStops();
        if (m_NeedsNetStateRefresh) {
            CopyNetStates(this);
        }
        m_NeedsNetStateRefresh = false;
        UpdateSpawn();
        // (the free entries have no insect)
        for (ListInsectEntry* entry = m_pFree; entry != NULL; entry = entry->next) {
            m_NetInsectStates[entry->index].id = item::INSECT_ID_INVALID;
            ShareNetStateOf(this, entry->index);
        }
        UpdateFlee();
    } else {
        SyncNetStates();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AD290
oml::framework::Result BsInsectFieldMgr::Finalize()
{
    // (the resources that are still loading are finished first)
    bool isLoaded = true;
    for (s32 i = 0; i < static_cast<s32>(MAX_ENTRY); i++) {
        if (!m_Resources[i].isLoaded) {
            RequestResource(m_Resources[i].id, g_InsectParams[m_Resources[i].id].path);
            isLoaded = false;
        }
    }
    for (s32 i = 0; i < static_cast<s32>(PERMANENT_ENTRY_NUM); i++) {
        if (!m_Resources2[i].isLoaded) {
            const char* path = m_Resources2[i].id == item::INSECT_ID_ANT ? g_InsectParams[item::INSECT_ID_ANT].path
                                                                         : GetBeeGroupPath();
            RequestResource(m_Resources2[i].id, path);
            isLoaded = false;
        }
    }
    if (!isLoaded) {
        return oml::framework::RESULT_RETRY;
    }
    bool isStopped = true;
    for (s32 i = 0; i < static_cast<s32>(MAX_ENTRY); i++) {
        if (m_ListInsects[i].actor != NULL) {
            m_ListInsects[i].actor->Stop();
            isStopped = false;
        }
    }
    for (s32 i = 0; i < static_cast<s32>(PERMANENT_ENTRY_NUM); i++) {
        if (m_ListInsects2[i].actor != NULL) {
            m_ListInsects2[i].actor->Stop();
            isStopped = false;
        }
    }
    if (!isStopped) {
        return oml::framework::RESULT_RETRY;
    }
    for (u32 i = 0; i < MAX_ENTRY; i++) {
        m_ListInsects[i].alloc.DestroyHeap();
    }
    for (u32 i = 0; i < PERMANENT_ENTRY_NUM; i++) {
        m_ListInsects2[i].alloc.DestroyHeap();
    }
    for (u32 i = 0; i < MAX_ENTRY; i++) {
        m_Resources[i].loader.Unload();
        if (m_IsVram) {
            m_Resources[i].vramBank.FinalizeBank();
        } else {
            m_Resources[i].bank.FinalizeBank();
        }
    }
    for (u32 i = 0; i < PERMANENT_ENTRY_NUM; i++) {
        m_Resources2[i].loader.Unload();
        if (m_IsVram) {
            m_Resources2[i].vramBank.FinalizeBank();
        } else {
            m_Resources2[i].bank.FinalizeBank();
        }
    }
    m_Alloc.DestroyHeap();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AD66C
bool BsInsectFieldMgr::IsInsectOfToday(u8 id)
{
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    const s64 time = time::MakeTime(now->year, now->month, now->day, now->hour, 0, 0);
    if (s_InsectOfTodayTime != time) {
        nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
        std::memset(s_InsectOfTodayBits, 0, sizeof(s_InsectOfTodayBits));
        const SpawnEntry* prevTable = NULL;
        bool prevIsRainy = true;
        do {
            const SpawnEntry* table = GetInsectSpawnTable(&date);
            const bool isRainy = weather::GetWeather(date) > weather::WEATHER_CLOUDY;
            time::AddHours(&date, 1);
            if (prevTable == table && prevIsRainy == isRainy) {
                continue;
            }
            prevTable = table;
            prevIsRainy = isRainy;
            // (not the flea, the dung beetle and the free entries)
            const SpawnEntry* entry = table;
            do {
                const u32 insect = entry->id;
                if (insect != item::INSECT_ID_INVALID && insect != item::INSECT_ID_FLEA &&
                    insect != item::INSECT_ID_DUNG_BEETLE) {
                    s_InsectOfTodayBits[insect >> 5] |= 1 << (insect & 31);
                }
            } while (static_cast<s32>((entry++)->rate) < static_cast<s32>(s_SpawnRateTotal));
            time::AddHours(&date, 1);
        } while (date.hour != 6);
        s_InsectOfTodayTime = time;
    }
    return (s_InsectOfTodayBits[id >> 5] & (1 << (id & 31))) != 0;
}

// 0x002AD7C8
bool BsInsectFieldMgr::IsInsectOfToday(const SvFgName& item)
{
    if (item.GetKind() != item::KIND_INSECT) {
        return false;
    }
    return IsInsectOfToday(static_cast<u8>(item::GetIndex(item)));
}

// 0x002AD7F8
void BsInsectFieldMgr::CreateHeaps()
{
    for (u32 i = 0; i < MAX_ENTRY; i++) {
        ListInsectEntry& entry = m_ListInsects[i];
        entry.next = m_pFree;
        m_pFree = &entry;
        entry.alloc.CreateExpHeap(0x2800, m_Alloc.m_pHeap, sead::SafeStringBase<char>("ListInsect.mAlloc"),
                                  sead::Heap::HEAP_DIRECTION_FORWARD, false);
        entry.index = i;
        entry.serial = i;
    }
    for (u32 i = 0; i < PERMANENT_ENTRY_NUM; i++) {
        ListInsectEntry& entry = m_ListInsects2[i];
        entry.alloc.CreateExpHeap(0x2800, m_Alloc.m_pHeap, sead::SafeStringBase<char>("ListInsect.mAlloc[Parmanent]"),
                                  sead::Heap::HEAP_DIRECTION_FORWARD, false);
        entry.index = i;
    }
    for (u32 i = 0; i < MAX_ENTRY; i++) {
        if (m_IsVram) {
            m_Resources[i].vramBank.CreateHeaps(m_Alloc.m_pHeap, "InsectResource");
        } else {
            m_Resources[i].bank.CreateHeaps(m_Alloc.m_pHeap, "InsectResource");
        }
        // (at the end of the list)
        if (m_pRes1 != NULL) {
            m_pRes2->next = &m_Resources[i];
            m_Resources[i].prev = m_pRes2;
            m_pRes2 = &m_Resources[i];
        } else {
            m_pRes2 = m_pRes1 = &m_Resources[i];
        }
    }
    for (u32 i = 0; i < PERMANENT_ENTRY_NUM; i++) {
        m_Resources2[i].bank.CreateHeaps(m_Alloc.m_pHeap, "InsectResourceParmanent");
    }
}

// 0x002ADD48
BsInsectFieldMgr::BsInsectFieldMgr()
    : m_IsVram(0), m_pNewest(NULL), m_pFree(NULL), m_pRes1(NULL), m_pRes2(NULL), m_Unknown11E4(0),
      m_DreamListPeriod(0), m_SpawnInterval(0), m_SpawnTimer(0), m_AntTimer(0), m_Serial(0), m_Unknown1203(0),
      m_Unknown1204(0), m_FleeTimer(0), m_NeedsNetStateRefresh(0), m_IsStoppedByEvent(0), m_DungBeetleSnowball(0),
      m_InitState(INIT_STATE_HEAPS), m_InitIndex(0), m_IsSpawnOnInit(0), m_IsCreateOnInit(0)
{
    m_pTimedActors.mBuffer[0] = NULL;
    m_pTimedActors.mBuffer[1] = NULL;
}

// 0x002ADEEC
// 0x002ADE60 (deleting dtor)
BsInsectFieldMgr::~BsInsectFieldMgr()
{
    // (only the members are destroyed)
}

// 0x00206F84
void BsInsectFieldMgr::NetInsectState::Reset()
{
    id = item::INSECT_ID_INVALID;
    owner = OWNER_STAGE;
}

// 0x002AB754
void BsInsectFieldMgr::RequestRafflesiaSearch()
{
    s_IsRafflesiaSearchRequested = true;
}

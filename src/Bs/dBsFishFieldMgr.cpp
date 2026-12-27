#include "Bs/dBsFishFieldMgr.h"
#include "Ac/dAcPlayer.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcFsFdShadow.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Bs/dBsMenuItemExtern.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "Camera/camera_Api.h"
#include "Camera/dCameraBase.h"
#include "demo/demo_Api.h"
#include "event/event_Api.h"
#include "fgobj/fgobj_Extern.h"
#include "field/dFdInfo.h"
#include "field/dFieldAttribute.h"
#include "field/field_Extern.h"
#include "g3d/modelEffect/dModelEffectHandle.h"
#include "Item/item_Api.h"
#include "netgame/dGameFunctions.h"
#include "netgame/dPacketId.h"
#include "nn/math/math_Api.h"
#include "Other/dActor.h"
#include "Other/dHeapInit.h"
#include "Other/dSeadParticle.h"
#include "Other/dTourData.h"
#include "Other/dWorldCurve.h"
#include "Particle/dParticleId.h"
#include "Resource/dResourceGetSkeletal.h"
#include "sead/seadHeapMgr.h"
#include "Sound/dSoundLabel.h"
#include "Sound/sound_Extern.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPlayer.h"
#include "time/time_Api.h"
#include "weather/weather_Api.h"
#include <math.h>
#include <string.h>
#include "script/dScriptExtern.h"

// 0x00950278
BsFishFieldMgr* BsFishFieldMgr::s_pInstance = NULL;

// 0x0086D2E0
const BsFishFieldMgr::ShadowFile BsFishFieldMgr::s_ShadowFiles[2] = {
    {"Fish/sdw_fish.bcres", 0x29D4},
    {"Fish/sdw_fishH.bcres", 0x3880},
};

// (filled by a static initializer of the game code)
// 0x009B5ED8
ProcName g_FishProcNames[item::FISH_ID_NUM + 1];

// the frames between two fish / two sea creatures (index: on a tour)
// 0x009502A8
s32 s_FishSpawnIntervals[2] = {150, 75};
// 0x009502B0
s32 s_DiveSpawnIntervals[2] = {150, 75};
// (the globals above are set by the static initializer of the file)
// 0x00799A04 (static initializer)

namespace {

// the netgame states of the net states of the fish
// 0x00847BD3
const u8 s_FishNetStateIds[BsFishFieldMgr::MAX_ENTRY] = {
    netgame::STATE_FISH_FIRST + 0,
    netgame::STATE_FISH_FIRST + 1,
    netgame::STATE_FISH_FIRST + 2,
    netgame::STATE_FISH_FIRST + 3,
    netgame::STATE_FISH_FIRST + 4,
    netgame::STATE_FISH_FIRST + 5,
    netgame::STATE_FISH_FIRST + 6,
    netgame::STATE_FISH_FIRST + 7,
};

// the bits of the fish of the hours until 6:00 (IsFishOfToday) and the time (hour) they were made for
// 0x0098BE20
u32 s_FishOfTodayBits[4];
// 0x009502B8
s64 s_FishOfTodayBitsTime;
// 0x009502C0
s64 s_FishOfTodayListTime;

// the value of 95E93E of deep water
const u8 ATTRIBUTE_95E93E_DEEP_WATER = 2;
// the distance (squared) around the player in which the jellyfish vanishes and a sea creature moves away
const f32 NEAR_DISTANCE_SQ = 96.0f * 96.0f;

// the point is in deep water below the surface on flat ground
inline bool IsDeepWater(const nn::math::VEC3& point)
{
    return GetAttribute95E93EAt(point, FIELD_NAME_CURRENT) == ATTRIBUTE_95E93E_DEEP_WATER &&
           point.y < FdInfo::GetSurfaceHeightEx(point, FIELD_NAME_CURRENT) &&
           FdInfo::GetHeight(point, FIELD_NAME_CURRENT) == 0.0f;
}

// a point in deep water is inside the bounds of the field
inline bool IsInsideField(const nn::math::VEC3& point)
{
    if (GetAttribute95E93EAt(point, FIELD_NAME_CURRENT) == ATTRIBUTE_95E93E_DEEP_WATER &&
        point.y < FdInfo::GetSurfaceHeightEx(point, FIELD_NAME_CURRENT)) {
        nn::math::VEC3 min;
        nn::math::VEC3 max;
        Func6F97EC(&min, &max);
        if (point.x < min.x || point.x > max.x || point.z < min.z || point.z > max.z) {
            return false;
        }
    }
    return true;
}

// the matrix at the curved position of the world
inline void MakeCurvedMatrix(nn::math::MTX34* matrix, const nn::math::VEC3& position)
{
    nn::math::VEC3 curved;
    const s16 angle = GetWorldCurvePositionFromCamera(&curved, position).value;
    *matrix = nn::math::MTX34(1.0f, 0.0f, 0.0f, curved.x, 0.0f, 1.0f, 0.0f, curved.y, 0.0f, 0.0f, 1.0f, curved.z);
    ssys::ma::RotateX(matrix, math::Angle16::Make(static_cast<u16>(angle)));
}

// the net state shared with netgame (only the first MAX_ENTRY)
inline void ShareNetStateOf(BsFishFieldMgr* mgr, s32 index)
{
    if (index < static_cast<s32>(BsFishFieldMgr::MAX_ENTRY)) {
        netgame::UpdateState(s_FishNetStateIds[index], &mgr->m_NetStates[index], true);
    }
}

} // namespace

// (a copy in the shared code; the functions of this file embed ShareNetState)
// 0x00719214 (name is ours)
void BsFishFieldMgr::ShareNetState(s32 index)
{
    ::ShareNetStateOf(this, index);
}

namespace {

// the owner of a net state
inline u32 GetOwner(const BsFishFieldMgr::NetFishState& state)
{
    return state.owner;
}

// the sea creature of the spawn table of the date (106 Deep-Sea Egg on Bunny Day)
inline u8 PickDiveFish()
{
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    if (!stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent()) && event::IsActive(event::EVENT_ID_BUNNY_DAY) &&
        static_cast<u8>(GetRandom(100)) < 40) {
        return item::FISH_ID_DEEP_SEA_EGG;
    }
    const FishSpawnEntry* entry = Func616B30(*date);
    const u32 random = GetRandom(100);
    while (entry->percent <= random) {
        entry++;
    }
    return entry->id;
}

// the frames until the next sea creature
inline s32 GetDiveSpawnInterval()
{
    return s_DiveSpawnIntervals[stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())];
}

// the most frequent fish of the rest of the day (PickFishOfToday)
const s32 FISH_OF_TODAY_NUM = 7;

// the junk of the fishing rod
inline bool IsJunk(u32 id)
{
    return id == item::FISH_ID_EMPTY_CAN || id == item::FISH_ID_BOOT || id == item::FISH_ID_OLD_TIRE;
}

} // namespace

// (other packets of two bytes call this constructor too)
// 0x002BBA6C (name is ours)
BsFishFieldMgr::OwnershipPacket::OwnershipPacket()
{
    index = 0;
    type = 0;
    player = 0;
    _unk1_6 = 0;
}

// 0x00251EB0
void BsFishFieldMgr::GetSharedNetState(NetFishState* state, u32 index)
{
    std::memcpy(state, netgame::GetState(s_FishNetStateIds[index]), sizeof(NetFishState));
}

// 0x00251ED8
g3d::ResourceLoader* BsFishFieldMgr::GetShadowResource(u32 index)
{
    return &m_ShadowResources[index];
}

// 0x00251EE8
f32 BsFishFieldMgr::Func251EE8()
{
    return 550.0f;
}

// 0x00251EF4
bool BsFishFieldMgr::GetActiveWaterItem(u32 index, nn::math::VEC3* position, SvFgName* item)
{
    WaterItem& water = m_WaterItems[index];
    if (water.state != WaterItem::STATE_ACTIVE) {
        return false;
    }
    *position = water.pos;
    *item = Func616DB8(water.fishId, 0);
    return true;
}

// 0x00251F58
bool BsFishFieldMgr::IsDiveArea(const nn::math::VEC3* position)
{
    const nn::math::VEC3 points[4] = {
        *position + nn::math::VEC3(0.0f, 0.0f, -32.0f),
        *position + nn::math::VEC3(0.0f, 0.0f, 32.0f),
        *position + nn::math::VEC3(32.0f, 0.0f, 0.0f),
        *position + nn::math::VEC3(-32.0f, 0.0f, 0.0f),
    };
    bool result = IsDeepWater(points[0]);
    result &= IsDeepWater(points[1]);
    result &= IsDeepWater(points[2]);
    return IsDeepWater(points[3]) & result;
}

// 0x002521E0
bool BsFishFieldMgr::IsMyFish(u32 index) const
{
    if (!netgame::IsMultiPlayer()) {
        return false;
    }
    const NetFishState& state = m_NetStates[index];
    bool isMine = false;
    if (!state.isPending) {
        const u32 owner = GetOwner(state);
        if (owner == OWNER_STAGE) {
            if (netgame::IsStageControl()) {
                isMine = true;
            }
        } else if (owner == netgame::GetMyPlayerNo()) {
            isMine = true;
        }
    }
    return isMine;
}

// 0x00252260
void BsFishFieldMgr::EndWaterItem(u32 index, bool checkJellyfish)
{
    WaterItem& water = m_WaterItems[index];
    if (water.swimEffect.IsAlive()) {
        water.swimEffect.Kill();
    }
    if (water.timer != 0) {
        nn::math::VEC3 position = water.pos;
        position.y = FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT);
        SeadParticle::Start(PARTICLE_CGU_ITM_SEAGET, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
        if (water.attentionEffect.IsAlive()) {
            water.attentionEffect.Kill();
        }
        water.audio.StartSound(SE_OBJ_SEAFOOD_GET);
    }
    water.timer = -1;
    water.audio.Stop();
    water.state = WaterItem::STATE_VANISH;
    if (checkJellyfish) {
        const nn::math::VEC3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
        if (player != NULL && m_JellyfishState == JELLYFISH_STATE_SWIM) {
            const f32 dx = player->x - m_JellyfishPos.x;
            const f32 dz = player->z - m_JellyfishPos.z;
            if (NEAR_DISTANCE_SQ > dx * dx + dz * dz) {
                m_JellyfishState = JELLYFISH_STATE_VANISH;
            }
        }
    }
}

// 0x0025238C
bool BsFishFieldMgr::LoadResources()
{
    bool isLoaded = true;
    for (s32 i = 0; i < 2; i++) {
        g3d::ResourceLoader& resource = m_ShadowResources[i];
        if (resource.m_SetupResult != g3d::ResourceSet::SETUP_RESULT_NONE && resource.m_GraphicsFile.IsValid()) {
            continue;
        }
        ssys::ma::HeapAllocator* alloc = i == 0 ? &m_NormalShadowBank.m_Allocators[0]
                                               : &m_FilletShadowBank.m_Allocators[0];
        if (!resource.LoadAsync(sead::SafeStringBase<char>(s_ShadowFiles[i].path), alloc->m_pHeap,
                                g3d::ResourceLoader::CGFX_ALIGNMENT)) {
            isLoaded = false;
            continue;
        }
        if (resource.IsLoadFailed()) {
            resource.Unload();
        }
        resource.InitializeCgfx(alloc, NULL, true);
    }

    bool isJellyfishLoaded = true;
    if (m_JellyfishResource.m_SetupResult == g3d::ResourceSet::SETUP_RESULT_NONE ||
        !m_JellyfishResource.m_GraphicsFile.IsValid()) {
        ssys::ma::HeapAllocator* alloc = &m_JellyfishBank.m_Allocators[0];
        if (!m_JellyfishResource.LoadAsync(sead::SafeStringBase<char>("Fish/fsh_kurage.bcres"), alloc->m_pHeap,
                                           g3d::ResourceLoader::CGFX_ALIGNMENT)) {
            isJellyfishLoaded = false;
        } else {
            if (m_JellyfishResource.IsLoadFailed()) {
                m_JellyfishResource.Unload();
            }
            m_JellyfishResource.InitializeCgfx(alloc, NULL, true);
        }
    }
    return isJellyfishLoaded & isLoaded;
}

// 0x002524D0
void BsFishFieldMgr::TakeOwnershipOfNetState(u32 index)
{
    NetFishState& state = m_NetStates[index];
    state.owner = netgame::GetMyPlayerNo();
    state.isPending = false;
    ShareNetStateOf(this, index);
    AcFsFdShadow* fish = m_ListFish[index].actor;
    if (fish != NULL) {
        fish->TakeOver();
    }
}

// 0x00252560
void BsFishFieldMgr::FinishRelease(u32 index, u8 value)
{
    NetFishState& state = m_NetStates[index];
    if (!state.isPending) {
        return;
    }
    AcFsFdShadow* fish = m_ListFish[index].actor;
    state.owner = OWNER_STAGE;
    state.isPending = false;
    ShareNetStateOf(this, index);
    if (fish != NULL) {
        fish->GiveBack(value);
    }
}

// 0x002525F0
bool BsFishFieldMgr::IsJellyfishNear(const nn::math::VEC3* position, f32 radius)
{
    if (m_JellyfishState != JELLYFISH_STATE_SWIM) {
        return false;
    }
    const f32 dx = position->x - m_JellyfishPos.x;
    const f32 dz = position->z - m_JellyfishPos.z;
    return radius * radius > dx * dx + dz * dz;
}

// 0x0025263C
void BsFishFieldMgr::RemoveFish(AcFsFdShadow* fish)
{
    m_SpawnTimer = m_SpawnInterval;
    ListFishEntry* prev = NULL;
    for (ListFishEntry* entry = m_pNewest; entry != NULL; entry = entry->next) {
        if (entry->actor == fish) {
            if (fish->m_IsSeaFish) {
                m_SeaFishNum--;
            } else {
                m_RiverFishNum--;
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

// 0x002526B8
void BsFishFieldMgr::SyncNetStates()
{
    bool canCopy = true;
    bool isStageFish = false;
    for (u32 i = 0; i < MAX_ENTRY; i++) {
        NetFishState& state = m_NetStates[i];
        if (netgame::IsMultiPlayer()) {
            bool isMine = false;
            isStageFish = false;
            if (!state.isPending) {
                const u32 owner = GetOwner(state);
                if (owner == OWNER_STAGE) {
                    if (!netgame::IsStageControl()) {
                        isStageFish = true;
                    } else {
                        isMine = true;
                    }
                } else if (owner == netgame::GetMyPlayerNo()) {
                    isMine = true;
                }
            }
            if (!isMine) {
                std::memcpy(&state, netgame::GetState(s_FishNetStateIds[i]), sizeof(NetFishState));
                canCopy = false;
                m_IsStageFish[i] = isStageFish;
                continue;
            }
        }
        if (canCopy && GetOwner(state) == OWNER_STAGE && m_IsStageFish[i]) {
            std::memcpy(&state, netgame::GetState(s_FishNetStateIds[i]), sizeof(NetFishState));
        }
        m_IsStageFish[i] = isStageFish;
    }
}

// 0x002527E8
void BsFishFieldMgr::RequestOwnership(netgame::PlayerNo player, u32 index)
{
    if (!netgame::IsMultiPlayer()) {
        return;
    }
    NetFishState& state = m_NetStates[index];
    if (netgame::GetMyPlayerNo() == player) {
        state.owner = netgame::GetMyPlayerNo();
        ShareNetStateOf(this, index);
        return;
    }
    BsFishFieldMgr::OwnershipPacket packet;
    packet.index = index;
    packet.type = BsFishFieldMgr::OwnershipPacket::TYPE_REQUEST;
    packet.player = player;
    netgame::EnqueuePacket(netgame::PACKET_FISH_OWNERSHIP, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
    packet.type = BsFishFieldMgr::OwnershipPacket::TYPE_REQUEST_CONFIRM;
    netgame::EnqueuePacket(netgame::PACKET_FISH_OWNERSHIP, player, &packet, sizeof(packet));
    state.isPending = true;
    ShareNetStateOf(this, index);
}

// 0x002528F4
void BsFishFieldMgr::ReleaseNetState(u32 index)
{
    if (!netgame::IsMultiPlayer()) {
        return;
    }
    NetFishState& state = m_NetStates[index];
    if (state.isPending) {
        return;
    }
    BsFishFieldMgr::OwnershipPacket packet;
    packet.index = index;
    packet.player = netgame::GetMyPlayerNo();
    if (netgame::IsStageControl()) {
        state.owner = OWNER_STAGE;
        ShareNetStateOf(this, index);
        return;
    }
    packet.type = BsFishFieldMgr::OwnershipPacket::TYPE_RELEASE;
    netgame::EnqueuePacket(netgame::PACKET_FISH_OWNERSHIP, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
    if (netgame::GetMyPlayerNo() != netgame::PLAYER_NO_HOST) {
        packet.type = BsFishFieldMgr::OwnershipPacket::TYPE_RELEASE_HOST;
        netgame::EnqueuePacket(netgame::PACKET_FISH_OWNERSHIP, netgame::PLAYER_NO_HOST, &packet, sizeof(packet));
    }
    state.isPending = true;
    ShareNetStateOf(this, index);
}

// 0x00252A08
bool BsFishFieldMgr::CanSpawn(u8 id)
{
    if (netgame::GetNetgameType() != netgame::TYPE_DREAM) {
        return true;
    }
    s32 index = 0;
    item::Kind kind = item::KIND_FISH;
    Func617740(&index, &kind, id);
    if (kind != item::KIND_FISH && kind != item::KIND_DIVE_FISH) {
        return true;
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return false;
    }
    const SvPlayerUnlockedItems* unlocked = &player->unlockedItems;
    const bool isRiver = g_FishParams[id].category < 5;
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    const u8 season = Func61640C(date);
    u8* listSeason;
    if (kind == item::KIND_DIVE_FISH) {
        listSeason = &m_DiveListSeason;
    } else if (isRiver) {
        listSeason = &m_RiverListSeason;
    } else {
        listSeason = &m_SeaListSeason;
    }
    if (*listSeason != season) {
        *listSeason = season;
        u8* list;
        if (kind == item::KIND_FISH) {
            list = isRiver ? m_RiverList : m_SeaList;
            Func6171B4(list, Func6166A4(isRiver, *date));
        } else {
            list = m_DiveList;
            Func6171B4(list, Func616B30(*date));
        }
        // (the listed fish the player has caught; the last of them is moved to the end of the list)
        s32 count = 0;
        item::Kind listKind = item::KIND_FISH;
        s32 listIndex = 0;
        s32 isCaught[3] = {0, 0, 0};
        for (s32 j = 0; j < 3; j++) {
            if (list[j] >= item::FISH_ID_NUM) {
                continue;
            }
            Func617740(&listIndex, &listKind, list[j]);
            if (listKind != item::KIND_FISH && listKind != item::KIND_DIVE_FISH) {
                continue;
            }
            if (!unlocked->IsUnlockedOfKind(listKind, listIndex)) {
                continue;
            }
            isCaught[j] = true;
            count++;
            if (j == 2) {
                s32 swap = 0;
                if (count != 1 && count == 2 && isCaught[0]) {
                    swap = 1;
                }
                const u8 other = list[swap];
                list[swap] = list[2];
                list[2] = other;
            }
        }
    }
    const u8* list;
    if (kind == item::KIND_DIVE_FISH) {
        list = m_DiveList;
    } else if (isRiver) {
        list = m_RiverList;
    } else {
        list = m_SeaList;
    }
    if (list[0] == id || list[1] == id) {
        return true;
    }
    return unlocked->IsUnlockedOfKind(kind, index);
}

// 0x00252C58
bool BsFishFieldMgr::SpawnFish()
{
    if (m_pFree == NULL) {
        return true;
    }
    bool isRiver;
    if (netgame::IsMultiplePlayer()) {
        isRiver = GetRandom(100) < 50;
    } else {
        isRiver = g_PlayerWork.unk_0x2AA08 < 0.5f;
    }

    u32 id;
    if (!stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent()) && event::IsActive(event::EVENT_ID_BUNNY_DAY) &&
        GetRandom(100) < 40) {
        id = item::FISH_ID_WATER_EGG;
    } else {
        const FishSpawnEntry* entry = Func6166A4(isRiver, *time::GetCurrentDate());
        const u32 random = GetRandom(100);
        while (entry->percent <= random) {
            entry++;
        }
        id = entry->id;
        if (id >= item::FISH_ID_NUM) {
            return true;
        }
    }
    if (IsJunk(id) && (netgame::IsMultiPlayer() || stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent()))) {
        return true;
    }
    if (!CanSpawn(id)) {
        return true;
    }
    // (no junk while the bit 4 of the byte 0x6214F of the save data is set)
    if (IsJunk(id) && ((reinterpret_cast<const u8*>(GetGardenPlus()) + 0x80)[0x6214F] & 0x10)) {
        return true;
    }
    math::Angle16Vec3 rotation;
    rotation.x.value = 0;
    rotation.y.value = 0;
    rotation.z.value = 0;
    nn::math::VEC3 position;
    if (g_FishPlaceFuncs[id](&position, &rotation, id, isRiver)) {
        CreateFish(static_cast<item::FishID>(id), position, rotation);
    }
    return true;
}

// 0x00252E0C
void BsFishFieldMgr::HideJellyfish()
{
    m_JellyfishState = JELLYFISH_STATE_VANISH;
}

// 0x00252E1C
f32 BsFishFieldMgr::Func252E1C()
{
    return 0.5f;
}

// 0x00252E28
bool BsFishFieldMgr::IsOthersFish(u32 index, bool* isStageFish)
{
    if (!netgame::IsMultiPlayer()) {
        return false;
    }
    const NetFishState& state = m_NetStates[index];
    bool isMine = false;
    bool isStage = false;
    if (!state.isPending) {
        const u32 owner = GetOwner(state);
        if (owner == OWNER_STAGE) {
            if (!netgame::IsStageControl()) {
                isStage = true;
            } else {
                isMine = true;
            }
        } else if (owner == netgame::GetMyPlayerNo()) {
            isMine = true;
        }
    }
    if (isStageFish != NULL) {
        *isStageFish = isStage;
    }
    return !isMine;
}

// 0x00252EB8
void BsFishFieldMgr::SpawnJellyfish()
{
    if (m_JellyfishState != JELLYFISH_STATE_NONE || m_JellyfishTimer > 0) {
        return;
    }
    ResetJellyfishTimer();
    const nn::math::VEC3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
    if (player == NULL) {
        return;
    }
    for (s32 tries = 100; tries != 0; tries--) {
        m_JellyfishPos = *player;
        const u32 angle = GetRandom(0x10000);
        const f32 distance = GetRandomF(160.0f) + 160.0f;
        m_JellyfishPos.x += distance * nn::math::SinIdx(angle);
        m_JellyfishPos.z += distance * nn::math::CosIdx(angle);
        if (!IsDiveArea(&m_JellyfishPos)) {
            continue;
        }
        if (!IsInsideField(m_JellyfishPos) ||
            !IsInsideField(m_JellyfishPos + nn::math::VEC3(32.0f, 0.0f, 0.0f)) ||
            !IsInsideField(m_JellyfishPos + nn::math::VEC3(-32.0f, 0.0f, 0.0f)) ||
            !IsInsideField(m_JellyfishPos + nn::math::VEC3(0.0f, 0.0f, 32.0f)) ||
            !IsInsideField(m_JellyfishPos + nn::math::VEC3(0.0f, 0.0f, -32.0f))) {
            continue;
        }
        m_JellyfishPos.y = 10.0f;
        m_JellyfishVelocity = *player - m_JellyfishPos;
        ssys::ma::NormalizeIfPossible(&m_JellyfishVelocity);
        m_JellyfishVelocity.x *= 0.8f;
        m_JellyfishVelocity.z *= 0.8f;
        m_JellyfishVelocity.y = 0.0f;
        m_JellyfishAlpha = 0;
        m_JellyfishState = JELLYFISH_STATE_APPEAR;
        nn::math::MTX34 matrix;
        MakeCurvedMatrix(&matrix, m_JellyfishPos);
        m_JellyfishModel.SetMatrix(matrix);
        m_JellyfishModel.UpdateAnims();
        m_JellyfishModel.Update();
        Func2FD6A8(&m_JellyfishModel, m_JellyfishAlpha);
        return;
    }
}

// 0x00253420
bool BsFishFieldMgr::ForEachFish(bool (*func)(AcFsFdShadow* fish, void* arg), void* arg)
{
    bool result = false;
    for (ListFishEntry* entry = m_pNewest; entry != NULL; entry = entry->next) {
        result |= func(entry->actor, arg);
    }
    return result;
}

// 0x00253460
void BsFishFieldMgr::UpdateDive()
{
    switch (stage::GetCurrent()) {
    case stage::NAME_ISLAND_BALLOON:
    case stage::NAME_ISLAND_FLOWER_PICKING:
    case stage::NAME_ISLAND_FISHING:
    case stage::NAME_ISLAND_MINING:
    case stage::NAME_ISLAND_FOSSIL_DIG:
        return;
    default:
        break;
    }
    if (!PlayerIsSwimming(netgame::PLAYER_NO_MY_NO)) {
        m_Unknown12F5 = 0;
    } else {
        if (m_Unknown12F5 == 0) {
            m_Unknown12F5 = 1;
        }
        for (u32 i = 0; i < m_WaterItemNum; i++) {
            if (m_WaterItems[i].state != WaterItem::STATE_NONE) {
                continue;
            }
            if (m_DiveSpawnTimer > 0) {
                continue;
            }
            m_DiveSpawnTimer = GetDiveSpawnInterval();
            const u8 id = PickDiveFish();
            if (id >= item::FISH_ID_NUM) {
                break;
            }
            if (CanSpawn(id)) {
                StartWaterItem(id, i);
            }
            break;
        }
        if (m_DiveSpawnTimer > 0) {
            m_DiveSpawnTimer--;
        } else {
            m_DiveSpawnTimer = GetDiveSpawnInterval();
        }
        SpawnJellyfish();
        if (m_JellyfishTimer > 0) {
            m_JellyfishTimer--;
        } else {
            ResetJellyfishTimer();
        }
    }
    UpdateWaterItems();
    UpdateJellyfish();
}

// 0x00253650
void BsFishFieldMgr::UpdateJellyfish()
{
    switch (m_JellyfishState) {
    case JELLYFISH_STATE_APPEAR:
        if (ssys::ma::Chase(&m_JellyfishAlpha, 255, 8)) {
            m_JellyfishState = JELLYFISH_STATE_SWIM;
        }
        Func2FD6A8(&m_JellyfishModel, m_JellyfishAlpha);
        break;
    case JELLYFISH_STATE_VANISH:
        if (ssys::ma::Chase(&m_JellyfishAlpha, 0, 16)) {
            m_JellyfishState = JELLYFISH_STATE_NONE;
        }
        Func2FD6A8(&m_JellyfishModel, m_JellyfishAlpha);
        break;
    case JELLYFISH_STATE_SWIM: {
        if (!demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL)) {
            m_JellyfishPos.x += m_JellyfishVelocity.x;
            m_JellyfishPos.y += m_JellyfishVelocity.y;
            m_JellyfishPos.z += m_JellyfishVelocity.z;
        }
        const nn::math::VEC3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
        if (player == NULL) {
            break;
        }
        const f32 dx = player->x - m_JellyfishPos.x;
        const f32 dz = player->z - m_JellyfishPos.z;
        const f32 distanceSq = dx * dx + dz * dz;
        nn::math::MTX34 matrix;
        MakeCurvedMatrix(&matrix, m_JellyfishPos);
        m_JellyfishModel.SetMatrix(matrix);
        m_JellyfishModel.UpdateAnims();
        m_JellyfishModel.Update();
        if (distanceSq > 480.0f * 480.0f || !IsDiveArea(&m_JellyfishPos)) {
            m_JellyfishState = JELLYFISH_STATE_VANISH;
        }
        break;
    }
    default:
        break;
    }
}

// 0x00253840
void BsFishFieldMgr::UpdateWaterItems()
{
    const f32 behindLimit = -(FdInfo::UNIT_WORLD_SIZE_ZF * 8.0f);
    for (u32 i = 0; i < m_WaterItemNum; i++) {
        WaterItem& water = m_WaterItems[i];
        switch (water.state) {
        case WaterItem::STATE_ACTIVE: {
            if (water.timer == -1) {
                // (the time starts once the player came near)
                const nn::math::VEC3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
                if (player != NULL) {
                    const f32 dz = water.pos.z - player->z;
                    if (dz > AcObjectBase::s_ViewAreaMinZ && dz < AcObjectBase::s_ViewAreaMaxZ &&
                        fabsf(water.pos.x - player->x) < AcObjectBase::s_ViewAreaMaxX) {
                        water.timer = static_cast<s32>(static_cast<f32>(g_FishParams[water.fishId].seconds) * 30.0f);
                    }
                }
                if (water.timer == -1) {
                    break;
                }
            } else if (water.timer > 0) {
                water.timer--;
            }
            nn::math::VEC3 position = water.pos;
            UpdateWaterItemSound(i);
            MoveWaterItem(i);
            position.y = FdInfo::GetHeight95E93E(position, FIELD_NAME_CURRENT) + 1.0f;
            bool isHidden = false;
            if (BsCamera::s_pInstance != NULL) {
                const f32 size = FdInfo::UNIT_WORLD_SIZE_ZF;
                isHidden = behindLimit > position.z - BsCamera::s_pInstance->m_pCamera->m_Target.z ||
                           camera::IsBeyondDepth(&position, size);
            }
            water.isVisible = !isHidden;
            if (water.isVisible) {
                nn::math::MTX34 matrix;
                MakeCurvedMatrix(&matrix, position);
                water.model.SetMatrix(matrix);
                water.model.Update();
            }
            if (water.timer == 0) {
                EndWaterItem(i, false);
            } else {
                water.swimEffect.SetTransform(&water.pos, &ANGLE16_VEC3_ZERO, true);
            }
            if (!IsDiveArea(&water.pos)) {
                water.state = WaterItem::STATE_VANISH;
                if (water.swimEffect.IsAlive()) {
                    water.swimEffect.Kill();
                }
                water.audio.Stop();
            }
            break;
        }
        case WaterItem::STATE_APPEAR:
            if (ssys::ma::Chase(&water.alpha, 255, 8)) {
                water.state = WaterItem::STATE_ACTIVE;
            }
            ResourceGetSkeletal::SetSeaShadowAlpha(&water.model, water.alpha);
            break;
        case WaterItem::STATE_VANISH:
            if (ssys::ma::Chase(&water.alpha, 0, 16)) {
                water.state = WaterItem::STATE_NONE;
            }
            ResourceGetSkeletal::SetSeaShadowAlpha(&water.model, water.alpha);
            break;
        default:
            break;
        }
    }
}

// 0x00253BA0
void BsFishFieldMgr::MoveWaterItem(u32 index)
{
    math::Angle16 playerAngle;
    playerAngle.value = 0;
    nn::math::VEC3 player;
    if (!PlayerGetPositionAndAngle(&player, &playerAngle, netgame::PLAYER_NO_MY_NO, true)) {
        return;
    }
    WaterItem& water = m_WaterItems[index];
    const f32 dx = water.pos.x - player.x;
    const f32 dz = water.pos.z - player.z;
    if (NEAR_DISTANCE_SQ > dx * dx + dz * dz) {
        // (the player is near: a movement away from them, turned along the flow of the water)
        if (water.moveFrames == 0) {
            const s16 angle = static_cast<s16>(math::Angle16::Atan2(dx, dz).value + (GetRandom(0x4000) - 0x2000));
            nn::math::VEC3 direction(0.0f, 0.0f, 1.0f);
            ssys::ma::RotateY(&direction, math::Angle16::Make(static_cast<u16>(angle)));
            nn::math::VEC3 flow(0.0f, 0.0f, 1.0f);
            const s16 flowAngle = static_cast<s16>(GetAttribute95E83FAt(water.pos, FIELD_NAME_CURRENT) << 13);
            ssys::ma::RotateY(&flow, math::Angle16::Make(static_cast<u16>(flowAngle)));
            if (!(flow.x * direction.x + flow.z * direction.z > 0.0f)) {
                ssys::ma::RotateY(&flow, math::Angle16::Make(static_cast<u16>(-0x4000)));
                if (flow.x * direction.x + flow.z * direction.z < 0.0f) {
                    ssys::ma::RotateY(&direction, math::Angle16::Make(static_cast<u16>(flowAngle - angle + 0x4000)));
                } else {
                    ssys::ma::RotateY(&direction, math::Angle16::Make(static_cast<u16>(flowAngle - angle - 0x4000)));
                }
            }
            const FishParam& param = g_FishParams[water.fishId];
            water.speed = param.speed;
            const f32 maxSpeed = param.maxSpeed;
            if (water.moveType == 2) {
                const f32 dot = water.velocity.x * direction.x + water.velocity.z * direction.z;
                water.velocity = direction;
                if (dot <= 0.0f) {
                    water.speed = 0.0f;
                }
                water.moveFrames = static_cast<s32>(maxSpeed * 30.0f);
            } else {
                nn::math::VEC3 velocity = water.velocity + direction * water.speed;
                if (velocity.x * velocity.x + velocity.y * velocity.y + velocity.z * velocity.z > maxSpeed * maxSpeed) {
                    ssys::ma::NormalizeIfPossible(&velocity);
                    velocity.x *= maxSpeed;
                    velocity.y *= maxSpeed;
                    velocity.z *= maxSpeed;
                }
                water.velocity = velocity;
                water.moveFrames = 1;
            }
        }
        if (water.moveType == 2) {
            ssys::ma::ChaseScale(&water.speed, 0.0f, 15.0f, 0.3f, 0.01f);
            f32 speed = 0.0f;
            if (water.speed > 0.0f) {
                speed = water.speed;
            }
            water.speed = speed;
            const nn::math::VEC3 move = water.velocity * speed;
            water.pos.x += move.x;
            water.pos.y += move.y;
            water.pos.z += move.z;
        } else {
            water.pos.x += water.velocity.x;
            water.pos.y += water.velocity.y;
            water.pos.z += water.velocity.z;
        }
        water.moveFrames--;
    } else if (water.moveType == 2 && water.moveFrames != 0) {
        // (a dash goes on)
        ssys::ma::ChaseScale(&water.speed, 0.0f, 15.0f, 0.3f, 0.01f);
        f32 speed = 0.0f;
        if (water.speed > 0.0f) {
            speed = water.speed;
        }
        water.speed = speed;
        const nn::math::VEC3 move = water.velocity * speed;
        water.pos.x += move.x;
        water.pos.y += move.y;
        water.pos.z += move.z;
        water.moveFrames--;
    } else {
        water.moveFrames = 0;
    }
}

// 0x00253FC0
void BsFishFieldMgr::UpdateFish()
{
    if (stage::GetCurrent() == stage::NAME_ISLAND_DIVING) {
        return;
    }
    if (netgame::IsMultiPlayer()) {
        SyncNetStates();
        if (!netgame::IsStageControl()) {
            CreateFishFromNetStates();
            return;
        }
    }
    if (m_RiverFishNum + m_SeaFishNum < static_cast<s32>(MAX_ENTRY)) {
        if (m_SpawnTimer > 0) {
            m_SpawnTimer--;
        } else if (SpawnFish()) {
            m_SpawnTimer = m_SpawnInterval;
        }
    }
    AcPlayer::Func6508A4Entry();
    for (s32 player = 0; player < netgame::PLAYER_NO_MAX; player++) {
        if (!Func5C1760(NULL, player)) {
            continue;
        }
        for (ListFishEntry* entry = m_pNewest; entry != NULL; entry = entry->next) {
            if (entry->actor != NULL) {
                entry->actor->FleeFromPlayer(player);
            }
        }
    }
    if (!netgame::IsMultiPlayer()) {
        return;
    }
    // (the free entries have no fish)
    for (ListFishEntry* entry = m_pFree; entry != NULL; entry = entry->next) {
        m_NetStates[entry->index].id = item::FISH_ID_INVALID;
        ShareNetStateOf(this, entry->index);
    }
}

// 0x00254180
u8 BsFishFieldMgr::GetWaterItemNum()
{
    if (s_pInstance == NULL) {
        return 0;
    }
    return s_pInstance->m_WaterItemNum;
}

// 0x0025419C
bool BsFishFieldMgr::IsDiveUnit(const s32* units, u8, u8)
{
    if (s_pInstance == NULL) {
        return false;
    }
    nn::math::VEC3 position;
    FdInfo::ToCenterWorld(&position, units[0], units[1], units[2], units[3]);
    position.y = 0.0f;
    return s_pInstance->IsDiveArea(&position);
}

// 0x002541F8
void BsFishFieldMgr::UpdateWaterItemSound(u32 index)
{
    // 0x00950284 (guard 0x00950280)
    static u32 s_BubbleInterval = 120;
    const nn::math::VEC3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
    if (player == NULL) {
        return;
    }
    WaterItem& water = m_WaterItems[index];
    const f32 dx = player->x - water.pos.x;
    const f32 dz = player->z - water.pos.z;
    nn::math::VEC3 position = water.pos;
    if (dx * dx + dz * dz > NEAR_DISTANCE_SQ) {
        position.y = FdInfo::GetSurfaceHeightEx(position, FIELD_NAME_CURRENT);
        if (water.timer > 0) {
            water.audio.SetPosition(&position);
            const u32 timer = water.timer;
            if (timer % s_BubbleInterval == 0) {
                if (static_cast<s32>(static_cast<f32>(g_FishParams[water.fishId].seconds) * 30.0f) == static_cast<s32>(timer)) {
                    SeadParticle::Start(&water.attentionEffect, PARTICLE_CG_ITM_SEAATTENTION_A, &position,
                                        &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
                } else {
                    SeadParticle::Start(&water.attentionEffect, PARTICLE_CG_ITM_SEAATTENTION_B, &position,
                                        &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
                    water.audio.StartSound(SE_OBJ_SEAFOOD_BUBBLE);
                }
            }
        }
    }
    if (water.timer == 0) {
        SeadParticle::Start(&water.attentionEffect, PARTICLE_CG_ITM_SEAATTENTION_C, &position, &ANGLE16_VEC3_ZERO,
                            &VEC3_ONE, true, 0);
        water.audio.StartSound(SE_OBJ_SEAFOOD_DISAPPEAR);
    }
}

// 0x002543CC
void BsFishFieldMgr::ResetJellyfishTimer()
{
    u32 seconds;
    if (stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent()) && stage::GetCurrent() == stage::NAME_ISLAND_DIVING) {
        const u32 random = GetRandom(3);
        const u8 kind = Func76F7E4(&TourData::s_pInstance->m_Seed);
        if (kind == 2) {
            seconds = random + 10;
        } else if (kind == 1) {
            seconds = random + 15;
        } else {
            seconds = random + 20;
        }
    } else {
        seconds = 20;
        if (IsTownState(8)) {
            seconds = 30;
        } else if (IsTownState(9)) {
            seconds = 15;
        }
    }
    m_JellyfishTimer = static_cast<s32>(static_cast<f32>(seconds) * 30.0f);
}

// 0x002544C0
bool BsFishFieldMgr::IsAnyFishAtFloat()
{
    for (ListFishEntry* entry = m_pNewest; entry != NULL; entry = entry->next) {
        if (entry->actor != NULL && entry->actor->IsAtFloat()) {
            return true;
        }
    }
    return false;
}

// 0x0025450C
bool BsFishFieldMgr::CreateFish(item::FishID id, const nn::math::VEC3& position, const math::Angle16Vec3& rotation)
{
    if (m_RiverFishNum + m_SeaFishNum >= static_cast<s32>(MAX_ENTRY)) {
        return false;
    }
    const u8 category = g_FishParams[id].category;
    if (category < 5) {
        m_RiverFishNum++;
    } else if (category < 8) {
        m_SeaFishNum++;
    }
    ListFishEntry* entry = m_pFree;
    // (a serial that no fish has)
    bool isUsed;
    do {
        m_Serial++;
        isUsed = false;
        for (ListFishEntry* other = m_pNewest; other != NULL; other = other->next) {
            if (other->actor != NULL && other->actor->m_Serial == m_Serial) {
                isUsed = true;
                break;
            }
        }
    } while (isUsed);
    entry->serial = m_Serial;
    const u32 arg = AcObjectBase::MakeCreateArg(id, entry->serial, entry->index, 0, 0);
    entry->alloc.m_pHeap->freeAll();
    {
        sead::ScopedCurrentHeapSetter setter(entry->alloc.m_pHeap);
        entry->actor = static_cast<AcFsFdShadow*>(
            Actor::Create(g_FishProcNames[id], this, arg, &position, &rotation));
    }
    if (entry->actor != NULL) {
        m_NetStates[m_pFree->index].id = id;
        m_NetStates[m_pFree->index].serial = entry->serial;
        m_NetStates[m_pFree->index].state = entry->actor->GetInitialState();
        m_NetStates[m_pFree->index].owner = OWNER_STAGE;
        m_NetStates[m_pFree->index].posX = static_cast<u32>(position.x) >> 2;
        m_NetStates[m_pFree->index].posZ = static_cast<u32>(position.z) >> 2;
        m_NetStates[m_pFree->index].isPending = false;
        ShareNetStateOf(this, m_pFree->index);
    }
    m_pFree = entry->next;
    entry->next = m_pNewest;
    m_pNewest = entry;
    return true;
}

// 0x00254808
void BsFishFieldMgr::SetupJellyfish()
{
    m_JellyfishAlloc.CreateExpHeap(0x1400, m_Alloc.m_pHeap, sead::SafeStringBase<char>("mJellyfish.mAlloc"),
                                   sead::Heap::HEAP_DIRECTION_FORWARD, false);
    void* model = m_JellyfishResource.GetGraphicsFile().GetModels(0);
    m_JellyfishModel.Create(nw::gfx::res::ResSceneObject(model), &m_JellyfishAlloc, &m_JellyfishAlloc, 0, true, 1);
    void* anim = m_JellyfishResource.GetGraphicsFile().ptr()->skeletalAnims.GetData("swim");
    m_JellyfishAnim.Build(&m_JellyfishModel, nw::anim::res::ResAnim(anim), &m_JellyfishAlloc, 0);
    m_JellyfishModel.SetSkeletalAnim(&m_JellyfishAnim);
    m_JellyfishAnim.SetPlayMode(g3d::FrameController::PLAY_MODE_LOOP);
    m_JellyfishAnim.SetSpeed(1.0f);
    m_JellyfishModel.SetScale(nn::math::VEC3(2.0f, 2.0f, 2.0f));
    m_JellyfishModel.UpdateAnims();
}

// 0x00254994
void BsFishFieldMgr::CreateFishFromNetStates()
{
    for (u32 i = 0; i < MAX_ENTRY; i++) {
        ListFishEntry* entry = &m_ListFish[i];
        const NetFishState& state = m_NetStates[i];
        AcFsFdShadow* fish = entry->actor;
        if (fish != NULL) {
            // (a fish whose state changed is removed)
            bool isChanged;
            if (state.id == item::FISH_ID_INVALID && static_cast<u8>(state.serial) == fish->m_Serial) {
                isChanged = fish->m_Unknown11A;
            } else {
                isChanged = state.id != fish->m_FishId || static_cast<u8>(state.serial) != fish->m_Serial;
            }
            if (isChanged) {
                fish->Stop();
            }
            continue;
        }
        if (state.id == item::FISH_ID_INVALID) {
            continue;
        }
        // (the entry from the free list into the list of the fish)
        ListFishEntry* found = m_pFree;
        if (found == entry) {
            m_pFree = found->next;
        } else {
            while (found != NULL) {
                ListFishEntry* next = found->next;
                if (next == entry) {
                    found->next = next->next;
                    found = next;
                    break;
                }
                found = next;
            }
        }
        if (found == NULL) {
            continue;
        }
        found->next = m_pNewest;
        m_pNewest = found;

        nn::math::VEC3 position(static_cast<f32>(static_cast<u32>(state.posX << 2)), 0.0f,
                                static_cast<f32>(static_cast<u32>(state.posZ << 2)));
        math::Angle16Vec3 rotation;
        rotation.x.value = 0;
        rotation.y.value = 0;
        rotation.z.value = 0;
        const u8 id = state.id;
        found->serial = static_cast<u8>(state.serial);
        const u32 arg = AcObjectBase::MakeCreateArg(id, found->serial, found->index, 0, 0);
        g_FishPlaceFuncs2[id](&position, &rotation, id);
        found->alloc.m_pHeap->freeAll();
        sead::ScopedCurrentHeapSetter setter(found->alloc.m_pHeap);
        found->actor = static_cast<AcFsFdShadow*>(Actor::Create(g_FishProcNames[id], this, arg, &position, &rotation));
    }
}

// 0x00254C04
void BsFishFieldMgr::StartWaterItem(u8 id, u32 index)
{
    s32 unit[4];
    if (!AcObjectBase::FindDiveUnit(unit, IsDiveUnit, id, 10)) {
        return;
    }
    nn::math::VEC3 position;
    FdInfo::ToCenterWorld(&position, unit[0], unit[1]);
    position.y = FdInfo::GetHeight95E93E(position, FIELD_NAME_CURRENT) + 1.0f;
    nn::math::VEC3 min;
    nn::math::VEC3 max;
    Func6F97EC(&min, &max);
    if (min.x > position.x || position.x > max.x || position.z < min.z || position.z > max.z) {
        return;
    }
    const nn::math::VEC3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
    if (player != NULL) {
        // 0x00950290 (guard 0x0095028C)
        static f32 s_MinDistance = FdInfo::UNIT_WORLD_SIZE_XF * 2.5f;
        // 0x00950294 (guard 0x00950288)
        static f32 s_MinDistanceSq = s_MinDistance * s_MinDistance;
        const nn::math::VEC3 offset = position - *player;
        if (offset.x * offset.x + offset.z * offset.z < s_MinDistanceSq) {
            return;
        }
    }
    WaterItem& water = m_WaterItems[index];
    water.pos = position;
    water.fishId = id;
    water.timer = -1;
    water.moveFrames = 0;
    water.speed = g_FishParams[id].speed;
    water.audio.Start(&position);
    water.velocity = nn::math::VEC3(0.0f, 0.0f, 1.0f);
    SeadParticle::Start(&water.swimEffect, PARTICLE_CG_PLY_SWIMLIMIT, &water.pos, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
    water.swimEffect.SetEmitInterval(3.0f);
    s32 unitX = 0;
    s32 unitZ = 0;
    Func307340(&unitX, &unitZ, &position);
    water.unitX = unitX;
    water.unitZ = unitZ;
    water.state = WaterItem::STATE_APPEAR;
    water.moveType = g_FishParams[water.fishId].moveType;
    const f32 scale = AcFishFieldBase::GetShadowLength(AcFishCommon::GetShadowSize(id));
    water.model.SetScale(nn::math::VEC3(scale, scale, scale));
    ResourceGetSkeletal::SetSeaShadowAlpha(&water.model, 255);
    nn::math::MTX34 matrix;
    MakeCurvedMatrix(&matrix, position);
    water.model.SetMatrix(matrix);
    water.model.Update();
}

// 0x00254F70
bool BsFishFieldMgr::GetWaterItemUnit(s32* unitX, s32* unitZ, u32 index)
{
    if (index >= WATER_ITEM_MAX) {
        return false;
    }
    const WaterItem& water = m_WaterItems[index];
    if (water.state == WaterItem::STATE_NONE) {
        return false;
    }
    *unitX = water.unitX;
    *unitZ = water.unitZ;
    return true;
}

// 0x00254FAC
bool BsFishFieldMgr::CanAppear(u8 id, bool isFish, bool isRiver, bool needsRain, const nn::fnd::DateTimeParameters* date)
{
    // 0x00847BD0
    static const s8 s_FishHours[3] = {16, 9, 21};
    for (s32 i = 0; i < 3; i++) {
        nn::fnd::DateTimeParameters at = *date;
        time::SetHour(&at, s_FishHours[i]);
        const FishSpawnEntry* entry;
        if (isFish) {
            entry = Func6166A4(isRiver, at);
        } else {
            entry = Func616B30(at);
        }
        bool isFound;
        for (;;) {
            if (entry->id == id) {
                isFound = true;
                break;
            }
            if (entry->percent == 100) {
                isFound = false;
                break;
            }
            entry++;
        }
        if (isFound && needsRain) {
            const weather::Weather weather = weather::GetWeather(at);
            if (weather == weather::WEATHER_RAIN || weather == weather::WEATHER_HEAVY_RAIN ||
                weather == weather::WEATHER_SNOW || weather == weather::WEATHER_HEAVY_SNOW) {
                return true;
            }
        } else if (isFound) {
            return true;
        }
    }
    return false;
}

// 0x00255094
SvFgName BsFishFieldMgr::PickFishOfToday(const SvFgName& except)
{
    // 0x0098BE30 (guard 0x0095027C)
    static SvFgName s_FishList[7];
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    const s64 time = time::MakeTime(now->year, now->month, now->day, now->hour, 0, 0);
    if (s_FishOfTodayListTime != time) {
        // (the chances of the fish summed over the hours until 6:00)
        u32 weights[item::FISH_ID_NUM];
        std::memset(weights, 0, sizeof(weights));
        nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
        do {
            const bool isRainy = weather::GetWeather(date) > weather::WEATHER_CLOUDY;
            const FishSpawnEntry* entry = Func6166A4(true, date);
            u32 prev = 0;
            do {
                const u32 fish = entry->id;
                if (fish != item::FISH_ID_INVALID) {
                    const u32 weight = entry->percent - prev;
                    if (weight == 0) {
                        weights[fish] = 0;
                    } else {
                        weights[fish] += weight;
                    }
                }
                prev = entry->percent;
                entry++;
            } while (prev < 100);
            entry = Func6166A4(false, date);
            prev = 0;
            do {
                const u32 fish = entry->id;
                if (fish != item::FISH_ID_INVALID && (g_FishParams[fish].category != 6 || isRainy)) {
                    const u32 weight = entry->percent - prev;
                    if (weight == 0) {
                        weights[fish] = 0;
                    } else {
                        weights[fish] += weight;
                    }
                }
                prev = entry->percent;
                entry++;
            } while (prev < 100);
            time::AddHours(&date, 1);
        } while (date.hour != 6);

        // (the seven fish with the largest sums, sorted)
        s32 top[FISH_OF_TODAY_NUM];
        for (s32 j = 0; j < FISH_OF_TODAY_NUM; j++) {
            top[j] = -1;
        }
        for (s32 fish = 0; fish < item::FISH_ID_NUM; fish++) {
            const u32 weight = weights[fish];
            for (s32 j = 0; j < FISH_OF_TODAY_NUM; j++) {
                if (top[j] == -1 || static_cast<s32>(weight) > static_cast<s32>(weights[top[j]])) {
                    for (s32 k = FISH_OF_TODAY_NUM - 1; k > j; k--) {
                        top[k] = top[k - 1];
                    }
                    top[j] = fish;
                    break;
                }
            }
        }
        for (s32 j = 0; j < FISH_OF_TODAY_NUM; j++) {
            if (top[j] < item::FISH_ID_EMPTY_CAN) {
                s_FishList[j] = SvFgName::MakeOfKind(item::KIND_FISH, top[j]);
            }
        }
        s_FishOfTodayListTime = time;
    }
    u32 pick = GetRandom(FISH_OF_TODAY_NUM);
    if (except.GetKind() == item::KIND_FISH && item::GetIndex(except) == item::GetIndex(s_FishList[pick])) {
        pick++;
        if (pick >= FISH_OF_TODAY_NUM) {
            pick = 0;
        }
    }
    return s_FishList[pick];
}

// 0x002553DC
oml::framework::Result BsFishFieldMgr::Draw()
{
    if (m_JellyfishState != JELLYFISH_STATE_NONE) {
        m_JellyfishModel.AddToScene(0);
    }
    for (u32 i = 0; i < m_WaterItemNum; i++) {
        WaterItem& water = m_WaterItems[i];
        if (water.state != WaterItem::STATE_NONE && water.isVisible) {
            water.model.AddToScene(0);
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00255458
oml::framework::Result BsFishFieldMgr::Initialize()
{
    switch (m_InitState) {
    case INIT_STATE_HEAPS: {
        if (s_pInstance != NULL) {
            return oml::framework::RESULT_FAIL;
        }
        s_pInstance = this;
        m_RiverFishLimit = 4;
        m_SeaFishLimit = 4;
        if (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent()) && TourData::s_pInstance != NULL &&
            TourData::s_pInstance->m_State == 2) {
            m_SeaFishLimit = 8;
            m_RiverFishLimit = 0;
        }
        const bool isDiving =
            stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent()) && stage::GetCurrent() == stage::NAME_ISLAND_DIVING;
        m_WaterItemNum = 7;
        u32 size;
        if (!isDiving) {
            size = 0x29E00;
        } else {
            m_WaterItemNum = WATER_ITEM_MAX;
            size = 0x39E00;
        }
        if (!m_Alloc.CreateExpHeap(size, HeapInit::s_pStageHeap, sead::SafeStringBase<char>("BsFishFieldMgr"),
                                   sead::Heap::HEAP_DIRECTION_FORWARD, false)) {
            return oml::framework::RESULT_FAIL;
        }
        m_NormalShadowBank.CreateHeaps(m_Alloc.m_pHeap, "SdwNormalResource");
        m_FilletShadowBank.CreateHeaps(m_Alloc.m_pHeap, "SdwFilletResource");
        m_JellyfishBank.CreateHeaps(m_Alloc.m_pHeap, "JellyfishResource");
        m_InitState = INIT_STATE_LOAD;
    }
    // fall through
    case INIT_STATE_LOAD:
        if (!LoadResources()) {
            return oml::framework::RESULT_RETRY;
        }
        for (u32 i = 0; i < MAX_ENTRY; i++) {
            ListFishEntry& entry = m_ListFish[i];
            entry.next = m_pFree;
            m_pFree = &entry;
            entry.alloc.CreateExpHeap(0x1C00, m_Alloc.m_pHeap, sead::SafeStringBase<char>("ListFish.mAlloc"),
                                      sead::Heap::HEAP_DIRECTION_FORWARD, false);
            entry.serial = i;
            entry.index = i;
        }
        if (netgame::IsMultiPlayer()) {
            for (u32 i = 0; i < MAX_ENTRY; i++) {
                m_NetStates[i].Reset();
                std::memcpy(&m_NetStates[i], netgame::GetState(s_FishNetStateIds[i]), sizeof(NetFishState));
                m_IsStageFish[i] = false;
            }
        }
        m_SpawnTimer = m_SpawnInterval = s_FishSpawnIntervals[stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())];
        m_DiveSpawnTimer = GetDiveSpawnInterval();
        ResetJellyfishTimer();
        SetupJellyfish();
        m_JellyfishPos = nn::math::VEC3(0.0f, -128.0f, 0.0f);
        m_JellyfishState = JELLYFISH_STATE_NONE;
        for (u32 i = 0; i < m_WaterItemNum; i++) {
            WaterItem& water = m_WaterItems[i];
            water.timer = -1;
            water.state = WaterItem::STATE_NONE;
            water.alloc.CreateExpHeap(0x2000, m_Alloc.m_pHeap, sead::SafeStringBase<char>("mWaterItem.mAlloc"),
                                      sead::Heap::HEAP_DIRECTION_FORWARD, false);
            g3d::ResourceLoader* resource = g3d::modelEffect::GetResourceLoader(g3d::modelEffect::RESOURCE_SDW_SEA);
            water.model.Create(nw::gfx::res::ResSceneObject(resource->GetGraphicsFile().GetModels(0)), &water.alloc,
                               &water.alloc, 0x834, true, 1);
            water.anim.Build(&water.model, nw::anim::res::ResAnim(resource->GetGraphicsFile().GetTextureAnims(0)),
                             &water.alloc, false);
            water.anim.SetPlayMode(g3d::FrameController::PLAY_MODE_LOOP);
            water.anim.SetSpeed(1.0f);
            water.model.SetMaterialAnim(&water.anim, 0);
        }
        m_RiverListSeason = 3;
        m_SeaListSeason = 3;
        m_DiveListSeason = 3;
        m_InitState = INIT_STATE_SPAWN;
        return oml::framework::RESULT_RETRY;
    case INIT_STATE_SPAWN:
        if (stage::GetCurrent() == stage::NAME_ISLAND_DIVING) {
            const u32 i = m_InitIndex;
            if (m_WaterItems[i].state == WaterItem::STATE_NONE) {
                const u8 id = PickDiveFish();
                if (id < item::FISH_ID_NUM) {
                    StartWaterItem(id, i);
                }
            }
            m_InitIndex++;
            if (m_InitIndex < m_WaterItemNum) {
                return oml::framework::RESULT_RETRY;
            }
        } else if (!netgame::IsMultiPlayer() || netgame::IsStageControl()) {
            SpawnFish();
            m_InitIndex++;
            if (m_InitIndex < MAX_ENTRY) {
                return oml::framework::RESULT_RETRY;
            }
        }
        m_InitState = INIT_STATE_DONE;
        return oml::framework::RESULT_SUCCESS;
    default:
        return oml::framework::RESULT_SUCCESS;
    }
}

// 0x00255A50
f32 BsFishFieldMgr::Func255A50()
{
    return 20.0f;
}

// 0x00255A5C
oml::framework::Result BsFishFieldMgr::Calc()
{
    UpdateFish();
    UpdateDive();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00255A78
f32 BsFishFieldMgr::Func255A78()
{
    return 3.0f;
}

// 0x00255AB8
oml::framework::Result BsFishFieldMgr::Finalize()
{
    bool isStopped = true;
    for (s32 i = 0; i < static_cast<s32>(MAX_ENTRY); i++) {
        if (m_ListFish[i].actor != NULL) {
            m_ListFish[i].actor->Stop();
            isStopped = false;
        }
    }
    if (!isStopped) {
        return oml::framework::RESULT_RETRY;
    }
    for (u32 i = 0; i < m_WaterItemNum; i++) {
        WaterItem& water = m_WaterItems[i];
        water.anim.Finalize();
        water.model.Finalize();
        water.alloc.DestroyHeap();
    }
    for (s32 i = 0; i < 2; i++) {
        m_ShadowResources[i].Unload();
    }
    m_NormalShadowBank.FinalizeBank();
    m_FilletShadowBank.FinalizeBank();
    m_JellyfishAnim.Finalize();
    m_JellyfishModel.Finalize();
    m_JellyfishAlloc.DestroyHeap();
    m_JellyfishResource.Unload();
    m_JellyfishBank.FinalizeBank();
    for (s32 i = 0; i < static_cast<s32>(MAX_ENTRY); i++) {
        m_ListFish[i].alloc.DestroyHeap();
    }
    m_Alloc.DestroyHeap();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00255CC4
BsFishFieldMgr::WaterItem::WaterItem()
    : timer(0), speed(0.0f), fishId(0), moveFrames(0), state(STATE_NONE), unitX(0), unitZ(0), moveType(0), alpha(0),
      isVisible(false)
{
}

// 0x00255D38
bool BsFishFieldMgr::IsFishOfToday(u8 id)
{
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    const s64 time = time::MakeTime(now->year, now->month, now->day, now->hour, 0, 0);
    if (s_FishOfTodayBitsTime != time) {
        nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
        std::memset(s_FishOfTodayBits, 0, sizeof(s_FishOfTodayBits));
        const FishSpawnEntry* prevTable = NULL;
        bool prevIsRainy = true;
        do {
            const FishSpawnEntry* table = Func6166A4(true, date);
            const bool isRainy = weather::GetWeather(date) > weather::WEATHER_CLOUDY;
            time::AddHours(&date, 1);
            if (prevTable == table && prevIsRainy == isRainy) {
                continue;
            }
            prevTable = table;
            prevIsRainy = isRainy;
            const FishSpawnEntry* entry = table;
            do {
                if (entry->id != item::FISH_ID_INVALID) {
                    s_FishOfTodayBits[entry->id >> 5] |= 1 << (entry->id & 31);
                }
            } while ((entry++)->percent < 100);
            entry = Func6166A4(false, date);
            do {
                const u32 fish = entry->id;
                if (fish != item::FISH_ID_INVALID && (g_FishParams[fish].category != 6 || isRainy)) {
                    s_FishOfTodayBits[fish >> 5] |= 1 << (fish & 31);
                }
            } while ((entry++)->percent < 100);
        } while (date.hour != 6);
        s_FishOfTodayBitsTime = time;
    }
    return (s_FishOfTodayBits[id >> 5] & (1 << (id & 31))) != 0;
}

// 0x00255ED8
bool BsFishFieldMgr::IsFishOfToday(const SvFgName& item)
{
    if (item.GetKind() != item::KIND_FISH) {
        return false;
    }
    return IsFishOfToday(static_cast<u8>(item::GetIndex(item)));
}

// 0x00255F08
AcFsFdShadow* BsFishFieldMgr::GetFish(u32 index)
{
    return m_ListFish[index].actor;
}

// 0x00255F18
s32 BsFishFieldMgr::Func255F18()
{
    return 3640;
}

// 0x00255F24
BsFishFieldMgr::NetFishState* BsFishFieldMgr::GetNetState(u32 index)
{
    return &m_NetStates[index];
}

// 0x00255F34
BsFishFieldMgr::BsFishFieldMgr()
    : m_Unknown13(0), m_pNewest(NULL), m_pFree(NULL), m_SpawnInterval(0), m_SpawnTimer(0), m_Serial(0),
      m_RiverFishNum(0), m_SeaFishNum(0), m_RiverFishLimit(0), m_SeaFishLimit(0), m_InitState(INIT_STATE_HEAPS),
      m_InitIndex(0), m_DiveSpawnTimer(0), m_Unknown1188(0), m_WaterItemNum(0), m_Unknown11D0(0),
      m_JellyfishState(JELLYFISH_STATE_NONE), m_JellyfishAlpha(0), m_JellyfishTimer(0), m_Unknown12F4(0),
      m_Unknown12F5(0), m_RiverListSeason(0), m_SeaListSeason(0), m_DiveListSeason(0)
{
}

// 0x00256114
// 0x00256104 (deleting dtor)
BsFishFieldMgr::~BsFishFieldMgr()
{
    // (only the members are destroyed)
}

// 0x001AF338
void BsFishFieldMgr::NetFishState::Reset()
{
    id = item::FISH_ID_INVALID;
    owner = OWNER_STAGE;
}

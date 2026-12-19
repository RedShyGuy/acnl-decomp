#include "ftr/dFtrApi.h"

#include <cmath>
#include <cstring>
#include "Ac/dAcFtr.h"
#include "Ac/dAcFtrAudio.h"
#include "Ac/dAcFtrBed.h"
#include "Ac/dAcFtrChair.h"
#include "Ac/dAcPlayer.h"
#include "Bank/bank_Extern.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsNpcMgr_NpcPosGetCB.h"
#include "Other/dActor.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvMuseum.h"
#include "sead/seadCheckedArray.h"
#include "Ac/dAcFtrExtern.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsFtrMgr.h"
#include "Other/dSeadParticle.h"
#include "Particle/dParticleId.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "fgobj/fgobj_Api.h"
#include "fgobj/fgobj_Extern.h"
#include "Item/item_Api.h"
#include "Npc/dNpcLockPlayerPermitBit.h"
#include "Sc/dScStageExtern.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvInitiative.h"
#include "bg/bg_Extern.h"
#include "field/dFieldAttribute.h"
#include "net/dNet.h"
#include "netgame/dGameGlobals.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/dPacketId.h"
#include "netgame/netgame_Api.h"
#include "script/dScriptExtern.h"
#include "Other/dTourData.h"
#include "Other/dOrderList.h"
#include "netgame/dGameFunctions.h"
#include "Player/dPlayerWork.h"
#include "Player/dPlayerApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "ssys/ma/ma_Math.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/field_Extern.h"
#include "ftr/ftr_Extern.h"
#include "isfactory/dTourType.h"
#include "sead/seadHeapMgr.h"
#include "stage/stage_Extern.h"
#include <float.h>

namespace ftr {

// 0x009539E4
State g_State;
// 0x009539E8
u16 g_Unknown9539E8;
// 0x00953A08
f32 g_Unknown953A08 = static_cast<f32>(static_cast<u16>(FdInfo::UNIT_WORLD_SIZE_XF * 0.2f));
// 0x009C89C4
ssys::ma::FileData g_RemakeParamFile;
// 0x009C89D4
SeatRequests g_SeatRequests;
// 0x009C8A14
FtrActors g_FtrActors;
// 0x009C8AD4
UnitMap g_UnitMap;
// 0x009C9FD4
Touch g_Touch;
// 0x009CA054
NetWaits g_NetWaits;

namespace {

// the units of the shapes by rotation (x, z)
// 0x00866454
const s32 s_ShapeUnits0[1][2] = {{0, 0}};
// 0x00866470
const s32 s_ShapeUnits1Rot0[2][2] = {{0, 0}, {1, 0}};
// 0x00866480
const s32 s_ShapeUnits1Rot1[2][2] = {{0, 0}, {0, -1}};
// 0x00866490
const s32 s_ShapeUnits1Rot2[2][2] = {{0, 0}, {-1, 0}};
// 0x008664A0
const s32 s_ShapeUnits1Rot3[2][2] = {{0, 0}, {0, 1}};
// 0x008664C4
const s32 s_ShapeUnits2[4][2] = {{0, 0}, {1, 0}, {0, 1}, {1, 1}};
// 0x008664F8
const s32 s_ShapeUnits3Rot0[6][2] = {{0, 0}, {-1, 0}, {1, 0}, {-1, 1}, {0, 1}, {1, 1}};
// 0x00866528
const s32 s_ShapeUnits3Rot1[6][2] = {{0, 0}, {0, 1}, {0, -1}, {1, 1}, {1, 0}, {1, -1}};
// 0x00866558
const s32 s_ShapeUnits3Rot2[6][2] = {{0, 0}, {1, 0}, {-1, 0}, {1, -1}, {0, -1}, {-1, -1}};
// 0x00866588
const s32 s_ShapeUnits3Rot3[6][2] = {{0, 0}, {0, -1}, {0, 1}, {-1, -1}, {-1, 0}, {-1, 1}};
// 0x008665CC
const s32 s_ShapeUnits4[9][2] = {{0, 0}, {-1, -1}, {0, -1}, {1, -1}, {-1, 0}, {1, 0}, {-1, 1}, {0, 1}, {1, 1}};

// 0x0086645C
const Shape s_Shape0 = {{s_ShapeUnits0, s_ShapeUnits0, s_ShapeUnits0, s_ShapeUnits0}, 1};
// 0x008664B0
const Shape s_Shape1 = {{s_ShapeUnits1Rot0, s_ShapeUnits1Rot1, s_ShapeUnits1Rot2, s_ShapeUnits1Rot3}, 2};
// 0x008664E4
const Shape s_Shape2 = {{s_ShapeUnits2, s_ShapeUnits2, s_ShapeUnits2, s_ShapeUnits2}, 4};
// 0x008665B8
const Shape s_Shape3 = {{s_ShapeUnits3Rot0, s_ShapeUnits3Rot1, s_ShapeUnits3Rot2, s_ShapeUnits3Rot3}, 6};
// 0x00866614
const Shape s_Shape4 = {{s_ShapeUnits4, s_ShapeUnits4, s_ShapeUnits4, s_ShapeUnits4}, 9};

// the four neighbours of a unit (x, z)
// 0x00866630
const s32 s_Neighbours[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

// the stages whose furniture the player can touch and move: the houses, the own showroom, the train station and the
// Museum shop (not as a screen), the fossil dig huts and the Scavenger huts of the tours, the camping car
DECOMP_ALWAYS_INLINE bool IsFtrStage()
{
    stage::Name stage = stage::GetCurrent();
    if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage) || stage::IsKind(stage::KIND_NPC_HOUSE, stage) ||
        stage::IsOwnShowroom(stage)) {
        return true;
    }
    if ((stage::IsKind(stage::KIND_TRAIN_STATION_ENVIRONMENT, stage) || stage == stage::NAME_MUSEUM_SHOP) &&
        !stage::IsKind(stage::KIND_SCREEN, stage)) {
        return true;
    }
    if (IsTourStage()) {
        TourData* tourData = TourData::s_pInstance;
        if (tourData != NULL && stage::IsOddIslandHut(stage) &&
            GetTourType(tourData->m_Tour) == isfactory::TOUR_TYPE_FOSSIL_DIG) {
            return true;
        }
    }
    if (stage::IsHutOfBorrowingRace(stage)) {
        return true;
    }
    return stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage::GetCurrent());
}

// the furniture actor can be switched from the entry (not one of AcFtr::IsRoomParamFlag3 from a side)
DECOMP_ALWAYS_INLINE bool CanSwitchFrom(AcFtr* ftr, const Touch::Entry* entry)
{
    return !(ftr->IsRoomParamFlag3() && entry->side != Touch::SIDE_FRONT);
}

} // namespace

// the static initializer of the globals of this file (GCC initializes most of them statically)
// 0x007A00E8 (static initializer)

// 0x00953A0C
const Shape* g_Shapes[SHAPE_NUM] = {&s_Shape0, &s_Shape1, &s_Shape2, &s_Shape3, &s_Shape4};
// 0x00866628
extern const s32 g_NoUnit[2] = {0, 0};

// 0x004E1338 (name is ours)
UnitMap* GetUnitMap()
{
    return &g_UnitMap;
}

// 0x004E1344 (name is ours)
bool HasActorAt(s32 x, s32 z, u8 layer)
{
    return g_UnitMap.GetIndex(x, z, layer) != -1;
}

// 0x004E1374 (name is ours)
const SvFgName* GetFgAt(s32 x, s32 z, u8 layer, Field* field, bool keepMarker)
{
    if (field == NULL || layer >= 2) {
        return &SvFgName::s_Empty;
    }
    const SvFgName* fg = field->GetFg(x, z, layer);
    if (fg == NULL || fg->IsEmpty()) {
        return &SvFgName::s_Empty;
    }
    if (!Func2FE704(fg, &SvFgName::s_MultispaceFurniture) || keepMarker) {
        return fg;
    }
    for (s32 dz = -1; dz <= 1; dz++) {
        for (s32 dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dz == 0) {
                continue;
            }
            const SvFgName* other = field->GetFg(x + dx, z + dz, layer);
            if (other == NULL || !other->Func30B658()) {
                continue;
            }
            FtrUnits units(other, 4);
            if (units.shape >= SHAPE_NUM || units.GetNum() <= 1) {
                continue;
            }
            for (u32 i = 1; i < units.GetNum(); i++) {
                const s32* offset = units.GetOffset(i);
                if (x + dx + offset[0] == x && z + dz + offset[1] == z) {
                    return other;
                }
            }
        }
    }
    return &SvFgName::s_Empty;
}

// 0x004E1518 (name is ours)
bool CanSitOnFg()
{
    if (g_State.isSitDisabled || stage::IsKind(stage::KIND_OUTDOOR_OTHER, stage::GetCurrent())) {
        return false;
    }
    return (g_PlayerWork.flags.flags0 & UnknownAAEAD4::FLAG0_UNKNOWN_5) == 0;
}

// 0x004E1570 (name is ours)
void DisableFtr()
{
    g_State.isFtrDisabled = true;
    g_State.isArrangeDisabled = true;
}

// 0x004E1588 (name is ours)
void DisableArrange()
{
    g_State.isArrangeDisabled = true;
}

// 0x004E159C (name is ours)
const RemakeParam* GetRemakeParam(const SvFgName* item)
{
    return FindRemakeParam(item);
}

// 0x004E15F0 (name is ours)
bool CanMoveFtr()
{
    if (g_State.isFtrDisabled) {
        return false;
    }
    return IsFtrStage();
}

// 0x004E1708 (name is ours)
bool CanArrange()
{
    if (g_State.isArrangeDisabled) {
        return false;
    }
    return stage::IsInPrivateRoom();
}

// 0x004E1734 (name is ours)
f32 GetFtrBoxHeight()
{
    return FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f;
}

// 0x004E1750 (name is ours)
u16* GetUnknown9539E8()
{
    return &g_Unknown9539E8;
}

namespace {

// (inline) SetAllFtrLightsOn (SetClubHaniwaLightsOn has it inlined)
DECOMP_ALWAYS_INLINE void SetFtrLightsOn(bool isOn, bool (*filter)(AcFtr*), bool keepPrevious)
{
    u32 num = stage::GetMaxFurniture(stage::GetCurrent());
    for (u32 i = 0; i < num; i++) {
        AcFtr* ftr = g_FtrActors.Get(i);
        if (ftr == NULL) {
            continue;
        }
        if (filter != NULL && !filter(ftr)) {
            continue;
        }
        if (ftr->IsOn() != isOn) {
            ftr->SetLightOn(isOn, keepPrevious);
        }
    }
}

} // namespace

// 0x004E175C (name is ours)
void SetAllFtrLightsOn(bool isOn, bool (*filter)(AcFtr*), bool keepPrevious)
{
    SetFtrLightsOn(isOn, filter, keepPrevious);
}

// 0x004E17FC (name is ours)
u32 CountFtr(bool (*filter)(AcFtr*), bool isOn)
{
    u32 count = 0;
    u32 num = stage::GetMaxFurniture(stage::GetCurrent());
    for (u32 i = 0; i < num; i++) {
        AcFtr* ftr = g_FtrActors.Get(i);
        if (ftr == NULL) {
            continue;
        }
        if (filter != NULL && !filter(ftr)) {
            continue;
        }
        if (ftr->IsOn() == isOn) {
            count++;
        }
    }
    return count;
}

// 0x004E188C (name is ours)
void Reset()
{
    g_State.isFtrDisabled = false;
    g_State.isArrangeDisabled = false;
    g_State.isSitDisabled = false;
    g_Touch.Clear();
    for (s32 z = 0; z < UnitMap::FLOOR_SIZE_Z; z++) {
        for (s32 x = 0; x < UnitMap::FLOOR_SIZE_X; x++) {
            g_UnitMap.floor[z][x] = -1;
            if (x < UnitMap::TOP_SIZE && z < UnitMap::TOP_SIZE) {
                g_UnitMap.top[z][x] = -1;
            }
        }
    }
    for (u32 i = 0; i < FtrActors::NUM; i++) {
        g_FtrActors.actors[i] = NULL;
    }
}

// 0x004E193C (name is ours)
AcFtr* Touch::GetActor(u32 layer)
{
    const Entry* entry = Get(layer);
    if (entry == NULL || entry->index == -1) {
        return NULL;
    }
    return g_FtrActors.Get(entry->index);
}

// 0x004E197C (name is ours)
bool Touch::StartPull()
{
    const Entry* entry = Get(0);
    AcFtr* ftr = GetActor(0);
    if (entry == NULL || ftr == NULL) {
        return false;
    }
    return ftr->StartPull(entry->angle);
}

// 0x004E19BC (name is ours)
bool Touch::StartPush()
{
    const Entry* entry = Get(0);
    AcFtr* ftr = GetActor(0);
    if (entry == NULL || ftr == NULL) {
        return false;
    }
    return ftr->StartPush(entry->angle);
}

// 0x004E19FC (name is ours)
bool Touch::StartRotateLeft()
{
    AcFtr* ftr = GetActor(0);
    if (ftr == NULL) {
        return false;
    }
    math::Angle16 angle = {0x4000};
    return ftr->StartRotate(&angle, false);
}

// 0x004E1A28 (name is ours)
bool Touch::StartRotateRight()
{
    AcFtr* ftr = GetActor(0);
    if (ftr == NULL) {
        return false;
    }
    math::Angle16 angle = {0xC000};
    return ftr->StartRotate(&angle, false);
}

// 0x004E1A58 (name is ours)
AcFtr* Touch::Switch()
{
    AcFtr* ftr0 = GetActor(0);
    const Entry* entry0 = Get(0);
    AcFtr* ftr1 = GetActor(1);
    const Entry* entry1 = Get(1);
    if (ftr0 != NULL && entry0 != NULL && (ftr0->IsChest() || ftr0->IsAudio()) && CanSwitchFrom(ftr0, entry0) &&
        ftr0->Switch()) {
        return ftr0;
    }
    if (ftr1 != NULL && entry1 != NULL && CanSwitchFrom(ftr1, entry1) && ftr1->Switch()) {
        return ftr1;
    }
    if (ftr0 != NULL && entry0 != NULL && CanSwitchFrom(ftr0, entry0) && ftr0->Switch()) {
        return ftr0;
    }
    return NULL;
}

// 0x004E1B74 (name is ours)
bool Touch::IsInstrument()
{
    for (s32 layer = 1; layer >= 0; layer--) {
        const Entry* entry = Get(layer);
        if (entry == NULL || entry->index < 0) {
            continue;
        }
        AcFtr* ftr = g_FtrActors.Get(entry->index);
        if (ftr == NULL) {
            continue;
        }
        return ftr->GetFtrKind() == AcFtr::FTR_KIND_INSTRUMENT;
    }
    return false;
}

// 0x004E1BF8 (name is ours)
bool Touch::Set(s32 index, u32 side, const nn::math::VEC3* playerPosition, const nn::math::VEC3* position,
                const nn::math::VEC3* target, const nn::math::VEC3* edge, s16 angle, f32 radius)
{
    if (index == -1) {
        return false;
    }
    AcFtr* ftr = g_FtrActors.Get(index);
    if (ftr == NULL) {
        return false;
    }
    Entry* entry = &entries[ftr->GetLayer() & 1];
    entry->index = index;
    entry->side = side;
    entry->playerPosition = *playerPosition;
    entry->position = *position;
    entry->target = *target;
    entry->edge = *edge;
    entry->angle = angle;
    entry->radius = radius;
    return true;
}

// 0x004E1CEC (empty, in the original too)
// (Touch::Entry::Entry is defined inline)

// 0x004E1CF0 (name is ours)
void Touch::Clear()
{
    for (Entry* entry = entries; entry < entries + 2; entry++) {
        entry->index = -1;
        entry->side = SIDE_NONE;
        entry->playerPosition.x = 0.0f;
        entry->playerPosition.y = 0.0f;
        entry->playerPosition.z = 0.0f;
        entry->position.x = 0.0f;
        entry->position.y = 0.0f;
        entry->position.z = 0.0f;
        entry->target.x = 0.0f;
        entry->target.y = 0.0f;
        entry->target.z = 0.0f;
        entry->edge.x = 0.0f;
        entry->edge.y = 0.0f;
        entry->edge.z = 0.0f;
        entry->angle = 0;
        entry->radius = 0.0f;
    }
}

// 0x004E1D60 (name is ours)
bool Touch::CanPlaceTurned()
{
    math::Angle16 angle = {0x8000};
    return CanPlaceAt(&angle);
}

// 0x004E1D7C (name is ours)
bool Touch::CanPlace()
{
    math::Angle16 angle = {0};
    return CanPlaceAt(&angle);
}

// 0x004E1D94 (name is ours)
bool Touch::CanRotateLeft()
{
    AcFtr* ftr = GetActor(0);
    if (ftr == NULL) {
        return false;
    }
    math::Angle16 angle = {0x4000};
    return ftr->CanRotate(&angle, false);
}

// 0x004E1DC0 (name is ours)
bool Touch::CanRotateRight()
{
    AcFtr* ftr = GetActor(0);
    if (ftr == NULL) {
        return false;
    }
    math::Angle16 angle = {0xC000};
    return ftr->CanRotate(&angle, false);
}

// 0x004E1DF0 (name is ours)
const Touch::Entry* Touch::Get(u32 layer)
{
    if (g_State.isFtrDisabled || !IsFtrStage()) {
        return NULL;
    }
    Entry* entry = &entries[layer & 1];
    if (entry->index == -1) {
        return NULL;
    }
    AcFtr* ftr = g_FtrActors.Get(entry->index);
    // in the Museum shop only the Museum Locker
    if (stage::GetCurrent() == stage::NAME_MUSEUM_SHOP && ftr != NULL &&
        !ftr->GetItem()->IsName(SvFgName::NAME_MUSEUM_LOCKER)) {
        return NULL;
    }
    return entry;
}

// 0x004E1FA0 (name is ours)
bool Touch::CanPlaceAt(const math::Angle16* angle)
{
    AcFtr* ftr = GetActor(0);
    const Entry* entry = Get(0);
    if (ftr == NULL || entry == NULL) {
        return false;
    }
    math::Angle16 rotation = {static_cast<u16>(entry->angle + angle->value)};
    // 0x009C89A0 (guard 0x009539FC)
    static nn::math::VEC3 s_Offset;
    s_Offset.x = 0.0f;
    s_Offset.y = 0.0f;
    s_Offset.z = FdInfo::UNIT_WORLD_SIZE_ZF;
    ssys::ma::RotateY(&s_Offset, rotation);
    return ftr->CanPlaceAt(&s_Offset);
}

namespace {

// (inline) SellFtr (SellFtrAt has it inlined)
DECOMP_ALWAYS_INLINE bool SellFtrImpl(s32 index, u32 arg, bool isIgnoreMaster)
{
    if (index < 0 || static_cast<u32>(index) > stage::GetMaxFurniture(stage::GetCurrent())) {
        return false;
    }
    AcFtr* ftr = g_FtrActors.Get(index);
    if (ftr == NULL) {
        return false;
    }
    ftr->SetAudioIgnoreMaster(isIgnoreMaster);
    if (stage::GetCurrent() == stage::NAME_RECYCLE_SHOP) {
        Func614B04();
    }
    return ftr->SetStateSold(arg);
}

} // namespace

// 0x004E205C (name is ours)
bool SellFtr(s32 index, u32 arg, bool isIgnoreMaster)
{
    return SellFtrImpl(index, arg, isIgnoreMaster);
}

// 0x004E20D8 (name is ours)
void EnableFtr()
{
    g_State.isFtrDisabled = false;
    g_State.isArrangeDisabled = false;
}

// 0x004E20F0 (name is ours)
void EnableArrange()
{
    g_State.isArrangeDisabled = false;
}

// 0x004E2104 (name is ours)
SeatPermission GetSeatPermission(const void*)
{
    return g_State.seatPermission;
}

// 0x004E2118 (name is ours)
SeatPermission GetSeatPermission2(const void*)
{
    return g_State.seatPermission;
}

// 0x004E212C (name is ours)
bool IsAnyAudioOn()
{
    return CountFtr(AcFtr::IsFtrAudio, true) != 0;
}

// 0x004E214C (name is ours)
void LoadRemakeParam()
{
    if (g_RemakeParamFile.m_pData != NULL) {
        return;
    }
    g_RemakeParamFile.Load("Ftr/Remake/Param/Remake.bin", sead::HeapMgr::s_pInstance->getCurrentHeap(), 0);
}

namespace {

// the number of songs the player owns (the bits of SvPlayer::addedSongs)
DECOMP_ALWAYS_INLINE u32 CountOwnedSongs(const u32* songs)
{
    u32 count = 0;
    u32 n = 0;
    for (u32 word = 0; word < 3; word++) {
        for (u32 bit = 0; bit < 32; bit++) {
            n++;
            if ((songs[word] >> bit) & 1) {
                count++;
            }
            if (n >= AcFtrAudio::SONG_NUM) {
                return count;
            }
        }
    }
    return count;
}
DECOMP_ALWAYS_INLINE bool HasSong(const u32* songs, u32 song)
{
    return song <= AcFtrAudio::SONG_NUM - 1 && ((songs[song >> 5] >> (song & 31)) & 1);
}

// the room music of the stage plays song (if it is in the playlist) with nextSong next (false: no room music / room)
DECOMP_ALWAYS_INLINE bool SetRoomSongs(stage::Name stage, s32 song, s32 nextSong)
{
    netgame::RoomMusic* music = GetRoomMusicBody(stage);
    if (music == NULL) {
        return false;
    }
    for (s8* entry = music->playlist; entry < music->playlist + netgame::RoomMusic::PLAYLIST_NUM; entry++) {
        if (*entry == static_cast<s8>(song)) {
            music->song = static_cast<s8>(song);
            break;
        }
    }
    music->nextSong = static_cast<s8>(nextSong);
    SvRoom* room = Func6FA758(stage);
    if (room == NULL) {
        return false;
    }
    SvFgName playing = SvFgName::MakeOfKind(item::KIND_MUSIC, song);
    SvFgName next = SvFgName::MakeOfKind(item::KIND_MUSIC, nextSong);
    room->SetSongs(playing, next);
    return true;
}

} // namespace

// 0x004E21A8 (name is ours)
bool StartStereoMusic(const SvFgName* song, bool isRandom, bool isAll)
{
    const u32 num = stage::GetMaxFurniture(stage::GetCurrent());
    for (u32 i = 0; i < num; i++) {
        AcFtr* ftr = g_FtrActors.At(i);
        if (ftr == NULL || !ftr->IsAudio() || ftr->IsOn()) {
            continue;
        }
        if (!(ftr->IsBusy() | isAll)) {
            continue;
        }
        // the others start the song later, after the time the packets need
        const u32 sessionTime = static_cast<u32>(net::Net::s_Instance.GetSessionTime());
        u32 delay = 0;
        if (netgame::IsMultiPlayer()) {
            u32 latency = 0;
            for (u32 player = 0; player < netgame::PLAYER_NO_MAX; player++) {
                const u32 value = netgame::GetLatency(static_cast<netgame::PlayerNo>(player));
                if (latency < value) {
                    latency = value;
                }
            }
            delay = netgame::IsHost() ? delay + latency : delay + latency * 2;
        }
        const u32 time = sessionTime + delay;
        if (!isRandom) {
            if (song->GetKind() == item::KIND_MUSIC) {
                return StartRoomMusic(ftr, AcFtrAudio::MUSIC_STATE_SYNC, time, song, &SvFgName::s_Empty, true);
            }
            continue;
        }

        stage::Name stage = stage::GetCurrent();
        if (!stage::IsKind(stage::KIND_PLAYER_HOUSE, stage) && !stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage)) {
            continue;
        }
        s32 first;
        s32 second;
        {
            SvFgName songs[netgame::RoomMusic::PLAYLIST_NUM];
            for (u32 n = 0; n < netgame::RoomMusic::PLAYLIST_NUM; n++) {
                songs[n] = SvFgName::s_Empty;
            }
            s32 playlist[netgame::RoomMusic::PLAYLIST_NUM];
            std::memset(playlist, -1, sizeof(playlist));
            SvPlayer* owner = Func6F91F4(stage);
            if (owner == NULL) {
                continue;
            }
            const u32* owned = owner->addedSongs;
            const u32 count = CountOwnedSongs(owned);
            SvFgNameSet set;
            set.Func302978(item::KIND_MUSIC);
            for (u32 n = 0; n < AcFtrAudio::SONG_NUM; n++) {
                if (!HasSong(owned, n)) {
                    SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_KK_CHORALE + n));
                    set.RemoveFgName(&item);
                }
            }
            if (count < 3) {
                continue;
            }
            const u32 songNum = count > netgame::RoomMusic::PLAYLIST_NUM ? netgame::RoomMusic::PLAYLIST_NUM : count;
            Func30031C(songs, songNum, &set);
            for (u32 n = 0; n < songNum; n++) {
                playlist[n] = item::GetIndex(songs[n]);
            }
            first = playlist[0];
            second = playlist[1];
            bool isSet = SetRoomPlaylist(playlist, stage, true);
            s32 nextPlaylist[netgame::RoomMusic::PLAYLIST_NUM];
            std::memset(nextPlaylist, -1, sizeof(nextPlaylist));
            isSet &= SetRoomPlaylist(nextPlaylist, stage, false);
            if (!isSet) {
                continue;
            }
        }
        if (static_cast<u32>(first) >= AcFtrAudio::SONG_NUM || static_cast<u32>(second) >= AcFtrAudio::SONG_NUM) {
            continue;
        }
        stage = stage::GetCurrent();
        if (!stage::IsKind(stage::KIND_PLAYER_HOUSE, stage) && !stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage)) {
            continue;
        }
        if (!netgame::IsMultiPlayer()) {
            if (!SetRoomSongs(stage, first, second)) {
                continue;
            }
        } else {
            if (netgame::IsHost() || netgame::IsStageControl(stage)) {
                SetRoomSongs(stage, first, second);
            }
            RoomMusicPacket packet;
            packet.stage = stage;
            packet.song = first;
            packet.nextSong = second;
            netgame::EnqueuePacket(netgame::PACKET_ROOM_MUSIC,
                                   netgame::IsHost() ? netgame::PLAYER_NO_TARGET_ALL : netgame::PLAYER_NO_HOST, &packet,
                                   sizeof(packet));
        }
        SvFgName playing = SvFgName::MakeOfKind(item::KIND_MUSIC, first);
        SvFgName next = SvFgName::MakeOfKind(item::KIND_MUSIC, second);
        if (playing.GetKind() == item::KIND_MUSIC && next.GetKind() == item::KIND_MUSIC &&
            BsFtrMgr::s_pInstance != NULL) {
            BsFtrMgr::s_pInstance->m_SongIndex = first;
            return StartRoomMusic(ftr, AcFtrAudio::MUSIC_STATE_SYNC, time, &playing, &next, isRandom);
        }
    }
    return true;
}

// 0x004E2868 (name is ours)
StandPlace CheckStandPlace(const nn::math::VEC3* base, math::Angle16 angle, bool isCentered, bool checkNpcs,
                           f32 distance)
{
    nn::math::VEC3 offset(0.0f, 0.0f, distance);
    ssys::ma::RotateY(&offset, angle);
    nn::math::VEC3 position = *base + offset;
    if (isCentered) {
        FdInfo::ToCenterWorld(&position, position);
    }
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, position);
    const FieldName field = GetFieldName(stage::GetCurrent());
    s32 unitX;
    s32 unitZ;
    FdInfo::ToUnit(unitX, unitZ, position);
    AcFtr* ftr = g_UnitMap.GetActor(unitX, unitZ, 0);
    if (ftr != NULL) {
        if (ftr->IsWallItem() && FdInfo::IsAttributeIn891666(x, z, field)) {
            return STAND_PLACE_FREE;
        }
        if (!ftr->IsRoomParamFlag2()) {
            return STAND_PLACE_BLOCKED;
        }
    }
    const f32 height = FdInfo::GetUnitOrBgHeight(position, FIELD_NAME_CURRENT);
    if (std::fabs(FdInfo::GetUnitOrBgHeight(*base, FIELD_NAME_CURRENT) - height) > FLT_EPSILON) {
        return STAND_PLACE_BLOCKED;
    }
    s32 floorX;
    s32 floorZ;
    FdInfo::ToUnit(floorX, floorZ, position);
    AcFtr* floorFtr = g_UnitMap.GetActor(floorX, floorZ, 0);
    f32 floorHeight;
    if (floorFtr != NULL) {
        floorHeight = floorFtr->IsRoomParamFlag2() ? floorFtr->m_Position.y : floorFtr->GetTopHeight();
    } else {
        floorHeight = FdInfo::GetUnitHeight(floorX, floorZ, FIELD_NAME_CURRENT);
    }
    if (std::fabs(floorHeight - height) > FLT_EPSILON) {
        return STAND_PLACE_BLOCKED;
    }
    if (!AcFtr::IsFreeOfActors(&position, checkNpcs)) {
        return STAND_PLACE_OCCUPIED;
    }
    if (GetAttribute95E740At(position, FIELD_NAME_CURRENT) == -1) {
        return STAND_PLACE_FREE;
    }
    return STAND_PLACE_BLOCKED;
}

// 0x004E2A94 (name is ours)
bool PlaceFtr(const SvFgName* item, s32 x, s32 z, u32 rotation, u32 layer, bool isDisplay, bool isUnknown4)
{
    if (g_UnitMap.GetIndex(x, z, layer) != -1) {
        return false;
    }
    BsFtrMgr::CreateFtrArg::PlaceType placeType =
        isDisplay ? BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY : BsFtrMgr::CreateFtrArg::PLACE_TYPE_DEFAULT;
    if (isUnknown4) {
        placeType = BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN;
    }
    if (placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DEFAULT) {
        Func319770(x, z, layer, 1, stage::GetCurrent());
    }
    BsFtrMgr::CreateFtrArg arg(*item, x, z, rotation, layer, placeType);
    BsFtrMgr::CreateFtrActor(arg);
    return true;
}

// 0x004E2B58 (name is ours)
SeatPermission GetSeatPermission3(const void*)
{
    return g_State.seatPermission;
}

// 0x004E2B6C (name is ours)
bool IsFtrDisabled()
{
    return g_State.isFtrDisabled;
}

// 0x004E2B7C (name is ours)
bool IsArrangeDisabled()
{
    return g_State.isArrangeDisabled;
}

// 0x004E2B8C (name is ours)
bool IsNextToFg303C2C(s32 x, s32 z)
{
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    for (u32 i = 0; i < 4; i++) {
        const s32 unitX = s_Neighbours[i][0] + x;
        const s32 unitZ = s_Neighbours[i][1] + z;
        const SvFgName* fg = field->GetFg(unitX, unitZ, 0);
        if (fg == NULL || fg->IsEmpty()) {
            continue;
        }
        SvFgName item(*fg);
        if (Func2FE704(&item, &SvFgName::s_MultispaceFurniture)) {
            item = *GetFgAt(unitX, unitZ, 0, field, false);
        }
        if (Func303C2C(&item)) {
            return true;
        }
    }
    return false;
}

// 0x004E2C90 (name is ours)
bool IsFtrOnAt(s32 x, s32 z, u8 layer)
{
    AcFtr* ftr = g_UnitMap.GetActor(x, z, layer);
    if (ftr == NULL) {
        return false;
    }
    return ftr->IsOn();
}

// 0x004E2CC4 (name is ours)
void NetWaits::Update()
{
    for (u32 i = 0; i < NUM; i++) {
        if (stages[i] >= stage::NAME_NONE) {
            continue;
        }
        if (times[i].value != 0) {
            times[i].value = times[i].value >= 1 ? times[i].value - 1 : 0;
        }
        if (times[i].value == 0) {
            stages[i] = stage::NAME_NONE;
            ids[i] = 0;
        }
    }
}

// 0x004E39DC (name is ours)
bool StopStereoMusic()
{
    const u32 num = stage::GetMaxFurniture(stage::GetCurrent());
    for (u32 i = 0; i < num; i++) {
        AcFtr* ftr = g_FtrActors.At(i);
        if (ftr != NULL && ftr->IsAudio() && ftr->IsOn()) {
            return StartRoomMusic(ftr, AcFtrAudio::MUSIC_STATE_OFF, net::Net::s_Instance.GetSessionTime(), &SvFgName::s_Empty,
                                  &SvFgName::s_Empty, true);
        }
    }
    return true;
}

namespace {

// the Magic Lamp at the unit of position on layer (NULL: none)
DECOMP_ALWAYS_INLINE AcFtr* FindMagicLampAt(const nn::math::VEC3* position, u8 layer)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    AcFtr* ftr = g_UnitMap.GetActor(x, z, layer);
    if (ftr != NULL && ftr->GetFtrKind() == AcFtr::FTR_KIND_YUTARO_LAMP) {
        return ftr;
    }
    return NULL;
}

} // namespace

// 0x004E3AA8 (name is ours)
void StartMagicLampRiseAt(const nn::math::VEC3* position)
{
    AcFtr* lamp = FindMagicLampAt(position, 1);
    if (lamp == NULL) {
        lamp = FindMagicLampAt(position, 0);
        if (lamp == NULL) {
            return;
        }
    }
    StartMagicLampRise(lamp);
}

// 0x004E3B50 (name is ours)
Actor* CreateDisplayFtr(oml::framework::Process* parent, SvFgName::ID id, u8 x, u8 z, u8 rotation)
{
    BsFtrMgr::CreateFtrArg arg;
    arg.item = SvFgName(id);
    arg.x = x;
    arg.y = z;
    arg.rotation = rotation;
    arg.layer = 0;
    arg.placeType = BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2;
    const item::ParamItemEntry* entry = item::GetParamItemEntry(arg.item);
    if (entry == NULL || arg.item.GetKind() != item::KIND_CLEAR_FTR || g_FtrActors.GetFreeNum() == 0) {
        return NULL;
    }
    return static_cast<Actor*>(Actor::Create(static_cast<ProcName>(GetFtrProcNameOfEntry(entry)), parent,
                                             reinterpret_cast<u32>(&arg), NULL, NULL));
}

// 0x004E3C78 (name is ours)
SeatPermission GetSeatPermission4(const void*)
{
    return g_State.seatPermission;
}

// 0x004E3C8C (name is ours)
void ReleaseSeat(const void*)
{
    g_State.seatPermission = SEAT_PERMISSION_WAIT;
    if (!netgame::IsMultiPlayer() || netgame::IsHost()) {
        g_SeatRequests.entries[0].isActive = false;
    } else {
        netgame::EnqueuePacket(netgame::PACKET_SEAT_RELEASE, netgame::PLAYER_NO_HOST, NULL, 0);
    }
}

// 0x004E3CE4 (name is ours)
void RequestSeat2(const void*, const nn::math::VEC3* position)
{
    RequestSeat(position);
}

// 0x004E3CF0 (name is ours)
u64 GetNetSyncTime(u32 time)
{
    if (!netgame::IsMultiPlayer()) {
        return 0;
    }
    u32 latency = 0;
    for (u32 player = 0; player < netgame::PLAYER_NO_MAX; player++) {
        const u32 value = netgame::GetLatency(static_cast<netgame::PlayerNo>(player));
        if (latency < value) {
            latency = value;
        }
    }
    return netgame::IsHost() ? time + latency : time + latency * 2;
}

// 0x004E3D48 (name is ours)
bool CanPutOnFtrAt(s32 x, s32 z)
{
    if (!stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        return false;
    }
    Field* field = FdInfo::GetCurrentField();
    AcFtr* ftr = g_UnitMap.GetActor(x, z, 0);
    if (field == NULL || ftr == NULL) {
        return false;
    }
    const SvFgName* top = field->GetFg(x, z, 1);
    if (ftr->GetFtrType() != AcFtr::FTR_TYPE_UNKNOWN_1 || top == NULL) {
        return false;
    }
    return Func2FE704(top, &SvFgName::s_Empty);
}

// 0x004E3DF0 (name is ours)
SeatPermission GetSeatPermission5(const void*)
{
    return g_State.seatPermission;
}

// 0x004E3E04 (name is ours)
bool IsFtrOfItemIdle(const SvFgName* item)
{
    if (!stage::IsOwnHouseRoom(stage::GetCurrent())) {
        return false;
    }
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    const s32 width = field->GetBlockWidth();
    const s32 height = field->GetBlockHeight();
    for (u32 layer = 0; layer < 2; layer++) {
        for (s32 blockZ = 0; blockZ < height; blockZ++) {
            for (s32 blockX = 0; blockX < width; blockX++) {
                for (s32 unitZ = 0; unitZ < 16; unitZ++) {
                    for (s32 unitX = 0; unitX < 16; unitX++) {
                        const SvFgName* fg = field->GetFg(blockX, blockZ, unitX, unitZ, layer);
                        if (fg == NULL || !Func2FE704(fg, item)) {
                            continue;
                        }
                        s32 x;
                        s32 z;
                        FdInfo::ToUnit(x, z, blockX, blockZ, unitX, unitZ);
                        AcFtr* ftr = g_UnitMap.GetActor(x, z, layer);
                        if (ftr == NULL || !ftr->IsIdle()) {
                            return false;
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// 0x004E3F98 (name is ours)
void RequestSeat3(const void*, const nn::math::VEC3* position)
{
    RequestSeat(position);
}

// 0x007666CC (name is ours)
// (a copy in the collection area, without the removed call of RequestSeat3)
void RequestSeat5(const void*, const nn::math::VEC3* position)
{
    RequestSeat(position);
}

// 0x004E3FA4 (name is ours)
void StartMagicLampShakeAt(const nn::math::VEC3* position)
{
    AcFtr* lamp = FindMagicLampAt(position, 1);
    if (lamp == NULL) {
        lamp = FindMagicLampAt(position, 0);
        if (lamp == NULL) {
            return;
        }
    }
    StartMagicLampShake(lamp);
}

// 0x004E404C (name is ours)
bool SetReddSignAt(s32 x, s32 z)
{
    if (stage::GetCurrent() == stage::NAME_GALLERY) {
        AcFtr* ftr = g_UnitMap.GetActor(x, z, 0);
        if (ftr != NULL) {
            ftr->m_Flags |= AcFtr::FLAG_REDD_SIGN;
            return true;
        }
    }
    return false;
}

// 0x004E40A4 (name is ours)
u8 GetRoomParam0At(s32 x, s32 z)
{
    if (BsFtrMgr::s_pInstance != NULL) {
        AcFtr* ftr = g_UnitMap.GetActor(x, z, 0);
        if (ftr != NULL && ftr->IsRoomParamFlag2()) {
            const u8 value = ftr->GetRoomParam0();
            if (value != 0) {
                return value;
            }
        }
    }
    return 0xFF;
}

// the four neighbour units of CanPlaceInNpcHouse and IsNextToWallItem (the same values as s_Neighbours in a table of its own; with external
// linkage, otherwise GCC merges the two tables)
extern const s32 g_PlaceNeighbours[4][2];
// 0x00866650
const s32 g_PlaceNeighbours[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

// 0x004E4104 (name is ours)
bool CanPlaceInNpcHouse(const SvFgName* item, s32 x, s32 z, u32 rotation)
{
    if (!stage::IsKind(stage::KIND_NPC_HOUSE, stage::GetCurrent())) {
        return false;
    }
    if (!item->Func30B658()) {
        return false;
    }
    if (g_FtrActors.GetFreeNum() == 0) {
        return false;
    }
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }

    // the units of the own player and of the first three NPCs
    s32 playerX = -1;
    s32 playerZ = -1;
    const nn::math::VEC3* playerPosition = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
    if (playerPosition != NULL) {
        FdInfo::ToUnit(playerX, playerZ, *playerPosition);
    }
    sead::CheckedArray<s32, 3> npcX;
    sead::CheckedArray<s32, 3> npcZ;
    for (s32 i = 0; i < 3; i++) {
        npcX[i] = -1;
        npcZ[i] = -1;
    }
    s32 npcNum = 0;
    if (BsNpcMgr::s_pInstance != NULL) {
        BsNpcMgr::NpcPosGetCB positions(NULL);
        BsNpcMgr::s_pInstance->ForeachImpl(positions);
        npcNum = positions.GetNum();
        if (npcNum > 3) {
            npcNum = 3;
        }
        for (s32 i = 0; i < npcNum; i++) {
            const nn::math::VEC3 position = positions.GetPosition(i);
            FdInfo::ToUnit(npcX[i], npcZ[i], position);
        }
    }

    SvFgName rotated(*item);
    rotated.SetFtrOrientation(rotation);
    FtrUnits units(&rotated, 4);
    for (u32 i = 0; i < units.GetNum(); i++) {
        const s32 unitX = units.GetOffset(i)[0] + x;
        const s32 unitZ = units.GetOffset(i)[1] + z;
        const SvFgName* top = field->GetFg(unitX, unitZ, 1);
        if (item->Func303BD4() && IsNextToFg303C2C(unitX, unitZ)) {
            return false;
        }
        if (Func303C2C(item)) {
            for (u32 n = 0; n < 4; n++) {
                AcFtr* ftr = g_UnitMap.GetActor(g_PlaceNeighbours[n][0] + unitX, g_PlaceNeighbours[n][1] + unitZ, 0);
                if (ftr != NULL && ftr->IsWallItem() && !ftr->IsRoomParamFlag2()) {
                    return false;
                }
            }
        }
        if (top == NULL || top->IsUsual() || top->Func769190()) {
            return false;
        }
        if (unitX == playerX && unitZ == playerZ) {
            return false;
        }
        for (s32 n = 0; n < npcNum; n++) {
            if (npcX[n] == unitX && npcZ[n] == unitZ) {
                return false;
            }
        }
    }
    return true;
}

namespace {

// the bed at position (NULL: none)
DECOMP_ALWAYS_INLINE AcFtrBed* FindBedAt(const nn::math::VEC3* position)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    AcFtr* ftr = g_UnitMap.GetActor(x, z, 0);
    if (ftr == NULL || !ftr->IsBed()) {
        return NULL;
    }
    return static_cast<AcFtrBed*>(ftr);
}

} // namespace

// 0x004E4614 (name is ours)
s32 CheckBedGetOutRight(void* checker, const nn::math::VEC3* position, const math::Angle16* angle)
{
    // 0x009C89B8 (guard 0x00953A04)
    static const nn::math::VEC3 s_GetOutOffsetRight(FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, 0.0f);
    const bool checkNpcs = !stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent());
    AcFtrBed* bed = FindBedAt(position);
    if (bed == NULL) {
        return AcFtrBed::GET_OUT_NONE;
    }
    return bed->CheckGetOut(checker, position, angle, &s_GetOutOffsetRight, checkNpcs);
}

// 0x004E4714 (name is ours)
void ReleaseSeat2(const void*)
{
    g_State.seatPermission = SEAT_PERMISSION_WAIT;
    if (!netgame::IsMultiPlayer() || netgame::IsHost()) {
        g_SeatRequests.entries[0].isActive = false;
    } else {
        netgame::EnqueuePacket(netgame::PACKET_SEAT_RELEASE, netgame::PLAYER_NO_HOST, NULL, 0);
    }
}

// 0x004E476C (name is ours)
void RequestSeatEntry(const nn::math::VEC3* position)
{
    // (a nop that falls into RequestSeat)
    RequestSeat(position);
}

// 0x004E4770 (name is ours)
void RequestSeat(const nn::math::VEC3* position)
{
    g_State.seatPermission = SEAT_PERMISSION_WAIT;
    if (!netgame::IsMultiPlayer() || netgame::IsHost()) {
        const stage::Name stage = stage::GetCurrent();
        if (!g_SeatRequests.IsFarFromOthers(0, stage, position)) {
            g_State.seatPermission = SEAT_PERMISSION_DENIED;
        } else {
            SeatRequest& request = g_SeatRequests.entries[0];
            request.isActive = true;
            request.stage = stage;
            request.position = *position;
            g_State.seatPermission = SEAT_PERMISSION_ALLOWED;
        }
    } else {
        SeatRequestPacket packet;
        packet.x = static_cast<u32>(position->x);
        packet.z = static_cast<u32>(position->z);
        packet.stage = stage::GetCurrent();
        netgame::EnqueuePacket(netgame::PACKET_SEAT_REQUEST, netgame::PLAYER_NO_HOST, &packet, sizeof(packet));
    }
}

// 0x004E486C (name is ours)
WallItemHeight GetWallItemHeightAt(s32 x, s32 z)
{
    AcFtr* ftr = g_UnitMap.GetActor(x, z, 0);
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) && ftr != NULL) {
        const u8 type = ftr->GetFtrType();
        if (type == AcFtr::FTR_TYPE_UNKNOWN_4) {
            return WALL_ITEM_HEIGHT_HIGH;
        }
        if (type == AcFtr::FTR_TYPE_UNKNOWN_5) {
            return WALL_ITEM_HEIGHT_LOW;
        }
    }
    return WALL_ITEM_HEIGHT_NONE;
}

// 0x004E48D4 (name is ours)
void GetFtrOriginUnit(s32* outX, s32* outZ, s32 x, s32 z, u8 layer, Field* field)
{
    if (outX == NULL || outZ == NULL || field == NULL || layer >= 2) {
        return;
    }
    *outZ = -1;
    *outX = -1;
    const SvFgName* fg = field->GetFg(x, z, layer);
    if (fg == NULL) {
        return;
    }
    if (!Func2FE704(fg, &SvFgName::s_MultispaceFurniture)) {
        *outX = x;
        *outZ = z;
        return;
    }
    for (s32 dz = -1; dz <= 1; dz++) {
        for (s32 dx = -1; dx <= 1; dx++) {
            if ((dz | dx) == 0) {
                continue;
            }
            const s32 unitX = x + dx;
            const s32 unitZ = z + dz;
            const SvFgName* other = field->GetFg(unitX, unitZ, layer);
            if (other == NULL || !other->Func30B658()) {
                continue;
            }
            FtrUnits units(other, 4);
            for (u32 i = 1; i < units.GetNum(); i++) {
                const s32* offset = units.GetOffset(i);
                if (offset[0] + unitX == x && offset[1] + unitZ == z) {
                    *outX = unitX;
                    *outZ = unitZ;
                    return;
                }
            }
        }
    }
}

// 0x004E4A94 (name is ours)
s32 CheckBedGetOutLeft(void* checker, const nn::math::VEC3* position, const math::Angle16* angle)
{
    // 0x009C89AC (guard 0x00953A00)
    static const nn::math::VEC3 s_GetOutOffsetLeft(-FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, 0.0f);
    const bool checkNpcs = !stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent());
    AcFtrBed* bed = FindBedAt(position);
    if (bed == NULL) {
        return AcFtrBed::GET_OUT_NONE;
    }
    return bed->CheckGetOut(checker, position, angle, &s_GetOutOffsetLeft, checkNpcs);
}

// 0x004E4B98 (name is ours)
bool IsFtrSameAsPreviousStage(stage::Name stage)
{
    Field* field = stage::GetField(GetFieldName(stage));
    if (field == NULL) {
        return false;
    }
    Field* previous = stage::GetField(GetFieldName(static_cast<stage::Name>(stage - 1)));
    if (previous == NULL) {
        return false;
    }
    s32 minX = 0;
    s32 minZ = 0;
    s32 maxX = 0;
    s32 maxZ = 0;
    Func2854A0(&minX, &minZ, &maxX, &maxZ);
    for (s32 z = minZ; z <= maxZ; z++) {
        for (s32 x = minX; x <= maxX; x++) {
            const SvFgName* expected = previous->GetFg(x, z, 0);
            const SvFgName* fg = field->GetFg(x, z, 0);
            if (expected != NULL && expected->Func30B658()) {
                if (fg == NULL || !fg->Func30B658() || !Func2FE704(expected, fg) ||
                    Func76A388(expected) != Func76A388(fg)) {
                    return false;
                }
            } else if (fg != NULL && (fg->IsUsual() || fg->Func769190())) {
                return false;
            }
        }
    }
    return true;
}

namespace {

// the room plays song alone (no next song of a playlist)
DECOMP_ALWAYS_INLINE bool PlaysOnlySong(const SvRoom* room, const SvFgName* song)
{
    if (room->HasNextSong()) {
        return false;
    }
    SvFgName playing(room->playingSong);
    return Func2FE704(&playing, song);
}

} // namespace

// 0x004E4D20 (name is ours)
void StopSong(const SvFgName* song)
{
    if (song->GetKind() != item::KIND_MUSIC) {
        return;
    }
    const stage::Name stage = stage::GetCurrent();
    const u8 saveNo = SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO);
    if (stage::IsOwnHouseRoom(stage)) {
        SvRoom* room = Func6FA758(stage);
        if (room != NULL && PlaysOnlySong(room, song)) {
            StopStereoMusic();
        }
    } else if (stage::IsOwnShowroom(stage)) {
        const u32 index = GetMuseumShowroomIndex(GetFieldName(stage));
        SvMuseumExhibit* exhibit = GetGardenData()->townData.museum.GetExhibit(index);
        if (exhibit->playerIndex == saveNo && PlaysOnlySong(&exhibit->museumRoom, song)) {
            StopStereoMusic();
        }
    }
    ClearSongOfRooms(saveNo, stage, song);
    if (netgame::IsMultiPlayer() && netgame::IsHost()) {
        SongStopPacket packet;
        packet.song = item::GetIndex(*song);
        packet.stage = stage;
        packet.saveNo = saveNo;
        netgame::EnqueuePacket(netgame::PACKET_SONG_STOP, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
    }
}

// 0x004E4EF8 (name is ours)
f32 GetFtrHeightAt(s32 x, s32 z, bool isSurface)
{
    f32 height = 0.0f;
    if (!stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        return height;
    }
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return height;
    }
    const SvFgName* fg = field->GetFg(x, z, 0);
    if (fg == NULL) {
        return height;
    }
    SvFgName item(*fg);
    if (item.IsEmpty()) {
        return height;
    }
    if (Func2FE704(&item, &SvFgName::s_MultispaceFurniture)) {
        item = *GetFgAt(x, z, 0, field, false);
    }
    const item::ParamItemEntry* entry = item::GetParamItemEntry(item);
    const u8* roomParam = Func5360C8(&item);
    if (entry == NULL || !Func749394(entry) || roomParam == NULL) {
        return height;
    }
    height = FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT);
    if (isSurface && Func7493C4(entry) != AcFtr::FTR_TYPE_UNKNOWN_1) {
        return height;
    }
    if (roomParam[4] & 4) {
        return height;
    }
    if (isSurface) {
        height += static_cast<s8>(roomParam[3]);
    } else {
        height += FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f;
    }
    return height;
}

// 0x004E5084 (name is ours)
bool IsUnitStandable(s32 x, s32 z)
{
    if (FdInfo::Get95E740(x, z, FIELD_NAME_CURRENT) == -1) {
        AcFtr* ftr = g_UnitMap.GetActor(x, z, 0);
        if (ftr == NULL || ftr->IsRoomParamFlag2()) {
            if (HasAttributeFlag01At(x, z, FIELD_NAME_CURRENT)) {
                return true;
            }
        } else {
            const FieldName field = GetFieldName(stage::GetCurrent());
            if (ftr->IsWallItem() && FdInfo::IsAttributeIn891666(x, z, field)) {
                return true;
            }
        }
    }
    return false;
}

// 0x004E5140 (name is ours)
void RequestSeat4(const void*, const nn::math::VEC3* position)
{
    RequestSeat(position);
}

namespace {

// the designs of a player (SvPlayer::patterns)
const u32 DESIGN_NUM = 10;
// the rooms of a house (SvPlayerHouse::rooms)
const u32 HOUSE_ROOM_NUM = 6;
// the museum rooms of a town
const u32 MUSEUM_SHOWROOM_NUM = 4;

// the design objects of the designs in indices are removed from the units of the room (x 3..11, z 4..12, both layers)
DECOMP_ALWAYS_INLINE void RemoveDesignObjectsOfField(Field* field, const s32* indices, u32 num)
{
    for (u32 layer = 0; layer < 2; layer++) {
        for (s32 z = 4; z < 13; z++) {
            for (s32 x = 3; x < 12; x++) {
                const SvFgName* fg = field->GetFg(x, z, layer);
                if (fg == NULL || fg->GetKind() != item::KIND_MY_DESIGN_OBJECT) {
                    continue;
                }
                SvFgName design = fg->ToCustomShirt();
                const s32 index = design.Func76CAE0();
                for (u32 i = 0; i < num; i++) {
                    if (indices[i] == index) {
                        field->PlaceItem(SvFgName::s_Empty, x, z, layer);
                        break;
                    }
                }
            }
        }
    }
}

// the position one unit in front of position (turned by angle)
DECOMP_ALWAYS_INLINE void GetUnitInFront(s32* x, s32* z, const nn::math::VEC3* position, math::Angle16 angle)
{
    nn::math::VEC3 offset(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_ZF);
    ssys::ma::RotateY(&offset, angle);
    const nn::math::VEC3 front = *position + offset;
    FdInfo::ToUnit(*x, *z, front);
}

// the seat of a shape of two units (AcFtr::SHAPE 1) that the player sits on at position: the player must sit away from
// its center (farther than g_Unknown953A08), and the unit in front (turned by angle) must not be the seat itself
DECOMP_ALWAYS_INLINE bool CanLeaveLongSeat(AcFtr* ftr, const nn::math::VEC3* position, math::Angle16 angle)
{
    nn::math::VEC3 center;
    ftr->GetDrawTranslation(&center);
    const nn::math::VEC3 diff = *position - center;
    if (std::sqrt(diff.x * diff.x + diff.z * diff.z) <= g_Unknown953A08) {
        return false;
    }
    s32 x;
    s32 z;
    GetUnitInFront(&x, &z, position, angle);
    AcFtr* front = g_UnitMap.GetActor(x, z, 0);
    return front == NULL || front != ftr;
}

// the place at the side (angle) is free to stand up to
DECOMP_ALWAYS_INLINE s32 CheckStandupPlace(const nn::math::VEC3* position, math::Angle16 angle, bool isCentered)
{
    bool checkNpcs = true;
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        checkNpcs = false;
    }
    if (CheckStandPlace(position, angle, isCentered, checkNpcs, FdInfo::UNIT_WORLD_SIZE_XF) != STAND_PLACE_FREE) {
        return AcPlayer::STANDUP_CHECK_BLOCKED;
    }
    return AcPlayer::STANDUP_CHECK_OK;
}

} // namespace

// 0x004E514C (name is ours)
void RemoveDesignObjects(u32 saveNo, const u8* bits)
{
    if (saveNo >= 4) {
        return;
    }
    s32 indices[DESIGN_NUM];
    u32 num = 0;
    for (u32 i = 0; i < DESIGN_NUM; i++) {
        if ((bits[i >> 3] >> (i & 7)) & 1) {
            indices[num++] = i;
        }
    }
    const u32 end = FIELD_NAME_PLAYER_HOUSE_0_1F + saveNo * HOUSE_ROOM_NUM + HOUSE_ROOM_NUM;
    for (u32 name = FIELD_NAME_PLAYER_HOUSE_0_1F + saveNo * HOUSE_ROOM_NUM; name < end; name++) {
        Field* field = stage::GetField(static_cast<FieldName>(name));
        if (field != NULL) {
            RemoveDesignObjectsOfField(field, indices, num);
        }
    }
    for (u32 name = FIELD_NAME_MUSEUM_SHOWROOM_1; name < FIELD_NAME_MUSEUM_SHOWROOM_1 + MUSEUM_SHOWROOM_NUM; name++) {
        const u32 index = GetMuseumShowroomIndex(static_cast<FieldName>(name));
        if (GetGardenData()->townData.museum.GetExhibit(index)->playerIndex != static_cast<s32>(saveNo)) {
            continue;
        }
        Field* field = stage::GetField(static_cast<FieldName>(name));
        if (field != NULL) {
            RemoveDesignObjectsOfField(field, indices, num);
        }
    }
}

// 0x004E5404 (name is ours)
bool FindNpcHouseSeat(s32* outX, s32* outZ, u8* outRotation)
{
    u32 count = 0;
    *outZ = 0;
    *outX = 0;
    *outRotation = 3;
    if (!stage::IsKind(stage::KIND_NPC_HOUSE, stage::GetCurrent())) {
        return false;
    }
    Field* field = FdInfo::GetCurrentField();
    const s32 blockWidth = field->GetBlockWidth();
    const s32 blockHeight = field->GetBlockHeight();
    for (s32 blockZ = 0; blockZ < blockHeight; blockZ++) {
        for (s32 blockX = 0; blockX < blockWidth; blockX++) {
            for (s32 unitZ = 16; unitZ >= 0; unitZ--) {
                for (s32 unitX = 0; unitX < 16; unitX++) {
                    const SvFgName* item = field->GetFg(blockX, blockZ, unitX, unitZ, 0);
                    if (item == NULL) {
                        continue;
                    }
                    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
                    if (entry == NULL || !Func749394(entry)) {
                        continue;
                    }
                    u8 ftrKind = entry->ftr;
                    if (ftrKind >= AcFtr::FTR_KIND_NUM) {
                        ftrKind = 0;
                    }
                    switch (ftrKind) {
                    case AcFtr::FTR_KIND_CHAIR_14:
                    case AcFtr::FTR_KIND_CHAIR_15:
                    case AcFtr::FTR_KIND_CHAIR_16:
                    case AcFtr::FTR_KIND_CHAIR_17:
                    case AcFtr::FTR_KIND_CHAIR_19:
                    case AcFtr::FTR_KIND_CHAIR_20:
                        break;
                    default:
                        continue;
                    }
                    const s32 x = unitX + blockX * 16;
                    const s32 z = unitZ + blockZ * 16;
                    const u8 rotation = Func76A388(item);
                    nn::math::VEC3 offset(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_ZF);
                    const math::Angle16 angle = {GetAngleOfQuarter(rotation)};
                    ssys::ma::RotateY(&offset, angle);
                    const u32 shape = entry->shape & 15;
                    if (shape >= SHAPE_NUM || shape == 0) {
                        nn::math::VEC3 center;
                        FdInfo::ToCenterWorld(&center, x, z);
                        const nn::math::VEC3 front = center + offset;
                        s32 frontX;
                        s32 frontZ;
                        FdInfo::ToUnit(frontX, frontZ, front);
                        const SvFgName* fg = field->GetFg(frontX, frontZ, 0);
                        if (fg == NULL || (fg->Func30B658() && !IsItemRoomParamFlag2(fg))) {
                            continue;
                        }
                        if (count == 0 || 1.0f / count > GetRandomF01()) {
                            *outX = x;
                            *outZ = z;
                            *outRotation = rotation;
                        }
                        count++;
                    } else if (shape == 1) {
                        FtrUnits units(item, 4);
                        const u32 num = units.GetNum();
                        bool isFree = true;
                        for (u32 i = 0; i < num; i++) {
                            const s32* unit = units.GetOffset(i);
                            nn::math::VEC3 center;
                            FdInfo::ToCenterWorld(&center, unit[0] + x, unit[1] + z);
                            const nn::math::VEC3 front = center + offset;
                            s32 frontX;
                            s32 frontZ;
                            FdInfo::ToUnit(frontX, frontZ, front);
                            const SvFgName* fg = field->GetFg(frontX, frontZ, 0);
                            if (fg == NULL || (fg->Func30B658() && !IsItemRoomParamFlag2(fg))) {
                                isFree = false;
                                break;
                            }
                        }
                        if (!isFree) {
                            continue;
                        }
                        const f32 random = GetRandomF01();
                        if (count == 0 || 1.0f / count > random) {
                            const u32 i = GetRandom(num);
                            *outX = units.GetOffset(i)[0] + x;
                            *outZ = units.GetOffset(i)[1] + z;
                            *outRotation = rotation;
                        }
                        count++;
                    }
                }
            }
        }
    }
    return count != 0;
}

// 0x004E5910 (name is ours)
s32 CheckStandupLeft(const nn::math::VEC3* position, math::Angle16 angle)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    AcFtr* ftr = g_UnitMap.GetActor(x, z, 0);
    const math::Angle16 side = {static_cast<u16>(angle.value + 0x4000)};
    if (ftr != NULL) {
        if (ftr->IsChair20()) {
            return AcPlayer::STANDUP_CHECK_TURN;
        }
        if (ftr->IsChair12()) {
            return AcPlayer::STANDUP_CHECK_SIDE_CLOSED;
        }
        if (ftr->IsChair15() &&
            static_cast<s16>(angle.value) != static_cast<s16>(GetFtrOrientationAngle(ftr->GetOrientedItem()))) {
            return AcPlayer::STANDUP_CHECK_SIDE_CLOSED;
        }
        if (ftr->IsChair14() || ftr->IsChair16Or17() || ftr->IsChair21()) {
            return AcPlayer::STANDUP_CHECK_SIDE_CLOSED;
        }
        if (ftr->GetShape() == 1 && !CanLeaveLongSeat(ftr, position, side)) {
            return AcPlayer::STANDUP_CHECK_SIDE_CLOSED;
        }
    }
    return CheckStandupPlace(position, side, true);
}

// 0x004E5B2C (name is ours)
s32 CheckStandupFrontEntry(const void*, const nn::math::VEC3* position, math::Angle16 angle)
{
    return CheckStandupFront(position, angle);
}

// 0x004E5B38 (name is ours)
s32 CheckStandupFront(const nn::math::VEC3* position, math::Angle16 angle)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    AcFtr* ftr = g_UnitMap.GetActor(x, z, 0);
    if (ftr == NULL) {
        return AcPlayer::STANDUP_CHECK_NO_SEAT;
    }
    if (ftr->IsChair11Or18() || ftr->IsChair12()) {
        return AcPlayer::STANDUP_CHECK_SIDE_CLOSED;
    }
    return CheckStandupPlace(position, angle, false);
}

// 0x004E5BF8 (name is ours)
s32 CheckStandupRight(const nn::math::VEC3* position, math::Angle16 angle)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    AcFtr* ftr = g_UnitMap.GetActor(x, z, 0);
    const math::Angle16 side = {static_cast<u16>(angle.value + 0xC000)};
    if (ftr != NULL) {
        if (ftr->IsChair20()) {
            return AcPlayer::STANDUP_CHECK_TURN;
        }
        if (ftr->IsChair11Or18() || ftr->IsChair13()) {
            return AcPlayer::STANDUP_CHECK_SIDE_CLOSED;
        }
        if (ftr->IsChair15()) {
            if (static_cast<s16>(side.value) != static_cast<s16>(GetFtrOrientationAngle(ftr->GetOrientedItem()))) {
                return AcPlayer::STANDUP_CHECK_SIDE_CLOSED;
            }
            s32 frontX;
            s32 frontZ;
            GetUnitInFront(&frontX, &frontZ, position, side);
            AcFtr* front = g_UnitMap.GetActor(frontX, frontZ, 0);
            if (front != NULL && !IsItemRoomParamFlag2(front->GetItem())) {
                return AcPlayer::STANDUP_CHECK_BLOCKED;
            }
        }
        if (ftr->IsChair16Or17() || ftr->IsChair21()) {
            return AcPlayer::STANDUP_CHECK_SIDE_CLOSED;
        }
        if (ftr->GetShape() == 1 && !CanLeaveLongSeat(ftr, position, side)) {
            return AcPlayer::STANDUP_CHECK_SIDE_CLOSED;
        }
    }
    return CheckStandupPlace(position, side, true);
}

// 0x004E5EA0 (name is ours)
bool CreateRetailFtr(const SvFgName* item, s32 x, s32 z, bool isIgnoreMaster)
{
    if (stage::GetCurrent() != stage::NAME_RECYCLE_SHOP) {
        return false;
    }
    if (!Func769774(item)) {
        return false;
    }
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    Func76D5CC(item);
    const SvFgName* fg = field->GetFg(x, z, 0);
    if (fg == NULL || !fg->IsEmpty()) {
        return false;
    }
    BsFtrMgr::CreateFtrArg arg(*item, x, z, 0, 0, BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY);
    AcFtr* ftr = static_cast<AcFtr*>(BsFtrMgr::CreateFtrActor(arg));
    if (ftr != NULL) {
        ftr->SetAudioIgnoreMaster(isIgnoreMaster);
    }
    return true;
}

// 0x004E5F70 (name is ours)
bool IsFtrSaleStage(stage::Name stage)
{
    return stage::IsKind(stage::KIND_AUTO_CAMP, stage) || stage == stage::NAME_MUSEUM_SHOP ||
           stage == stage::NAME_RECYCLE_SHOP || stage == stage::NAME_TOUR_DESK;
}

// 0x004E5FAC (name is ours)
void PlaceFtrItem(stage::Name stage, s32 x, s32 z, u8 layer, bool isOn, const SvFgName* item, bool isSend)
{
    if (!stage::IsKind(stage::KIND_INDOOR, stage) && !stage::IsKind(stage::KIND_AUTO_CAMP, stage)) {
        return;
    }
    const SvFgName placed(*item);
    Field* field;
    if (stage::GetCurrent() == stage) {
        field = FdInfo::GetCurrentField();
    } else {
        field = stage::GetField(GetFieldName(stage));
    }
    if (field == NULL) {
        return;
    }
    FtrUnits units(&placed, 4);
    for (u32 i = 0; i < units.GetNum(); i++) {
        const s32 unitX = units.GetOffset(i)[0] + x;
        const s32 unitZ = units.GetOffset(i)[1] + z;
        if (!field->PlaceItem(i != 0 ? SvFgName::s_MultispaceFurniture : placed, unitX, unitZ, layer)) {
            return;
        }
        Func319770(unitX, unitZ, layer, isOn, stage);
    }
    if (isSend && netgame::IsMultiPlayer()) {
        FtrPlacePacket packet;
        packet.item = placed.GetWord();
        packet.x = x;
        packet.z = z;
        packet.layer = layer;
        packet.isOn = isOn;
        netgame::EnqueuePacket(netgame::PACKET_FTR_PLACE, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
    }
}

// 0x004E61FC (name is ours)
bool PlaceRetailFtr(const SvFgName* item, s32 x, s32 z, bool isIgnoreMaster)
{
    if (stage::GetCurrent() != stage::NAME_RECYCLE_SHOP) {
        return false;
    }
    if (Func76A650(item)) {
        return false;
    }
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    if (BsFtrMgr::s_pInstance == NULL || !(BsFtrMgr::s_pInstance->m_UtlFlags & BsFtrMgr::UTL_FLAG_INITIALIZED)) {
        field->PlaceItem(*item, x, z, 0);
        return false;
    }
    s32 unitZ = z;
    if (Func76D5CC(item)) {
        unitZ++;
    }
    const SvFgName* fg = field->GetFg(x, unitZ, 0);
    if (fg == NULL) {
        return false;
    }
    if (!fg->IsEmpty() && !fg->IsName(SvFgName::NAME_RETAIL_SOLD_OUT_SIGN)) {
        return false;
    }
    if (fg->IsName(SvFgName::NAME_RETAIL_SOLD_OUT_SIGN)) {
        field->PlaceItem(SvFgName::s_Empty, x, unitZ, 0);
        fgobj::RefreshUnit(x, unitZ, true);
    }
    BsFtrMgr::CreateFtrArg arg(*item, x, z, 0, 0, BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY);
    AcFtr* ftr = static_cast<AcFtr*>(BsFtrMgr::CreateFtrActor(arg));
    if (ftr != NULL) {
        ftr->SetAudioIgnoreMaster(isIgnoreMaster);
    }
    return true;
}

namespace {

// the design objects of the design index are removed from the units of the room (x 3..11, z 4..12, both layers): in
// the room of the stage (isCurrent) their furniture actors are sold, elsewhere the items are removed from the field
DECOMP_ALWAYS_INLINE void RemoveDesignObjectsOfRoom(Field* field, bool isCurrent, u32 index, bool isIgnoreMaster)
{
    for (u32 layer = 0; layer < 2; layer++) {
        for (s32 z = 4; z < 13; z++) {
            for (s32 x = 3; x < 12; x++) {
                const SvFgName* fg = field->GetFg(x, z, layer);
                if (fg == NULL || fg->GetKind() != item::KIND_MY_DESIGN_OBJECT) {
                    continue;
                }
                SvFgName design = fg->ToCustomShirt();
                if (static_cast<u32>(design.Func76CAE0()) != index) {
                    continue;
                }
                if (!isCurrent) {
                    field->PlaceItem(SvFgName::s_Empty, x, z, layer);
                    continue;
                }
                AcFtr* ftr = g_UnitMap.FindActor(x, z, layer);
                if (ftr == NULL) {
                    continue;
                }
                ftr->SetAudioIgnoreMaster(isIgnoreMaster);
                if (ftr->IsIdle()) {
                    ftr->SetState(AcFtr::STATE_SOLD);
                } else {
                    ftr->m_Flags |= AcFtr::FLAG_SOLD_AFTER_TALK;
                }
            }
        }
    }
}

// the design objects of the design index are removed from the room of the field name (the current field: isCurrent)
DECOMP_ALWAYS_INLINE void RemoveDesignObjectsOfFieldName(FieldName name, FieldName current, u32 index, bool isIgnoreMaster)
{
    Field* field = stage::GetField(name);
    if (field == NULL) {
        return;
    }
    if (current == name) {
        RemoveDesignObjectsOfRoom(field, true, index, isIgnoreMaster);
    } else {
        RemoveDesignObjectsOfRoom(field, false, index, isIgnoreMaster);
    }
}

} // namespace

// 0x004E638C (name is ours)
void RemoveDesignObjectsOf(u32 saveNo, u32 index, bool isIgnoreMaster)
{
    if (saveNo >= 4) {
        return;
    }
    const FieldName current = GetFieldName(stage::GetCurrent());
    const u32 end = FIELD_NAME_PLAYER_HOUSE_0_1F + saveNo * HOUSE_ROOM_NUM + HOUSE_ROOM_NUM;
    for (u32 name = FIELD_NAME_PLAYER_HOUSE_0_1F + saveNo * HOUSE_ROOM_NUM; name < end; name++) {
        RemoveDesignObjectsOfFieldName(static_cast<FieldName>(name), current, index, isIgnoreMaster);
    }
    for (u32 name = FIELD_NAME_MUSEUM_SHOWROOM_1; name < FIELD_NAME_MUSEUM_SHOWROOM_1 + MUSEUM_SHOWROOM_NUM; name++) {
        const u32 showroom = GetMuseumShowroomIndex(static_cast<FieldName>(name));
        if (GetGardenData()->townData.museum.GetExhibit(showroom)->playerIndex != static_cast<s32>(saveNo)) {
            continue;
        }
        RemoveDesignObjectsOfFieldName(static_cast<FieldName>(name), current, index, isIgnoreMaster);
    }
}

// 0x004E6888 (name is ours)
SvFgName GetVillageFtrItemAt(const nn::math::VEC3* position)
{
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        s32 x;
        s32 z;
        FdInfo::ToUnit(x, z, *position);
        AcFtr* ftr = g_UnitMap.GetActor(x, z, 0);
        if (ftr != NULL) {
            return SvFgName(*ftr->GetItem());
        }
    }
    return SvFgName(SvFgName::s_Empty);
}

namespace {

// the song of the index (the empty item for SONG_NUM or more)
DECOMP_ALWAYS_INLINE SvFgName MakeSong(u32 index)
{
    SvFgName song(SvFgName::s_Empty);
    if (index < AcFtrAudio::SONG_NUM) {
        song = SvFgName::MakeOfKind(item::KIND_MUSIC, index);
    }
    return song;
}

} // namespace

// 0x004E6914 (name is ours)
void ReceiveRoomMusicStart(const RoomMusicStartPacket* packet)
{
    if (packet->isToHost) {
        {
            const SvFgName song = MakeSong(packet->song);
            const SvFgName next = MakeSong(packet->nextSong);
            SetRoomMusicSongs(packet->stage, packet->startTime, &song, &next);
        }
        RoomMusicStartPacket forward = *packet;
        forward.isToHost = false;
        netgame::EnqueuePacket(netgame::PACKET_ROOM_MUSIC_START, netgame::PLAYER_NO_TARGET_ALL, &forward,
                               sizeof(forward));
    } else {
        const SvFgName song = MakeSong(packet->song);
        const SvFgName next = MakeSong(packet->nextSong);
        SetRoomMusicSongs(packet->stage, packet->startTime, &song, &next);
    }
}

// 0x004E6AE4 (name is ours)
void ReceiveOrgelSpot(const OrgelSpotPacket* packet)
{
    OrgelSpot* spot = GetOrgelSpot(static_cast<stage::Name>(packet->stage));
    if (spot != NULL) {
        spot->data = packet->data;
        spot->x = packet->x;
        spot->z = packet->z;
    }
}

namespace {

// the room plays a playlist or song (the receiver of PACKET_SONG_STOP; StopSong tests the other way round)
DECOMP_ALWAYS_INLINE bool PlaysPlaylistOrSong(const SvRoom* room, const SvFgName* song)
{
    if (room->HasNextSong()) {
        return true;
    }
    SvFgName playing(room->playingSong);
    return Func2FE704(&playing, song);
}

} // namespace

// 0x004E6B2C (name is ours)
void ReceiveSongStop(const SongStopPacket* packet)
{
    const SvFgName song = SvFgName::MakeOfKind(item::KIND_MUSIC, packet->song);
    if (song.GetKind() != item::KIND_MUSIC) {
        return;
    }
    const stage::Name stage = stage::GetCurrent();
    if (packet->stage != stage) {
        if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage)) {
            SvRoom* room = Func6FA758(stage);
            if (room != NULL && PlaysPlaylistOrSong(room, &song)) {
                StopStereoMusic();
            }
        } else if (stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage)) {
            const u32 index = GetMuseumShowroomIndex(GetFieldName(stage));
            SvMuseumExhibit* exhibit = GetGardenData()->townData.museum.GetExhibit(index);
            if (PlaysPlaylistOrSong(&exhibit->museumRoom, &song)) {
                StopStereoMusic();
            }
        }
    }
    if (packet->saveNo < 4) {
        ClearSongOfRooms(packet->saveNo, stage, &song);
    }
}

// 0x004E6CD4 (name is ours)
void ReceiveFtrSwitchOn(const FtrSwitchOnPacket* packet)
{
    if (packet->isHaniwa) {
        SwitchFtrHaniwa(static_cast<stage::Name>(packet->stage), packet->x, packet->z, packet->layer, 1);
    } else {
        SwitchFtrTheremin(static_cast<stage::Name>(packet->stage), packet->x, packet->z, packet->layer, 1);
    }
}

// 0x004E6D14 (name is ours)
void ReceiveRoomPlaylist(const RoomPlaylistPacket* packet, u32 sender)
{
    if (netgame::IsHost()) {
        for (u32 player = 1; player < netgame::PLAYER_NO_MAX; player++) {
            if (player == sender || !netgame::ExistsPlayer(static_cast<netgame::PlayerNo>(player))) {
                continue;
            }
            RoomPlaylistPacket forward = *packet;
            netgame::EnqueuePacket(netgame::PACKET_ROOM_PLAYLIST, static_cast<netgame::PlayerNo>(player), &forward,
                                   sizeof(forward));
        }
    }
    netgame::RoomMusic* music = GetRoomMusicBody(static_cast<stage::Name>(packet->stage));
    if (music != NULL) {
        std::memcpy(packet->isPlaylist ? music->playlist : music->nextPlaylist, packet->songs,
                    netgame::RoomMusic::PLAYLIST_NUM);
    }
}

// 0x004E6DFC (name is ours)
void ReceiveSeatRequest(const SeatRequestPacket* packet, u32 sender)
{
    nn::math::VEC3 position(0.0f, 0.0f, 0.0f);
    position.x = static_cast<f32>(packet->x);
    position.z = static_cast<f32>(packet->z);
    const u8 stage = packet->stage;
    netgame::PacketId answer;
    if (g_SeatRequests.IsFarFromOthers(sender, stage, &position)) {
        if (sender < SeatRequests::NUM) {
            SeatRequest& request = g_SeatRequests.entries[sender];
            request.isActive = true;
            request.stage = stage;
            request.position = position;
        }
        answer = netgame::PACKET_SEAT_ALLOWED;
    } else {
        answer = netgame::PACKET_SEAT_DENIED;
    }
    netgame::EnqueuePacket(answer, static_cast<netgame::PlayerNo>(sender), NULL, 0);
}

namespace {

// the music state of the furniture actor at the unit (only in the room of the stage and if the actor is initialized),
// else the unit of the room is switched by isOn
DECOMP_ALWAYS_INLINE void ApplyFtrMusicState(stage::Name stage, s32 x, s32 z, u8 layer, bool isOn, u32 state,
                                             u64 startTime)
{
    if (stage::GetCurrent() == stage && stage::IsKind(stage::KIND_INDOOR, stage)) {
        AcFtr* ftr = g_UnitMap.GetActor(x, z, layer);
        if (ftr != NULL && (ftr->m_Flags & AcFtr::FLAG_INITIALIZED)) {
            ftr->SetMusicState(state, startTime);
            return;
        }
    }
    Func319770(x, z, layer, isOn, stage);
}

} // namespace

// 0x004E6ED8 (name is ours)
void ReceiveFtrMusicState(const FtrMusicStatePacket* packet)
{
    if (packet->isToHost) {
        if (!ReserveOrgelMusicState(static_cast<stage::Name>(packet->stage), packet->x, packet->z, packet->id, packet->state)) {
            return;
        }
        ApplyFtrMusicState(static_cast<stage::Name>(packet->stage), packet->x, packet->z, packet->layer, packet->isOn,
                           packet->state, packet->startTime);
        FtrMusicStatePacket forward = *packet;
        forward.isToHost = false;
        netgame::EnqueuePacket(netgame::PACKET_FTR_MUSIC_STATE, netgame::PLAYER_NO_TARGET_ALL, &forward,
                               sizeof(forward));
    } else {
        ApplyFtrMusicState(static_cast<stage::Name>(packet->stage), packet->x, packet->z, packet->layer, packet->isOn,
                           packet->state, packet->startTime);
    }
}

// 0x004E70C4 (name is ours)
void ReceiveRoomMusic(const RoomMusicPacket* packet)
{
    const stage::Name stage = static_cast<stage::Name>(packet->stage);
    const u8 song = packet->song;
    const u8 nextSong = packet->nextSong;
    if (song >= AcFtrAudio::SONG_NUM || nextSong >= AcFtrAudio::SONG_NUM) {
        return;
    }
    if (!SetRoomSongs(stage, song, nextSong)) {
        return;
    }
    if (netgame::IsHost()) {
        RoomMusicPacket forward = *packet;
        netgame::EnqueuePacket(netgame::PACKET_ROOM_MUSIC, netgame::PLAYER_NO_TARGET_ALL, &forward, sizeof(forward));
    }
}

// 0x004E71D0 (name is ours)
void ReceiveRoomMusicTime(const RoomMusicTimePacket* packet)
{
    netgame::RoomMusic* music = GetRoomMusicBody(static_cast<stage::Name>(packet->stage));
    if (music == NULL) {
        return;
    }
    music->startTime = packet->startTime;
    if (netgame::IsHost()) {
        RoomMusicTimePacket forward = *packet;
        netgame::EnqueuePacket(netgame::PACKET_ROOM_MUSIC_TIME, netgame::PLAYER_NO_TARGET_ALL, &forward,
                               sizeof(forward));
    }
}

// 0x004E7224 (name is ours)
void ReceiveFtrPlace(stage::Name stage, const FtrPlacePacket* packet)
{
    const SvFgName item(packet->item);
    PlaceFtrItem(stage, packet->x, packet->z, packet->layer, packet->isOn, &item, false);
}

// 0x004E7288 (name is ours)
void ReceiveFtrRemove(stage::Name stage, const FtrRemovePacket* packet)
{
    SvFgName item;
    item.SetWord(packet->item);
    RemoveFtrItem(stage, packet->x, packet->z, packet->layer, packet->isOn, &item, packet->alsoLayer1, false);
}

namespace {

// the field of stage (indoors): the field of the room of the current stage, or of another one (NULL: none)
DECOMP_ALWAYS_INLINE Field* GetIndoorField(stage::Name stage, stage::Name current)
{
    if (stage::IsKind(stage::KIND_INDOOR, current) && stage == current) {
        return FdInfo::GetCurrentField();
    }
    return stage::GetField(GetFieldName(stage));
}

} // namespace

// 0x004E72F8 (name is ours)
void ReceiveItemOnFtr(stage::Name stage, const ItemOnFtrPacket* packet)
{
    SvFgName item;
    item.SetWord(packet->item);
    const s32 x = packet->x;
    const s32 z = packet->z;
    const stage::Name current = stage::GetCurrent();
    if (!stage::IsKind(stage::KIND_INDOOR, stage)) {
        return;
    }
    Field* field = GetIndoorField(stage, current);
    if (field == NULL) {
        return;
    }
    if (field->PlaceItem(item, x, z, 1)) {
        fgobj::RefreshUnit(x, z, true);
    }
}

// 0x004E73C8 (name is ours)
bool CreateTailorDesignFtr(const SvFgName* item, s32 x, s32 z)
{
    if (stage::GetCurrent() != stage::NAME_TAILOR) {
        return false;
    }
    if (item->GetKind() != item::KIND_MY_DESIGN_OBJECT) {
        return false;
    }
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    const SvFgName* fg = field->GetFg(x, z, 0);
    if (fg == NULL || !fg->IsEmpty()) {
        return false;
    }
    BsFtrMgr::CreateFtrArg arg(*item, x, z, 0, 0, BsFtrMgr::CreateFtrArg::PLACE_TYPE_DEFAULT);
    AcFtr* ftr = static_cast<AcFtr*>(BsFtrMgr::CreateFtrActor(arg));
    if (ftr != NULL) {
        nn::math::VEC3 position;
        FdInfo::ToCenterWorld(&position, x, z);
        SoundMgr::SPlaySharedSound(SE_OBJ_FUR_CMN_APPEAR, &position, ftr, true);
        SeadParticle::Start(PARTICLE_CG_FNI_OPEN, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
    }
    return true;
}

// 0x004E74D4 (name is ours)
bool StopFtrAt(s32 x, s32 z)
{
    AcFtr* ftr = g_UnitMap.GetActor(x, z, 0);
    if (ftr == NULL) {
        return false;
    }
    ftr->SetState(AcFtr::STATE_STOP);
    return true;
}

// 0x004E750C (name is ours)
bool IsOddHutOfFossilTour(stage::Name stage)
{
    if (!IsTourStage()) {
        return false;
    }
    TourData* tour = TourData::s_pInstance;
    if (tour == NULL || !stage::IsOddIslandHut(stage)) {
        return false;
    }
    return GetTourType(tour->m_Tour) == isfactory::TOUR_TYPE_FOSSIL_DIG;
}

// 0x004E7560 (name is ours)
bool SetOrgelSpot(stage::Name stage, bool, OrgelData data, s32 x, s32 z, bool isSend)
{
    OrgelSpot* spot = GetOrgelSpot(stage);
    if (spot == NULL) {
        return false;
    }
    spot->data = data;
    spot->x = x;
    spot->z = z;
    if (isSend) {
        OrgelSpotPacket packet;
        packet.data = data;
        packet.stage = stage;
        packet.x = x;
        packet.z = z;
        netgame::EnqueuePacket(netgame::PACKET_ORGEL_SPOT, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
    }
    return true;
}

// 0x004E75FC (name is ours)
void RemoveFtrItem(stage::Name stage, s32 x, s32 z, u8 layer, bool isOn, const SvFgName* item, bool alsoLayer1,
                   bool isSend)
{
    if (!stage::IsKind(stage::KIND_INDOOR, stage)) {
        return;
    }
    const SvFgName removed(*item);
    Field* field;
    if (stage::GetCurrent() == stage) {
        field = FdInfo::GetCurrentField();
    } else {
        field = stage::GetField(GetFieldName(stage));
    }
    if (field == NULL) {
        return;
    }
    FtrUnits units(&removed, 4);
    for (u32 i = 0; i < units.GetNum(); i++) {
        const s32 unitX = units.GetOffset(i)[0] + x;
        const s32 unitZ = units.GetOffset(i)[1] + z;
        if (!field->PlaceItem(SvFgName::s_Empty, unitX, unitZ, layer)) {
            return;
        }
        Func319770(unitX, unitZ, layer, isOn, stage);
        if (alsoLayer1 && layer == 0) {
            if (!field->PlaceItem(SvFgName::s_Empty, unitX, unitZ, 1)) {
                return;
            }
            Func319770(unitX, unitZ, 1, isOn, stage);
            fgobj::RefreshUnit(unitX, unitZ, true);
        }
    }
    if (isSend && netgame::IsMultiPlayer()) {
        FtrRemovePacket packet;
        packet.item = removed.GetWord();
        packet.x = x;
        packet.z = z;
        packet.layer = layer;
        packet.isOn = isOn;
        packet.alsoLayer1 = alsoLayer1;
        netgame::EnqueuePacket(netgame::PACKET_FTR_REMOVE, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
    }
}

// 0x004E7890 (name is ours)
bool CanArrange2()
{
    if (g_State.isArrangeDisabled) {
        return false;
    }
    return stage::IsInPrivateRoom();
}

// 0x004E78BC (name is ours)
void PlaceItemOnFtr(stage::Name stage, const SvFgName* item, s32 x, s32 z, bool isSend)
{
    const stage::Name current = stage::GetCurrent();
    if (!stage::IsKind(stage::KIND_INDOOR, stage)) {
        return;
    }
    Field* field = GetIndoorField(stage, current);
    if (field == NULL) {
        return;
    }
    if (!field->PlaceItem(*item, x, z, 1)) {
        return;
    }
    fgobj::RefreshUnit(x, z, true);
    if (isSend && netgame::IsMultiPlayer()) {
        ItemOnFtrPacket packet;
        packet.item = item->GetWord();
        packet.x = x;
        packet.z = z;
        netgame::EnqueuePacket(netgame::PACKET_ITEM_ON_FTR, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
    }
}

// 0x004E79CC (name is ours)
bool IsEvenHutOfFossilTour(stage::Name stage)
{
    if (!IsTourStage()) {
        return false;
    }
    TourData* tour = TourData::s_pInstance;
    if (tour == NULL || !stage::IsEvenIslandHut(stage)) {
        return false;
    }
    return GetTourType(tour->m_Tour) == isfactory::TOUR_TYPE_FOSSIL_DIG;
}

// 0x004E7A20 (name is ours)
void UpdateSleepBed(const AcPlayer* player)
{
    // (a nop that falls into UpdateSleepBedAt)
    UpdateSleepBedAt(&static_cast<const nn::math::VEC3&>(player->m_Position),
                     player->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_IS_CONTROLLED));
}

// 0x004E7A34 (name is ours)
void UpdateSleepBedAt(const nn::math::VEC3* position, bool isIgnoreMaster)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    AcFtr* ftr = g_UnitMap.GetActor(x, z, 0);
    if (ftr == NULL || ftr->GetFtrKind() != AcFtr::FTR_KIND_BED_36) {
        return;
    }
    ftr->SetAudioIgnoreMaster(isIgnoreMaster);
    static_cast<AcFtrBed*>(ftr)->KeepAnim();
    ftr->SetAudioNextIsOn();
}

// 0x004E7AAC (name is ours)
void SetClubHaniwaLightsOn(bool isOn, bool keepPrevious)
{
    if (stage::GetCurrent() == stage::NAME_CLUB444_DJKK) {
        SetFtrLightsOn(isOn, AcFtr::IsFtrHaniwa, keepPrevious);
    }
}

// 0x004E7B60 (name is ours)
void SetupStageFtr()
{
    const stage::Name stage = stage::GetCurrent();
    if (stage::IsKind(stage::KIND_POLICE, stage)) {
        return;
    }
    for (u32 i = 0; i < FtrActors::NUM; i++) {
        g_FtrActors.actors[i] = NULL;
    }
    for (s32 z = 0; z < UnitMap::FLOOR_SIZE_Z; z++) {
        for (s32 x = 0; x < UnitMap::FLOOR_SIZE_X; x++) {
            g_UnitMap.floor[z][x] = -1;
            if (x < UnitMap::TOP_SIZE && z < UnitMap::TOP_SIZE) {
                g_UnitMap.top[z][x] = -1;
            }
        }
    }
    g_Touch.Clear();
    if (stage::IsKind(stage::KIND_OUTDOOR, stage)) {
        // the invisible seats of the campsite
        Field* field = FdInfo::GetCurrentField();
        if (field == NULL) {
            return;
        }
        switch (stage::GetCurrent()) {
        case stage::NAME_AUTO_CAMP_L: {
            const SvFgName chair(static_cast<SvFgName::ID>(SvFgName::NAME_RV_UNK_CHAIR_INVISIBLE));
            field->PlaceItem(chair, 6, 5, 0);
            const SvFgName stump(static_cast<SvFgName::ID>(SvFgName::NAME_CAMPSITE_TREE_STUMP_INVISIBLE));
            field->PlaceItem(stump, 8, 14, 0);
            SvFgName log0(static_cast<SvFgName::ID>(SvFgName::NAME_CAMPSITE_LOG_SEAT_INVISIBLE));
            log0.SetFtrOrientation(3);
            SvFgName log1(static_cast<SvFgName::ID>(SvFgName::NAME_CAMPSITE_LOG_SEAT_INVISIBLE));
            log1.SetFtrOrientation(0);
            field->PlaceItem(log0, 11, 11, 0);
            field->PlaceItem(log1, 8, 9, 0);
            break;
        }
        case stage::NAME_AUTO_CAMP_R: {
            const SvFgName chair(static_cast<SvFgName::ID>(SvFgName::NAME_RV_UNK_CHAIR_INVISIBLE));
            field->PlaceItem(chair, 7, 5, 0);
            const SvFgName stump(static_cast<SvFgName::ID>(SvFgName::NAME_CAMPSITE_TREE_STUMP_INVISIBLE));
            field->PlaceItem(stump, 7, 14, 0);
            SvFgName log0(static_cast<SvFgName::ID>(SvFgName::NAME_CAMPSITE_LOG_SEAT_INVISIBLE));
            log0.SetFtrOrientation(1);
            SvFgName log1(static_cast<SvFgName::ID>(SvFgName::NAME_CAMPSITE_LOG_SEAT_INVISIBLE));
            log1.SetFtrOrientation(0);
            field->PlaceItem(log0, 4, 12, 0);
            field->PlaceItem(log1, 6, 9, 0);
            break;
        }
        default:
            break;
        }
        return;
    }
    PlaceStageFtr();
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return;
    }
    const s32 width = field->GetBlockWidth();
    const s32 height = field->GetBlockHeight();
    // the furniture actors of the items of the field
    for (u32 layer = 0; layer < MAX_LAYER_NUM; layer++) {
        for (s32 blockZ = 0; blockZ < height; blockZ++) {
            for (s32 blockX = 0; blockX < width; blockX++) {
                for (s32 unitZ = 0; unitZ < static_cast<s32>(UNIT_BASE_NUM); unitZ++) {
                    for (s32 unitX = 0; unitX < static_cast<s32>(UNIT_BASE_NUM); unitX++) {
                        const SvFgName* item = field->GetFg(blockX, blockZ, unitX, unitZ, layer);
                        if (item == NULL || !item->Func30B658()) {
                            continue;
                        }
                        s32 x;
                        s32 z;
                        FdInfo::ToUnit(x, z, blockX, blockZ, unitX, unitZ);
                        PlaceFtrItem(stage, x, z, layer, Func583604(x, z, layer, stage), item, false);
                    }
                }
            }
        }
    }
    if (!stage::IsKind(stage::KIND_NPC_HOUSE, stage::GetCurrent())) {
        return;
    }
    // in an NPC house the items of Func303BD4 next to an item of Func303C2C are removed
    for (s32 blockZ = 0; blockZ < height; blockZ++) {
        for (s32 blockX = 0; blockX < width; blockX++) {
            for (s32 unitZ = 0; unitZ < static_cast<s32>(UNIT_BASE_NUM); unitZ++) {
                for (s32 unitX = 0; unitX < static_cast<s32>(UNIT_BASE_NUM); unitX++) {
                    const SvFgName* item = field->GetFg(blockX, blockZ, unitX, unitZ, 0);
                    if (item == NULL || item->IsEmpty() || !item->Func303BD4()) {
                        continue;
                    }
                    s32 x;
                    s32 z;
                    FdInfo::ToUnit(x, z, blockX, blockZ, unitX, unitZ);
                    if (!IsNextToFg303C2C(x, z)) {
                        if (item->Func3054B8() != AcFtr::SHAPE_2X1) {
                            continue;
                        }
                        const FtrUnits units(item, 4);
                        const s32* offset = units.GetOffset(1);
                        if (!IsNextToFg303C2C(offset[0] + x, offset[1] + z)) {
                            continue;
                        }
                    }
                    const SvFgName removed(*item);
                    Field* current = FdInfo::GetCurrentField();
                    current->PlaceItem(SvFgName::s_Empty, blockX, blockZ, unitX, unitZ, 0);
                    if (removed.Func3054B8() == AcFtr::SHAPE_2X1) {
                        const FtrUnits units(&removed, 4);
                        const s32* offset = units.GetOffset(1);
                        current->PlaceItem(SvFgName::s_Empty, offset[0] + x, offset[1] + z, 0);
                    }
                }
            }
        }
    }
}

// 0x004E81AC (name is ours)
void UpdateSitChair(const AcPlayer* player)
{
    // (a nop that falls into UpdateSitChairAt)
    UpdateSitChairAt(&static_cast<const nn::math::VEC3&>(player->m_Position),
                     player->m_ActionFlags.Test(AcPlayer::ACTION_FLAG_IS_CONTROLLED));
}

// 0x004E81C0 (name is ours)
void UpdateSitChairAt(const nn::math::VEC3* position, bool isIgnoreMaster)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    AcFtr* ftr = g_UnitMap.GetActor(x, z, 0);
    if (ftr == NULL || !ftr->IsChair17Or18()) {
        return;
    }
    ftr->SetAudioIgnoreMaster(isIgnoreMaster);
    static_cast<AcFtrChair*>(ftr)->KeepAnim();
    ftr->SetAudioNextIsOn();
}

// 0x004E8238 (name is ours)
bool SellFtrAt(s32 x, s32 z, u8 layer)
{
    return SellFtrImpl(g_UnitMap.GetIndex(x, z, layer), 0, false);
}

// 0x004E82DC (name is ours)
bool IsNextToWallItem(s32 x, s32 z)
{
    for (u32 i = 0; i < 4; i++) {
        AcFtr* ftr = g_UnitMap.FindActor(g_PlaceNeighbours[i][0] + x, g_PlaceNeighbours[i][1] + z, 0);
        if (ftr != NULL && ftr->IsWallItem() && !ftr->IsRoomParamFlag2()) {
            return true;
        }
    }
    return false;
}

// 0x004E83B8 (name is ours)
void ReceiveSeatRelease(u32 sender, const void* data, u32 size, u32 target, u32 stage)
{
    (void)data;
    (void)size;
    (void)target;
    (void)stage;
    // (a nop that falls into ClearSeatRequest)
    ClearSeatRequest(sender, true);
}

// 0x004E83C0 (name is ours)
void ClearSeatRequest(u32 player, bool unused)
{
    (void)unused;
    if (player < SeatRequests::NUM) {
        g_SeatRequests.entries[player].isActive = false;
    }
}

// 0x004E83DC (name is ours)
bool SetRoomMusicTime(stage::Name stage, u64 startTime)
{
    if (!stage::IsKind(stage::KIND_PLAYER_HOUSE, stage) && !stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage)) {
        return false;
    }
    if (!netgame::IsMultiPlayer() || (netgame::IsMultiPlayer() && netgame::IsHost())) {
        netgame::RoomMusic* music = GetRoomMusicBody(stage);
        if (music != NULL) {
            music->startTime = startTime;
            if (!netgame::IsMultiPlayer()) {
                return true;
            }
        }
        if (!netgame::IsMultiPlayer()) {
            return false;
        }
    }
    RoomMusicTimePacket packet;
    packet.startTime = startTime;
    packet.stage = stage;
    netgame::EnqueuePacket(netgame::PACKET_ROOM_MUSIC_TIME,
                           netgame::IsHost() ? netgame::PLAYER_NO_TARGET_ALL : netgame::PLAYER_NO_HOST, &packet,
                           sizeof(packet));
    return true;
}

// 0x004E84C0 (name is ours)
bool SetFtrMusicState(AcFtr* ftr, u32 state, u64 startTime, bool isSend)
{
    if (ftr != NULL && ftr->m_HeightMode != AcFtr::HEIGHT_MODE_NONE &&
        ftr->m_HeightMode != AcFtr::HEIGHT_MODE_UNKNOWN_2) {
        ftr->SetMusicState(state, startTime);
        return true;
    }
    if (ftr == NULL || !stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        return false;
    }
    s32 x;
    s32 z;
    const math::Angle16 angle = {0};
    if (!ftr->GetPlacedUnit(&x, &z, NULL, &angle)) {
        return false;
    }
    return SetFtrMusicStateAt(x, z, ftr->GetLayer(), state, state, startTime, startTime, isSend);
}

// 0x004E85B0 (name is ours)
void MoveRoomEdgeItems(u32 kind, u32 room, u32 player)
{
    if (kind != 3 && kind != 4) {
        return;
    }
    Field* field = stage::GetField(GetPlayerHouseFieldName(player, room));
    if (field == NULL) {
        return;
    }
    // the items of a row (z: from -> to, x: x0..x1), of a right column (x: from -> to, z: z0..z1) and of a left column
    // (x: from -> to, z: z1..z0)
    bool isRow = false;
    bool isRight = false;
    bool isLeft = false;
    s32 rowX0 = 0;
    s32 rowX1 = 0;
    s32 rowFrom = 0;
    s32 rowTo = 0;
    s32 rightZ0 = 0;
    s32 rightZ1 = 0;
    s32 rightFrom = 0;
    s32 rightTo = 0;
    s32 leftZ0 = 0;
    s32 leftZ1 = 0;
    s32 leftFrom = 0;
    s32 leftTo = 0;
    switch (room) {
    case 0:
    case 1:
    case 2:
    case 5:
        isRow = true;
        isRight = true;
        isLeft = true;
        if (kind == 3) {
            rowX0 = 6;
            rowX1 = 9;
            rowFrom = 8;
            rowTo = 6;
            rightZ0 = 9;
            rightZ1 = 12;
            rightFrom = 10;
            rightTo = 11;
            leftZ0 = 9;
            leftZ1 = 12;
            leftFrom = 5;
            leftTo = 4;
        } else if (kind == 4) {
            rowX0 = 5;
            rowX1 = 10;
            rowFrom = 6;
            rowTo = 4;
            rightZ0 = 7;
            rightZ1 = 12;
            rightFrom = 11;
            rightTo = 12;
            leftZ0 = 7;
            leftZ1 = 12;
            leftFrom = 4;
            leftTo = 3;
        }
        break;
    case 3:
        isRow = true;
        isRight = true;
        if (kind == 3) {
            rowX0 = 4;
            rowX1 = 7;
            rowFrom = 8;
            rowTo = 6;
            rightZ0 = 9;
            rightZ1 = 12;
            rightFrom = 8;
            rightTo = 10;
        } else if (kind == 4) {
            rowX0 = 4;
            rowX1 = 9;
            rowFrom = 6;
            rowTo = 4;
            rightZ0 = 7;
            rightZ1 = 12;
            rightFrom = 10;
            rightTo = 12;
        }
        break;
    case 4:
        isRow = true;
        isLeft = true;
        if (kind == 3) {
            rowX0 = 8;
            rowX1 = 11;
            rowFrom = 8;
            rowTo = 6;
            leftZ0 = 9;
            leftZ1 = 12;
            leftFrom = 7;
            leftTo = 5;
        } else if (kind == 4) {
            rowX0 = 6;
            rowX1 = 11;
            rowFrom = 6;
            rowTo = 4;
            leftZ0 = 7;
            leftZ1 = 12;
            leftFrom = 5;
            leftTo = 3;
        }
        break;
    default:
        break;
    }
    const stage::Name stage = GetPlayerHouseRoomStage(player, room);
    if (isRow) {
        for (s32 x = rowX0; x <= rowX1; x++) {
            MoveFgItem(field, field, stage, stage, x, rowFrom, x, rowTo, 1, 0, false);
        }
    }
    if (isRight) {
        for (s32 z = rightZ0; z <= rightZ1; z++) {
            MoveFgItem(field, field, stage, stage, rightFrom, z, rightTo, z, 0, 1, false);
        }
    }
    if (isLeft) {
        for (s32 z = leftZ1; z >= leftZ0; z--) {
            MoveFgItem(field, field, stage, stage, leftFrom, z, leftTo, z, 0, -1, false);
        }
    }
}

// 0x004E893C (name is ours)
bool AddWallClothesInitiative(const SvFgName* item)
{
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL) {
        return false;
    }
    const u8 kind = entry->kind;
    if (!(kind < item::KIND_END && (kind == item::KIND_TOPS_WALL || kind == item::KIND_ONE_PIECE_WALL))) {
        const u32 id = item->GetFgNameId();
        if (id - SvFgName::NAME_CUSTOM_DESIGN_T_SHIRT_WALL >
            static_cast<u32>(SvFgName::NAME_CUSTOM_DESIGN_LONG_SLEEVE_DRESS_WALL -
                             SvFgName::NAME_CUSTOM_DESIGN_T_SHIRT_WALL)) {
            return false;
        }
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        player->initiative.AddProgress(SvInitiative::FashionForward, 1);
        player->initiative.AddProgress(SvInitiative::FashionForward2, 1);
    }
    return true;
}

// 0x004E89CC (name is ours)
bool RequestFtrMusicState(AcFtr* ftr, u32 state, u64 startTime, u16 id, bool keepUnlocked, bool isSend)
{
    if (!stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        return false;
    }
    if (ftr->m_HeightMode != AcFtr::HEIGHT_MODE_NONE && ftr->m_HeightMode != AcFtr::HEIGHT_MODE_UNKNOWN_2) {
        ftr->SetMusicState(state, startTime);
        return true;
    }
    if (ftr == NULL) {
        return false;
    }
    s32 x;
    s32 z;
    const math::Angle16 angle = {0};
    if (!ftr->GetPlacedUnit(&x, &z, NULL, &angle)) {
        return false;
    }
    return RequestFtrMusicStateAt(x, z, ftr->GetLayer(), state, startTime, id, keepUnlocked, isSend);
}

namespace {

// the music state of the furniture actor at the unit is sent (only in a game with others and not for a preview;
// false: no actor): from a guest to the host (isToHost) or from the host to all
DECOMP_ALWAYS_INLINE bool SendFtrMusicState(s32 x, s32 z, u8 layer, u32 state, u64 startTime, u16 id, bool isToHost)
{
    AcFtr* ftr = g_UnitMap.GetActor(x, z, layer);
    if (ftr == NULL) {
        return false;
    }
    if (netgame::IsMultiPlayer() && !ftr->IsPreviewPlace()) {
        const bool isOn = ftr->IsMusicOnState(state);
        FtrMusicStatePacket packet;
        packet.startTime = startTime;
        packet.x = x;
        packet.z = z;
        packet.stage = stage::GetCurrent();
        packet.layer = layer;
        packet.isOn = isOn;
        packet.state = state;
        packet.isToHost = isToHost;
        packet.id = id;
        netgame::EnqueuePacket(netgame::PACKET_FTR_MUSIC_STATE,
                               isToHost ? netgame::PLAYER_NO_HOST : netgame::PLAYER_NO_TARGET_ALL, &packet,
                               sizeof(packet));
    }
    return true;
}

} // namespace

// 0x004E8AC4 (name is ours)
bool RequestFtrMusicStateAt(s32 x, s32 z, u8 layer, u32 state, u64 startTime, u16 id, bool keepUnlocked, bool isSend)
{
    if (!stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        return false;
    }
    AcFtr* ftr = g_UnitMap.GetActor(x, z, layer);
    if (ftr == NULL) {
        return false;
    }
    if (netgame::IsHost() || !netgame::IsMultiPlayer()) {
        if (!ReserveOrgelMusicState(stage::GetCurrent(), x, z, id, state)) {
            return false;
        }
        return SetFtrMusicStateAt(x, z, layer, state, state, startTime, startTime, isSend);
    }
    if (!isSend) {
        return false;
    }
    if (!SendFtrMusicState(x, z, layer, state, startTime, id, true)) {
        return false;
    }
    if (!keepUnlocked) {
        ftr->m_IsLocked = true;
    }
    return true;
}

// 0x004E8CC0 (name is ours)
bool UpdateRoomSongs(stage::Name stage, s32 song, s32 nextSong)
{
    if (!stage::IsKind(stage::KIND_PLAYER_HOUSE, stage) && !stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage)) {
        return false;
    }
    if (static_cast<u32>(song) >= AcFtrAudio::SONG_NUM || static_cast<u32>(nextSong) >= AcFtrAudio::SONG_NUM) {
        return false;
    }
    if (!netgame::IsMultiPlayer()) {
        return SetRoomSongs(stage, song, nextSong);
    }
    if (netgame::IsHost() || netgame::IsStageControl(stage)) {
        SetRoomSongs(stage, song, nextSong);
    }
    RoomMusicPacket packet;
    packet.stage = stage;
    packet.song = song;
    packet.nextSong = nextSong;
    netgame::EnqueuePacket(netgame::PACKET_ROOM_MUSIC,
                           netgame::IsHost() ? netgame::PLAYER_NO_TARGET_ALL : netgame::PLAYER_NO_HOST, &packet,
                           sizeof(packet));
    return true;
}

// 0x004E8EF0 (name is ours)
void RefreshPocketDesigns()
{
    SvGetPlayerSaveNo(); // (the result is not used)
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    for (u32 slot = 0; slot < SvPlayerInventory::SIZE; slot++) {
        const SvFgName item(*player->inventory.GetItem(slot));
        SvFgName refreshed(item);
        if (!item.Func3132A8()) {
            continue;
        }
        u8 isPlayer = 0;
        u32 owner = 1;
        u32 design = 10;
        item.Func76D2A4(&isPlayer, &owner, &design);
        if (isPlayer != 0 && design < 10) {
            SvFgName shirt(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_SHIRT));
            Func304E74(&shirt, design);
            refreshed.Func6BBF0C(shirt);
            Func2BFF98(&player->inventory, slot, &refreshed, 0, 1);
        } else {
            refreshed.Func6BBEA8(0);
        }
    }
}

// 0x004E902C (name is ours)
void SetOrgelMusicState(AcFtr* ftr, u32 state, u64 startTime)
{
    if (ftr == NULL || !ftr->IsRemakeOrgel()) {
        return;
    }
    // the id of the request: the player (2 bits) and the frame (14 bits)
    const u16 id = static_cast<u16>(((netgame::GetMyPlayerNo() << 30) >> 16) |
                                    ((static_cast<u32>(netgame::g_FrameCounter) << 18) >> 18));
    // (the states of AcFtrAudio::MusicState)
    if (state == AcFtrAudio::MUSIC_STATE_PLAY || state == AcFtrAudio::MUSIC_STATE_NEXT) {
        // the other music boxes of the stage are switched
        const u32 num = stage::GetMaxFurniture(stage::GetCurrent());
        for (u32 i = 0; i < num; i++) {
            AcFtr* other = g_FtrActors.At(i);
            if (other == NULL || !other->IsRemakeOrgel() || other == ftr) {
                continue;
            }
            if (other->IsOn()) {
                RequestFtrMusicState(other, AcFtrAudio::MUSIC_STATE_OFF, 0, id, true, true);
            } else {
                if (!Func1501B0(other, 5)) {
                    Func1501B0(other, 4);
                }
                RequestFtrMusicState(other, AcFtrAudio::MUSIC_STATE_ON, 0, id, true, true);
            }
        }
    }
    RequestFtrMusicState(ftr, state, startTime, id, true, true);
}

namespace {

// the songs (8 indices) become the playlist or the next playlist of the room music
DECOMP_ALWAYS_INLINE void CopyPlaylist(netgame::RoomMusic* music, const s32* songs, bool isPlaylist)
{
    s8 list[netgame::RoomMusic::PLAYLIST_NUM];
    for (u32 i = 0; i < netgame::RoomMusic::PLAYLIST_NUM; i++) {
        list[i] = songs[i];
    }
    std::memcpy(isPlaylist ? music->playlist : music->nextPlaylist, list, sizeof(list));
}

} // namespace

// 0x004E9188 (name is ours)
bool SetRoomPlaylist(const s32* songs, stage::Name stage, bool isPlaylist)
{
    if (!stage::IsKind(stage::KIND_PLAYER_HOUSE, stage) && !stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage)) {
        return false;
    }
    if (!netgame::IsMultiPlayer()) {
        netgame::RoomMusic* music = GetRoomMusicBody(stage);
        if (music == NULL) {
            return false;
        }
        CopyPlaylist(music, songs, isPlaylist);
        return true;
    }
    if (netgame::IsHost() || netgame::IsStageControl(stage)) {
        netgame::RoomMusic* music = GetRoomMusicBody(stage);
        if (music != NULL) {
            CopyPlaylist(music, songs, isPlaylist);
        }
    }
    RoomPlaylistPacket packet;
    for (u32 i = 0; i < netgame::RoomMusic::PLAYLIST_NUM; i++) {
        packet.songs[i] = songs[i];
    }
    packet.stage = stage;
    packet.isPlaylist = isPlaylist;
    netgame::EnqueuePacket(netgame::PACKET_ROOM_PLAYLIST,
                           netgame::IsHost() ? netgame::PLAYER_NO_TARGET_ALL : netgame::PLAYER_NO_HOST, &packet,
                           sizeof(packet));
    return true;
}

// 0x004E92FC (name is ours)
void ReceiveSeatDenied(u32 sender, const void* data, u32 size, u32 target, u32 stage)
{
    (void)sender;
    (void)data;
    (void)size;
    (void)target;
    (void)stage;
    // (a nop that falls into SetSeatAnswer)
    SetSeatAnswer(false);
}

// 0x004E9304 (name is ours)
void SetSeatAnswer(bool isAllowed)
{
    g_State.seatPermission = isAllowed ? SEAT_PERMISSION_ALLOWED : SEAT_PERMISSION_DENIED;
}

// 0x004E9320 (name is ours)
bool SetFtrMusicStateEx(AcFtr* ftr, u32 state, u32 sendState, u64 startTime, u64 sendTime, bool isSend)
{
    if (ftr == NULL || !stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        return false;
    }
    s32 x;
    s32 z;
    const math::Angle16 angle = {0};
    if (!ftr->GetPlacedUnit(&x, &z, NULL, &angle)) {
        return false;
    }
    return SetFtrMusicStateAt(x, z, ftr->GetLayer(), state, sendState, startTime, sendTime, isSend);
}

// 0x004E93E4 (name is ours)
bool SetFtrMusicStateAt(s32 x, s32 z, u8 layer, u32 state, u32 sendState, u64 startTime, u64 sendTime, bool isSend)
{
    if (!stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        return false;
    }
    AcFtr* ftr = g_UnitMap.GetActor(x, z, layer);
    if (ftr == NULL) {
        return false;
    }
    ftr->SetMusicState(state, startTime);
    if (isSend && !SendFtrMusicState(x, z, layer, sendState, sendTime, 0, false)) {
        return false;
    }
    return true;
}

namespace {

// the index of a song item for a packet (-1: no song)
DECOMP_ALWAYS_INLINE u32 GetSongIndexOf(const SvFgName* song)
{
    return song->GetKind() == item::KIND_MUSIC ? item::GetIndex(*song) : -1;
}

// the start of the room music is sent (only in a game with others): from the host to all or from a guest to the host
// (isToHost)
DECOMP_ALWAYS_INLINE void SendRoomMusicStart(stage::Name stage, s32 x, s32 z, u8 layer, u32 state, u64 startTime,
                                             const SvFgName* song, const SvFgName* nextSong, netgame::PlayerNo target,
                                             bool isToHost)
{
    if (!netgame::IsMultiPlayer()) {
        return;
    }
    RoomMusicStartPacket packet;
    packet.startTime = startTime;
    packet.song = GetSongIndexOf(song);
    packet.nextSong = GetSongIndexOf(nextSong);
    packet.stage = stage;
    packet.x = x;
    packet.z = z;
    packet.layer = layer;
    packet.state = state;
    packet.isToHost = isToHost;
    netgame::EnqueuePacket(netgame::PACKET_ROOM_MUSIC_START, target, &packet, sizeof(packet));
}

} // namespace

// 0x004E955C (name is ours)
bool StartRoomMusic(AcFtr* ftr, u32 state, u64 startTime, const SvFgName* song, const SvFgName* nextSong, bool isSend)
{
    const stage::Name stage = stage::GetCurrent();
    if (!stage::IsKind(stage::KIND_PLAYER_HOUSE, stage) && !stage::IsKind(stage::KIND_NPC_HOUSE, stage) &&
        !stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage) && !stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage)) {
        return false;
    }
    // (the original tests this twice, with a removed call between)
    if (!nextSong->IsEmpty() && stage::IsKind(stage::KIND_NPC_HOUSE, stage)) {
        return false;
    }
    s32 x = 0;
    s32 z = 0;
    bool isPlaced = false;
    if (ftr != NULL) {
        const math::Angle16 angle = {0};
        isPlaced = ftr->GetPlacedUnit(&x, &z, NULL, &angle);
    }
    if (netgame::IsMultiPlayer()) {
        if (netgame::IsHost() & isSend & isPlaced) {
            SendRoomMusicStart(stage, x, z, ftr->GetLayer(), state, startTime, song, nextSong,
                               netgame::PLAYER_NO_TARGET_ALL, false);
            const bool isSet = SetRoomMusicSongs(stage, startTime, song, nextSong);
            return RequestFtrMusicState(ftr, state, 0, 0, false, true) & isSet;
        }
    } else if (SetRoomMusicSongs(stage, startTime, song, nextSong)) {
        return RequestFtrMusicState(ftr, state, 0, 0, false, true);
    }
    if (!(isSend & isPlaced)) {
        return false;
    }
    SendRoomMusicStart(stage, x, z, ftr->GetLayer(), state, startTime, song, nextSong, netgame::PLAYER_NO_HOST, true);
    return RequestFtrMusicState(ftr, state, 0, 0, false, true);
}

// 0x004E9900 (name is ours)
void SwitchOnFtrAt(stage::Name stage, const nn::math::VEC3* position, u8 layer, bool isHaniwa, u32 unknown)
{
    s32 x = 0;
    s32 z = 0;
    FdInfo::ToUnit(x, z, *position);
    if (netgame::IsMultiPlayer() && !netgame::IsStageControl(stage) && unknown != 0) {
        FtrSwitchOnPacket packet;
        packet.stage = stage;
        packet.x = x;
        packet.z = z;
        packet.layer = layer;
        packet.isHaniwa = isHaniwa;
        netgame::EnqueuePacket(netgame::PACKET_FTR_SWITCH_ON, netgame::PLAYER_NO_TARGET_STAGE_OWNER, &packet,
                               sizeof(packet));
        return;
    }
    if (isHaniwa) {
        SwitchFtrHaniwa(stage, x, z, layer, unknown);
    } else {
        SwitchFtrTheremin(stage, x, z, layer, unknown);
    }
}

// 0x004E99F8 (name is ours)
void FtrRef::Set(const AcFtr* ftr)
{
    index = ftr != NULL ? ftr->m_FtrIndex : -1;
}

// 0x004E9A0C (name is ours)
AcFtr* FtrRef::Get()
{
    AcFtr* ftr = index < 0 ? NULL : g_FtrActors.At(index);
    if (ftr == NULL) {
        index = -1;
    }
    return ftr;
}

// 0x004E9A60 (name is ours)
bool IsUnitBlocked(s32 x, s32 z, bool isWallItemBlocking)
{
    const SvFgName item(*GetFgAt(x, z, 0, FdInfo::GetCurrentField(), false));
    if (!isWallItemBlocking && item.Func303BD4()) {
        return false;
    }
    return !IsItemRoomParamFlag2(&item);
}

// 0x004E9AEC (name is ours)
s32 FtrActors::Add(AcFtr* ftr)
{
    u32 num = stage::GetMaxFurniture(stage::GetCurrent());
    for (u32 i = 0; i < num; i++) {
        if (actors[i] == ftr) {
            return i;
        }
    }
    for (u32 i = 0; i < num; i++) {
        if (actors[i] == NULL) {
            actors[i] = ftr;
            return i;
        }
    }
    return -1;
}

// 0x004E9BA4 (name is ours)
bool FtrActors::Remove(AcFtr* ftr)
{
    u32 num = stage::GetMaxFurniture(stage::GetCurrent());
    for (u32 i = 0; i < num; i++) {
        if (actors[i] == ftr) {
            actors[i] = NULL;
            return true;
        }
    }
    return false;
}

// 0x004E9BF4 (name is ours)
AcFtr* GetFtrActorOf(const s32* indices, u32 slot)
{
    // (falls into FtrActors::Get)
    return GetFtrActors()->Get(indices[slot & 3]);
}

// 0x004E9C14 (name is ours)
AcFtr* FtrActors::Get(s32 index)
{
    return At(index);
}

// 0x004E9C3C (name is ours)
FtrUnits::FtrUnits(const SvFgName* item, u32 rotation)
{
    shape = item->Func3054B8();
    if (rotation >= 4) {
        rotation = Func76A388(item);
    }
    this->rotation = rotation;
}

// 0x004E9C78 (name is ours)
void ClearFlags()
{
    g_State.isFtrDisabled = false;
    g_State.isArrangeDisabled = false;
    g_State.isSitDisabled = false;
}

// 0x004E9C94 (name is ours)
bool UnitMap::ToIndices(s32* row, s32* column, s32 x, s32 z, u8 layer)
{
    if (row == NULL || column == NULL) {
        return false;
    }
    if (layer == 0) {
        *row = FLOOR_SIZE_Z;
        *column = FLOOR_SIZE_X;
    } else {
        *row = TOP_SIZE;
        *column = TOP_SIZE;
    }
    stage::Name stage = stage::GetCurrent();
    if ((stage::IsKind(stage::KIND_INDOOR, stage) && x < TOP_SIZE && z < TOP_SIZE) ||
        stage::IsKind(stage::KIND_DOWNTOWN, stage) || stage::IsKind(stage::KIND_AUTO_CAMP, stage)) {
        *row = z;
        *column = x;
    } else if (stage::IsKind(stage::KIND_VILLAGE, stage) && IsInVillageField(x, z)) {
        *row = z - 16;
        *column = x - 16;
    }
    if (layer == 0) {
        return static_cast<u32>(*row) < FLOOR_SIZE_Z && static_cast<u32>(*column) < FLOOR_SIZE_X;
    }
    if (layer == 1) {
        return static_cast<u32>(*row) < TOP_SIZE && static_cast<u32>(*column) < TOP_SIZE;
    }
    return false;
}

// 0x006B1FA4 (name is ours; it lies apart from the block, but ARMCC addresses its statics over g_State)
bool SeatRequests::IsFarFromOthers(u32 self, u8 stage, const nn::math::VEC3* position)
{
    const u32 num = netgame::IsMultiPlayer() && netgame::IsMultiplePlayer() ? NUM : 1;
    if (self >= num) {
        return false;
    }
    for (u32 i = 0; i < num; i++) {
        const SeatRequest& request = entries[i];
        if (i == self || !request.isActive || request.stage != stage) {
            continue;
        }
        // 0x009539F4 (guard 0x009539F0)
        static const f32 s_SeatRadius = FdInfo::UNIT_WORLD_SIZE_XF * 0.75f;
        // 0x009539F8 (guard 0x009539EC)
        static const f32 s_SeatRadiusSq = s_SeatRadius * s_SeatRadius;
        const f32 dx = position->x - request.position.x;
        const f32 dz = position->z - request.position.z;
        if (dx * dx + dz * dz < s_SeatRadiusSq) {
            return false;
        }
    }
    return true;
}

namespace {

// the furniture actor ftr takes the unit x, z on layer (index) or leaves it (-1) (false: no field, a layer the stage has
// not, outside the field, an unknown actor or outside the map)
DECOMP_ALWAYS_INLINE bool SetUnitIndex(UnitMap* map, AcFtr* ftr, s32 x, s32 z, u8 layer, bool isTaken)
{
    Field* field = FdInfo::GetCurrentField();
    const u8 lightingType = stage::GetLightingType(stage::GetCurrent());
    if (field == NULL || lightingType >= 2 || lightingType < layer) {
        return false;
    }
    if (!field->IsInside(x, z)) {
        return false;
    }
    const s32 index = g_FtrActors.GetIndexInline(ftr);
    if (index == -1) {
        return false;
    }
    s32 row = 0;
    s32 column = 0;
    if (!UnitMap::ToIndices(&row, &column, x, z, layer)) {
        return false;
    }
    const s8 value = isTaken ? static_cast<s8>(index) : -1;
    if (layer == 1) {
        map->top[row][column] = value;
    } else {
        map->floor[row][column] = value;
    }
    return true;
}

// the height at the unit x, z: of the furniture actor on the floor there (its position for one of
// AcFtr::IsRoomParamFlag2, else its top), else of the unit
DECOMP_ALWAYS_INLINE f32 GetTopHeightAtImpl(s32 x, s32 z)
{
    AcFtr* ftr = g_UnitMap.GetActor(x, z, 0);
    if (ftr == NULL) {
        return FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT);
    }
    if (ftr->IsRoomParamFlag2()) {
        return ftr->m_Position.y;
    }
    return ftr->GetTopHeight();
}

} // namespace

// 0x004E9DC0 (name is ours)
bool UnitMap::Take(AcFtr* ftr, s32 x, s32 z, u8 layer)
{
    return SetUnitIndex(this, ftr, x, z, layer, true);
}

// 0x004E9F1C (name is ours)
bool UnitMap::Leave(AcFtr* ftr, s32 x, s32 z, u8 layer)
{
    return SetUnitIndex(this, ftr, x, z, layer, false);
}

// 0x004EA078 (name is ours)
AcFtr* UnitMap::GetActorAt(const nn::math::VEC3* position, u8 layer)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    return GetActor(x, z, layer);
}

// 0x004EA0B0 (name is ours)
AcFtr* UnitMap::GetActor(s32 x, s32 z, u8 layer)
{
    return FindActor(x, z, layer);
}

// 0x004EA100 (name is ours)
bool PutSoldOutSign(s32 x, s32 z, u32 sign, bool isIgnoreMaster)
{
    const s32 index = g_UnitMap.GetIndex(x, z, 0);
    AcFtr* ftr = g_FtrActors.At(index);
    if (ftr != NULL && (ftr->m_Flags & AcFtr::FLAG_INITIALIZED)) {
        // the furniture actor plays the animation of the sale
        return SellFtrImpl(index, sign, isIgnoreMaster);
    }
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    s32 originX;
    s32 originZ;
    GetFtrOriginUnit(&originX, &originZ, x, z, 0, field);
    const SvFgName* item = field->GetFg(originX, originZ, 0);
    if (item == NULL) {
        return false;
    }
    const FtrUnits units(item, 4);
    bool result = true;
    for (u32 i = 0; i < units.GetNum(); i++) {
        const s32* offset = units.GetOffset(i);
        const s32 unitX = offset[0] + originX;
        s32 unitZ = offset[1] + originZ;
        if (i != 0) {
            // the other units of the item become empty
            result &= field->PlaceItem(SvFgName::s_Empty, unitX, unitZ, 0);
            continue;
        }
        SvFgName soldOut(static_cast<SvFgName::ID>(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN));
        switch (sign) {
        case SOLD_OUT_SIGN_NOOKLINGS_WALL:
            soldOut.SetName(SvFgName::NAME_NOOKLINGS_SOLD_OUT_SIGN_WALL);
            break;
        case SOLD_OUT_SIGN_GRACIE:
            soldOut.SetName(SvFgName::NAME_GRACIE_SOLD_OUT_SIGN);
            break;
        case SOLD_OUT_SIGN_GRACIE_WALL:
            soldOut.SetName(SvFgName::NAME_GRACIE_SOLD_OUT_SIGN_WALL);
            break;
        case SOLD_OUT_SIGN_RETAIL:
            soldOut.SetName(SvFgName::NAME_RETAIL_SOLD_OUT_SIGN);
            if (Func76D5CC(item)) {
                unitZ++;
            }
            break;
        }
        result &= field->PlaceItem(soldOut, unitX, unitZ, 0);
        fgobj::RefreshUnit(unitX, unitZ, true);
    }
    return result;
}

// 0x004EA450 (name is ours)
void ResetFtrSystem()
{
    g_State.seatPermission = SEAT_PERMISSION_WAIT;
    for (u32 i = 0; i < SeatRequests::NUM; i++) {
        SeatRequest& request = g_SeatRequests.entries[i];
        request.isActive = false;
        request.stage = stage::NAME_NONE;
        request.position.x = 0.0f;
        request.position.y = 0.0f;
        request.position.z = 0.0f;
    }
    for (u32 i = 0; i < FtrActors::NUM; i++) {
        g_FtrActors.actors[i] = NULL;
    }
    for (s32 z = 0; z < UnitMap::FLOOR_SIZE_Z; z++) {
        for (s32 x = 0; x < UnitMap::FLOOR_SIZE_X; x++) {
            g_UnitMap.floor[z][x] = -1;
            if (x < UnitMap::TOP_SIZE && z < UnitMap::TOP_SIZE) {
                g_UnitMap.top[z][x] = -1;
            }
        }
    }
    ClearFlags();
    BsFtrMgr::s_pInstance = NULL;
    g_IsFtrAppearing = false;
    ClearOrderItems();
    BsFtrMgr::ClearTalkItems();
    BsFtrMgr::WorkPool* pool = BsFtrMgr::GetWorkPool();
    pool->m_BlockSize = 0;
    pool->m_Num = 0;
    pool->m_pBuffer = NULL;
    for (u32 i = 0; i < sizeof(pool->m_Bits); i++) {
        pool->m_Bits[i] = 0;
    }
    AcFtrAudio::ClearRequestedMusic();
    netgame::Func582F4C();
}

// 0x004EA5FC (name is ours)
f32 GetTopHeightAt(const nn::math::VEC3* position)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    return GetTopHeightAtImpl(x, z);
}

// 0x004EA670 (name is ours)
f32 GetTopHeightAt(s32 x, s32 z)
{
    return GetTopHeightAtImpl(x, z);
}

// 0x004EA6D0 (name is ours)
FtrActors* GetFtrActors()
{
    return &g_FtrActors;
}

} // namespace ftr

// 0x004EA588 (name is ours)
void netgame::RoomMusic::SetSong(u64 time, const SvFgName* song)
{
    startTime = time;
    this->song = ftr::GetSongIndexOf(song);
}

// 0x004EA5B8 (name is ours)
netgame::RoomMusic::RoomMusic()
{
    startTime = 0;
    nextSong = -1;
    song = -1;
    std::memset(playlist, -1, sizeof(playlist));
    std::memset(nextPlaylist, -1, sizeof(nextPlaylist));
}

// 0x00746548 (name is ours)
bool netgame::RoomMusic::IsPlaylistEmpty() const
{
    for (const s8* p = playlist; p < playlist + PLAYLIST_NUM; p++) {
        if (*p != -1) {
            return false;
        }
    }
    return true;
}

// 0x00746580 (name is ours)
bool netgame::RoomMusic::IsNextPlaylistEmpty() const
{
    for (const s8* p = nextPlaylist; p < nextPlaylist + PLAYLIST_NUM; p++) {
        if (*p != -1) {
            return false;
        }
    }
    return true;
}

// 0x007465B8 (name is ours)
s32 netgame::RoomMusic::FindSong(s32 song) const
{
    if (song == -1) {
        song = this->song;
    }
    for (u32 i = 0; i < PLAYLIST_NUM; i++) {
        if (playlist[i] == song) {
            return i;
        }
    }
    return -1;
}

// 0x00746600 (name is ours)
s32 netgame::RoomMusic::GetSong(u32 index, bool isPlaylist) const
{
    if (static_cast<u64>(index) >= PLAYLIST_NUM) {
        return -1;
    }
    return isPlaylist ? playlist[index] : nextPlaylist[index];
}

// 0x004E2D28 (name is ours)
void OrgelSpot::Clear()
{
    data.unknown0 = 0;
    data.unknown4 = 0;
    data.unknown8 = 0.0f;
    x = 0;
    z = 0;
}

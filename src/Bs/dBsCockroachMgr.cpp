#include "field/dFieldAttribute.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsCockroachMgr.h"
#include "ftr/dFtrApi.h"
#include "Player/dPlayerApi.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Bs/dBsCockroachMgrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsSvMgr.h"
#include "bg/bg_Extern.h"
#include "Camera/camera_Extern.h"
#include "demo/demo_Api.h"
#include "field/dFdInfo.h"
#include "netgame/dPacketId.h"
#include "netgame/dStateFunctions.h"
#include "netgame/netgame_Api.h"
#include "Other/dActor.h"
#include "Other/dHeapInit.h"
#include "Other/dProcMgr.h"
#include "script/dScriptExtern.h"
#include "sead/seadExpHeap.h"
#include "Sound/sound_Extern.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvProcExtern.h"
#include <string.h>

// 0x0094FE3C
u8 BsCockroachMgr::s_Unknown94FE3C;
// 0x0094FE40
BsCockroachMgr* BsCockroachMgr::s_pInstance;
// 0x0094FE44
u8 BsCockroachMgr::s_PlayerFlags[4];
// 0x0094FE48
f32 BsCockroachMgr::s_Unknown94FE48 = static_cast<f32>(static_cast<u16>(FdInfo::UNIT_WORLD_SIZE_XF * 0.2f));
// (the global above is set by the static initializer of the file)
// 0x007999C8 (static initializer)

namespace {

// the size of the heap
const u32 HEAP_SIZE = 0x8C00;
// the units of a room (x and z)
const s32 ROOM_UNIT_WIDTH = 16;
const u32 ROOM_UNIT_NUM = 16 * 16;
// the first netgame state of the cockroaches: two per room, the room house * 12 + room * 2 (more than 38: 0)
const u32 NET_STATE_COCKROACH = netgame::STATE_COCKROACH_FIRST;
const u32 NET_STATE_ROOM_MAX = 38;
// the frames a demo is tried after the last cockroach is gone
const u16 DEMO_FRAMES = 600;
// NetState::unknown26 after Reset and in the states the stage control sends
const u32 NET_STATE_UNKNOWN_26 = 4;
// the scale of the positions in NetState
const u32 NET_STATE_POSITION_SCALE = 4;

// the cockroach data of the house of the current stage and its room
inline SvCockroachData* GetRoomData(u8* room)
{
    const FieldName field = ::GetFieldName(stage::GetCurrent());
    *room = Func6FBC1C(field);
    return GetGardenData()->GetPlayerHouse(Func6FB278(field))->GetCockroachData();
}

// the first netgame state of the room of the current stage
inline u32 GetNetStateBase()
{
    const FieldName field = ::GetFieldName(stage::GetCurrent());
    const u8 room = Func6FBC1C(field);
    u32 offset = Func6FB278(field) * 12 + room * 2;
    if (offset > NET_STATE_ROOM_MAX) {
        offset = 0;
    }
    return NET_STATE_COCKROACH + offset;
}

// the states of the stage control
inline void ReadNetStates(BsCockroachMgr* mgr)
{
    const u32 base = GetNetStateBase();
    for (u32 i = 0; i < BsCockroachMgr::COCKROACH_NUM; i++) {
        mgr->m_NetStates[i] = *static_cast<const BsCockroachMgr::NetState*>(netgame::GetState(static_cast<u8>(base + i)));
    }
}

// the cockroaches of the room: the actors after the initialization, else the save data
inline u32 GetCockroachNum(BsCockroachMgr* mgr)
{
    if (mgr->m_InitState == BsCockroachMgr::INIT_STATE_DONE) {
        u32 num = 0;
        if (mgr->m_Cockroaches[0].pCockroach != NULL) {
            num = 1;
        }
        if (mgr->m_Cockroaches[1].pCockroach != NULL) {
            num++;
        }
        return num;
    }
    u8 room;
    return GetRoomData(&room)->GetNum(room);
}

// the members of an actor
inline CockroachFields* GetFields(AcCockroach* cockroach)
{
    return reinterpret_cast<CockroachFields*>(cockroach);
}

} // namespace

// 0x0029EF64 (name is ours)
void BsCockroachMgr::NetState::Reset()
{
    isCreated = 0;
    unknown26 = NET_STATE_UNKNOWN_26;
}

// 0x001BEFA8 (name is ours)
BsCockroachMgr::Link::Link() : pCockroach(NULL)
{
}

// 0x001BEFB4 (name is ours)
BsCockroachMgr::Link::~Link()
{
    if (pCockroach != NULL) {
        Func14FDB0(pCockroach);
    }
}

// 0x00250B6C
bool BsCockroachMgr::IsBlocked(const ssys::ma::Vec3* position)
{
    if (netgame::IsMultiPlayer() && !netgame::IsStageControl()) {
        return false;
    }
    if (position->x < m_MinX || position->x > m_MaxX || position->z < m_MinZ || position->z > m_MaxZ) {
        return true;
    }
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    if (FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT) == ftr::GetFtrHeightAt(x, z, false)) {
        return false;
    }
    return true;
}

// 0x00250C30
g3d::ResourceLoader* BsCockroachMgr::GetLoader()
{
    return &m_Loader;
}

// 0x00250C38
f32 BsCockroachMgr::Func250C38()
{
    return 6.0f;
}

// 0x00250C44
f32 BsCockroachMgr::Func250C44()
{
    return 3.0f;
}

// 0x00250C50
f32 BsCockroachMgr::Func250C50()
{
    return 4.5f;
}

// 0x00250C5C
void BsCockroachMgr::RemoveCockroach(u8 player, u8 index)
{
    if (netgame::GetMyPlayerNo() != player) {
        return;
    }
    u8 room;
    SvCockroachData* data = GetRoomData(&room);
    data->Remove(room, index);
    const u32 total = data->GetTotalNum();
    if (total == 0) {
        data->Clear();
    }
    if (netgame::IsMultiPlayer()) {
        u8 packet = index;
        netgame::EnqueuePacket(netgame::PACKET_COCKROACH_GONE, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
    }
    if (total == 0 && !PlayerStartCockroachesGoneAnnouncement()) {
        m_DemoTimer = DEMO_FRAMES;
    }
}

// 0x00250D20
f32 BsCockroachMgr::Func250D20()
{
    return 8.0f;
}

// 0x00250D2C
f32 BsCockroachMgr::Func250D2C()
{
    return 6.0f;
}

// 0x00250D38
f32 BsCockroachMgr::Func250D38()
{
    return 3.0f;
}

// 0x00250D44
f32 BsCockroachMgr::Func250D44()
{
    return 16.0f;
}

// 0x00250D50
f32 BsCockroachMgr::Func250D50()
{
    return 4.5f;
}

// 0x00250D5C
bool BsCockroachMgr::RemoveCockroach(u32* total, u32 /* sender */, u8 stage, u32 index)
{
    const FieldName field = ::GetFieldName(static_cast<stage::Name>(stage));
    const u8 room = Func6FBC1C(field);
    SvCockroachData* data = GetGardenData()->GetPlayerHouse(Func6FB278(field))->GetCockroachData();
    data->Remove(room, index);
    *total = data->GetTotalNum();
    if (*total == 0) {
        data->Clear();
    }
    return true;
}

// 0x00250DD0
void BsCockroachMgr::CreateCockroaches(u32 num)
{
    // the free units of the room: on the floor and on other heights (furniture)
    u32 floorUnits[ROOM_UNIT_NUM] = {0};
    u32 otherUnits[ROOM_UNIT_NUM] = {0};
    u32 floorNum = 0;
    u32 otherNum = 0;
    for (s32 x = 0; x < ROOM_UNIT_WIDTH; x++) {
        for (s32 z = 0; z < ROOM_UNIT_WIDTH; z++) {
            if (!HasAttributeFlag02At(x, z, FIELD_NAME_CURRENT)) {
                continue;
            }
            const f32 height = FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT);
            if (height == ftr::GetFtrHeightAt(x, z, false)) {
                floorUnits[floorNum++] = x * ROOM_UNIT_WIDTH + z;
            } else {
                otherUnits[otherNum++] = x * ROOM_UNIT_WIDTH + z;
            }
        }
    }
    bool isCreated[COCKROACH_NUM] = {false, false};
    if (floorNum != 0) {
        u8 room;
        SvCockroachData* data = GetRoomData(&room);
        // the first cockroach on the floor, the second elsewhere
        const bool isOnFloor[COCKROACH_NUM] = {true, false};
        for (s32 i = 0; i < static_cast<s32>(COCKROACH_NUM); i++) {
            if (i == 1 && (num == 1 || otherNum == 0)) {
                break;
            }
            u32 unit;
            if (isOnFloor[i]) {
                unit = floorUnits[GetRandom(floorNum)];
            } else {
                unit = otherUnits[GetRandom(otherNum)];
            }
            ssys::ma::Vec3 position;
            FdInfo::ToCenterWorldWithUnitHeight(&position, unit / ROOM_UNIT_WIDTH, unit % ROOM_UNIT_WIDTH);
            // (the slot of the cockroach of the save data, else the next one)
            const u32 index = data->Has(room, i) ? i : i + 1;
            AcCockroach* cockroach = reinterpret_cast<AcCockroach*>(
                Actor::Create(PROC_AC_COCKROACH, this, Func14FF68(index, 1, i), &position, NULL));
            Link& link = m_Cockroaches[index];
            if (link.pCockroach != NULL) {
                Func14FDB0(link.pCockroach);
            }
            if (cockroach != NULL) {
                Func14FF70(cockroach, &link.pCockroach);
                isCreated[i] = GetFields(cockroach)->unknown94 != 0;
            }
        }
    }
    if (netgame::IsMultiPlayer() && netgame::IsStageControl()) {
        for (u32 i = 0; i < COCKROACH_NUM; i++) {
            NetState& state = m_NetStates[i];
            state.isCreated = isCreated[i];
            state.unknown26 = NET_STATE_UNKNOWN_26;
            if (static_cast<s32>(i) < static_cast<s32>(COCKROACH_NUM)) {
                netgame::UpdateState(static_cast<u8>(GetNetStateBase() + i), &state, true);
            }
        }
    }
}

// 0x002510F0
void BsCockroachMgr::Func2510F0(SvGardenPlus* /* data */)
{
    BsTimeBelWindow::EndWeedingEvent();
    ClearPlayerFlags();
}

// 0x00251100 (name is ours)
void BsCockroachMgr::ClearPlayerFlags()
{
    std::memset(s_PlayerFlags, 0, sizeof(s_PlayerFlags));
}

// 0x00251114
void BsCockroachMgr::CreateCockroachesFromNetStates()
{
    ReadNetStates(this);
    u8 room;
    SvCockroachData* data = GetRoomData(&room);
    for (u32 i = 0; i < COCKROACH_NUM; i++) {
        if (!data->Has(room, i)) {
            continue;
        }
        const NetState& state = m_NetStates[i];
        ssys::ma::Vec3 position;
        position.x = static_cast<f32>(state.x * NET_STATE_POSITION_SCALE);
        position.z = static_cast<f32>(state.z * NET_STATE_POSITION_SCALE);
        // (not created by the stage control: at the own player)
        if (state.isCreated == 0) {
            const ssys::ma::Vec3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
            if (player != NULL) {
                position.x = player->x;
                position.y = player->y;
                position.z = player->z;
            }
        }
        position.y = FdInfo::GetUnitHeight(position, FIELD_NAME_CURRENT);
        AcCockroach* cockroach = reinterpret_cast<AcCockroach*>(
            Actor::Create(PROC_AC_COCKROACH, this, Func14FF68(i, state.isCreated, 0), &position, NULL));
        Link& link = m_Cockroaches[i];
        if (link.pCockroach != NULL) {
            Func14FDB0(link.pCockroach);
        }
        if (cockroach != NULL) {
            Func14FF70(cockroach, &link.pCockroach);
        }
    }
}

// 0x002512FC
bool BsCockroachMgr::HasCockroach()
{
    return GetCockroachNum(this) != 0;
}

// 0x0025137C
oml::framework::Result BsCockroachMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00251384
oml::framework::Result BsCockroachMgr::Initialize()
{
    if (m_InitState == INIT_STATE_NONE) {
        m_InitState = INIT_STATE_HEAP;
        if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
            return oml::framework::RESULT_FAIL;
        }
        if (GetGardenPlus()->data.townData.townFlags.beautifulOrdinance) {
            return oml::framework::RESULT_FAIL;
        }
        if (s_Unknown94FE3C != 0) {
            return oml::framework::RESULT_FAIL;
        }
        if (GetCockroachNum(this) == 0) {
            return oml::framework::RESULT_FAIL;
        }
        if (s_pInstance != NULL) {
            return oml::framework::RESULT_FAIL;
        }
        s_pInstance = this;
        if (!m_Allocator.CreateExpHeap(HEAP_SIZE, HeapInit::s_pStageHeap, sead::SafeStringBase<char>("BsCockroachMgr"),
                                       sead::Heap::HEAP_DIRECTION_FORWARD, false)) {
            return oml::framework::RESULT_FAIL;
        }
    }
    if (m_Loader.m_SetupResult == g3d::ResourceSet::SETUP_RESULT_NONE || !m_Loader.m_GraphicsFile.IsValid()) {
        if (!m_Loader.LoadAsync(sead::SafeStringBase<char>("Insect/ins_goki.bcres"), m_Allocator.m_pHeap,
                                g3d::ResourceLoader::CGFX_ALIGNMENT)) {
            return oml::framework::RESULT_RETRY;
        }
        if (m_Loader.IsLoadFailed()) {
            m_Loader.Unload();
            return oml::framework::RESULT_RETRY;
        }
        m_Loader.InitializeCgfx(&m_Allocator, NULL, true);
    }
    const u32 num = GetCockroachNum(this);
    if (num == 0) {
        return oml::framework::RESULT_FAIL;
    }
    Func285114(&m_MinX, &m_MinZ, &m_MaxX, &m_MaxZ);
    for (u32 i = 0; i < COCKROACH_NUM; i++) {
        m_NetStates[i].Reset();
    }
    if (!netgame::IsMultiPlayer() || netgame::IsStageControl()) {
        CreateCockroaches(num);
    } else {
        CreateCockroachesFromNetStates();
    }
    if (m_Cockroaches[0].pCockroach != NULL || m_Cockroaches[1].pCockroach != NULL) {
        PlayerRequestCockroachShock();
    }
    m_InitState = INIT_STATE_DONE;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0025166C
oml::framework::Result BsCockroachMgr::Calc()
{
    if (m_DemoTimer != 0) {
        m_DemoTimer--;
        if (demo::CheckOrder(demo::ORDER_5, false)) {
            m_DemoTimer = 0;
        } else {
            PlayerStartCockroachesGoneAnnouncement();
        }
    }
    if (!netgame::IsMultiPlayer() || netgame::IsStageControl()) {
        // (the states of the stage control once more after the own player became it)
        if (m_IsGuest) {
            ReadNetStates(this);
        }
        m_IsGuest = false;
    } else {
        ReadNetStates(this);
        m_IsGuest = true;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002517C4
oml::framework::Result BsCockroachMgr::Finalize()
{
    s_Unknown94FE3C = 0;
    if (s_pInstance == NULL) {
        return oml::framework::RESULT_SUCCESS;
    }
    if (m_Cockroaches[0].pCockroach != NULL || m_Cockroaches[1].pCockroach != NULL) {
        return oml::framework::RESULT_RETRY;
    }
    m_Loader.Unload();
    m_Allocator.DestroyHeap();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00251820
BsCockroachMgr::BsCockroachMgr()
{
    // (only the members are constructed; the factory clears the object before)
}

// 0x002518C0
// 0x00251878 (deleting dtor)
BsCockroachMgr::~BsCockroachMgr()
{
    // (only the members are destroyed)
}

namespace netgame {

// 0x0017C74C (name is ours)
// a cleared state (the state functions call it: in the original not in their file, which file is unknown)
void InitCockroachState(void* state)
{
    *static_cast<BsCockroachMgr::NetState*>(state) = BsCockroachMgr::NetState();
}

} // namespace netgame

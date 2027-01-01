#include "Bs/dBsPikoHanObjMgr.h"
#include "ssys/ma/dVec3.h"
#include "Player/dPlayerApi.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Bs/dBsPikoHanObjMgrExtern.h"
#include "netgame/dGameFunctions.h"
#include "netgame/dPacketId.h"
#include "netgame/netgame_Api.h"
#include "field/dFdInfo.h"
#include "nn/os/os_Tick.h"
#include "Other/dActor.h"
#include "Other/dHeapInit.h"
#include "Other/dProcMgr.h"
#include "Other/dTourData.h"
#include "Other/dTourResult.h"
#include "photo/dMgr.h"
#include "sead/seadExpHeap.h"
#include "Sound/sound_Extern.h"
#include "stage/stage_Api.h"
#include "Sv/dSvFgName.h"

// 0x00951374
BsPikoHanObjMgr* BsPikoHanObjMgr::s_pInstance;

namespace {

// the size of the heap
const u32 HEAP_SIZE = 0xAC00;
// the frames of a unit of the tour value (the time limit)
const s32 TIME_LIMIT_FRAMES = 1800;
// the frames until a sent phase starts
const u32 SEND_TIME_DELAY = 750;
// the frames of phase 4
const u32 PHASE_4_FRAMES = 200;

// the members of the object of the module
inline PikoHanObjFields* GetFields(AcPikoHanObj* obj)
{
    return reinterpret_cast<PikoHanObjFields*>(obj);
}

// the time of PACKET_PIKO_HAN_TIME
struct TimePacket
{
    u32 kind : 2; // BsPikoHanObjMgr::TimeKind
    u32 time : 30;
};

} // namespace

// 0x0028D92C
g3d::ResourceLoader* BsPikoHanObjMgr::GetLoader()
{
    return &m_Loader;
}

// 0x0028D934
void BsPikoHanObjMgr::OnHit(u8 player)
{
    if (m_State == STATE_WAIT_1 || m_State == STATE_WAIT_2) {
        m_HitNum++;
    }
    if (m_Count < m_TimeLimit && netgame::GetMyPlayerNo() == player && TourResult::s_pInstance != NULL) {
        TourResult::s_pInstance->ChangeScore(static_cast<netgame::PlayerNo>(player), 1, SvFgName::s_Empty);
    }
    Func150070(m_pPikoHanObj, player);
}

// 0x0028D9B8
void BsPikoHanObjMgr::UpdateState()
{
    if (!netgame::IsMultiPlayer() || netgame::IsStageControl()) {
        switch (m_State) {
        case STATE_WAIT_1:
            if (m_HitNum >= HIT_NUM) {
                m_HitNum = 0;
                m_State = STATE_UNKNOWN_1;
                SendTime(&m_Time1, TIME_KIND_1);
            }
            break;
        case STATE_UNKNOWN_1:
            if (m_Count > m_Time1) {
                Func150078(m_pPikoHanObj);
                m_State = STATE_WAIT_2;
            }
            break;
        case STATE_WAIT_2:
            if (m_HitNum >= HIT_NUM) {
                m_HitNum = 0;
                m_State = STATE_UNKNOWN_3;
                SendTime(&m_Time3, TIME_KIND_3);
            }
            break;
        case STATE_UNKNOWN_3:
            if (m_Count > m_Time3) {
                Func150080(m_pPikoHanObj);
                m_State = STATE_UNKNOWN_4;
            }
            break;
        case STATE_UNKNOWN_4:
            if (m_Count > m_Time3 + PHASE_4_FRAMES) {
                Func150088(m_pPikoHanObj);
                m_State = STATE_WAIT_1;
            }
            break;
        default:
            break;
        }
    } else {
        switch (m_State) {
        case STATE_UNKNOWN_1:
            if (m_Count > m_Time1) {
                Func150078(m_pPikoHanObj);
                m_State = STATE_WAIT_2;
            }
            break;
        case STATE_UNKNOWN_3:
            if (m_Count > m_Time3) {
                Func150080(m_pPikoHanObj);
                m_State = STATE_UNKNOWN_4;
            }
            break;
        case STATE_UNKNOWN_4:
            if (m_Count > m_Time3 + PHASE_4_FRAMES) {
                Func150088(m_pPikoHanObj);
                m_State = STATE_WAIT_1;
            }
            break;
        default:
            break;
        }
    }
}

// 0x0028DB24
bool BsPikoHanObjMgr::IsHit(const ssys::ma::Vec3* center, u32 unknown, f32 radius)
{
    return Func150090(m_pPikoHanObj, center, unknown, radius);
}

// 0x0028DB2C
void BsPikoHanObjMgr::UpdateTime()
{
    if (!m_IsStarted || photo::Mgr::s_pInstance == NULL) {
        return;
    }
    const s64 tick = photo::Mgr::s_pInstance->GetUnknown150();
    if (!(tick > 0)) {
        return;
    }
    // (the milliseconds as frames of 1/30 s)
    const s64 milliSeconds = nn::os::Tick(tick).ToTimeSpan().GetMilliSeconds();
    s32 frames = static_cast<s32>(static_cast<f32>(milliSeconds) * 0.03f + 0.5f);
    const u32 count = m_Count;
    const u32 newCount = count + frames;
    m_Count = newCount;
    s32 mode = -1;
    s32 value = 0;
    s32 offset = -1;
    switch (m_State) {
    case STATE_UNKNOWN_1:
        if (newCount > m_Time1 && newCount - 1 != m_Time1) {
            m_State = STATE_WAIT_2;
            offset = 0;
            if (count <= m_Time1) {
                offset = m_Time1 - count + 1;
            }
        }
        break;
    case STATE_UNKNOWN_3: {
        const s32 over = newCount - m_Time3;
        if (over > 0) {
            frames = frames - over + 1;
        }
        if (newCount > m_Time3 && newCount - 1 != m_Time3) {
            value = over - 1;
            m_State = STATE_UNKNOWN_4;
            mode = value <= 30 ? 3 : 4;
        }
        break;
    }
    case STATE_UNKNOWN_4: {
        const s32 over = newCount - m_Time3;
        frames = over - 231;
        if (newCount > m_Time3 + PHASE_4_FRAMES && over != 201) {
            value = over - 201;
            m_State = STATE_WAIT_1;
            if (value <= 30) {
                mode = 5;
            } else {
                mode = 1;
                value -= 30;
            }
        }
        break;
    }
    case STATE_WAIT_1: {
        PikoHanObjFields* fields = GetFields(m_pPikoHanObj);
        if (fields->state == 5) {
            const u32 used = fields->unknown1A2;
            if (static_cast<u32>(frames) > used) {
                frames -= used;
                mode = 1;
            } else {
                fields->unknown1A2 = used - frames;
                frames = 0;
            }
        }
        break;
    }
    default:
        break;
    }
    Func150098(m_pPikoHanObj, frames, mode, value, offset);
}

// 0x0028DD98
void BsPikoHanObjMgr::ReceiveTime(u8 kind, u32 time)
{
    if (kind == TIME_KIND_1) {
        m_Time1 = time;
        if (m_Count > time) {
            Func150078(m_pPikoHanObj);
            m_State = STATE_WAIT_2;
        } else {
            m_State = STATE_UNKNOWN_1;
        }
    } else if (kind == TIME_KIND_3) {
        m_Time3 = time;
        if (m_Count > time) {
            Func150080(m_pPikoHanObj);
            m_State = STATE_UNKNOWN_4;
        } else {
            m_State = STATE_UNKNOWN_3;
        }
    }
}

// 0x0028DDFC
oml::framework::Result BsPikoHanObjMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x0028DE04
oml::framework::Result BsPikoHanObjMgr::Initialize()
{
    if (m_InitState == 0) {
        m_InitState = 1;
        if (s_pInstance != NULL) {
            return oml::framework::RESULT_FAIL;
        }
        s_pInstance = this;
        if (!m_Allocator.CreateExpHeap(HEAP_SIZE, HeapInit::s_pStageHeap, sead::SafeStringBase<char>("BsPikoHanObjMgr"),
                                       sead::Heap::HEAP_DIRECTION_FORWARD, false)) {
            return oml::framework::RESULT_FAIL;
        }
        if (stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent())) {
            m_TimeLimit = static_cast<s16>(TourData::s_pInstance->m_Unknown1E) * TIME_LIMIT_FRAMES;
        }
    }
    if (m_Loader.m_SetupResult == g3d::ResourceSet::SETUP_RESULT_NONE || !m_Loader.m_GraphicsFile.IsValid()) {
        if (!m_Loader.LoadAsync(sead::SafeStringBase<char>("RC_car/RC_car.bcres"), m_Allocator.m_pHeap,
                                g3d::ResourceLoader::CGFX_ALIGNMENT)) {
            return oml::framework::RESULT_RETRY;
        }
        if (m_Loader.IsLoadFailed()) {
            m_Loader.Unload();
            return oml::framework::RESULT_RETRY;
        }
        m_Loader.InitializeCgfx(&m_Allocator, NULL, true);
    }
    m_Count = 1;
    ssys::ma::Vec3 position;
    if (stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent())) {
        netgame::Func6C45A8(&position);
        position.z += FdInfo::UNIT_WORLD_SIZE_ZF;
    } else {
        const ssys::ma::Vec3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
        if (player != NULL) {
            position.x = player->x;
            position.y = player->y;
            position.z = player->z - FdInfo::UNIT_WORLD_SIZE_ZF;
        }
    }
    // (AcPikoHanObj is a class of ModuleTour, incomplete here)
    m_pPikoHanObj = reinterpret_cast<AcPikoHanObj*>(Actor::Create(PROC_AC_PIKO_HAN_OBJ, this, 0, &position, NULL));
    m_InitState = 2;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0028E000
oml::framework::Result BsPikoHanObjMgr::Calc()
{
    if (!m_IsStarted && BsTimeBelWindow::s_State.mode == BsTimeBelWindow::MODE_TOUR && !BsTimeBelWindow::s_State.isEnded) {
        m_IsStarted = true;
    }
    UpdateTime();
    UpdateState();
    if (m_IsStarted) {
        m_Count++;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0028E078
oml::framework::Result BsPikoHanObjMgr::Finalize()
{
    if (s_pInstance == NULL) {
        return oml::framework::RESULT_SUCCESS;
    }
    m_Loader.Unload();
    m_Allocator.DestroyHeap();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0028E0B8
void BsPikoHanObjMgr::SendTime(u32* time, u8 kind)
{
    *time = m_Count + SEND_TIME_DELAY;
    if (netgame::IsMultiPlayer()) {
        TimePacket packet;
        u8* bytes = reinterpret_cast<u8*>(&packet);
        bytes[0] = 0;
        bytes[1] = 0;
        bytes[2] = 0;
        bytes[3] = 0;
        packet.time = *time;
        packet.kind = kind;
        netgame::EnqueuePacket(netgame::PACKET_PIKO_HAN_TIME, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
    }
}

// 0x0028E13C
BsPikoHanObjMgr::BsPikoHanObjMgr()
    : m_pPikoHanObj(NULL), m_Count(0), m_Time1(0), m_Time3(0), m_TimeLimit(0), m_HitNum(0), m_Unknown13A(0),
      m_State(STATE_WAIT_1), m_InitState(0), m_Unknown13E(0), m_IsStarted(false)
{
}

// 0x0028E1C4
// 0x0028E198 (deleting dtor)
BsPikoHanObjMgr::~BsPikoHanObjMgr()
{
    // (only the members are destroyed)
}

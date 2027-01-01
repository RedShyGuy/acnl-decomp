#include "Other/dTotakekeLiveCamera.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsNpcMgr.h"
#include "Camera/camera_Api.h"
#include "Camera/camera_Extern.h"
#include "Npc/dNpcCalcMtxRequestFunction.h"
#include "Other/dHeapInit.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "nn/math/math_Api.h"
#include "sead/seadSafeStringBase.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Extern.h"

// 0x0095D6B8
TotakekeLiveCamera::Shot** g_pTotakekeLiveShots;

namespace {
// the number of shots of the file
const s32 SHOT_NUM = 12;

// the placement of a setting of the table at the origin
inline void OutputSetting(CameraGame::Placement* placement, u8 index)
{
    const CameraBase::Setting* setting = camera::GetSetting(index);
    placement->position = VEC3_ZERO;
    placement->offset = setting->offset;
    placement->rotation[0] = setting->rotation[0];
    placement->rotation[1] = setting->rotation[1];
    placement->distance = setting->distance;
}

// KIND_MOVE at a frame
inline void PlaceMove(CameraGame::Placement* placement, const TotakekeLiveCamera::Shot* shot, s16 frame)
{
    f32 ratio = GetEasedRatio(static_cast<f32>(frame), 0.0f, static_cast<f32>(shot->move.frames),
                           static_cast<f32>(shot->move.accel), static_cast<f32>(shot->move.decel));
    f32 keep = 1.0f - ratio;
    placement->offset.x = shot->offset.x * keep + shot->move.offsetEnd.x * ratio;
    placement->offset.y = shot->offset.y * keep + shot->move.offsetEnd.y * ratio;
    placement->offset.z = shot->offset.z * keep + shot->move.offsetEnd.z * ratio;
    placement->distance = shot->move.distance + (shot->move.distanceEnd - shot->move.distance) * ratio;
    placement->rotation[0] = shot->move.rotation[0] +
        static_cast<s16>(static_cast<s32>(
            static_cast<f32>(static_cast<s16>(shot->move.rotation[1] - shot->move.rotation[0])) * ratio));
    placement->rotation[1] = shot->move.rotationY[0] +
        static_cast<s16>(static_cast<s32>(
            static_cast<f32>(static_cast<s16>(shot->move.rotationY[1] - shot->move.rotationY[0])) * ratio));
}
} // namespace

// 0x002EC3F0 (name is ours)
bool TotakekeLiveCamera::UnloadShots()
{
    m_Loader.Reset();
    return true;
}

// 0x002EC67C (name is ours)
void TotakekeLiveCamera::Start()
{
    m_RecentShots.Clear();
    m_pUpdate = &TotakekeLiveCamera::UpdateFirst;
    m_TurnAngle = 0;
    m_Mark = -1;
    m_Frame = 0;
    camera::SetTargetInterface(this, 11, 0);
}

// 0x002EC404 (name is ours)
void TotakekeLiveCamera::StartShot(CameraGame::Placement* placement)
{
    // a random shot that is not one of the last four
    BitSet32 candidates;
    candidates.Init(SHOT_NUM, true);
    for (s32 i = 0; i < m_RecentShots.m_Count; i++) {
        s32 pos = m_RecentShots.m_Head + i;
        if (m_RecentShots.m_Capacity <= pos) {
            pos -= m_RecentShots.m_Capacity;
        }
        candidates.Remove(m_RecentShots.m_pData[pos]);
    }
    s16 shotIndex = static_cast<s16>(candidates.PickRandom());
    m_Shot = shotIndex;
    if (m_RecentShots.m_Count >= m_RecentShots.m_Capacity && m_RecentShots.m_Count > 0) {
        if (++m_RecentShots.m_Head >= m_RecentShots.m_Capacity) {
            m_RecentShots.m_Head = 0;
        }
        m_RecentShots.m_Count--;
    }
    m_RecentShots.PushBack(shotIndex);

    m_TurnAngle = 0;
    m_Frame = 0;
    const Shot* shot = &m_pShots[m_Shot];
    if (shot->kind == Shot::KIND_TURN) {
        placement->offset = shot->offset;
        placement->distance = shot->turn.distance;
        placement->rotation[0] = shot->turn.rotation[0];
        placement->rotation[1] = shot->turn.rotation[1];
    } else if (shot->kind == Shot::KIND_MOVE) {
        PlaceMove(placement, shot, 0);
    }
    m_pUpdate = &TotakekeLiveCamera::UpdateLive;
    camera::SkipTransition();
}

// 0x002EC6B4 (name is ours)
void TotakekeLiveCamera::UpdateLive(CameraGame::Placement* placement)
{
    s16 mark = SoundMgr::SGetLiveMark();
    if (m_Mark != mark) {
        if (mark == 2) {
            OutputSetting(placement, 65);
            m_pUpdate = &TotakekeLiveCamera::UpdateEnd;
            m_Frame = 30;
        } else {
            StartShot(placement);
        }
        m_Mark = mark;
        return;
    }
    const Shot* shot = &m_pShots[m_Shot];
    if (shot->kind == Shot::KIND_TURN) {
        // turn about the pivot
        placement->offset = shot->offset;
        if (placement->distance > 20.0f) {
            placement->distance += shot->turn.distanceSpeed;
        }
        placement->rotation[1] += shot->turn.turnSpeed;
        m_TurnAngle += shot->turn.turnSpeed;
        ssys::ma::Vec3 pivot(shot->turn.pivotX, 0.0f, shot->turn.pivotZ);
        placement->offset.x += pivot.x;
        placement->offset.y += pivot.y;
        placement->offset.z += pivot.z;
        ssys::ma::RotateY(&pivot, math::Angle16::Make(static_cast<u16>(m_TurnAngle)));
        placement->offset.x -= pivot.x;
        placement->offset.y -= pivot.y;
        placement->offset.z -= pivot.z;
    } else if (shot->kind == Shot::KIND_MOVE) {
        PlaceMove(placement, shot, m_Frame);
        if (m_Frame < shot->move.frames) {
            m_Frame++;
        }
    }
}

// 0x002EC988 (name is ours)
void TotakekeLiveCamera::UpdateFirst(CameraGame::Placement* placement)
{
    s16 mark = SoundMgr::SGetLiveMark();
    m_Mark = mark;
    if (mark >= 0) {
        StartShot(placement);
        return;
    }
    OutputSetting(placement, 64);
}

// 0x002ECA04 (name is ours)
void TotakekeLiveCamera::UpdateEnd(CameraGame::Placement* /*placement*/)
{
    if (--m_Frame <= 0) {
        camera::SetSettingAt(&VEC3_ZERO, 66, 12, 0);
        m_pUpdate = NULL;
    }
}

// 0x002ECA50 slot 0x00 (name is ours)
void TotakekeLiveCamera::Update(CameraGame::Placement* placement)
{
    if (m_pUpdate != NULL) {
        // the NPCs compute their matrices again
        NpcCalcMtxRequestFunction request;
        BsNpcMgr::s_pInstance->ForeachImpl(request);
        (this->*m_pUpdate)(placement);
    }
}

// 0x002ECB14 (name is ours)
bool TotakekeLiveCamera::LoadShots()
{
    bool isLoaded = m_Loader.Read(sead::SafeStringBase<char>("Other/tkk_live_cam.bin"), HeapInit::s_pStageHeap, 4);
    if (isLoaded && m_pShots == NULL && m_Loader.m_Size == sizeof(Shot) * SHOT_NUM) {
        m_pShots = reinterpret_cast<Shot*>(m_Loader.m_pData);
        m_ShotNum = SHOT_NUM;
        m_pShotsEnd = m_pShots + SHOT_NUM;
        g_pTotakekeLiveShots = &m_pShots;
    }
    return isLoaded;
}

// 0x002ECBB8 (name is ours)
TotakekeLiveCamera::TotakekeLiveCamera()
    : m_pUpdate(NULL), m_TurnAngle(0), m_Mark(-1), m_Frame(0), m_Shot(0), m_pShots(NULL), m_pShotsEnd(NULL),
      m_ShotNum(0)
{
}

// 0x002ECC2C (name is ours)
TotakekeLiveCamera::~TotakekeLiveCamera()
{
    // (only the members are destroyed)
}

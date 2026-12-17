#include "Bs/dBsTourBalloonMgr.h"

#include "Ac/dAcTourBalloon.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"
#include "sead/seadSafeStringBase.h"

namespace {

// the size of the heap of the balloons
const u32 HEAP_SIZE = 0xAF000;

} // namespace

// 0x00150A18 (import thunk)
// ModuleTour.cro +0x006108
BsTourBalloonMgr::BsTourBalloonMgr()
{
    m_IsResourceLoaded[0] = 0;
    m_IsResourceLoaded[1] = 0;
    m_State = 0;
    m_NextBalloon = 0;
    m_Unknown628 = 0;
    m_Unknown72C = 0;
    m_Unknown730 = 0;
    m_Unknown734 = 0;
    m_Mode = 0;
    m_Unknown738 = 0.0f;
    for (s32 player = 0; player < PLAYER_NUM; player++) {
        for (s32 i = 0; i < BALLOON_NUM; i++) {
            m_Balloons[player][i] = NULL;
            m_BalloonX[player][i] = -1;
            m_BalloonZ[player][i] = -1;
            m_Unknown62C[player][i] = -1;
            m_Unknown6AC[player][i] = -1;
        }
        m_Unknown73C[player] = 0;
    }
}

// ModuleTour.cro +0x001218
BsTourBalloonMgr::BalloonBits::BalloonBits()
{
    bits[0] = 0;
}

// ModuleTour.cro +0x006304 slot 0x00
// ModuleTour.cro +0x0062C0 (deleting dtor)
BsTourBalloonMgr::~BsTourBalloonMgr()
{
    // (only the bases and members are destroyed)
}

// ModuleTour.cro +0x00E868 slot 0x0C
oml::framework::Result BsTourBalloonMgr::Initialize()
{
}

// ModuleTour.cro +0x00E904 slot 0x18
oml::framework::Result BsTourBalloonMgr::Finalize()
{
}

// ModuleTour.cro +0x0060CC slot 0x24
oml::framework::Result BsTourBalloonMgr::Calc()
{
}

// ModuleTour.cro +0x0060C4 slot 0x30
oml::framework::Result BsTourBalloonMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// ModuleTour.cro +0x005558 slot 0x40
bool BsTourBalloonMgr::StartInitialize()
{
    if (m_Allocator.m_pHeap == NULL) {
        if (!m_Allocator.CreateExpHeap(HEAP_SIZE, HeapInit::s_pStageHeap, sead::SafeStringBase<char>("BsTourBalloonMgr"),
                                       sead::Heap::HEAP_DIRECTION_FORWARD, false)) {
            return false;
        }
    }
    return true;
}

// ModuleTour.cro +0x00530C slot 0x44
oml::framework::Result BsTourBalloonMgr::UpdateInitialize()
{
}

// ModuleTour.cro +0x0052F8 slot 0x48
bool BsTourBalloonMgr::EndInitialize()
{
    s_pInstance = this;
    return true;
}

// ModuleTour.cro +0x00560C slot 0x4C
bool BsTourBalloonMgr::StartFinalize()
{
    for (s32 player = 0; player < PLAYER_NUM; player++) {
        for (s32 i = 0; i < BALLOON_NUM; i++) {
            if (m_Balloons[player][i] != NULL) {
                GetBalloon(player, i)->Stop();
            }
        }
    }
    s_pInstance = NULL;
    return true;
}

// ModuleTour.cro +0x005604 slot 0x50
oml::framework::Result BsTourBalloonMgr::UpdateFinalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// ModuleTour.cro +0x0055CC slot 0x54
bool BsTourBalloonMgr::EndFinalize()
{
    for (s32 i = 0; i < RESOURCE_NUM; i++) {
        m_Resources[i].Release();
    }
    m_Allocator.DestroyHeap();
    return true;
}

// 0x0014FE50 (import thunk)
// ModuleTour.cro +0x00D0BC
const nn::math::VEC3* BsTourBalloonMgr::GetBalloonPosition(u32, u32)
{
}

// 0x0014FE90 (import thunk)
// ModuleTour.cro +0x00D040
bool BsTourBalloonMgr::IsBalloonArgFlagSet(u32, u32)
{
}

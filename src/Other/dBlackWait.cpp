#include "state/dMode.h"
#include "Other/dBlackWait.h"
#include "Other/dBlackWait_SingletonDisposer_.h"
#include "stage/stage_Api.h"

// 0x0094F4C4
u8 BlackWait::s_CurrentStage = 0;
// 0x0094F4C5
u8 BlackWait::s_NextStage = 0;
// 0x0094F4C8
BlackWait* BlackWait::s_pInstance = NULL;
// 0x0094F4CC
BlackWait::SingletonDisposer_* BlackWait::s_pDisposer = NULL;

// 0x006CF1CC (name is ours)
void BlackWait::Func6CF1CC()
{
    stage::Name next = stage::GetNext();
    if (next == stage::NAME_NONE) {
        return;
    }
    stage::Name current = stage::GetCurrent();
    if (current != s_CurrentStage && current != stage::NAME_NONE) {
        s_CurrentStage = current;
    }
    if (next != s_NextStage) {
        s_NextStage = next;
    }
    bool nextKind = stage::IsKind(0x20000, next) | stage::IsKind(0x200000, next);
    bool currentKind = stage::IsKind(0x20000, current) | stage::IsKind(0x200000, current);
    if (currentKind | nextKind) {
        m_Unknown0xA12 = 1;
        return;
    }
    if (current == stage::NAME_MINI_GAME_0) {
        if (!stage::s_IsMiniGameStarted) {
            stage::GetPrevious();
        }
        m_Unknown0xA12 = 4;
        return;
    }
    stage::GetPrevious();
    if (current == stage::NAME_MINI_GAME_1) {
        m_Unknown0xA12 = 4;
    } else if (next == stage::NAME_MINI_GAME_0) {
        m_Unknown0xA12 = 2;
    } else if (next == stage::NAME_MINI_GAME_1) {
        m_Unknown0xA12 = 3;
    } else {
        m_Unknown0xA12 = 0;
    }
}

// 0x006CF884 slot 0x00 | slot vf_0x00 of sead::IDisposer
// 0x006CF82C (deleting dtor)
BlackWait::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pDisposer) {
        s_pDisposer = NULL;
        s_pInstance->~BlackWait();
        s_pInstance = NULL;
    }
}

// ctor candidate(s) 0x001215C0 (unverified)
BlackWait::BlackWait()
{
}

// 0x006AA7C4
BlackWait::WaitLayout::~WaitLayout()
{
    // (only the members are destroyed)
}

// 0x006CFD64 slot 0x00
// 0x006CFD18 (deleting dtor)
BlackWait::~BlackWait()
{
    // (only the members are destroyed)
}

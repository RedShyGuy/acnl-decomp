#include "script/dITalkRecept.h"
#include "script/dIFlowRecept.h"
#include "script/dTalkSystem.h"
#include "Sv/dSvProc.h"
#include "Other/dMoveFromTalkReceptBase.h"

// 0x00330BC4
MoveFromTalkReceptBase::MoveFromTalkReceptBase()
    : IFlowRecept(this), m_pCallback(NULL), m_Delegate(this, &MoveFromTalkReceptBase::UpdateMessage), m_State(0),
      m_IsActionDone(false), m_Timer(0), m_Unknown138(0)
{
}

// 0x00330B38 slot 0x94
void MoveFromTalkReceptBase::Slot94()
{
    if (m_pCallback != NULL) {
        if (m_pCallback->invoke()) {
            m_pCallback = NULL;
        }
    }
}

// 0x00330430 slot 0x9C
void MoveFromTalkReceptBase::OnMessageStart(script::TalkLabel*)
{
    m_Unknown138 = 0;
}

// 0x00330828 slot 0xAC
void MoveFromTalkReceptBase::OnEnd()
{
    if (!m_Flags.Test(0) && m_Flags.Test(1)) {
        m_Flags.Set(1, false);
        if (m_Flags.Test(2) && m_Flags.Test(3)) {
            if (ITalkRecept::GetOwner()->CanQuit(false)) {
                ITalkRecept::GetOwner()->RequestQuit(0, false, true);
            }
        }
    }
}

// 0x00330AA8 slot 0xFC | virtual slot, introduced by MoveFromTalkReceptBase
bool MoveFromTalkReceptBase::vf_0xFC()
{
    if (m_Flags.Test(4)) {
        SvReturnToLoad();
        return true;
    }
    return false;
}

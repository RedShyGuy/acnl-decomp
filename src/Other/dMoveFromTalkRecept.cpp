#include "Other/dMoveFromTalkReceptBase.h"
#include "Other/dMoveFromTalkRecept.h"
#include "libms/FlowNodeBranch.h"
#include "libms/FlowNodeEvent.h"

// 0x002E5E24 slot 0x00 | slot vf_0x00 of script::ITalkRecept
// 0x00773BB0 (thunk 124)
// 0x00773B64 (deleting thunk 124)
MoveFromTalkRecept::~MoveFromTalkRecept()
{
}

// 0x002CF988 slot 0x94
void MoveFromTalkRecept::Slot94()
{
    MoveFromTalkReceptBase::Slot94();
    m_Receiver.Update();
}

// 0x002E52E0 slot 0x100 | slot 0x0C of script::IFlowRecept
// 0x00773AA4 (thunk 124)
s32 MoveFromTalkRecept::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = IFlowRecept::OnBranch(index, node);
    if (result != RESULT_NONE) {
        return result;
    }
    if (node.GetId() == BRANCH_SAVE_RESULT) {
        if (node.GetParam() == 0) {
            if (m_SaveStep == 2) {
                *index = 0;
            } else {
                *index = 1;
            }
            result = RESULT_DONE;
        }
    } else if (node.GetId() == BRANCH_CONNECT_RESULT) {
        if (node.GetParam() == 0) {
            switch (m_ConnectStep) {
            case 2:
                *index = 0;
                break;
            case 4:
                *index = 2;
                break;
            default:
                *index = 1;
                break;
            }
            result = RESULT_DONE;
        }
    }
    return result;
}

// 0x002E4EB0 slot 0x104 | slot 0x10 of script::IFlowRecept
// 0x002E4EA8 (thunk 124)
s32 MoveFromTalkRecept::OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = IFlowRecept::OnEvent(flow, node);
    if (result != RESULT_NONE) {
        return result;
    }
    if (node.GetId() == EVENT_MESSAGE) {
        u16 low;
        u16 high;
        node.GetParams(&low, &high);
        switch (low) {
        case ACTION_CONNECT:
            if (IsFirstCall()) {
                StartConnect();
                m_EventState++;
            }
            result = RunMessageAction(11, "SYS_Network", &m_Action, true, true, 2);
            break;
        case ACTION_RECEIVE:
            if (IsFirstCall()) {
                StartReceive();
                m_EventState++;
            }
            result = RunMessageAction(13, "SYS_Network", &m_Action, true, true, 1);
            break;
        case ACTION_CANCEL:
            if (IsFirstCall() && m_Receiver.m_State != 0) {
                m_Receiver.Cancel();
            }
            if (m_Receiver.m_State == 0) {
                result = RESULT_DONE;
            } else {
                result = RESULT_WAIT;
            }
            break;
        }
    }
    return result;
}

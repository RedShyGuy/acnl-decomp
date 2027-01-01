#pragma once

#include "decomp.h"
#include "Other/dMigrationReceiver.h"
#include "Other/dMoveFromTalkReceptBase.h"
#include "Sv/dSvStepInner.h"
#include "sead/seadDelegateR.h"

// The talk of a move from another town: the events and branches of its flow receive the data and save it (the class
// name after the RTTI, all other names are ours)
// RTTI 18MoveFromTalkRecept @ 0x008CC868
// vtable 0x008F47C0 (vptr 0x008F47C8), offset_to_top 0, 66 entries
// vtable 0x008F48D0 (vptr 0x008F48D8), offset_to_top -124, 14 entries
class MoveFromTalkRecept : public ::MoveFromTalkReceptBase
{
public:
    enum
    {
        // the event (EVENT_MESSAGE) by its first parameter
        ACTION_CONNECT = 0,
        ACTION_RECEIVE = 1,
        ACTION_CANCEL = 2,

        BRANCH_SAVE_RESULT = 96,
        BRANCH_CONNECT_RESULT = 97,

        CONNECT_TIME = 1800,
    };

    // (inlined in ModuleVillage)
    MoveFromTalkRecept()
        : m_ConnectStep(0), m_ReceiveStep(0), m_Step444(0), m_SaveStep(0), m_ActionTimer(0),
          m_SaveRequest(SvStepInner::FLAG_KEEP_ERROR), m_pBuffer488(NULL), m_pBuffer48C(NULL), m_pBuffer490(NULL)
    {
    }
    virtual ~MoveFromTalkRecept(); // 0x002E5E24 slot 0x00 | slot vf_0x00 of script::ITalkRecept
    // 0x002E5DD8 slot 0x04 | slot vf_0x04 of script::ITalkRecept (deleting dtor)
    virtual void Slot94(); // 0x002CF988 slot 0x94
    virtual s32 OnBranch(u32* index, const libms::FlowNodeBranch& node); // 0x002E52E0 slot 0x100 | slot 0x0C of script::IFlowRecept
    virtual s32 OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x002E4EB0 slot 0x104 | slot 0x10 of script::IFlowRecept

    // the work of a frame during the messages (true: done)
    bool UpdateConnect(); // 0x002E539C
    bool UpdateReceive(); // 0x002E56FC

    MigrationReceiver m_Receiver;                         // 0x140
    sead::DelegateR<MoveFromTalkRecept, bool> m_Action; // 0x430 UpdateConnect or UpdateReceive
    s16 m_ConnectStep;                                    // 0x440 the step of UpdateConnect (2: connected)
    s16 m_ReceiveStep;                                    // 0x442 the step of UpdateReceive
    s16 m_Step444;                                        // 0x444
    s16 m_SaveStep;                                       // 0x446 (2: saved)
    s32 m_ActionTimer;                                          // 0x448 frames
    SvStepInner m_SaveRequest;                            // 0x450
    void* m_pBuffer488;                                   // 0x488
    void* m_pBuffer48C;                                   // 0x48C
    void* m_pBuffer490;                                   // 0x490

private:
    typedef sead::DelegateR<MoveFromTalkRecept, bool> Action;
    static void SetAction(Action* action, MoveFromTalkRecept* recept, const Action::MethodType& method)
    {
        action->mObject = recept;
        action->mMethod = method;
    }
    void StartConnect()
    {
        m_ActionTimer = CONNECT_TIME;
        m_ConnectStep = 0;
        SetAction(&m_Action, this, &MoveFromTalkRecept::UpdateConnect);
    }
    void StartReceive()
    {
        m_ActionTimer = CONNECT_TIME;
        m_ReceiveStep = 0;
        SetAction(&m_Action, this, &MoveFromTalkRecept::UpdateReceive);
    }
};
ASSERT_OFFSET(MoveFromTalkRecept, m_Receiver, 0x140);
ASSERT_OFFSET(MoveFromTalkRecept, m_Action, 0x430);
ASSERT_OFFSET(MoveFromTalkRecept, m_SaveRequest, 0x450);

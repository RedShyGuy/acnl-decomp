#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_Vector3.h"
#include "Other/dDemoActor.h"
#include "Other/dObjTalkRecept.h"
#include "Utl/dUtlBase.h"

// The sign at the entrance of the campground (class name after the RTTI, all other names are ours): it stands at the
// position of the campground (stage::GetAutoCampPosition) plus s_Offset and shows the message
// NPC_OBJ_COMMON_CAMPGROUND_SIGN of NPC_Obj_Common ("This is the <tag> campground.") when the player talks to it.
// Factory 0x007F281C.
// RTTI 24AcAutoCampEntrySignboard @ 0x008CCF58
// vtable 0x008F7494 (vptr 0x008F749C), offset_to_top 0, 37 entries
// vtable 0x008F7530 (vptr 0x008F7538), offset_to_top -104, 72 entries
// vtable 0x008F7658 (vptr 0x008F7660), offset_to_top -228, 14 entries
class AcAutoCampEntrySignboard : public ::UtlBase<DemoActor>, public ::ObjTalkRecept
{
public:
    // m_State
    enum State : u8
    {
        STATE_WAIT = 0, // nothing
        STATE_TALK = 1, // the talk runs (ObjTalkRecept::BeginAndStartTalk) until the demo ends
        STATE_NUM = 2,
    };
    // the functions of a state (begin, every frame, end)
    struct StateFuncs
    {
        void (AcAutoCampEntrySignboard::*begin)();
        void (AcAutoCampEntrySignboard::*calc)();
        void (AcAutoCampEntrySignboard::*end)();
    };

    AcAutoCampEntrySignboard(); // 0x003360A0
    ~AcAutoCampEntrySignboard() override; // 0x00336104 slot 0x00
    // 0x003360E8 slot 0x04 (deleting dtor)
    oml::framework::Result Calc() override; // 0x00336038 slot 0x24
    oml::framework::Result Draw() override; // 0x00336030 slot 0x30
    bool vf_0x48(DemoActor* actor) override { return true; } // 0x00726684 slot 0x48
    // the messages 2 and 4 start the talk
    void vf_0x50(u8 message, netgame::PlayerNo player) override; // 0x00336088 slot 0x50
    bool StartInitialize() override; // 0x00335EF4 slot 0x78
    oml::framework::Result UpdateInitialize() override; // 0x00335EEC slot 0x7C
    bool EndInitialize() override; // 0x00335E70 slot 0x80
    bool StartFinalize() override; // 0x00335F0C slot 0x84
    oml::framework::Result UpdateFinalize() override; // 0x00335F04 slot 0x88
    bool EndFinalize() override; // 0x00335EFC slot 0x8C
    // the message of the sign
    void SetupTalk() override; // 0x00335F14 slot 0x90

    DECOMP_NOINLINE void ChangeState(u8 state); // 0x00335F44
    void CalcWait(); // 0x00335FD4
    // the talk is released once it has ended; STATE_WAIT when the demo has ended too
    void CalcStateTalk(); // 0x00335FD8
    void EndWait(); // 0x00336024
    void EndStateTalk(); // 0x00336028
    void BeginWait(); // 0x0033602C

    static const StateFuncs s_StateFuncs[STATE_NUM];
    // the sign from the position of the campground
    static nn::math::VEC3 s_Offset;
    // the message of the sign (NpcObjCommonLabel)
    static s32 s_MessageNumber;

    u8 m_State; // 0x169 State (in the tail padding of ObjTalkRecept)
};
ASSERT_OFFSET(AcAutoCampEntrySignboard, m_State, 0x169);
ASSERT_SIZE(AcAutoCampEntrySignboard, 0x16C);

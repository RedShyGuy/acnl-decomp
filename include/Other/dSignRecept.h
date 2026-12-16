#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"

// The talk of AcSimpleTalk<SignRecept> (class name after the RTTI of ModuleOutdoor, the rest is ours). The class is in ModuleOutdoor
// (vtables and overrides); the main program builds it in the factory of the actor (inline constructor) and
// destroys it with the actor (implicit destructor, its copies are in dSignRecept.cpp of the module).
// vtable +0x923EC in ModuleOutdoor.cro, offset_to_top 0, 72 entries
// vtable +0x92514 in ModuleOutdoor.cro, offset_to_top -124, 14 entries
class SignRecept : public ::ObjTalkRecept
{
public:
    explicit SignRecept(DemoActor* actor) : ObjTalkRecept(actor), m_Unknown102(0) {}

    void GetTag17_5(script::IWord* word) override; // ModuleOutdoor.cro +0x00A0C0 slot 0x64
    void SetupTalk() override; // ModuleOutdoor.cro +0x00A09C slot 0x104
    s32 OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node) override; // ModuleOutdoor.cro +0x009F4C slot 0x10C
    s32 OnBranch(u32* index, const libms::FlowNodeBranch& node) override; // ModuleOutdoor.cro +0x00A028 slot 0x110

    u8 m_Unused101; // 0x101 (no code reads or writes it; ARMCC has m_Unknown102 behind it)
    u8 m_Unknown102; // 0x102 a flag the flow reads with the branch 96
};
ASSERT_SIZE(SignRecept, 0x104);

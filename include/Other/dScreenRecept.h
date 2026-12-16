#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"

// The talk of AcSimpleTalk<ScreenRecept> (class name after the RTTI of ModuleOutdoor, the rest is ours). The class is in ModuleOutdoor
// (vtables and overrides); the main program builds it in the factory of the actor (inline constructor) and
// destroys it with the actor (implicit destructor, its copies are in dScreenRecept.cpp of the module).
// vtable +0x93B68 in ModuleOutdoor.cro, offset_to_top 0, 72 entries
// vtable +0x93C90 in ModuleOutdoor.cro, offset_to_top -124, 14 entries
class ScreenRecept : public ::ObjTalkRecept
{
public:
    explicit ScreenRecept(DemoActor* actor) : ObjTalkRecept(actor), m_Unknown102(0) {}

    void SetupTalk() override; // ModuleOutdoor.cro +0x018608 slot 0x104
    s32 OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node) override; // ModuleOutdoor.cro +0x0182E8 slot 0x10C
    s32 OnBranch(u32* index, const libms::FlowNodeBranch& node) override; // ModuleOutdoor.cro +0x018480 slot 0x110

    u8 m_Unused101; // 0x101 (no code reads or writes it; ARMCC has m_Unknown102 behind it)
    u8 m_Unknown102; // 0x102
};
ASSERT_SIZE(ScreenRecept, 0x104);

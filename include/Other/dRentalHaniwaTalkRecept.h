#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"

// The talk of AcSimpleTalk<RentalHaniwaTalkRecept> (class name after the RTTI of ModuleOutdoor, the rest is ours). The class is in ModuleOutdoor
// (vtables and overrides); the main program builds it in the factory of the actor (inline constructor) and
// destroys it with the actor (implicit destructor, its copies are in dRentalHaniwaTalkRecept.cpp of the module).
// vtable +0x97BC0 in ModuleOutdoor.cro, offset_to_top 0, 72 entries
// vtable +0x97CE8 in ModuleOutdoor.cro, offset_to_top -124, 14 entries
class RentalHaniwaTalkRecept : public ::ObjTalkRecept
{
public:
    explicit RentalHaniwaTalkRecept(DemoActor* actor) : ObjTalkRecept(actor) {}

    void GetVoices(sead::CheckedArray<u8, 4>* voices) override; // ModuleOutdoor.cro +0x07E62C slot 0xF8
    void SetupTalk() override; // ModuleOutdoor.cro +0x05E82C slot 0x104
    s32 OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node) override; // ModuleOutdoor.cro +0x05E5F0 slot 0x10C
    s32 OnBranch(u32* index, const libms::FlowNodeBranch& node) override; // ModuleOutdoor.cro +0x05E7C8 slot 0x110
};
ASSERT_SIZE(RentalHaniwaTalkRecept, 0x104);

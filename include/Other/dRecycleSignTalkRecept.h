#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"

// The talk of AcSimpleTalk<RecycleSignTalkRecept> (class name after the RTTI of ModuleOutdoor, the rest is ours). The class is in ModuleOutdoor
// (vtables and overrides); the main program builds it in the factory of the actor (inline constructor) and
// destroys it with the actor (implicit destructor, its copies are in dRecycleSignTalkRecept.cpp of the module).
// vtable +0x97A4C in ModuleOutdoor.cro, offset_to_top 0, 72 entries
// vtable +0x97B74 in ModuleOutdoor.cro, offset_to_top -124, 14 entries
class RecycleSignTalkRecept : public ::ObjTalkRecept
{
public:
    explicit RecycleSignTalkRecept(DemoActor* actor) : ObjTalkRecept(actor) {}

    void GetWord2AC(script::IWord* word, u32 index, u32 subIndex) override; // ModuleOutdoor.cro +0x05E418 slot 0x4C
    void OnBegin(u8 value) override; // ModuleOutdoor.cro +0x05E414 slot 0xA0
    void SetupTalk() override; // ModuleOutdoor.cro +0x05E51C slot 0x104
};
ASSERT_SIZE(RecycleSignTalkRecept, 0x104);

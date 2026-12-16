#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"

// The talk of AcSimpleTalk<MuseumListRecept> (class name after the RTTI of ModuleDowntown, the rest is ours). The class is in ModuleDowntown
// (vtables and overrides); the main program builds it in the factory of the actor (inline constructor) and
// destroys it with the actor (implicit destructor, its copies are in dMuseumListRecept.cpp of the module).
// vtable +0x12A0C in ModuleDowntown.cro, offset_to_top 0, 72 entries
// vtable +0x12B34 in ModuleDowntown.cro, offset_to_top -124, 14 entries
class MuseumListRecept : public ::ObjTalkRecept
{
public:
    explicit MuseumListRecept(DemoActor* actor) : ObjTalkRecept(actor) {}

    void GetWord2AC(script::IWord* word, u32 index, u32 subIndex) override; // ModuleDowntown.cro +0x002574 slot 0x4C
    void SetupTalk() override; // ModuleDowntown.cro +0x00262C slot 0x104
    s32 OnBranch(u32* index, const libms::FlowNodeBranch& node) override; // ModuleDowntown.cro +0x002468 slot 0x110
};
ASSERT_SIZE(MuseumListRecept, 0x104);

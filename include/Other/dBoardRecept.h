#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"

// The talk of AcSimpleTalk<BoardRecept> (class name after the RTTI of ModuleOutdoor, the rest is ours). The class is in ModuleOutdoor
// (vtables and overrides); the main program builds it in the factory of the actor (inline constructor) and
// destroys it with the actor (implicit destructor, its copies are in dBoardRecept.cpp of the module).
// vtable +0x92900 in ModuleOutdoor.cro, offset_to_top 0, 72 entries
// vtable +0x92A28 in ModuleOutdoor.cro, offset_to_top -124, 14 entries
class BoardRecept : public ::ObjTalkRecept
{
public:
    explicit BoardRecept(DemoActor* actor) : ObjTalkRecept(actor) {}

    void SetupTalk() override; // ModuleOutdoor.cro +0x00CCA8 slot 0x104
};
ASSERT_SIZE(BoardRecept, 0x104);

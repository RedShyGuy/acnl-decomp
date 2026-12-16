#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"

// The talk of AcSimpleTalk<NpcWanderTalkRecept> (class name after the RTTI of ModuleOutdoor, the rest is ours). The class is in ModuleOutdoor
// (vtables and overrides); the main program builds it in the factory of the actor (inline constructor) and
// destroys it with the actor (implicit destructor, its copies are in dNpcWanderTalkRecept.cpp of the module).
// vtable +0x977E8 in ModuleOutdoor.cro, offset_to_top 0, 72 entries
// vtable +0x97910 in ModuleOutdoor.cro, offset_to_top -124, 14 entries
class NpcWanderTalkRecept : public ::ObjTalkRecept
{
public:
    explicit NpcWanderTalkRecept(DemoActor* actor) : ObjTalkRecept(actor) {}

    void OnBegin(u8 value) override; // ModuleOutdoor.cro +0x05D9F4 slot 0xA0
    void SetupTalk() override; // ModuleOutdoor.cro +0x05DA24 slot 0x104
};
ASSERT_SIZE(NpcWanderTalkRecept, 0x104);

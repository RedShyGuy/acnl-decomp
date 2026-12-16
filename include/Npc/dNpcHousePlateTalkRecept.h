#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"

// The talk of AcSimpleTalk<NpcHousePlateTalkRecept> (class name after the RTTI of ModuleOutdoor, the rest is ours). The class is in ModuleOutdoor
// (vtables and overrides); the main program builds it in the factory of the actor (inline constructor) and
// destroys it with the actor (implicit destructor, its copies are in dNpcHousePlateTalkRecept.cpp of the module).
// vtable +0x97D28 in ModuleOutdoor.cro, offset_to_top 0, 72 entries
// vtable +0x97E50 in ModuleOutdoor.cro, offset_to_top -124, 14 entries
class NpcHousePlateTalkRecept : public ::ObjTalkRecept
{
public:
    explicit NpcHousePlateTalkRecept(DemoActor* actor) : ObjTalkRecept(actor) {}

    void OnBegin(u8 value) override; // ModuleOutdoor.cro +0x05E8AC slot 0xA0
    void SetupTalk() override; // ModuleOutdoor.cro +0x05E8DC slot 0x104
};
ASSERT_SIZE(NpcHousePlateTalkRecept, 0x104);

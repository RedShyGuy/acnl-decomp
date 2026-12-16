#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"

// The talk of AcSimpleTalk<ServeTimeRecept> (class name after the RTTI of ModuleOutdoor, the rest is ours). The class is in ModuleOutdoor
// (vtables and overrides); the main program builds it in the factory of the actor (inline constructor) and
// destroys it with the actor (implicit destructor, its copies are in dServeTimeRecept.cpp of the module).
// vtable +0x95B90 in ModuleOutdoor.cro, offset_to_top 0, 72 entries
// vtable +0x95CB8 in ModuleOutdoor.cro, offset_to_top -124, 14 entries
class ServeTimeRecept : public ::ObjTalkRecept
{
public:
    explicit ServeTimeRecept(DemoActor* actor) : ObjTalkRecept(actor), m_Unknown104(-1) {}

    void OnBegin(u8 value) override; // ModuleOutdoor.cro +0x0351A0 slot 0xA0
    void SetupTalk() override; // ModuleOutdoor.cro +0x035220 slot 0x104

    s32 m_Unknown104; // 0x104 (-1 at the start)
};
ASSERT_SIZE(ServeTimeRecept, 0x108);

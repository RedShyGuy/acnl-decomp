#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"

// The talk of the brochure (AcSimpleTalk<BrochureTalkRecept>, the message actor of AcBrochure; class name after the
// RTTI, the rest is ours): the flow OBJ_Brochure.
// RTTI 18BrochureTalkRecept @ 0x008CC728
// vtable 0x008F3EA8 (vptr 0x008F3EB0), offset_to_top 0, 72 entries
// vtable 0x008F3FD0 (vptr 0x008F3FD8), offset_to_top -124, 14 entries
class BrochureTalkRecept : public ::ObjTalkRecept
{
public:
    explicit BrochureTalkRecept(DemoActor* actor) : ObjTalkRecept(actor) {}
    // 0x00773A9C (thunk)
    // 0x00773A88 (deleting thunk)
    // 0x002D6C0C slot 0x04 (deleting dtor)
    virtual ~BrochureTalkRecept() {} // 0x002D6C1C slot 0x00
    void SetupTalk(); // 0x002D6BEC slot 0x104
};
ASSERT_SIZE(BrochureTalkRecept, 0x104);

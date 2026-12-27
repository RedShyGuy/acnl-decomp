#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"
#include "sead/seadFixedSafeString.h"

// The talk of AcVersatilePlate (class name after the RTTI, the rest is ours): the message m_Number of the talk file
// m_File, which the creator of the actor sets (AcVersatilePlate::SetMessage; e.g. the signs of BsIndoorPlateMgr).
// RTTI 24VersatilePlateTalkRecept @ 0x008CD030
// vtable 0x008F7948 (vptr 0x008F7950), offset_to_top 0, 72 entries
// vtable 0x008F7A70 (vptr 0x008F7A78), offset_to_top -124, 14 entries
class VersatilePlateTalkRecept : public ::ObjTalkRecept
{
public:
    explicit VersatilePlateTalkRecept(DemoActor* actor); // 0x0033EF4C
    // 0x0033EFD0 (deleting dtor)
    // 0x00773DC8 (thunk)
    // 0x00773DA4 (deleting thunk)
    virtual ~VersatilePlateTalkRecept() {} // 0x0033EFF4 slot 0x00
    // 0x0033EFD0 slot 0x04 (deleting dtor)
    // the file m_File and, with an actor, the message m_Number, if the file is set
    void SetupTalk(); // 0x0033EEE8 slot 0x104

    sead::FixedSafeString<32> m_File; // 0x104
    s32 m_Number;                     // 0x130
};
ASSERT_SIZE(VersatilePlateTalkRecept, 0x134);

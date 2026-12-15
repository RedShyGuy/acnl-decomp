#pragma once

#include "decomp.h"

class AcInsectFieldBase;
class SvFgName;

// The insect that a player caught with the net (AcPlayer +0x884; the insect points back to it with
// AcInsectFieldBase::m_pCatcher; the functions lie in the code of AcInsectFieldBase; names are ours)
struct InsectCatcher
{
    InsectCatcher() : pInsect(NULL) {}

    // the slot takes insect (checkState: not while the state of the insect (slot 0x8C) is 1, 3 or 4); the insect is
    // shown (BsShowMgr::RequestInsect; in the net game it waits for the host first)
    void Catch(AcInsectFieldBase* insect, bool checkState); // 0x002C2F64
    // the item of the insect (SvFgName::NAME_EMPTY without one)
    SvFgName GetItem() const; // 0x002C2F40
    // BsShowMgr::GetInsectStep of the insect (InsectPacket::STEP_REFUSE without one or when it is stopped)
    u8 GetShowStep() const; // 0x002C3030

    AcInsectFieldBase* pInsect; // 0x0
};
ASSERT_SIZE(InsectCatcher, 0x4);

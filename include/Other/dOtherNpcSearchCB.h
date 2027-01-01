#pragma once

#include "decomp.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgr_NpcForeachFunction.h"
class AcNpc;

// RTTI 16OtherNpcSearchCB @ 0x008CC380
// vtable 0x008F2BA0 (vptr 0x008F2BA8), offset_to_top 0, 1 entries
class OtherNpcSearchCB : public ::BsNpcMgr::NpcForeachFunction
{
public:
    OtherNpcSearchCB(); // ctor address unknown
    // a villager of another villager index sets m_IsFound (names are ours)
    virtual void Invoke(AcNpc* npc); // 0x0010B520 slot 0x00 (Thumb)

    s32 m_VillagerIndex; // 0x04 the villager index of the search
    bool m_IsFound;      // 0x08
};
ASSERT_SIZE(OtherNpcSearchCB, 0xC);

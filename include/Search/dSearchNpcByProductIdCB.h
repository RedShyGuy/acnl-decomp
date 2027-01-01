#pragma once

#include "decomp.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgr_NpcForeachFunction.h"

// RTTI 22SearchNpcByProductIdCB @ 0x008CCE44
// vtable 0x008F6C4C (vptr 0x008F6C54), offset_to_top 0, 1 entries
class SearchNpcByProductIdCB : public ::BsNpcMgr::NpcForeachFunction
{
public:
    SearchNpcByProductIdCB(); // ctor address unknown
    // finds the villager of the id whose record is got the ordinary way (NpcInfo netKind 0)
    virtual void Invoke(AcNpc* npc); // 0x0010BACD slot 0x00

    u32 m_ProductId; // 0x04 compared with NpcInfo::villager.id (name after the class)
    AcNpc* m_pNpc;   // 0x08 the found NPC
};

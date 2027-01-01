#pragma once

#include "decomp.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgr_NpcForeachFunction.h"

namespace npcutil {
// RTTI N7npcutil11NpcSearchCBE @ 0x008D3F94
// vtable 0x0090BD90 (vptr 0x0090BD98), offset_to_top 0, 1 entries
class NpcSearchCB : public ::BsNpcMgr::NpcForeachFunction
{
public:
    NpcSearchCB(); // ctor address unknown
    // the villager of the villager index is kept in m_pNpc (names are ours)
    virtual void Invoke(AcNpc* npc); // 0x0062D4A0 slot 0x00

    s32 m_VillagerIndex; // 0x04 the villager index of the search
    AcNpc* m_pNpc;       // 0x08
};
ASSERT_SIZE(NpcSearchCB, 0xC);
} // namespace npcutil

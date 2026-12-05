#pragma once

#include "decomp.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgr_NpcForeachFunction.h"

// RTTI 25NpcCalcMtxRequestFunction @ 0x008CD060
// vtable 0x008F7CC4 (vptr 0x008F7CCC), offset_to_top 0, 1 entries
// Asks every NPC to compute its matrices again (the flag 0x80 of AcNpc+0xB06; names of the slot ours).
class NpcCalcMtxRequestFunction : public ::BsNpcMgr::NpcForeachFunction
{
public:
    NpcCalcMtxRequestFunction() {}
    void Invoke(AcNpc* npc) override; // 0x0033F9EC slot 0x00
};

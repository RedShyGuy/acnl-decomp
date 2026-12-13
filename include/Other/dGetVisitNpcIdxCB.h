#pragma once

#include "decomp.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgr_NpcForeachFunction.h"

// RTTI 16GetVisitNpcIdxCB @ 0x008CC320
// vtable 0x008F29E8 (vptr 0x008F29F0), offset_to_top 0, 1 entries
class GetVisitNpcIdxCB : public ::BsNpcMgr::NpcForeachFunction
{
public:
    // (inline in AcNpcNml::TalkRcpt::Func64C57C; names are ours)
    explicit GetVisitNpcIdxCB(s32 houseIndex) : m_HouseIndex(houseIndex), m_VisitorIndex(-1) {}
    // an NPC that is not identified by a villager id (m_Info.kind) with a villager index other than the one of the
    // house becomes the visitor
    virtual void Invoke(AcNpc* npc) override; // 0x002B8638 slot 0x00

    s32 m_HouseIndex;   // 0x4 the villager of the house (stage::GetNpcHouseIndex)
    s32 m_VisitorIndex; // 0x8 (-1: none)
};
ASSERT_SIZE(GetVisitNpcIdxCB, 0xC);

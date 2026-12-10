#pragma once

#include "decomp.h"
#include "Road/dRoadSearch.h"
#include "Road/dRoadSearchForeachNodeCB.h"

// The units a NPC cannot stand on become blocked before it looks for a place away from a new building (AcNpc::OnBuild;
// class name after the RTTI, all other names are ours).
// RTTI 27NpcBuildStrcEscapeForeachCB @ 0x008CD0EC
// vtable 0x008F80B8 (vptr 0x008F80C0), offset_to_top 0, 1 entries
class NpcBuildStrcEscapeForeachCB : public ::RoadSearchForeachNodeCB
{
public:
    // (inline)
    explicit NpcBuildStrcEscapeForeachCB(RoadSearch<IRootLocateRelative>* search) : m_pSearch(search) {}
    void Call(RoadSearchNode* node) override; // 0x00343114 slot 0x00

    RoadSearch<IRootLocateRelative>* m_pSearch; // 0x4
};
ASSERT_SIZE(NpcBuildStrcEscapeForeachCB, 0x8);

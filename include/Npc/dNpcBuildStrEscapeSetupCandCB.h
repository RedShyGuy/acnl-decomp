#pragma once

#include "decomp.h"
#include "Road/dRoadSearch.h"
#include "Road/dRoadSearchSetupCandCB.h"

// The candidates of the place of a NPC away from a new building are the units outside of the building (AcNpc::OnBuild;
// class name after the RTTI, all other names are ours).
// RTTI 28NpcBuildStrEscapeSetupCandCB @ 0x008CD118
// vtable 0x008F812C (vptr 0x008F8134), offset_to_top 0, 1 entries
class NpcBuildStrEscapeSetupCandCB : public ::RoadSearchSetupCandCB
{
public:
    // (inline) the units of the building (inside of x0..x1 and z0..z1, the edges excluded)
    NpcBuildStrEscapeSetupCandCB(s32 x0, s32 z0, s32 x1, s32 z1) : m_X0(x0), m_Z0(z0), m_X1(x1), m_Z1(z1) {}
    bool Call(const RoadSearchNode* node) override; // 0x00343B4C slot 0x00

    s32 m_X0; // 0x04
    s32 m_Z0; // 0x08
    s32 m_X1; // 0x0C
    s32 m_Z1; // 0x10
};
ASSERT_SIZE(NpcBuildStrEscapeSetupCandCB, 0x14);

#pragma once

#include "decomp.h"
#include "Ac/dAcNpc.h"
#include "Road/dRoadSearch.h"
#include "Road/dRoadSearchSetupCandCB.h"

// The candidates of a place to wander to are the units at least radius away from the center in x or z (class name
// after the RTTI, all other names are ours).
// RTTI N5AcNpc18WanderSearchCandCBE @ 0x008D2558
// vtable 0x00907408 (vptr 0x00907410), offset_to_top 0, 1 entries
class AcNpc::WanderSearchCandCB : public ::RoadSearchSetupCandCB
{
public:
    // (inline)
    WanderSearchCandCB(s32 x, s32 z, s32 radius) : m_X(x), m_Z(z), m_Radius(radius) {}
    bool Call(const RoadSearchNode* node) override; // 0x00579C60 slot 0x00

    s32 m_X;      // 0x04 the center
    s32 m_Z;      // 0x08
    s32 m_Radius; // 0x0C
};
ASSERT_SIZE(AcNpc::WanderSearchCandCB, 0x10);

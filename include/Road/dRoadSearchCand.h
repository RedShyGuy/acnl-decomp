#pragma once

#include "decomp.h"
#include "Road/dRoadSearch.h"
#include "Road/dRoadSearchCandCore.h"

// a grid of W x H nodes with its candidates (TRoot: IRootLocateZero or IRootLocateRelative; names other than the class
// and Cand are ours)
// Instantiations found in the binary:
//   RoadSearchCand<11, 11, IRootLocateRelative>::Cand  typeinfo 0x008CD9E8  vtable 0x008FB43C
//   RoadSearchCand<15, 15, IRootLocateRelative>::Cand  typeinfo 0x008CD9F4  vtable 0x008FB44C
//   RoadSearchCand<16, 16, IRootLocateRelative>::Cand  typeinfo 0x008CDA0C  vtable 0x008FB46C
//   RoadSearchCand<16, 16, IRootLocateZero>::Cand  typeinfo 0x008CDA00  vtable 0x008FB45C
//   RoadSearchCand<9, 9, IRootLocateRelative>::Cand  typeinfo 0x008CDA18  vtable 0x008FB47C
template <s32 W, s32 H, typename TRoot>
class RoadSearchCand : public RoadSearchCandBase<TRoot>
{
public:
    // the candidates of the grid with their bits
    class Cand : public RoadSearchCandCore
    {
    public:
        // (inline)
        Cand() : RoadSearchCandCore(W, H, m_Bits) {}

        u32 m_Bits[(W * H + 31) / 32];
    };

    // (inline; the root of a relative grid gets its bounds)
    RoadSearchCand() : RoadSearchCandBase<TRoot>(W, H, m_Nodes, &m_Cand) { this->SetupBounds(W, H); }

    RoadSearchNode m_Nodes[W * H];
    Cand m_Cand;
};

#pragma once

#include "decomp.h"
#include "Search/dSearchCandXZCore.h"

// the candidates of the grid of a RoadSearchCand (index = z * width + x from the root of the grid); a place is a
// candidate when the filter function allows it (without one: never; names are ours)
// RTTI 18RoadSearchCandCore @ 0x008CC8B0
class RoadSearchCandCore : public ::SearchCandXZCore
{
public:
    // the filter: x, z on the grid and the user data
    typedef bool (*FilterFunc)(s32 x, s32 z, void* userData);

    // (inline)
    RoadSearchCandCore(s32 width, s32 height, u32* bits)
        : SearchCandXZCore(width, height, bits), m_pFilter(NULL), m_pUserData(NULL), m_Unknown24(0), m_Unknown28(0)
    {
    }

    // (the copy of all RoadSearchCand<...>::Cand)
    bool IsCandidateXZ(s32 x, s32 z) override; // 0x002E6098 slot 0x04

    FilterFunc m_pFilter; // 0x1C
    void* m_pUserData;    // 0x20
    u32 m_Unknown24;      // 0x24
    u32 m_Unknown28;      // 0x28
};
ASSERT_SIZE(RoadSearchCandCore, 0x2C);

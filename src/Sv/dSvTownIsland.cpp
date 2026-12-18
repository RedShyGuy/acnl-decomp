// The island part of the town data (SvTownDataUnk1CA92, Sv/dSvTown.h; the same block is the island map that the
// multiplayer sends, netgame::GetIslandMap).
#include "Sv/dSvTown.h"

// 0x0072419C (name is ours)
SvStrc* SvTownDataUnk1CA92::GetBuilding(u32 index)
{
    if (index < ISLAND_BUILDING_NUM) {
        return &islandBuildings[index];
    }
    return &islandBuildings[0];
}

#include "Sv/dSvTown.h"

#include "script/dScriptExtern.h"

// The ranks of the four town groups of walls, carpets and furniture (SvTownData::unk_0xEE28; names are ours).

namespace {
const u32 KIND_NUM = 3;
const u32 GROUP_NUM = 4;
} // namespace

// 0x0088F78C
const u8 SvTownDataUnkEE28::s_RandomRanks[24] = {
    0x1B, 0x1E, 0x27, 0x2D, 0x36, 0x39, 0x4B, 0x4E, 0x63, 0x6C, 0x72, 0x78,
    0x87, 0x8D, 0x93, 0x9C, 0xB1, 0xB4, 0xC6, 0xC9, 0xD2, 0xD8, 0xE1, 0xE4,
};

// 0x001B2038 (name is ours)
void SvTownDataUnkEE28::Validate()
{
    for (u32 i = 0; i < KIND_NUM; i++) {
        u32 seen[GROUP_NUM] = {0, 0, 0, 0};
        // every rank stores itself: 0 + 1 + 2 + 3 only when each rank is there once
        for (u32 bits = ranks[i]; bits != 0; bits >>= 2) {
            const u32 rank = bits & 3;
            seen[rank] = rank;
        }
        if (seen[0] + seen[1] + seen[2] + seen[3] != 6) {
            ranks[i] = DEFAULT_RANKS;
        }
    }
}

// 0x001B20B4 (name is ours)
void SvTownDataUnkEE28::InitRandom()
{
    for (u32 i = 0; i < KIND_NUM; i++) {
        ranks[i] = s_RandomRanks[GetRandom(24)];
    }
}

// 0x001B20E8
void SvTownDataUnkEE28::Init()
{
    ranks[0] = 0;
    ranks[1] = 0;
    ranks[2] = 0;
}

// 0x001B20FC
SvTownDataUnkEE28::SvTownDataUnkEE28(const SvTownDataUnkEE28& other)
{
    ranks[0] = other.ranks[0];
    ranks[1] = other.ranks[1];
    ranks[2] = other.ranks[2];
}

#pragma once

#include "decomp.h"

namespace math {
class Random;
} // namespace math

// RTTI 14SearchCandCore @ 0x008CBD94
// vtable 0x008F0730 (vptr 0x008F0738), offset_to_top 0, 1 entries
//
// A set of candidates 0..num-1 as a bit field: candidates are removed and one of the rest is picked at random. The
// derived classes hold the bits (SearchCand<N>). Member and function names are ours.
class SearchCandCore
{
public:
    SearchCandCore(); // (placeholder for the derived classes that are not decompiled yet)
    SearchCandCore(s32 num, u32* bits); // 0x00306FF8
    // whether the candidate may be picked (the derived classes filter)
    virtual bool IsCandidate(s32 index); // 0x00276058 slot 0x00

    // all candidates again / none
    void Reset(); // 0x00306EA8
    void Clear(); // 0x00306E84
    // the places for which IsCandidate holds become candidates
    void AddCandidates(); // 0x003070B8
    // a candidate is added / removed
    void Add(s32 index); // 0x00276014
    void Remove(s32 index); // 0x003071A8
    // a random one of the remaining candidates (none: -1)
    s32 Pick(); // 0x00306F8C
    // (copies in the shared area) the n-th remaining candidate (none: -1) / a random one of the remaining candidates
    // with the given random numbers (none: -1)
    s32 GetNth(s32 n) const; // 0x00719970
    s32 Pick(math::Random* random); // 0x007199C8
    // (a copy in the shared area) whether the index is still a candidate
    DECOMP_NOINLINE bool IsSet(s32 index) const; // 0x00719A40

    s32 m_Num;        // 0x04
    s32 m_WordNum;    // 0x08 the words of the bits
    u32* m_pBits;     // 0x0C
    s32 m_RestNum;    // 0x10 the remaining candidates
};
ASSERT_SIZE(SearchCandCore, 0x14);

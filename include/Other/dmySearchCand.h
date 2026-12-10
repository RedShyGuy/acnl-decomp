#pragma once

#include "decomp.h"
#include "Search/dSearchCandCore.h"

// Instantiations found in the binary:
//   mySearchCand<256>  typeinfo 0x008CB850  vtable 0x008EE930
// a class of the talks with the layout of SearchCand<N>: the candidates 0..N-1 with their bits (member names are ours)
template <int N>
class mySearchCand : public SearchCandCore
{
public:
    // (inline)
    mySearchCand() : SearchCandCore(N, m_Bits) {}

    u32 m_Bits[(N + 31) / 32]; // 0x14
};

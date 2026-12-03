#pragma once

#include "decomp.h"
#include "sead/hostio/seadNode.h"

// the host I/O node of the confetti (an instance in dBsWeatherPaper.cpp)
// RTTI 21BsWeatherPaperHioNode @ 0x008CCCC0
// vtable 0x008F6120 (vptr 0x008F6128), offset_to_top 0, 1 entries
class BsWeatherPaperHioNode : public ::sead::hostio::Node
{
public:
    BsWeatherPaperHioNode() {}
    // (the code is shared with other nodes)
};
ASSERT_SIZE(BsWeatherPaperHioNode, 0x4);

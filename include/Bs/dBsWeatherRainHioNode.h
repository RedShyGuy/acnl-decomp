#pragma once

#include "decomp.h"
#include "sead/hostio/seadNode.h"

// the host I/O node of the rain (an instance in dBsWeatherRain.cpp)
// RTTI 20BsWeatherRainHioNode @ 0x008CCB40
// vtable 0x008F5754 (vptr 0x008F575C), offset_to_top 0, 1 entries
class BsWeatherRainHioNode : public ::sead::hostio::Node
{
public:
    BsWeatherRainHioNode() {}
    // (the code is shared with other nodes)
};
ASSERT_SIZE(BsWeatherRainHioNode, 0x4);

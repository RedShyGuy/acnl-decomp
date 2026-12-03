#pragma once

#include "decomp.h"
#include "sead/hostio/seadNode.h"

// the host I/O node of the snow (an instance in dBsWeatherSnow.cpp)
// RTTI 20BsWeatherSnowHioNode @ 0x008CCB4C
// vtable 0x008F5760 (vptr 0x008F5768), offset_to_top 0, 1 entries
class BsWeatherSnowHioNode : public ::sead::hostio::Node
{
public:
    BsWeatherSnowHioNode() {}
    // (the code is shared with other nodes)
};
ASSERT_SIZE(BsWeatherSnowHioNode, 0x4);

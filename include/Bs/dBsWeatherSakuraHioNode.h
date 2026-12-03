#pragma once

#include "decomp.h"
#include "sead/hostio/seadNode.h"

// the host I/O node of the cherry petals (an instance in dBsWeatherSakura.cpp)
// RTTI 22BsWeatherSakuraHioNode @ 0x008CCDC8
// vtable 0x008F6A14 (vptr 0x008F6A1C), offset_to_top 0, 1 entries
class BsWeatherSakuraHioNode : public ::sead::hostio::Node
{
public:
    BsWeatherSakuraHioNode() {}
    // (the code is shared with other nodes)
};
ASSERT_SIZE(BsWeatherSakuraHioNode, 0x4);

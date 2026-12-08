#pragma once

#include "decomp.h"
#include "Other/dBase.h"

// Adds the Mii models (cfl) to the scene every frame. Class name after the RTTI.
// RTTI 5BsCfl @ 0x008CD2A4
// vtable 0x008F89FC (vptr 0x008F8A04), offset_to_top 0, 16 entries
class BsCfl : public ::Base
{
public:
    BsCfl(); // 0x0057C8D4
    virtual ~BsCfl(); // 0x0057C8FC slot 0x00
    // 0x0057C8EC slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x0057C8BC slot 0x0C
    oml::framework::Result Finalize() override; // 0x0057C8CC slot 0x18
    oml::framework::Result Calc() override; // 0x0057C8C4 slot 0x24
    oml::framework::Result Draw() override; // 0x0057C8AC slot 0x30
};

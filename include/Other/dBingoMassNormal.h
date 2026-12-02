#pragma once

#include "decomp.h"
#include "Other/dBingoMassBase.h"

// A field of the bingo card with a number (class name from the RTTI, all other names are ours).
// RTTI 15BingoMassNormal @ 0x008CBEC0
// vtable 0x008F11FC (vptr 0x008F1204), offset_to_top 0, 6 entries
class BingoMassNormal : public ::BingoMassBase
{
public:
    // (the entry 0x00283C4C loads the vptr of the base first)
    BingoMassNormal(); // 0x00283C4C (name after the RTTI)
    ~BingoMassNormal() override; // 0x00283D24 slot 0x00
    // 0x00283CB8 slot 0x04 (deleting dtor)
    void Setup(ssys::ma::lyt::ArcResAccReader* reader) override; // 0x00283B38 slot 0x08
};

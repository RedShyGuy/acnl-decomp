#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSpPostOffice.h"

// vtable +0x65A68 in ModuleIndoor.cro, offset_to_top 0, 89 entries
class AcNpcSpPeriko : public ::AcNpcSpPostOffice
{
public:
    class TalkRecept;
    AcNpcSpPeriko(); // ModuleIndoor.cro +0x0126C0 (import thunk 0x001506D8)
    virtual ~AcNpcSpPeriko(); // ModuleIndoor.cro +0x0127AC slot 0x00
};

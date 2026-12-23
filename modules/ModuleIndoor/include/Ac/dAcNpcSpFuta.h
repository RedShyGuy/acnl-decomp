#pragma once

#include "decomp.h"
#include "Ac/dAcNpcSp.h"

// vtable +0x65548 in ModuleIndoor.cro, offset_to_top 0, 89 entries
class AcNpcSpFuta : public ::AcNpcSp
{
public:
    class TalkRecept;
    AcNpcSpFuta(); // ModuleIndoor.cro +0x009254 (import thunk 0x00150558)
    virtual ~AcNpcSpFuta(); // ModuleIndoor.cro +0x00944C slot 0x00
};

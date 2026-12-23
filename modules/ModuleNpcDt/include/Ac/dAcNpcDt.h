#pragma once

#include "decomp.h"
#include "Ac/dAcNpcNml.h"

// vtable +0x873C in ModuleNpcDt.cro, offset_to_top 0, 105 entries
class AcNpcDt : public ::AcNpcNml
{
public:
    class DtTalkRcpt;
    AcNpcDt(); // ModuleNpcDt.cro +0x006644 (import thunk 0x00150DB0)
    virtual ~AcNpcDt(); // ModuleNpcDt.cro +0x006940 slot 0x00
    virtual oml::framework::Result Initialize(); // ModuleNpcDt.cro +0x007618 slot 0x0C
    virtual oml::framework::Result Finalize(); // ModuleNpcDt.cro +0x0076B4 slot 0x18
    virtual bool Unk0(); // ModuleNpcDt.cro +0x006A10 slot 0x3C
};

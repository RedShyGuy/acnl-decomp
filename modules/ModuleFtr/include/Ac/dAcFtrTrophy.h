#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// vtable +0x260D4 in ModuleFtr.cro, offset_to_top 0, 74 entries
// vtable +0x26204 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x2621C in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x26344 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrTrophy : public ::AcFtr
{
public:
    virtual ~AcFtrTrophy(); // ModuleFtr.cro +0x005148 slot 0x00
    virtual void vf_0x10C(); // ModuleFtr.cro +0x004F1C slot 0x10C
    virtual void vf_0x110(); // ModuleFtr.cro +0x004F30 slot 0x110
    virtual void vf_0x114(); // ModuleFtr.cro +0x004D64 slot 0x114
    virtual void vf_0x118(); // ModuleFtr.cro +0x004FC4 slot 0x118
    virtual void vf_0x11C(); // ModuleFtr.cro +0x005018 slot 0x11C
    virtual void vf_0x120(); // ModuleFtr.cro +0x004F70 slot 0x120
    virtual void vf_0x124(); // ModuleFtr.cro +0x004E2C slot 0x124
};
ASSERT_SIZE(AcFtrTrophy, 0x838);

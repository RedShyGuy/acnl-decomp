#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"
#include "ftr/dBaseModelResLoader.h"

// vtable +0x26384 in ModuleFtr.cro, offset_to_top 0, 74 entries
// vtable +0x264B4 in ModuleFtr.cro, offset_to_top -104, 4 entries
// vtable +0x264CC in ModuleFtr.cro, offset_to_top -176, 72 entries
// vtable +0x265F4 in ModuleFtr.cro, offset_to_top -300, 14 entries
class AcFtrBromide : public ::AcFtr
{
public:
    virtual ~AcFtrBromide(); // ModuleFtr.cro +0x005D20 slot 0x00
    virtual void vf_0x10C(); // ModuleFtr.cro +0x00F50C slot 0x10C
    virtual void vf_0x110(); // ModuleFtr.cro +0x0051C4 slot 0x110
    virtual void vf_0x114(); // ModuleFtr.cro +0x005408 slot 0x114
    virtual void vf_0x118(); // ModuleFtr.cro +0x0052C0 slot 0x118
    virtual void vf_0x11C(); // ModuleFtr.cro +0x00552C slot 0x11C
    virtual void vf_0x120(); // ModuleFtr.cro +0x00541C slot 0x120
    virtual void vf_0x124(); // ModuleFtr.cro +0x005790 slot 0x124

    // the members of the module class are not known yet; the factory sizes and constructs them
    u8 m_Unknown834[0x4];
    ftr::BaseModelResLoader m_BaseModelResLoader838; // 0x838 (constructed by the factory)
};
ASSERT_OFFSET(AcFtrBromide, m_BaseModelResLoader838, 0x838);
ASSERT_SIZE(AcFtrBromide, 0x940);

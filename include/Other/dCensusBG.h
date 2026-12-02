#pragma once

#include "decomp.h"
#include "Other/dInOutAnimation.h"
#include "Other/dInOutWindow.h"

// The background window of the census (CensusWindow): its layout with the small in/out animations. Class name from the
// RTTI, all other names are ours.
// RTTI 8CensusBG @ 0x008CD4D8
// vtable 0x008F9BB8 (vptr 0x008F9BC0), offset_to_top 0, 13 entries
class CensusBG : public ::InOutWindow
{
public:
    // (inline in CensusWindow)
    CensusBG() {}
    // 0x006A3738 (deleting dtor)
    ~CensusBG() override; // 0x006A375C slot 0x00
    void Setup(const InitArg& arg) override; // 0x002B8030 slot 0x28

    InOutAnimation m_InOut;                    // 0x1B0
};
ASSERT_OFFSET(CensusBG, m_InOut, 0x1B0);
ASSERT_SIZE(CensusBG, 0x20C);

#pragma once

#include "decomp.h"
#include "Ac/dAcNpc.h"

// vtable +0x11E60 in ModuleTour.cro, offset_to_top 0, 89 entries
class AcNpcTour : public ::AcNpc
{
public:
    class TourTalkRcpt;
    AcNpcTour(); // ModuleTour.cro +0x00CE14 (import thunk 0x00150E10)
    virtual ~AcNpcTour(); // ModuleTour.cro +0x00CED8 slot 0x00
    u8 m_UnknownB0C[0x780]; // 0xB0C the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcNpcTour, 0x128C);

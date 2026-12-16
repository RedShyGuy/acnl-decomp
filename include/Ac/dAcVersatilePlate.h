#pragma once

#include "decomp.h"
#include "Ac/dAcSimpleTalk.h"
#include "Other/dVersatilePlateTalkRecept.h"

// An object that shows a message its creator sets (class name after the RTTI, the rest is ours; e.g. the signs of
// BsIndoorPlateMgr). Built in the factory Process::Create (zeroed memory, implicit constructor).
// RTTI 16AcVersatilePlate @ 0x008CC1A8
// vtable 0x008F22B4 (vptr 0x008F22BC), offset_to_top 0, 37 entries
class AcVersatilePlate : public ::AcSimpleTalk<VersatilePlateTalkRecept>
{
public:
    virtual ~AcVersatilePlate(); // 0x002AA304 slot 0x00
    // 0x002AA2CC slot 0x04 (deleting dtor)
    // the unit of the position (x in the high byte, z in the low byte)
    u16 GetActorIndex() override; // 0x0071D820 slot 0x90

    // the text of the sign: the message number of the talk file
    void SetMessage(const char* file, s32 number); // 0x002AA2A4
};
ASSERT_SIZE(AcVersatilePlate, 0x1AC);

#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "Utl/dUtlBase.h"

// The signs of some rooms (class name after the RTTI, the rest is ours): when the room is built it creates AcVersatilePlate
// actors with a text (the floor guide in T.I.Y. and the T&T Emporium, the sign of Leif's garden corner, the sign to the
// second floor of the museum) and AcVersatileFlow actors with a message flow (the board of the train station).
// RTTI 16BsIndoorPlateMgr @ 0x008CC1BC
// vtable 0x008F2350 (vptr 0x008F2358), offset_to_top 0, 22 entries
class BsIndoorPlateMgr : public ::UtlBase<Base>
{
public:
    // a sign at a fixed place: a text (message file and number) or a message flow (file only)
    struct Sign
    {
        nn::math::VEC3_ position;   // 0x00
        math::Angle16 rotationY;    // 0x0C
        const char* file;           // 0x10
        u32 number;                 // 0x14
    };

    BsIndoorPlateMgr(); // 0x002AAB18
    virtual ~BsIndoorPlateMgr(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Calc() override; // 0x002AAB10 slot 0x24
    oml::framework::Result Draw() override; // 0x002AAB08 slot 0x30
    bool StartInitialize() override; // 0x002AAAE8 slot 0x40
    oml::framework::Result UpdateInitialize() override; // 0x002AAAB8 slot 0x44
    bool EndInitialize() override; // 0x002AA6E4 slot 0x48
    bool StartFinalize() override; // 0x002AAB00 slot 0x4C
    oml::framework::Result UpdateFinalize() override; // 0x002AAAF8 slot 0x50
    bool EndFinalize() override; // 0x002AAAF0 slot 0x54

    // the sign to the second floor in the museum entrance (while the museum shop is open)
    static Sign s_MuseumSigns[1];
    // the board of the train station (a message flow)
    static Sign s_StationSigns[1];
};
ASSERT_SIZE(BsIndoorPlateMgr::Sign, 0x18);

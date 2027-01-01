#pragma once

#include "decomp.h"
#include "ssys/ma/dVec3.h"

class AcPikoHanObj;

// The functions of AcPikoHanObj (ModuleTour) that BsPikoHanObjMgr calls through the import thunks of static.crs (names
// are ours, meanings unknown), and the members it reads (the class is not in the main program).
void Func150070(AcPikoHanObj* obj, u8 player); // 0x00150070 (ModuleTour +0x007338) a hit
void Func150078(AcPikoHanObj* obj); // 0x00150078 (ModuleTour +0x001968) the start of phase 2
void Func150080(AcPikoHanObj* obj); // 0x00150080 (ModuleTour +0x001A1C) the start of phase 4
void Func150088(AcPikoHanObj* obj); // 0x00150088 (ModuleTour +0x001934) back to phase 0
bool Func150090(AcPikoHanObj* obj, const ssys::ma::Vec3* center, u32 unknown,
                f32 radius); // 0x00150090 (ModuleTour +0x0016FC)
void Func150098(AcPikoHanObj* obj, s32 frames, s32 mode, s32 value, s32 offset); // 0x00150098 (ModuleTour +0x001C74)

struct PikoHanObjFields
{
    u8 _unk000[0x7C];
    s32 state;          // 0x07C
    u8 _unk080[0x1A2 - 0x80];
    u16 unknown1A2;     // 0x1A2 frames used up in state 5 before the counter goes on
};

#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"

// the members of AcSimpleTalkBase that BsIndoorPlateMgr sets on its signs (the class is not decompiled yet; names are ours)
struct SimpleTalkFields
{
    u8 _unk000[0x6C];
    u8 flags6C;        // 0x6C BsIndoorPlateMgr sets bit 1 and clears bit 2
    u8 _unk06D[3];
    f32 talkRange;     // 0x70 the unit size * 1.5 (DemoActor::m_ReachDistanceSq gets its square)
    u16 unknown74;     // 0x74 0x2000
};

// a locator of the room model of ModuleIndoor (names are ours): its position and rotation
struct IndoorLocator
{
    nn::math::VEC3 position;     // 0x00
    math::Angle16Vec3 rotation;  // 0x0C
};

// (ModuleIndoor, through the import thunk of static.crs; name is ours) the locator of the name in the room model of the
// view manager (Func285104); false: none
bool Func1500E8(void* viewMgr, IndoorLocator* locator, const char* name); // 0x001500E8 (ModuleIndoor +0x01E458)

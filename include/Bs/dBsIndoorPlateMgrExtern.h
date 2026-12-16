#pragma once

#include "decomp.h"
#include "math/dAngle16.h"
#include "nn/math/math_Vector3.h"

// a locator of the room model of ModuleIndoor (names are ours): its position and rotation
struct IndoorLocator
{
    nn::math::VEC3 position;     // 0x00
    math::Angle16Vec3 rotation;  // 0x0C
};

// (ModuleIndoor, through the import thunk of static.crs; name is ours) the locator of the name in the room model of the
// view manager (Func285104); false: none
bool Func1500E8(void* viewMgr, IndoorLocator* locator, const char* name); // 0x001500E8 (ModuleIndoor +0x01E458)

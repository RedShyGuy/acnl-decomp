#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"

// The functions of the game that BsHandItem calls (not decompiled yet; the name is ours).

// three values of the user data name (from index on) of the resource at object + 0x3F0 (object: AcNpc + 0xB4); false: none
bool Func7195A8(const void* object, nn::math::VEC3* out, const char* name, s32 index); // 0x007195A8

#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"

// The parts of the game that BsStrcCatalog uses (not decompiled yet; names after the addresses).

// the name of the model of a structure (the folder and the file under Strc/fobj or Strc/sobj)
const char* Func5CA20C(u8 structure); // 0x005CA20C
// how a structure is shown in the catalog (table 0x0088D72C: x, z, the rotation in degrees and the scale; y is -488 for
// the bridges; nothing for 252 and above)
void Func5CAD7C(nn::math::VEC3* position, s16* rotation, f32* scale, u8 structure); // 0x005CAD7C

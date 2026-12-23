#pragma once

#include "decomp.h"

namespace sead {
// Instantiations found in the binary:
//   sead::BaseVec3<int>  typeinfo 0x008D2188
// The components of a Vector3 (the base of Vector3 after its RTTI). As a plain aggregate it can be
// initialized constantly, like the direction tables of ptcl in .rodata. (Member names are ours.)
template <typename T0>
class BaseVec3
{
public:
    T0 x;
    T0 y;
    T0 z;
};
} // namespace sead

#pragma once

#include "decomp.h"

namespace sead {
namespace hostio {
// RTTI N4sead6hostio13LifeCheckableE @ 0x008D20E4
class LifeCheckable
{
public:
    LifeCheckable() {}
    // the one slot of the vtables of all host I/O nodes (65 classes: the HioNodes of the game, the sead managers, the
    // sound subsets, ptcl); every one of them points to this copy, which returns 1 (meaning unknown; name is ours)
    virtual bool vf_0x00() { return true; } // 0x0074EE78
};
} // namespace hostio
} // namespace sead

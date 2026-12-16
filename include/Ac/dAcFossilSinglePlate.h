#pragma once

#include "decomp.h"
#include "Ac/dAcSimpleTalk.h"
#include "Other/dFossilSinglePlateTalkRecept.h"

// The plate of the single fossils in the museum (class name after the RTTI of ModuleMusFossil, the rest is ours). The class is in ModuleMusFossil (vtable,
// destructor, overrides); the main program builds it in the factory Process::Create (zeroed memory, implicit
// constructor; the talk through the import thunk of its constructor).
// The slots 0x0C..0x44 are the code of AcFossilPartsPlate (armlink folded the identical copies).
// vtable +0x2478 in ModuleMusFossil.cro, offset_to_top 0, 37 entries
class AcFossilSinglePlate : public ::AcSimpleTalk<FossilSinglePlateTalkRecept>
{
public:
    virtual ~AcFossilSinglePlate(); // ModuleMusFossil.cro +0x000B08 slot 0x00
    // ModuleMusFossil.cro +0x000AE4 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // ModuleMusFossil.cro +0x001178 slot 0x0C
    oml::framework::Result Finalize() override; // ModuleMusFossil.cro +0x001214 slot 0x18
    u32 GetTypeMask() override; // ModuleMusFossil.cro +0x000E98 slot 0x3C
    void OnThrownBeanLand(const nn::math::VEC3* position) override; // ModuleMusFossil.cro +0x000E14 slot 0x40
    u32 vf_0x44() override; // ModuleMusFossil.cro +0x000EA0 slot 0x44
    u16 GetActorIndex() override; // ModuleMusFossil.cro +0x000E54 slot 0x90
};
ASSERT_SIZE(AcFossilSinglePlate, 0x198);

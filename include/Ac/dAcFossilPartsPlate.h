#pragma once

#include "decomp.h"
#include "Ac/dAcSimpleTalk.h"
#include "Other/dFossilPartsPlateTalkRecept.h"

// The plate of the fossils made of parts in the museum (class name after the RTTI of ModuleMusFossil, the rest is ours). The class is in ModuleMusFossil (vtable,
// destructor, overrides); the main program builds it in the factory Process::Create (zeroed memory, implicit
// constructor; the talk through the import thunk of its constructor).
// vtable +0x23DC in ModuleMusFossil.cro, offset_to_top 0, 37 entries
class AcFossilPartsPlate : public ::AcSimpleTalk<FossilPartsPlateTalkRecept>
{
public:
    virtual ~AcFossilPartsPlate(); // ModuleMusFossil.cro +0x000A9C slot 0x00
    // ModuleMusFossil.cro +0x000A58 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // ModuleMusFossil.cro +0x001178 slot 0x0C
    oml::framework::Result Finalize() override; // ModuleMusFossil.cro +0x001214 slot 0x18
    u32 GetTypeMask() override; // ModuleMusFossil.cro +0x000E98 slot 0x3C
    void OnThrownBeanLand(const nn::math::VEC3* position) override; // ModuleMusFossil.cro +0x000E14 slot 0x40
    u32 vf_0x44() override; // ModuleMusFossil.cro +0x000EA0 slot 0x44
    u16 GetActorIndex() override; // ModuleMusFossil.cro +0x000E18 slot 0x90
};
ASSERT_SIZE(AcFossilPartsPlate, 0x180);

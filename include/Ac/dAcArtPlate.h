#pragma once

#include "decomp.h"
#include "Ac/dAcSimpleTalk.h"
#include "Other/dArtPlateTalkRecept.h"

// The plate of the pictures and sculptures in the museum (class name after the RTTI of ModuleMuseum, the rest is ours). The class is in ModuleMuseum (vtable,
// destructor, overrides); the main program builds it in the factory Process::Create (zeroed memory, implicit
// constructor; the talk through the import thunk of its constructor).
// vtable +0x3284 in ModuleMuseum.cro, offset_to_top 0, 37 entries
class AcArtPlate : public ::AcSimpleTalk<ArtPlateTalkRecept>
{
public:
    virtual ~AcArtPlate(); // ModuleMuseum.cro +0x0004F4 slot 0x00
    // ModuleMuseum.cro +0x0004D0 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // ModuleMuseum.cro +0x002C34 slot 0x0C
    oml::framework::Result Finalize() override; // ModuleMuseum.cro +0x002CD0 slot 0x18
    u32 GetTypeMask() override; // ModuleMuseum.cro +0x0027B8 slot 0x3C
    void OnThrownBeanLand(const nn::math::VEC3* position) override; // ModuleMuseum.cro +0x0026FC slot 0x40
    u32 vf_0x44() override; // ModuleMuseum.cro +0x0027C0 slot 0x44
    u16 GetActorIndex() override; // ModuleMuseum.cro +0x002774 slot 0x90
};
ASSERT_SIZE(AcArtPlate, 0x198);

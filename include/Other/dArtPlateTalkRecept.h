#pragma once

#include "decomp.h"
#include "Other/dMuseumPlateBaseTalkRecept.h"

// The talk of the plates of the pictures and sculptures in the museum (AcArtPlate; class name after the RTTI of
// ModuleMuseum, the rest is ours). The class is in ModuleMuseum; the main program builds it through the import thunk of
// the constructor. The destructor is implicit (its copies in the module: +0x001D38, deleting +0x0024F8, thunks
// +0x0027DC/+0x0027C8).
// vtable +0x3480 in ModuleMuseum.cro, offset_to_top 0, 72 entries
// vtable +0x35A8 in ModuleMuseum.cro, offset_to_top -124, 14 entries
class ArtPlateTalkRecept : public ::MuseumPlateBaseTalkRecept
{
public:
    explicit ArtPlateTalkRecept(DemoActor* actor); // ModuleMuseum.cro +0x0024D8 (import thunk 0x00150480)

    void OnPageEnd(u8 value) override; // ModuleMuseum.cro +0x002410 slot 0xA4
};
ASSERT_SIZE(ArtPlateTalkRecept, 0x120);

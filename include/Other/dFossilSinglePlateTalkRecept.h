#pragma once

#include "decomp.h"
#include "Other/dMuseumPlateBaseTalkRecept.h"

// The talk of the plates of the single fossils in the museum (AcFossilSinglePlate; class name after the RTTI of
// ModuleMusFossil, the rest is ours). The class is in ModuleMusFossil (the base is imported from ModuleMuseum); the main
// program builds it through the import thunk of the constructor. The destructor is implicit (its copies in the module:
// +0x000E08, deleting +0x000DF8, thunks +0x000F18/+0x000F04).
// vtable +0x267C in ModuleMusFossil.cro, offset_to_top 0, 65 entries
// vtable +0x27A4 in ModuleMusFossil.cro, offset_to_top -124, 14 entries
class FossilSinglePlateTalkRecept : public ::MuseumPlateBaseTalkRecept
{
public:
    explicit FossilSinglePlateTalkRecept(DemoActor* actor); // ModuleMusFossil.cro +0x000DD8 (import thunk 0x00150BA0)

    void OnPageEnd(u8 value) override; // ModuleMusFossil.cro +0x000D54 slot 0xA4
};
ASSERT_SIZE(FossilSinglePlateTalkRecept, 0x120);

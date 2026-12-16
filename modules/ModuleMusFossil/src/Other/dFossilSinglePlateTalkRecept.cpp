#include "Other/dFossilSinglePlateTalkRecept.h"

// ModuleMusFossil.cro +0x000DD8
// 0x00150BA0 (import thunk)
FossilSinglePlateTalkRecept::FossilSinglePlateTalkRecept(DemoActor* actor) : MuseumPlateBaseTalkRecept(actor)
{
}

// (the destructor is implicit; its copies in the module)
// ModuleMusFossil.cro +0x000E08 slot 0x00
// ModuleMusFossil.cro +0x000DF8 (deleting dtor)
// ModuleMusFossil.cro +0x000F18 (thunk)
// ModuleMusFossil.cro +0x000F04 (deleting thunk)

// ModuleMusFossil.cro +0x000D54 slot 0xA4
void FossilSinglePlateTalkRecept::OnPageEnd(u8 value)
{
}

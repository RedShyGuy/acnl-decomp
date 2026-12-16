#include "Other/dArtPlateTalkRecept.h"

// ModuleMuseum.cro +0x0024D8
// 0x00150480 (import thunk)
ArtPlateTalkRecept::ArtPlateTalkRecept(DemoActor* actor) : MuseumPlateBaseTalkRecept(actor)
{
}

// (the destructor is implicit; its copies in the module)
// ModuleMuseum.cro +0x001D38 slot 0x00
// ModuleMuseum.cro +0x0024F8 (deleting dtor)
// ModuleMuseum.cro +0x0027DC (thunk)
// ModuleMuseum.cro +0x0027C8 (deleting thunk)

// ModuleMuseum.cro +0x002410 slot 0xA4
void ArtPlateTalkRecept::OnPageEnd(u8 value)
{
}

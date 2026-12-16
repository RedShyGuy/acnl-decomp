#include "Other/dBrochureTalkRecept.h"

// 0x002D6C1C slot 0x00
// 0x002D6C0C (deleting dtor)
// 0x00773A9C (thunk)
// 0x00773A88 (deleting thunk)
BrochureTalkRecept::~BrochureTalkRecept()
{
    // empty (in the original too)
}

// 0x002D6BEC slot 0x104
void BrochureTalkRecept::SetupTalk()
{
    SetStart("OBJ_Brochure", "OBJ_Brochure");
}

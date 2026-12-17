#pragma once

// The item select menu of a gyroid (Haniwa) furniture: ModuleFtr (AcFtrHaniwa) imports both functions (names are ours).

#include "decomp.h"

struct SvFgName;

namespace ftr {

// opens the item select menu 31 with the pocket items that FilterHaniwa allows (false if the menu was not created)
bool OpenHaniwaMenu(); // 0x001BA3C4
// the item chosen in that menu (SvFgName::s_Empty if none); clears BsMenuMgr::s_DisabledPocketSlots
void GetHaniwaMenuResult(SvFgName* item); // 0x001BA350

} // namespace ftr

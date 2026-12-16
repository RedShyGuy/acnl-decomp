#include "Ac/dAcFtrChair.h"
#include "Player/player_Extern.h"

// (in a file of its own: GCC folds the table into AcFtrChair::UpdateSitDown otherwise)
// 0x0083F6E0
const u8 AcFtrChair::s_EntryKindOfSide[3] = {
    Unknown9C9FD4Entry::KIND_FRONT,
    Unknown9C9FD4Entry::KIND_LEFT,
    Unknown9C9FD4Entry::KIND_RIGHT,
};

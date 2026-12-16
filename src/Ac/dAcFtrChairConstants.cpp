#include "Ac/dAcFtrChair.h"
#include "ftr/dFtrApi.h"
#include "ftr/dFtrApi.h"

// (in a file of its own: GCC folds the table into AcFtrChair::UpdateSitDown otherwise)
// 0x0083F6E0
const u8 AcFtrChair::s_EntryKindOfSide[3] = {
    ftr::Touch::SIDE_FRONT,
    ftr::Touch::SIDE_LEFT,
    ftr::Touch::SIDE_RIGHT,
};

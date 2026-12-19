#include "Other/dRandomPlacer.h"

// (own file: GCC would fold the table into RandomPlacer::UpdateCount)

// 0x008667F4
const u8 RandomPlacer::s_NibbleBitCounts[16] = {0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4};

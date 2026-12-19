#include "decomp.h"

// The weights of the three values that the campground picks every day (SvCampground::unk_0x14[0..2], UpdateCampgroundDay; the
// meaning of the values 0..7 is unknown). In an own file, else GCC folds the table into the code.

// 0x008903F0
extern const s32 g_CampgroundWeights[3][8] = {
    {0, 60, 60, 20, 10, 20, 10, 10},
    {0, 20, 40, 0, 20, 20, 60, 60},
    {0, 60, 60, 0, 0, 0, 0, 0},
};

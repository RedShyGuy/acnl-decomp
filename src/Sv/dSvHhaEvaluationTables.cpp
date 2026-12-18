#include "Sv/dSvPlayer.h"

// The point limits of the evaluation of the Happy Home Academy (own file, otherwise GCC folds them into
// SvHhaEvaluation::SetHousePoints).

// 0x0088F6BC
const u32 SvHhaEvaluation::s_AwardPoints[SvHhaEvaluation::AWARD_NUM + 1] = {
    0, 10000, 20000, 30000, 50000, 70000, 90000, 100000, 150000,
};

// 0x0088F6E0
const u32 SvHhaEvaluation::s_GoldExteriorPoints[SvHhaEvaluation::GOLD_EXTERIOR_NUM + 1] = {
    0, 300000, 500000, 700000, 900000, 1100000,
};

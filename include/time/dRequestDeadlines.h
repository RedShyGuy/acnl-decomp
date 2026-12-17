#pragma once

#include "decomp.h"
#include "nn/fnd/fnd_DateTime.h"

// The deadlines of the requests of SvPlayerUnk8D5C (Func7578D8 0x007578D8): the kind unk_0xA (0..8) picks a function
// that turns the date of the request into the date it ends; NULL (kind 7) keeps the date. The functions only compute
// dates; what the kinds are in the game is not known (all names are ours).
namespace time {

typedef nn::fnd::DateTimeParameters (*RequestDeadlineFunc)(const nn::fnd::DateTimeParameters& base);

// the next full hour, the one after it from minute 50 on
nn::fnd::DateTimeParameters GetNextFullHourDeadline(const nn::fnd::DateTimeParameters& base); // 0x00181390
// 12:00 before 10:00, 18:00 before 16:00, else the next midnight
nn::fnd::DateTimeParameters GetNextNoonOrEveningDeadline(const nn::fnd::DateTimeParameters& base); // 0x0018244C
// the next midnight
nn::fnd::DateTimeParameters GetNextMidnightDeadline(const nn::fnd::DateTimeParameters& base); // 0x00181110
// the start of the next game day (6:00; the game day begins at 6:00)
nn::fnd::DateTimeParameters GetNextGameDayDeadline(const nn::fnd::DateTimeParameters& base); // 0x00183DA8
// the midnight after the next one
nn::fnd::DateTimeParameters GetSecondMidnightDeadline(const nn::fnd::DateTimeParameters& base); // 0x00181B58
// the start of the game day three days later (6:00)
nn::fnd::DateTimeParameters GetThirdGameDayDeadline(const nn::fnd::DateTimeParameters& base); // 0x001830A0
// twelve hours later (seconds dropped)
nn::fnd::DateTimeParameters GetHalfDayDeadline(const nn::fnd::DateTimeParameters& base); // 0x00181AFC
// seven days later (seconds dropped)
nn::fnd::DateTimeParameters GetWeekDeadline(const nn::fnd::DateTimeParameters& base); // 0x00180CA0

// by the kind (SvPlayerUnk8D5C::unk_0xA)
static const u32 REQUEST_DEADLINE_KIND_NUM = 9;
extern const RequestDeadlineFunc s_RequestDeadlineFuncs[REQUEST_DEADLINE_KIND_NUM];

} // namespace time

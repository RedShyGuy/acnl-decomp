#include "script/dTalkInsert.h"

#include "script/dStrCommonLabel.h"
#include "script/dStrWeekLabel.h"

// The tables of TalkInsert (a file of their own, else GCC folds them into the code).

namespace script {
// 0x00891732
const u8 TalkInsert::s_WeekStrings[7] = {STR_WEEK_SUNDAY, STR_WEEK_MONDAY, STR_WEEK_TUESDAY, STR_WEEK_WEDNESDAY,
                                         STR_WEEK_THURSDAY,
                                          STR_WEEK_FRIDAY, STR_WEEK_SATURDAY};
// 0x00891710
const u8 TalkInsert::s_SeasonStrings[4] = {STR_COMMON_SPRING, STR_COMMON_SUMMER, STR_COMMON_FALL, STR_COMMON_WINTER};
} // namespace script

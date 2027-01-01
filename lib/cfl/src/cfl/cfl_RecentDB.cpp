#include "cfl/cfl_RecentDB.h"

// removes an entry of the order
// 0x002B7530 | nintendogs:bytes [tier B]
s32 CFLiRecentDBFile::DeleteIndex(int index)
{
    s32 result = CFL_RESULT_INVALID_ARGUMENT;
    if (0 <= index && index < num) {
        num--;
        for (int i = index; i < num; i++) {
            order[i] = order[i + 1];
        }
        order[num] = 0;
        result = CFL_RESULT_SUCCESS;
    }
    return result;
}

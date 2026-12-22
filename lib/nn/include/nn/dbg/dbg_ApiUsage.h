#pragma once

// A call that some functions make on their first steps: (0, id), the id 0x04000xxx is different at each
// place. The function is empty in this program; armlink replaced every call with a nop, only the
// loads of the arguments are left. What it recorded is unknown (all names are ours).

#include "types.h"

namespace nn {
namespace dbg {
namespace detail {
// the ids, named after the function that passes them (numbered in the order of the calls)
enum ApiUsageId {
    API_USAGE_INIT_LOCALE_1 = 0x04000000,
    API_USAGE_INIT_LOCALE_2 = 0x04000027,
    API_USAGE_MW_QR_DECODER = 0x04000048,
    API_USAGE_MW_QR_ENCODER = 0x0400005E,
    API_USAGE_NEX_UTILITY_CLIENT = 0x04000091,
    API_USAGE_NEX_GLOBAL_VARIABLES = 0x040000AE,
    API_USAGE_PIA_COMMON_1 = 0x040000C8,
    API_USAGE_PIA_COMMON_2 = 0x040000E2,
    API_USAGE_PIA_INET = 0x04000103,
    API_USAGE_PIA_LOCAL = 0x04000122,
    API_USAGE_PIA_SESSION = 0x04000142,
    API_USAGE_PIA_TRANSPORT = 0x04000164,
    API_USAGE_CAMERA_ACTIVATE = 0x04000188,
    API_USAGE_CAMERA_INITIALIZE = 0x040001A6,
    API_USAGE_FS_SECURE_VALUE_1 = 0x040001C6,
    API_USAGE_FS_SECURE_VALUE_3 = 0x040001E9,
    API_USAGE_FS_SECURE_VALUE_2 = 0x04000213,
    API_USAGE_NFP_INITIALIZE = 0x04000238,
    API_USAGE_OS_RUN_ON_SNAKE = 0x0400024B,
    API_USAGE_OS_EXT_APPLICATION = 0x04000267,
    API_USAGE_RO_INITIALIZE = 0x04000290,
    API_USAGE_NEX_MATCH_MAKING_CLIENT = 0x04000306,
    API_USAGE_NW_FONT = 0x04000323,
    API_USAGE_NW_LYT_INITIALIZE = 0x04000342,
    API_USAGE_CX_DEFLATE = 0x04000375,
};

void RecordApiUsage(s32 unknown, bit32 id);
} // namespace detail
} // namespace dbg
} // namespace nn

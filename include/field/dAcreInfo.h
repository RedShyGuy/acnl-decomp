#pragma once

#include "decomp.h"
#include "field/dFieldTypes.h"
#include "Sv/dSvBgName.h"

class BgInfo;

// The ground block (acre) of a block of a field and its two kinds (all names are ours).
struct AcreInfo {
    // the kinds of BG_NAME_NONE
    static const u8 KIND_NONE = 120;
    static const u8 KIND2_NONE = 21;

    AcreInfo(s32 blockX, s32 blockZ, FieldName field); // 0x005CFE8C

    /* 0x0 */ BgInfo* bg;
    /* 0x4 */ u16 acre; // SvBgName
    /* 0x6 */ u8 kind;  // Func6060E8
    /* 0x7 */ u8 kind2; // Func6060F8
};
ASSERT_SIZE(AcreInfo, 0x8);

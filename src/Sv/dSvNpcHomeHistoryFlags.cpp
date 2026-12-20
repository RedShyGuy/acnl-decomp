#include "Sv/dSvNpc.h"
#include "libms/FlowNodeBranch.h"

// The bit fields of SvNpcHomeHistory at 0xB6 that the talk of the villagers reads and writes by the index of the field
// (the code 0x001DFB08..0x001E0680; all names are ours).

namespace {
// (inline) a value is added to a field: a result above max becomes max for a positive value and 0 for a negative one
template <u32 MAX>
DECOMP_ALWAYS_INLINE u32 AddClamped(u32 current, s32 value)
{
    u32 result = current + value;
    if (result > MAX) {
        result = value > 0 ? MAX : 0;
    }
    return result;
}
} // namespace

// 0x001DFB08 (name is ours; no caller in code.bin)
void SvNpcHomeHistoryFlags::SetUnk0x0_6(bool on)
{
    unk_0x0_6 = on;
}

// 0x001DFB20 (name is ours; no caller in code.bin)
void SvNpcHomeHistoryFlags::AddUnk0x0_0(s32 value)
{
    unk_0x0_0 = AddClamped<7>(unk_0x0_0, value);
}

// 0x001DFB54 (name is ours; no caller in code.bin)
void SvNpcHomeHistoryFlags::AddUnk0x3_1(s32 value)
{
    unk_0x3_1 = AddClamped<255>(unk_0x3_1, value);
}

// 0x001DFBA4 (name is ours; no caller in code.bin)
void SvNpcHomeHistoryFlags::AddUnk0x4_1(s32 value)
{
    unk_0x4_1 = AddClamped<7>(unk_0x4_1, value);
}

// 0x001DFBD8 (name is ours; no caller in code.bin)
void SvNpcHomeHistoryFlags::AddUnk0x0_3(s32 value)
{
    unk_0x0_3 = AddClamped<7>(unk_0x0_3, value);
}

// 0x001DFC0C (name is ours; no caller in code.bin)
void SvNpcHomeHistoryFlags::SetUnk0x6_7(bool on)
{
    unk_0x6_7 = on;
}

// 0x001DFC24 (name is ours; no caller in code.bin)
void SvNpcHomeHistoryFlags::AddUnk0x4_4(s32 value)
{
    unk_0x4_4 = AddClamped<7>(unk_0x4_4, value);
}

// 0x001DFC58 (name is ours)
void SvNpcHomeHistoryFlags::ResetAll()
{
    for (u32 i = 0; i < FIELD_NUM; i++) {
        Reset(i);
    }
}

// 0x001DFF60 (name is ours)
bool SvNpcHomeHistoryFlags::AddValue(u32 index, s32 value)
{
    switch (index) {
    case 0:
        unk_0x0_0 = AddClamped<7>(unk_0x0_0, value);
        break;
    case 1:
        unk_0x0_3 = AddClamped<7>(unk_0x0_3, value);
        break;
    case 5:
        unk_0x1_1 = AddClamped<14>(unk_0x1_1, value);
        break;
    case 6:
        unk_0x1_5 = AddClamped<14>(unk_0x1_5, value);
        break;
    case 9:
        unk_0x2_3 = AddClamped<7>(unk_0x2_3, value);
        break;
    case 10:
        unk_0x2_6 = AddClamped<7>(unk_0x2_6, value);
        break;
    case 11:
        unk_0x3_1 = AddClamped<255>(unk_0x3_1, value);
        break;
    case 12:
        unk_0x4_1 = AddClamped<7>(unk_0x4_1, value);
        break;
    case 13:
        unk_0x4_4 = AddClamped<7>(unk_0x4_4, value);
        break;
    case 21:
        unk_0x5_6 = AddClamped<3>(unk_0x5_6, value);
        break;
    default:
        return false;
    }
    return true;
}

// 0x001E0224 (name is ours)
bool SvNpcHomeHistoryFlags::SetValue(u32 index, u32 value)
{
    switch (index) {
    case 0:
        unk_0x0_0 = value;
        break;
    case 1:
        unk_0x0_3 = value;
        break;
    case 2:
        unk_0x0_6 = value != 0;
        break;
    case 3:
        unk_0x0_7 = value != 0;
        break;
    case 4:
        unk_0x1_0 = value != 0;
        break;
    case 5:
        unk_0x1_1 = value;
        break;
    case 6:
        unk_0x1_5 = value;
        break;
    case 7:
        unk_0x2_1 = value != 0;
        break;
    case 8:
        unk_0x2_2 = value != 0;
        break;
    case 9:
        unk_0x2_3 = value;
        break;
    case 10:
        unk_0x2_6 = value;
        break;
    case 11:
        unk_0x3_1 = value;
        break;
    case 12:
        unk_0x4_1 = value;
        break;
    case 13:
        unk_0x4_4 = value;
        break;
    case 14:
        unk_0x4_7 = value != 0;
        break;
    case 15:
        unk_0x5_0 = value != 0;
        break;
    case 16:
        unk_0x5_1 = value != 0;
        break;
    case 17:
        unk_0x5_2 = value != 0;
        break;
    case 18:
        unk_0x5_3 = value != 0;
        break;
    case 19:
        unk_0x5_4 = value != 0;
        break;
    case 20:
        unk_0x5_5 = value != 0;
        break;
    case 21:
        unk_0x5_6 = value;
        break;
    case 22:
        unk_0x6_0 = value != 0;
        break;
    case 23:
        unk_0x6_1 = value != 0;
        break;
    case 24:
        unk_0x6_2 = value != 0;
        break;
    case 25:
        unk_0x6_3 = value != 0;
        break;
    case 26:
        unk_0x6_4 = value != 0;
        break;
    case 27:
        unk_0x6_5 = value != 0;
        break;
    case 28:
        unk_0x6_6 = value != 0;
        break;
    case 29:
        unk_0x6_7 = value != 0;
        break;
    case 30:
        unk_0x7_0 = value != 0;
        break;
    case 31:
        unk_0x7_1 = value != 0;
        break;
    case 32:
        unk_0x7_2 = value != 0;
        break;
    case 33:
        unk_0x7_3 = value != 0;
        break;
    case 34:
        unk_0x7_4 = value != 0;
        break;
    case 35:
        unk_0x7_5 = value != 0;
        break;
    case 36:
        unk_0x7_6 = value != 0;
        break;
    case 37:
        unk_0x7_7 = value != 0;
        break;
    case 38:
        unk_0x8_0 = value != 0;
        break;
    case 39:
        unk_0x8_1 = value != 0;
        break;
    case 40:
        unk_0x8_2 = value != 0;
        break;
    default:
        return false;
    }
    return true;
}

// 0x0070FDD0 (name is ours)
s32 SvNpcHomeHistoryFlags::GetValue(u32 index) const
{
    switch (index) {
    case 0:
        return unk_0x0_0;
    case 1:
        return unk_0x0_3;
    case 2:
        return unk_0x0_6;
    case 3:
        return unk_0x0_7;
    case 4:
        return unk_0x1_0;
    case 5:
        return unk_0x1_1;
    case 6:
        return unk_0x1_5;
    case 7:
        return unk_0x2_1;
    case 8:
        return unk_0x2_2;
    case 9:
        return unk_0x2_3;
    case 10:
        return unk_0x2_6;
    case 11:
        return unk_0x3_1;
    case 12:
        return unk_0x4_1;
    case 13:
        return unk_0x4_4;
    case 14:
        return unk_0x4_7;
    case 15:
        return unk_0x5_0;
    case 16:
        return unk_0x5_1;
    case 17:
        return unk_0x5_2;
    case 18:
        return unk_0x5_3;
    case 19:
        return unk_0x5_4;
    case 20:
        return unk_0x5_5;
    case 21:
        return unk_0x5_6;
    case 22:
        return unk_0x6_0;
    case 23:
        return unk_0x6_1;
    case 24:
        return unk_0x6_2;
    case 25:
        return unk_0x6_3;
    case 26:
        return unk_0x6_4;
    case 27:
        return unk_0x6_5;
    case 28:
        return unk_0x6_6;
    case 29:
        return unk_0x6_7;
    case 30:
        return unk_0x7_0;
    case 31:
        return unk_0x7_1;
    case 32:
        return unk_0x7_2;
    case 33:
        return unk_0x7_3;
    case 34:
        return unk_0x7_4;
    case 35:
        return unk_0x7_5;
    case 36:
        return unk_0x7_6;
    case 37:
        return unk_0x7_7;
    case 38:
        return unk_0x8_0;
    case 39:
        return unk_0x8_1;
    case 40:
        return unk_0x8_2;
    default:
        return -1;
    }
}

namespace {
// the branches of the flows of the villagers on the fields (names are ours)
enum HistoryBranch
{
    BRANCH_FIELD_IS_1 = 108,
    BRANCH_FIELD_0_AT_LEAST = 109,
    BRANCH_FIELD_1_AT_LEAST = 110,
    BRANCH_FIELD_5_AT_LEAST = 111,
    BRANCH_FIELD_6_AT_LEAST = 112,
    BRANCH_FIELD_9_AT_LEAST = 113,
    BRANCH_FIELD_10_AT_LEAST = 114,
    BRANCH_FIELD_11_AT_LEAST = 115,
    BRANCH_FIELD_12_AT_LEAST = 116,
    BRANCH_FIELD_13_AT_LEAST = 117,
    BRANCH_FIELD_21_AT_LEAST = 118,
};
} // namespace

// 0x0070FBA8 (name is ours)
s32 SvNpcHomeHistoryFlags::TestBranch(u32* index, const libms::FlowNodeBranch& node) const
{
    s32 handled = 0;
    u32 result;
    switch (node.GetId()) {
    case BRANCH_FIELD_IS_1:
        result = GetValue(node.GetParam()) == 1 ? 0 : 1;
        break;
    case BRANCH_FIELD_0_AT_LEAST:
        result = GetValue(0) >= node.GetParam() ? 0 : 1;
        break;
    case BRANCH_FIELD_1_AT_LEAST:
        result = GetValue(1) >= node.GetParam() ? 0 : 1;
        break;
    case BRANCH_FIELD_5_AT_LEAST:
        result = GetValue(5) >= node.GetParam() ? 0 : 1;
        break;
    case BRANCH_FIELD_6_AT_LEAST:
        result = GetValue(6) >= node.GetParam() ? 0 : 1;
        break;
    case BRANCH_FIELD_9_AT_LEAST:
        result = GetValue(9) >= node.GetParam() ? 0 : 1;
        break;
    case BRANCH_FIELD_10_AT_LEAST:
        result = GetValue(10) >= node.GetParam() ? 0 : 1;
        break;
    case BRANCH_FIELD_11_AT_LEAST:
        result = GetValue(11) >= node.GetParam() ? 0 : 1;
        break;
    case BRANCH_FIELD_12_AT_LEAST:
        result = GetValue(12) >= node.GetParam() ? 0 : 1;
        break;
    case BRANCH_FIELD_13_AT_LEAST:
        result = GetValue(13) >= node.GetParam() ? 0 : 1;
        break;
    case BRANCH_FIELD_21_AT_LEAST:
        result = GetValue(21) >= node.GetParam() ? 0 : 1;
        break;
    default:
        return handled;
    }
    handled = 1;
    *index = result;
    return handled;
}

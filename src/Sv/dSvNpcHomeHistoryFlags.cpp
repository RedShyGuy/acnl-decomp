#include "Sv/dSvNpc.h"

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

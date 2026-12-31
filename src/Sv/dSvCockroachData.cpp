#include "Sv/dSvHouse.h"

// 0x001DEA64 (name is ours)
void SvCockroachData::Remove(u32 room, u32 index)
{
    cockroachAmount &= ~((index + 1) << (room * 2));
}

// 0x001DEA7C (name is ours)
u32 SvCockroachData::GetTotalNum() const
{
    u32 num = 0;
    for (s32 room = 0; room < 6; room++) {
        num += GetNum(room);
    }
    return num;
}

// 0x001DED8C (name is ours)
u32 SvCockroachData::GetNum(u32 room) const
{
    const u32 bits = (cockroachAmount >> (room * 2)) & 3;
    if (bits == 3) {
        return 2;
    }
    return bits != 0 ? 1 : 0;
}

// 0x001DEDB4 (name is ours)
bool SvCockroachData::Has(u32 room, u32 index) const
{
    return ((cockroachAmount >> (room * 2)) & 3 & (index + 1)) != 0;
}

// 0x001DEDF0 (name is ours)
void SvCockroachData::Clear()
{
    cockroachAmount = 0;
    unk_0x2 = 30;
}

// 0x001DEEB8
SvCockroachData::SvCockroachData() : cockroachAmount(0), unk_0x2(0)
{
}

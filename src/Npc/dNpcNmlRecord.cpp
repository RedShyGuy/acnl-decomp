// The record of a villager of the town (NpcNmlRecord, Npc/dNpcFeeling.h; names are ours).

#include "Bs/dBsNpcMgrExtern.h"
#include "Npc/dNpcFeeling.h"
#include "Other/dHelpers30.h"
#include "field/dFieldGrowth.h"

// 0x00309828
void NpcNmlRecord::Func309828(void* bits, u32 bit, bool on)
{
    u8* byte = static_cast<u8*>(bits) + (bit >> 3);
    const u8 mask = 1 << (bit & 7);
    if (on) {
        if (bit < 29) {
            *byte |= mask;
        }
    } else {
        if (bit < 29) {
            *byte &= ~mask;
        }
    }
}

// 0x00309A00 (name is ours)
bool NpcNmlRecord::IsNpcNmlRecordUnk44Bit(u32 bit) const
{
    return (unk_0x44 & (1 << bit)) != 0;
}

// 0x0030E8C4 (name is ours)
bool NpcNmlRecord::IsNpcNmlRecordBit(u32 bit) const
{
    if (bit >= 29) {
        return false;
    }
    return (reinterpret_cast<const u8*>(this)[bit >> 3] >> (bit & 7)) & 1;
}

// 0x0030E8E4 (name is ours)
void NpcNmlRecord::SetNpcNmlRecordFlag(u32 bit)
{
    unk_0x44 |= 1 << bit;
}

// 0x0030E8F8 (name is ours)
void NpcNmlRecord::ClearNpcNmlRecordFlag(u32 bit)
{
    unk_0x44 &= ~(1 << bit);
}

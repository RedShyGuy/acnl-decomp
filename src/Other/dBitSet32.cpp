// A set of 32 bits with a random pick (BitSet32; names are ours).

#include "Bs/dBsNpcMgrExtern.h"
#include "Npc/dNpcFeeling.h"
#include "Other/dHelpers30.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Other/dAddressBook.h"
#include "Other/dRandomPlacer.h"

// 0x00308870 (name is ours)
void BitSet32::Clear()
{
    bits = 0;
    count = 0;
}

// A set of 32 bits with a random pick (BitSet32; names are ours). The Thumb part.
#pragma thumb

// 0x00116E48 (name is ours)
void BitSet32::Add(u32 index)
{
    if (index < num) {
        const u32 bit = 1 << index;
        if ((bits & bit) == 0) {
            bits |= bit;
            count++;
        }
    }
}

// 0x00116E66 (name is ours)
void BitSet32::Remove(u32 index)
{
    if (index < num) {
        const u32 bit = 1 << index;
        if ((bits & bit) != 0) {
            bits &= ~bit;
            count--;
        }
    }
}

// 0x00116EBC (name is ours)
void BitSet32::Init(u32 num, bool isFull)
{
    this->num = num;
    if (isFull) {
        bits = (1 << num) - 1;
        count = num;
    } else {
        bits = 0;
        count = 0;
    }
}

// 0x00116ED6 (name is ours)
BitSet32::BitSet32(u32 num, u32 bits) : num(num), bits(bits), count(0)
{
    for (s32 i = 0; i < static_cast<s32>(num); i++) {
        if ((1 << i) & bits) {
            count++;
        }
    }
}

// 0x0011B50E (name is ours)
bool BitSet32::Test(u32 index) const
{
    if (index < num && (bits & (1 << index)) != 0) {
        return true;
    }
    return false;
}

// 0x002FE468 (Thumb) (name is ours)
s32 BitSet32::PickRandom() const
{
    if (count != 0) {
        u32 n = Func2FF638(count);
        for (s32 i = 0; i < static_cast<s32>(num); i++) {
            if (bits & (1u << i)) {
                if (n == 0) {
                    return i;
                }
                n--;
            }
        }
    }
    return -1;
}

#pragma arm

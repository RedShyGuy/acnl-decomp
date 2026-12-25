#pragma once

#include "decomp.h"
#include "Sv/dSvTownFlags.h"

#include <string.h>

namespace sead {
class Heap;
} // namespace sead

// Data of a town that is visited (only the parts the flows use are laid out; the class name is from the RTTI, the rest
// is ours): each part stands in for the data of the own town while its flag is set.
class VisitorLocalInfo
{
public:
    class SingletonDisposer_;

    // (game code; names are ours) the copy of the town flags of the own town is made / the hash of the town id of the
    // own town is kept / the 51 flags are set up / the five flags 42 are set up: bit 0 cleared, the bits 1..4 for up to
    // three random players of the town (a player with a valid id or an empty slot)
    void SetupTownFlags(); // 0x002C2AA8
    void SetupTownHash(); // 0x002C2ADC
    void SetupFlags(); // 0x002C2B10
    void SetupByte42(); // 0x002C2B34
    // (names are ours) the parts are given back: the town flags, the town hash (when the player is back in the own town),
    // the 51 flags, the flags 42
    void ResetTownFlags(); // 0x002C2B04
    void ResetTownHash(); // 0x002C2B28
    void ResetFlags(); // 0x002C2CDC
    void ResetByte42(); // 0x002C2CF4
    // (names are ours) the flag 41 is set up / given back (its bit 0 is cleared)
    void SetupByte41(); // 0x002C2A78
    void ResetByte41(); // 0x002C2A90

    // the 51 flags the flow events 64/65 and the branch 146 use
    struct Flags
    {
        // cleared, then every flag is cleared (name is ours)
        Flags()
        {
            memset(this, 0, sizeof(*this));
            ClearAll();
        }
        // (game code of another part, not decompiled yet; names are ours) every flag is cleared one by one (a loop with a
        // switch over the bits) / a flag is set
        void ClearAll(); // 0x002BBA7C
        void Set(u32 index, bool value); // 0x002BBDE8

        u8 bit0 : 1;
        u8 bit1 : 1;
        u8 bit2 : 1;
        u8 bit3 : 1;
        u8 bit4 : 1;
        u8 bit5 : 1;
        u8 bit6 : 1;
        u8 bit7 : 1;
        u8 bit8 : 1;
        u8 bit9 : 1;
        u8 bit10 : 1;
        u8 bit11 : 1;
        u8 bit12 : 1;
        u8 bit13 : 1;
        u8 bit14 : 1;
        u8 bit15 : 1;
        u8 bit16 : 1;
        u8 bit17 : 1;
        u8 bit18 : 1;
        u8 bit19 : 1;
        u8 bit20 : 1;
        u8 bit21 : 1;
        u8 bit22 : 1;
        u8 bit23 : 1;
        u8 bit24 : 1;
        u8 bit25 : 1;
        u8 bit26 : 1;
        u8 bit27 : 1;
        u8 bit28 : 1;
        u8 bit29 : 1;
        u8 bit30 : 1;
        u8 bit31 : 1;
        u8 bit32 : 1;
        u8 bit33 : 1;
        u8 bit34 : 1;
        u8 bit35 : 1;
        u8 bit36 : 1;
        u8 bit37 : 1;
        u8 bit38 : 1;
        u8 bit39 : 1;
        u8 bit40 : 1;
        u8 bit41 : 1;
        u8 bit42 : 1;
        u8 bit43 : 1;
        u8 bit44 : 1;
        u8 bit45 : 1;
        u8 bit46 : 1;
        u8 bit47 : 1;
        u8 bit48 : 1;
        u8 bit49 : 1;
        u8 bit50 : 1;
    };

    // the flag 41 and the five flags 42 (bit 0 and a bit for up to three players of the town; BsNpcMgr: the owner of the
    // player house was met already), read and written by the flows as bytes (names are ours)
    struct Byte41
    {
        // cleared, then the flag is cleared
        Byte41()
        {
            memset(this, 0, sizeof(*this));
            ClearAll();
        }
        void ClearAll() { value &= ~1; }

        u8 value;
    };
    struct Byte42
    {
        // cleared, then the flags are cleared one by one
        Byte42()
        {
            memset(this, 0, sizeof(*this));
            ClearAll();
        }
        void ClearAll()
        {
            for (s32 i = 0; i < 5; i++) {
                switch (i) {
                case 0:
                    value &= ~1;
                    break;
                case 1:
                    value &= ~2;
                    break;
                case 2:
                    value &= ~4;
                    break;
                case 3:
                    value &= ~8;
                    break;
                case 4:
                    value &= ~16;
                    break;
                }
            }
        }

        // the bit of a player of the town (0..3) is set
        void SetPlayer(s32 player)
        {
            switch (player) {
            case 0:
                value |= 2;
                break;
            case 1:
                value |= 4;
                break;
            case 2:
                value |= 8;
                break;
            case 3:
                value |= 16;
                break;
            }
        }

        u8 value;
    };

    // the part when it is set up, otherwise the one of the own town (the town flags of the save data) or a cleared
    // default (the flags; a function static, cleared again at each call)
    SvTownFlags* GetTownFlags(); // 0x002C2764
    u8* GetByte41(); // 0x002C27F4
    Flags* GetFlags(); // 0x002C28D0
    u8* GetByte42(); // 0x002C293C

    // the instance is made on the heap (no new one while it exists)
    static VisitorLocalInfo* createInstance(sead::Heap* heap); // 0x002C2790

    VisitorLocalInfo(); // 0x002C2D70

    u32 m_SingletonDisposerBuf[4]; // 0x00 (SingletonDisposer_, built by createInstance)
    SvTownFlags m_TownFlags;       // 0x10
    Flags m_Flags;                 // 0x22
    Byte41 m_Byte41;               // 0x29
    Byte42 m_Byte42;               // 0x2A
    u32 m_TownHash;                // 0x2C (HashTownId of the town id of the own town)
    u8 m_HasTownFlags;             // 0x30
    u8 m_HasFlags;                 // 0x31
    u8 m_HasByte41;                // 0x32
    u8 m_HasByte42;                // 0x33
    u8 m_HasTownHash;              // 0x34

    static VisitorLocalInfo* s_pInstance;               // 0x0095EF84
    static SingletonDisposer_* s_pSingletonDisposer;   // 0x0095EF88
};
ASSERT_OFFSET(VisitorLocalInfo, m_Flags, 0x22);
ASSERT_OFFSET(VisitorLocalInfo, m_TownHash, 0x2C);
ASSERT_OFFSET(VisitorLocalInfo, m_HasTownHash, 0x34);
ASSERT_SIZE(VisitorLocalInfo, 0x38);

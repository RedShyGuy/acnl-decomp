#pragma once

#include "decomp.h"
#include "Sv/dSvFgName.h"

class IslandData
{
public:
    class SingletonDisposer_;

    // (the SingletonDisposer_ clears them; names are ours)
    static IslandData* s_pInstance;         // 0x00954238
    static SingletonDisposer_* s_pDisposer; // 0x0095423C

    // (a member of its own: this gives the order of the code of the destructor in the original)
    struct Items
    {
        SvFgName m_Items[4];
    };

    u8 _unk000[0x10];
    Items m_Items; // 0x010 (only their destructors are known; names are ours)
};

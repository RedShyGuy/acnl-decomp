#pragma once

#include "decomp.h"
#include "ssys/ma/dFileData.h"

class DLLRoMgr
{
public:
    class SingletonDisposer_;

    // (the SingletonDisposer_ clears them; names are ours)
    static DLLRoMgr* s_pInstance;           // 0x0095269C
    static SingletonDisposer_* s_pDisposer; // 0x009526A0

    // (a member of its own: ARMCC takes the address of the second file from the destructor of the first)
    struct Files
    {
        ssys::ma::FileData m_File0; // 0x00
        ssys::ma::FileData m_File1; // 0x10
    };

    u8 _unk000[0xE00];
    Files m_Files; // 0xE00 (names are ours)
};

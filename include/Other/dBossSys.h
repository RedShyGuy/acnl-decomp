#pragma once

#include "decomp.h"
#include "Sv/dSvFgName.h"

namespace sead {
class Thread;
}

// A sead singleton (class name after the RTTI; the member names are ours, game code not decompiled yet).
class BossSys
{
public:
    class SingletonDisposer_;

    // (inline in SingletonDisposer_::~SingletonDisposer_ 0x00606D08)
    ~BossSys();

    u8 m_SingletonDisposerBuf[0x10]; // 0x00
    u8 m_DelegateBuf[0x10];          // 0x10 (sead::Delegate2<BossSys, sead::Thread*, int>)
    sead::Thread* m_pThread;         // 0x20
    u32 m_Unknown0x24;               // 0x24
    u8 m_Unknown0x28;                // 0x28
    u8 m_Unknown0x29[3];             // 0x29
    SvFgName m_Item;                 // 0x2C
    u16 m_Unknown0x30;               // 0x30
    u16 m_Unknown0x32;               // 0x32

    // (names after sead)
    static BossSys* s_pInstance;
    static SingletonDisposer_* s_pDisposer;
};
ASSERT_SIZE(BossSys, 0x34);

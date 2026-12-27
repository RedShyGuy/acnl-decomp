#pragma once

#include "decomp.h"

namespace applet {
class ErrEulaMgr
{
public:
    class SingletonDisposer_;

    // (names are ours; only what the stage code reads)
    static ErrEulaMgr* s_pInstance;
    static SingletonDisposer_* s_pSingletonDisposer;

    // the flag at 0xFAD (meaning unknown; g3d::Draw draws nothing while it is set)
    static bool IsUnknownFADSet(); // 0x005CEE38 (name is ours)
    // whether the input of the game is ignored (the menus and the network steps wait; meaning of the two flags unknown)
    static bool IsInputBlocked(); // 0x005CF1AC (name is ours)
    // (game code, not decompiled yet; names are ours) the instance (0xFB4 bytes, heap NULL) / calls the function of
    // the state (the member function pointer at +0x14)
    static ErrEulaMgr* createInstance(); // 0x005CF520
    static void Calc(); // 0x005CF604

    u8 _unknown0[0x10];
    u8 m_Unknown0x10;       // 0x010
    u8 _unknown11[0xFAC - 0x11];
    u8 m_UnknownFAC;        // 0xFAC
    bool m_UnknownFAD;      // 0xFAD (meaning unknown)
    u8 m_UnknownFAE;        // 0xFAE (while it is 0, SystemTask::calc calculates the wipes and fades)
    u8 _unknownFAF;
    bool m_FB0;             // 0xFB0 (meaning unknown)
};
} // namespace applet

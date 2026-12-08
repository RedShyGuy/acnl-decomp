#pragma once

#include "decomp.h"

namespace sead {
class Heap;
}

// The data store of the dream suite (class name after the RTTI; a sead singleton; the rest is ours, game code not decompiled
// yet): BsReturnSaveMgr creates it when the return starts and ends it step by step.
class DataStore
{
public:
    class DataInfo;
    class SingletonDisposer_;

    // (sead singleton; names after sead)
    static DataStore* createInstance(sead::Heap* heap); // 0x006E3148
    static void deleteInstance(); // 0x006E31B0

    // the steps of the end of the data store (true: started) and the state of the last one (1: done, -1: failed; names are ours)
    bool Func6E2F2C(); // 0x006E2F2C
    bool Func6E3084(); // 0x006E3084
    bool Func6E414C(); // 0x006E414C
    s32 Func6E4870(); // 0x006E4870
    static void Func6E2FCC(); // 0x006E2FCC

    static DataStore* s_pInstance;
};

#pragma once

#include "decomp.h"

namespace sead {
class Heap;
} // namespace sead

namespace compass {
class Mgr
{
public:
    class SingletonDisposer_;

    static Mgr* s_pInstance;
    static SingletonDisposer_* s_pSingletonDisposer;

    // (game code, not decompiled yet; name after the sead singletons)
    static Mgr* createInstance(sead::Heap* heap); // 0x00615EA8
};
} // namespace compass

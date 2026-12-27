#pragma once

#include "decomp.h"

class BossMgr
{
public:
    class SingletonDisposer_;

    static BossMgr* s_pInstance;
    static SingletonDisposer_* s_pSingletonDisposer;
};

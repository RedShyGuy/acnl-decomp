#pragma once

#include "decomp.h"

class ExhibitionParkInfo
{
public:
    class SingletonDisposer_;

    static ExhibitionParkInfo* s_pInstance;
    static SingletonDisposer_* s_pSingletonDisposer;
};

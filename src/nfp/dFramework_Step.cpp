#include "nfp/dFramework_Step.h"

// ctor address unknown
nfp::Framework::Step::Step()
{
}

// 0x0051C868 slot 0x00 | virtual slot, introduced by nfp::Framework::Step
void nfp::Framework::Step::vf_0x00()
{
}

// 0x0051C864 slot 0x04 | virtual slot, introduced by nfp::Framework::Step
void nfp::Framework::Step::vf_0x04()
{
    operator delete(this);
}


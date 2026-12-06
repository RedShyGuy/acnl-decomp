#include "Bs/dBsSeadParticleDrawDefault.h"
#include "Other/dSeadParticle.h"

// 0x0032F954 (name is ours; falls into the base in the original)
oml::framework::Result BsSeadParticleDrawDefault::Initialize()
{
    return BsSeadParticleDrawBase::Initialize();
}

// 0x0032FD60 (name is ours; falls into the base in the original)
oml::framework::Result BsSeadParticleDrawDefault::Finalize()
{
    return BsSeadParticleDrawBase::Finalize();
}

// 0x0033F0C8 (name is ours; falls into the base in the original)
oml::framework::Result BsSeadParticleDrawDefault::Calc()
{
    return BsSeadParticleDrawBase::Calc();
}

// 0x0032F8DC (name is ours; falls into the base in the original)
oml::framework::Result BsSeadParticleDrawDefault::Draw()
{
    return BsSeadParticleDrawBase::Draw();
}

// 0x0033F0CC (name is ours)
BsSeadParticleDrawDefault::BsSeadParticleDrawDefault()
{
    m_Group = SeadParticle::GROUP_DEFAULT;
}

// 0x0033F0FC slot 0x00
// 0x0033F0EC (deleting dtor)
BsSeadParticleDrawDefault::~BsSeadParticleDrawDefault()
{
    // (only the base is destroyed)
}

#include "Bs/dBsSeadParticleDrawFootmark.h"
#include "Other/dSeadParticle.h"

// 0x00342A68 (name is ours)
oml::framework::Result BsSeadParticleDrawFootmark::Initialize()
{
    const oml::framework::Result result = BsSeadParticleDrawBase::Initialize();
    if (result == oml::framework::RESULT_SUCCESS) {
        m_Func.SetFunctions(DrawFuncOpaque, NULL, this);
    }
    return result;
}

// 0x00342AA4 (name is ours)
oml::framework::Result BsSeadParticleDrawFootmark::Finalize()
{
    return BsSeadParticleDrawBase::Finalize();
}

// 0x00342AA0 (name is ours)
oml::framework::Result BsSeadParticleDrawFootmark::Calc()
{
    return BsSeadParticleDrawBase::Calc();
}

// 0x00342A64 (name is ours)
oml::framework::Result BsSeadParticleDrawFootmark::Draw()
{
    return BsSeadParticleDrawBase::Draw();
}

// 0x00342AA8 (name is ours)
BsSeadParticleDrawFootmark::BsSeadParticleDrawFootmark()
{
    m_Group = SeadParticle::GROUP_FOOTMARK;
}

// 0x00342AD8 slot 0x00
// 0x00342AC8 (deleting dtor)
BsSeadParticleDrawFootmark::~BsSeadParticleDrawFootmark()
{
    // (only the base is destroyed)
}

// 0x007267DC slot 0x44 (name is ours)
u8 BsSeadParticleDrawFootmark::GetNumPtclLog2()
{
    return 8;
}

// 0x007267D4 slot 0x48 (name is ours)
u8 BsSeadParticleDrawFootmark::GetNumEmitterLog2()
{
    return 7;
}

// 0x007267EC slot 0x4C (name is ours)
u8 BsSeadParticleDrawFootmark::GetNumEmitterSetLog2()
{
    return 7;
}

// 0x007267E4 slot 0x50 (name is ours)
s32 BsSeadParticleDrawFootmark::GetNumStripes()
{
    return 0;
}

#include "Bs/dBsSeadParticleDrawFireworks.h"
#include "Other/dSeadParticle.h"

// 0x00342F2C (name is ours)
oml::framework::Result BsSeadParticleDrawFireworks::Initialize()
{
    const oml::framework::Result result = BsSeadParticleDrawBase::Initialize();
    if (result == oml::framework::RESULT_SUCCESS) {
        m_Func.SetFunctions(DrawFuncOpaque, NULL, this);
    }
    return result;
}

// 0x00342F68 (name is ours)
oml::framework::Result BsSeadParticleDrawFireworks::Finalize()
{
    return BsSeadParticleDrawBase::Finalize();
}

// 0x00342F64 (name is ours)
oml::framework::Result BsSeadParticleDrawFireworks::Calc()
{
    return BsSeadParticleDrawBase::Calc();
}

// 0x00342F28 (name is ours)
oml::framework::Result BsSeadParticleDrawFireworks::Draw()
{
    return BsSeadParticleDrawBase::Draw();
}

// 0x00342F6C (name is ours)
BsSeadParticleDrawFireworks::BsSeadParticleDrawFireworks()
{
    m_Group = SeadParticle::GROUP_FIREWORKS;
}

// 0x00342F9C slot 0x00
// 0x00342F8C (deleting dtor)
BsSeadParticleDrawFireworks::~BsSeadParticleDrawFireworks()
{
    // (only the base is destroyed)
}

// 0x00726804 slot 0x48 (name is ours)
u8 BsSeadParticleDrawFireworks::GetNumEmitterLog2()
{
    return 4;
}

// 0x00726810 slot 0x4C (name is ours)
u8 BsSeadParticleDrawFireworks::GetNumEmitterSetLog2()
{
    return 4;
}

// 0x0072680C slot 0x50 (name is ours)
s32 BsSeadParticleDrawFireworks::GetNumStripes()
{
    return BsSeadParticleDrawBase::GetNumStripes();
}

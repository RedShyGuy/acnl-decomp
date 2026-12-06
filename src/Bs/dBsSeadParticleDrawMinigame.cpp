#include "Bs/dBsSeadParticleDrawMinigame.h"
#include "Other/dSeadParticle.h"

// 0x00342AE0 (name is ours)
oml::framework::Result BsSeadParticleDrawMinigame::Initialize()
{
    SeadParticle::GetInstance()->LoadMinigameResource();
    return BsSeadParticleDrawBase::Initialize();
}

// 0x00342B00 (name is ours)
oml::framework::Result BsSeadParticleDrawMinigame::Finalize()
{
    SeadParticle::GetInstance()->UnloadMinigameResource();
    return BsSeadParticleDrawBase::Finalize();
}

// 0x00342AFC (name is ours)
oml::framework::Result BsSeadParticleDrawMinigame::Calc()
{
    return BsSeadParticleDrawBase::Calc();
}

// 0x00342ADC (name is ours)
oml::framework::Result BsSeadParticleDrawMinigame::Draw()
{
    return BsSeadParticleDrawBase::Draw();
}

// 0x00342B1C (name is ours)
BsSeadParticleDrawMinigame::BsSeadParticleDrawMinigame()
{
    m_Group = SeadParticle::GROUP_MINIGAME;
}

// 0x00342B4C slot 0x00
// 0x00342B3C (deleting dtor)
BsSeadParticleDrawMinigame::~BsSeadParticleDrawMinigame()
{
    // (only the base is destroyed)
}

// 0x007267F8 slot 0x44 (name is ours)
u8 BsSeadParticleDrawMinigame::GetNumPtclLog2()
{
    return BsSeadParticleDrawBase::GetNumPtclLog2();
}

// 0x007267F4 slot 0x48 (name is ours)
u8 BsSeadParticleDrawMinigame::GetNumEmitterLog2()
{
    return BsSeadParticleDrawBase::GetNumEmitterLog2();
}

// 0x00726800 slot 0x4C (name is ours)
u8 BsSeadParticleDrawMinigame::GetNumEmitterSetLog2()
{
    return BsSeadParticleDrawBase::GetNumEmitterSetLog2();
}

// 0x007267FC slot 0x50 (name is ours)
s32 BsSeadParticleDrawMinigame::GetNumStripes()
{
    return BsSeadParticleDrawBase::GetNumStripes();
}

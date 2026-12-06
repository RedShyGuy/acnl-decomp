#pragma once

#include "decomp.h"
#include "Bs/dBsSeadParticleDrawBase.h"

// The draw process of the particles of the minigames (loads Particle/minigame.ptcl with the process) (SeadParticle::GROUP_MINIGAME).
// RTTI 26BsSeadParticleDrawMinigame @ 0x008CD0B0
// vtable 0x008F7E6C (vptr 0x008F7E74), offset_to_top 0, 21 entries
class BsSeadParticleDrawMinigame : public ::BsSeadParticleDrawBase
{
public:
    BsSeadParticleDrawMinigame(); // 0x00342B1C
    virtual ~BsSeadParticleDrawMinigame(); // 0x00342B4C slot 0x00
    // 0x00342B3C slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x00342AE0 slot 0x0C
    oml::framework::Result Finalize() override; // 0x00342B00 slot 0x18
    oml::framework::Result Calc() override; // 0x00342AFC slot 0x24
    oml::framework::Result Draw() override; // 0x00342ADC slot 0x30
    u8 GetNumPtclLog2() override; // 0x007267F8 slot 0x44
    u8 GetNumEmitterLog2() override; // 0x007267F4 slot 0x48
    u8 GetNumEmitterSetLog2() override; // 0x00726800 slot 0x4C
    s32 GetNumStripes() override; // 0x007267FC slot 0x50
};
ASSERT_SIZE(BsSeadParticleDrawMinigame, 0x44);

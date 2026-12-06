#pragma once

#include "decomp.h"
#include "Bs/dBsSeadParticleDrawBase.h"

// The draw process of the particles of the fireworks (drawn in the opaque pass; 16 emitters and emitter sets) (SeadParticle::GROUP_FIREWORKS).
// RTTI 27BsSeadParticleDrawFireworks @ 0x008CD0E0
// vtable 0x008F805C (vptr 0x008F8064), offset_to_top 0, 21 entries
class BsSeadParticleDrawFireworks : public ::BsSeadParticleDrawBase
{
public:
    BsSeadParticleDrawFireworks(); // 0x00342F6C
    virtual ~BsSeadParticleDrawFireworks(); // 0x00342F9C slot 0x00
    // 0x00342F8C slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x00342F2C slot 0x0C
    oml::framework::Result Finalize() override; // 0x00342F68 slot 0x18
    oml::framework::Result Calc() override; // 0x00342F64 slot 0x24
    oml::framework::Result Draw() override; // 0x00342F28 slot 0x30
    u8 GetNumEmitterLog2() override; // 0x00726804 slot 0x48
    u8 GetNumEmitterSetLog2() override; // 0x00726810 slot 0x4C
    s32 GetNumStripes() override; // 0x0072680C slot 0x50
};
ASSERT_SIZE(BsSeadParticleDrawFireworks, 0x44);

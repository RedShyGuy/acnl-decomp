#pragma once

#include "decomp.h"
#include "Bs/dBsSeadParticleDrawBase.h"

// The draw process of the particles of the footmarks (drawn in the opaque pass; 256 particles, 128 emitters and emitter sets, no stripes) (SeadParticle::GROUP_FOOTMARK).
// RTTI 26BsSeadParticleDrawFootmark @ 0x008CD0A4
// vtable 0x008F7E10 (vptr 0x008F7E18), offset_to_top 0, 21 entries
class BsSeadParticleDrawFootmark : public ::BsSeadParticleDrawBase
{
public:
    BsSeadParticleDrawFootmark(); // 0x00342AA8
    virtual ~BsSeadParticleDrawFootmark(); // 0x00342AD8 slot 0x00
    // 0x00342AC8 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x00342A68 slot 0x0C
    oml::framework::Result Finalize() override; // 0x00342AA4 slot 0x18
    oml::framework::Result Calc() override; // 0x00342AA0 slot 0x24
    oml::framework::Result Draw() override; // 0x00342A64 slot 0x30
    u8 GetNumPtclLog2() override; // 0x007267DC slot 0x44
    u8 GetNumEmitterLog2() override; // 0x007267D4 slot 0x48
    u8 GetNumEmitterSetLog2() override; // 0x007267EC slot 0x4C
    s32 GetNumStripes() override; // 0x007267E4 slot 0x50
};
ASSERT_SIZE(BsSeadParticleDrawFootmark, 0x44);

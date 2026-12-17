#pragma once

#include "decomp.h"
#include "Bs/dBsSeadParticleDrawBase.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_MTX44.h"

// The draw process of the 2D particles of Puzzle League (SeadParticle::GROUP_2D): a fixed camera that looks from 100
// in front at the origin and an orthographic projection of the top screen (400 x 240, depth -500..500, turned for the
// LCD). Member names are ours.
// RTTI 20BsSeadParticleDraw2D @ 0x008CCB34
// vtable 0x008F56F8 (vptr 0x008F5700), offset_to_top 0, 21 entries
class BsSeadParticleDraw2D : public ::BsSeadParticleDrawBase
{
public:
    BsSeadParticleDraw2D(); // 0x0031CD98
    virtual ~BsSeadParticleDraw2D(); // 0x0032FE6C slot 0x00
    // 0x0031CDB8 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x0031CA9C slot 0x0C
    oml::framework::Result Finalize() override; // 0x0031CD74 slot 0x18
    oml::framework::Result Calc() override; // 0x0032FB48 slot 0x24
    oml::framework::Result Draw() override; // 0x0031CA94 slot 0x30
    u8 GetNumPtclLog2() override; // 0x007261A0 slot 0x44
    u8 GetNumEmitterLog2() override; // 0x00726188 slot 0x48
    u8 GetNumEmitterSetLog2() override; // 0x007261C4 slot 0x4C
    s32 GetNumStripes() override; // 0x007261B8 slot 0x50

    // the process while it exists (NULL: none)
    static BsSeadParticleDraw2D* s_pInstance;
    // (game code, not decompiled yet; name after the address) draws the particles of the group (SystemTask draws the
    // upper screen with it)
    void Func31C998(); // 0x0031C998

    nn::math::MTX34 m_ViewMatrix;        // 0x44
    nn::math::MTX44 m_ProjectionMatrix;  // 0x74
};
ASSERT_SIZE(BsSeadParticleDraw2D, 0xB4);

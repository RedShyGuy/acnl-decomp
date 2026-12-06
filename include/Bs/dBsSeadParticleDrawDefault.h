#pragma once

#include "decomp.h"
#include "Bs/dBsSeadParticleDrawBase.h"

// The draw process of the particles of the default group (SeadParticle::GROUP_DEFAULT).
// RTTI 25BsSeadParticleDrawDefault @ 0x008CD048
// vtable 0x008F7C24 (vptr 0x008F7C2C), offset_to_top 0, 21 entries
class BsSeadParticleDrawDefault : public ::BsSeadParticleDrawBase
{
public:
    BsSeadParticleDrawDefault(); // 0x0033F0CC
    virtual ~BsSeadParticleDrawDefault(); // 0x0033F0FC slot 0x00
    // 0x0033F0EC slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x0032F954 slot 0x0C
    oml::framework::Result Finalize() override; // 0x0032FD60 slot 0x18
    oml::framework::Result Calc() override; // 0x0033F0C8 slot 0x24
    oml::framework::Result Draw() override; // 0x0032F8DC slot 0x30
};
ASSERT_SIZE(BsSeadParticleDrawDefault, 0x44);

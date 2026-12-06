#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "Other/dSeadParticleHandle.h"
#include "sead/hostio/seadNode.h"
#include "sead/seadColor4f.h"

// The host I/O node of the particles (an instance in dBsSeadParticleMgr.cpp): the values of a test effect that the host
// could edit; the game only constructs and destroys it. Member names are ours.
// RTTI 24BsSeadParticleMgrHioNode @ 0x008CCFD0
// vtable 0x008F7850 (vptr 0x008F7858), offset_to_top 0, 1 entries
class BsSeadParticleMgrHioNode : public ::sead::hostio::Node
{
public:
    BsSeadParticleMgrHioNode()
        : m_Unknown4(true), m_Unknown5(false), m_Unknown6(false), m_Unknown8(0), m_UnknownC(1), m_Unknown10(0),
          m_Unknown14(1.0f), m_Position(0.0f, 0.0f, 0.0f)
    {
        m_Color.r = 1.0f;
        m_Color.g = 1.0f;
        m_Color.b = 1.0f;
        m_Color.a = 1.0f;
        m_Unknown34 = 1.0f;
        m_Unknown38 = 1.0f;
    }
    ~BsSeadParticleMgrHioNode(); // 0x0033DB50
    // (the virtual slot is shared with other nodes)

    bool m_Unknown4;              // 0x04
    bool m_Unknown5;              // 0x05
    bool m_Unknown6;              // 0x06
    s32 m_Unknown8;               // 0x08
    s32 m_UnknownC;               // 0x0C
    s32 m_Unknown10;              // 0x10
    f32 m_Unknown14;              // 0x14
    nn::math::VEC3 m_Position;    // 0x18
    sead::Color4f m_Color;        // 0x24
    f32 m_Unknown34;              // 0x34
    f32 m_Unknown38;              // 0x38
    SeadParticleHandle m_Handle;  // 0x3C
};
ASSERT_SIZE(BsSeadParticleMgrHioNode, 0x54);

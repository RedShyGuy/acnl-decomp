#pragma once

#include "decomp.h"
#include "g3d/modelEffect/dModelEffectHandle.h"
#include "nn/math/math_Vector3.h"
#include "sead/hostio/seadNode.h"

// The host I/O node of the model effects (an instance in dBsModelEffectMgr.cpp): the values of a test effect that the
// host could edit; the game only constructs and destroys it. Member names are ours.
// RTTI 23BsModelEffectMgrHioNode @ 0x008CCED8
// vtable 0x008F7190 (vptr 0x008F7198), offset_to_top 0, 1 entries
class BsModelEffectMgrHioNode : public ::sead::hostio::Node
{
public:
    BsModelEffectMgrHioNode()
        : m_Unknown4(true), m_Unknown8(0), m_UnknownC(0), m_Position(0.0f, 0.0f, 0.0f), m_Scale(1.0f, 1.0f, 1.0f)
    {
    }
    ~BsModelEffectMgrHioNode(); // 0x00334FE0
    // (the virtual slot is shared with other nodes)

    bool m_Unknown4;                             // 0x04
    s32 m_Unknown8;                              // 0x08
    s32 m_UnknownC;                              // 0x0C
    nn::math::VEC3 m_Position;                   // 0x10
    nn::math::VEC3 m_Scale;                      // 0x1C
    g3d::modelEffect::ModelEffectHandle m_Handle; // 0x28
};
ASSERT_SIZE(BsModelEffectMgrHioNode, 0x34);

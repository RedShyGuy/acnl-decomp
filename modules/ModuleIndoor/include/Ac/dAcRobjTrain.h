#pragma once

#include "decomp.h"
#include "Other/dActor.h"
#include "nn/math/math_MTX34.h"
#include "Utl/dUtlBase.h"

// vtable +0x656B4 in ModuleIndoor.cro, offset_to_top 0, 23 entries
class AcRobjTrain : public ::UtlBase<Actor>
{
public:
    AcRobjTrain(); // ModuleIndoor.cro +0x00A918 (import thunk 0x00150560)
    virtual ~AcRobjTrain(); // ModuleIndoor.cro +0x00AA64 slot 0x00
    virtual oml::framework::Result Calc(); // ModuleIndoor.cro +0x00A17C slot 0x24
    virtual oml::framework::Result Draw(); // ModuleIndoor.cro +0x00A158 slot 0x30

    // (only what code.bin reads; names are ours)
    u8 m_Unknown[0x480 - sizeof(UtlBase<Actor>)]; // (after the base)
    u8 m_Unknown480;                  // 0x480 not 0: the train moves the cloth of BsFlag
    u8 m_Unknown481[3];
    nn::math::MTX34 m_ShadowMatrix;   // 0x484 the world matrix of its shadow on the shadow map (BsShadowMapMgr)
    virtual bool StartInitialize(); // ModuleIndoor.cro +0x009E64 slot 0x44
    virtual oml::framework::Result UpdateInitialize(); // ModuleIndoor.cro +0x009CC8 slot 0x48
    virtual bool EndInitialize(); // ModuleIndoor.cro +0x009558 slot 0x4C
    virtual bool StartFinalize(); // ModuleIndoor.cro +0x00A140 slot 0x50
    virtual oml::framework::Result UpdateFinalize(); // ModuleIndoor.cro +0x00A138 slot 0x54
    virtual bool EndFinalize(); // ModuleIndoor.cro +0x009FD0 slot 0x58
    u8 m_Unknown4B4[0x1C]; // 0x4B4 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(AcRobjTrain, 0x4D0);
ASSERT_OFFSET(AcRobjTrain, m_ShadowMatrix, 0x484);

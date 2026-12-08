#pragma once

#include "decomp.h"
#include "g3d/dResourceLoader.h"
#include "Item/dResLoader.h"
#include "math/dAngle16.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "Other/dFlagFunctor.h"
#include "ssys/ma/dHeapAllocator.h"
#include "Utl/dUtlBase.h"

// A flag with a design as its cloth (model Other/flag.bcres, heap "OfficeFlag"; Create is called by ModuleOutdoor). Class
// name after the RTTI, the rest is ours.
// RTTI 6BsFlag @ 0x008CD2D8
// vtable 0x008F8BC8 (vptr 0x008F8BD0), offset_to_top 0, 22 entries
class BsFlag : public ::UtlBase<Base>
{
public:
    typedef void (BsFlag::*CalcFunc)();

    // the argument of the process
    enum Kind
    {
        KIND_0 = 0,     // the wave, with its own sphere for the visibility test
        KIND_CLOTH = 2, // the cloth at a fixed place, also moved by the train (g_pTrain); all others are the wave
    };

    BsFlag(); // 0x005BFC40
    virtual ~BsFlag(); // 0x005BFEC0 slot 0x00
    // 0x005BFE68 slot 0x04 (deleting dtor)
    oml::framework::Result Calc() override; // 0x005BFBEC slot 0x24
    oml::framework::Result Draw() override; // 0x005BFBD8 slot 0x30
    bool StartInitialize() override; // 0x005BF89C slot 0x40
    oml::framework::Result UpdateInitialize() override; // 0x005BF7C8 slot 0x44
    bool EndInitialize() override; // 0x005BF508 slot 0x48
    bool StartFinalize() override; // 0x005BF9FC slot 0x4C
    oml::framework::Result UpdateFinalize() override; // 0x005BF9F4 slot 0x50
    bool EndFinalize() override; // 0x005BF9B0 slot 0x54

    // a flag (a NULL value: the one of the flag before stays; parent NULL: the scene)
    static oml::framework::Process* Create(const nn::math::VEC3* position, const nn::math::VEC3* offset,
                                           const math::Angle16Vec3* rotation, oml::framework::Process* parent,
                                           u32 kind); // 0x005BF404

    // the Calc functions
    void CalcWave(); // 0x005BF720
    void CalcCloth(); // 0x005BFA04

    FlagFunctor m_Functor;                // 0x0014
    CalcFunc m_CalcFunc;                  // 0x2A1C
    item::ResLoader m_DesignLoader;       // 0x2A24 the texture of the cloth
    g3d::ResourceLoader m_ModelLoader;    // 0x2B38
    ssys::ma::HeapAllocator m_Allocator;  // 0x2C40
    nn::math::VEC3 m_Position;            // 0x2C48
    nn::math::VEC3 m_Offset;              // 0x2C54 the place of the cloth from m_Position (the wave)
    math::Angle16Vec3 m_Rotation;         // 0x2C60
    nn::math::MTX34 m_Matrix;             // 0x2C68
};
ASSERT_OFFSET(BsFlag, m_CalcFunc, 0x2A1C);
ASSERT_OFFSET(BsFlag, m_Matrix, 0x2C68);
ASSERT_SIZE(BsFlag, 0x2C98);

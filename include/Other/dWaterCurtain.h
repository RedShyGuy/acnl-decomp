#pragma once

#include "decomp.h"
#include "Bs/dBsGrRenderer.h"
#include "Bs/dBsGrRenderer_Functor.h"
#include "nn/math/math_MTX34.h"
#include "ssys/ma/dHeapAllocator.h"

// the object of WaterCurtain that draws the curtain itself (the class is not decompiled; the class, function and
// member names are ours)
class WaterCurtainShape
{
public:
    WaterCurtainShape(); // 0x005B2F68
    // (empty and out of line: the original calls it; armlink put a nop in the place of the call)
    __declspec(noinline) ~WaterCurtainShape();

    void Draw(); // 0x005B2DB0

    u8 m_Unknown000[0xD20]; // 0x000
};
ASSERT_SIZE(WaterCurtainShape, 0xD20);

// RTTI 12WaterCurtain @ 0x008CB844
// vtable 0x008EE91C (vptr 0x008EE924), offset_to_top 0, 3 entries
class WaterCurtain : public ::BsGrRenderer::Functor
{
public:
    // the commands that are the same in every frame: the shader and its uniforms (compare BalloonString::SetupCommand)
    struct SetupCommand
    {
        SetupCommand() : pCommand(NULL), num(0) {}

        u32* pCommand; // 0x0
        u32 num;       // 0x4 in words
    };

    explicit WaterCurtain(s32 unknown); // 0x0020E694
    virtual ~WaterCurtain(); // 0x0020E6F8 slot 0x00
    // 0x0020E6CC slot 0x04 (deleting dtor)
    void Draw(nw::gfx::MeshRenderer* renderer); // 0x0020E178 slot 0x08

    nn::math::MTX34 m_Matrix;            // 0x008 the uniform UnivReg
    nn::math::MTX34 m_SecondMatrix;      // 0x038 the second drawing (village and tours)
    WaterCurtainShape m_Shape;           // 0x068
    SetupCommand m_SetupCommand;         // 0xD88
    ssys::ma::HeapAllocator m_Allocator; // 0xD90
};
ASSERT_OFFSET(WaterCurtain, m_Shape, 0x68);
ASSERT_OFFSET(WaterCurtain, m_Allocator, 0xD90);
ASSERT_SIZE(WaterCurtain, 0xD98);

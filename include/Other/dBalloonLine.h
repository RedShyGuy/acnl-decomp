#pragma once
#include "decomp.h"
#include "Bs/dBsGrRenderer.h"
#include "Bs/dBsGrRenderer_Functor.h"
#include "math/dAngle16.h"
#include "nn/gr/CTR/gr_Combiner.h"
#include "nn/gr/CTR/gr_RenderState.h"
#include "nn/gr/CTR/gr_Vertex.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Vector3.h"
#include "ssys/ma/dHeapAllocator.h"

namespace sead {
class Heap;
} // namespace sead

class GrShader;

// A straight string drawn with the shader of BsGrRenderer: a thin square prism (four sides and two caps, height 1)
// that is scaled to the distance of its two ends and turned towards the other end. The balloons of ModuleTour
// (AcTourBalloon) and ModuleVillage make one and set its ends every frame. Class name from the RTTI, the rest is ours.
// RTTI 11BalloonLine @ 0x008CB234
// vtable 0x008EC7A4 (vptr 0x008EC7AC), offset_to_top 0, 3 entries
class BalloonLine : public ::BsGrRenderer::Functor
{
public:
    // the corners of a side (bottom, bottom, top, top), the sides, the two centers of the caps
    static const s32 SIDE_NUM = 4;
    static const s32 POINT_NUM = SIDE_NUM * 4 + 2;
    static const s32 POINT_BOTTOM_CENTER = SIDE_NUM * 4;
    static const s32 POINT_TOP_CENTER = SIDE_NUM * 4 + 1;
    // a triangle of the bottom cap, two of the side and one of the top cap for every side
    static const s32 INDEX_NUM = SIDE_NUM * 12;

    // (inline in Create)
    BalloonLine()
        : m_Unknown04(-1), m_pSetupCommands(NULL), m_SetupCommandCount(0), m_UnknownB28(255), m_ColorB(255),
          m_ColorG(230), m_ColorR(230), m_Alpha(255), m_UnknownB2D(0)
    {
        m_RotationX.value = 0;
        m_RotationY.value = 0;
        m_RotationZ.value = 0;
    }
    virtual ~BalloonLine(); // 0x001C23DC slot 0x00
    // 0x001C23A4 slot 0x04 (deleting dtor)
    void Draw(nw::gfx::MeshRenderer* renderer) override; // 0x001C1E18 slot 0x08

    // a new line in heap (alignment 4) with its own heap for the commands
    static BalloonLine* Create(sead::Heap* heap); // 0x001C1C94
    // the render state, the saved commands of the shader and the shape
    void Setup(); // 0x001C15B8
    // the points, normals and indices of the prism and the vertex attributes
    void SetupShape(GrShader* shader); // 0x001C1A5C
    // queues the line for the opaque pass, or for the translucent one if it is not opaque; false without a renderer
    bool AddToRenderer(); // 0x001C2250
    // destroys the line in place (the memory is freed by the caller)
    void Destroy(); // 0x001C22A4
    // the line from origin to end (both on the curve of the world) with width
    void SetLine(const nn::math::VEC3& end, const nn::math::VEC3& origin, f32 width); // 0x001C22B0

    s32 m_Unknown04;                                        // 0x004 (-1)
    nn::gr::CTR::RenderState m_RenderState;                 // 0x008
    nn::gr::CTR::Combiner m_Combiner;                       // 0x088
    nn::math::VEC3 m_Positions[POINT_NUM];                  // 0x11C
    nn::math::VEC3 m_Normals[POINT_NUM];                    // 0x1F4
    u16 m_Indices[INDEX_NUM];                               // 0x2CC
    nn::gr::CTR::Vertex m_Vertex;                           // 0x32C
    nn::gr::CTR::Vertex::IndexStream m_IndexStream;         // 0xABC
    u32* m_pSetupCommands;                                  // 0xAC8 the shader and its uniforms
    s32 m_SetupCommandCount;                                // 0xACC in words
    ssys::ma::HeapAllocator m_Allocator;                    // 0xAD0
    nn::math::MTX34 m_Matrix;                               // 0xAD8 the uniform UnivReg
    math::Angle16 m_RotationX;                              // 0xB08
    math::Angle16 m_RotationY;                              // 0xB0A
    math::Angle16 m_RotationZ;                              // 0xB0C (not used)
    nn::math::VEC3 m_Position;                              // 0xB10 the origin
    nn::math::VEC3 m_Scale;                                 // 0xB1C width, length, width
    u8 m_UnknownB28;                                        // 0xB28 (255; not read here)
    u8 m_ColorB;                                            // 0xB29
    u8 m_ColorG;                                            // 0xB2A
    u8 m_ColorR;                                            // 0xB2B
    u8 m_Alpha;                                             // 0xB2C 255: opaque (the balloons set it every frame)
    u8 m_UnknownB2D;                                        // 0xB2D (0; not read here)
};
ASSERT_OFFSET(BalloonLine, m_Combiner, 0x88);
ASSERT_OFFSET(BalloonLine, m_Positions, 0x11C);
ASSERT_OFFSET(BalloonLine, m_Normals, 0x1F4);
ASSERT_OFFSET(BalloonLine, m_Indices, 0x2CC);
ASSERT_OFFSET(BalloonLine, m_Vertex, 0x32C);
ASSERT_OFFSET(BalloonLine, m_IndexStream, 0xABC);
ASSERT_OFFSET(BalloonLine, m_Allocator, 0xAD0);
ASSERT_OFFSET(BalloonLine, m_Matrix, 0xAD8);
ASSERT_OFFSET(BalloonLine, m_Position, 0xB10);
ASSERT_OFFSET(BalloonLine, m_Alpha, 0xB2C);
ASSERT_SIZE(BalloonLine, 0xB30);

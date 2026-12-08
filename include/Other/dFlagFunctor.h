#pragma once

#include "decomp.h"
#include "g3d/dFunc.h"
#include "g3d/dModel.h"
#include "math/dAngle16.h"
#include "nn/gr/CTR/gr_Vertex.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Vector2.h"
#include "nn/math/math_Vector3.h"

namespace nw {
namespace gfx {
class MeshRenderer;
} // namespace gfx
} // namespace nw

class GrShader;

namespace ssys {
namespace ma {
class Allocator;
} // namespace ma
} // namespace ssys

// The cloth of a flag: 4 x 4 points drawn from both sides with the material of a model. The points move as a cloth of
// springs (Update) or as a wave (UpdateWave). Used by BsFlag, ModuleOutdoor and ModuleMiniGame0. Class name after the
// RTTI, the rest is ours.
// RTTI 11FlagFunctor @ 0x008CB2D8
// vtable 0x008ECB78 (vptr 0x008ECB80), offset_to_top 0, 3 entries
class FlagFunctor
{
public:
    // the points of a side, all points and the size of the point arrays
    static const s32 SIDE_NUM = 4;
    static const s32 POINT_NUM = SIDE_NUM * SIDE_NUM;
    static const s32 POINT_CAPACITY = 32;
    // two triangles for every cell
    static const s32 INDEX_NUM = (SIDE_NUM - 1) * (SIDE_NUM - 1) * 6;
    // the points are written into one buffer while the other one may still be drawn
    static const s32 BUFFER_NUM = 2;

    // the bits of m_Flags
    enum Flag : u8
    {
        FLAG_ENABLED = 1 << 0, // AddToScene may add the cloth
        FLAG_VISIBLE = 1 << 1, // AddToScene added it: the points move
    };

    // the commands that are the same in every frame: the shader and its uniforms
    struct SetupCommand
    {
        SetupCommand() : pCommand(NULL), num(0) {}
        void Create(GrShader* shader, ssys::ma::Allocator* allocator); // 0x00170ACC

        u32* pCommand; // 0x0
        s32 num;       // 0x4 in words
    };

    FlagFunctor()
        : m_Buffer(0), m_WindAngle(), m_Unknown29E6(), m_WaveAngles(), m_ColorScale(1.0f), m_Radius(32.0f),
          m_Flags(FLAG_ENABLED | FLAG_VISIBLE)
    {
    }
    virtual ~FlagFunctor(); // 0x001C9E14 slot 0x00
    // 0x001C9DEC slot 0x04 (deleting dtor)
    virtual void Draw(nw::gfx::MeshRenderer* renderer, const nn::math::MTX34& viewMatrix); // 0x001C9730 slot 0x08

    // the node, the vertex setup and the points at rest (isMirrored: the texture is mirrored)
    void Initialize(ssys::ma::Allocator* allocator, const nn::math::MTX34& matrix, bool isMirrored); // 0x001C99F4
    // the model whose material is used
    bool CreateModel(nw::gfx::res::ResSceneObject resource, ssys::ma::Allocator* allocator); // 0x001C8878
    // a step of the cloth: the wind and the movement of the matrix push the points
    void Update(const nn::math::MTX34& matrix, const nn::math::VEC3& wind); // 0x001C88C8
    // a step of the wave
    void UpdateWave(const nn::math::MTX34& matrix); // 0x001C8F18
    // adds the cloth to the scene if it is enabled and the sphere around it is in view
    void AddToScene(); // 0x001C9D28

    void SetupVertices(ssys::ma::Allocator* allocator); // 0x001C9290
    u32* MakeDrawCommand(u32* command); // 0x001C94E0
    // the draw function of the node (userData: the functor)
    static void DrawOpaque(nw::gfx::MeshRenderer* renderer, void* userData); // 0x0018837C

    g3d::Func m_Func;                                              // 0x0004
    g3d::Model m_Model;                                            // 0x000C
    nn::gr::CTR::Vertex m_FrontVertices[BUFFER_NUM];               // 0x0018
    nn::gr::CTR::Vertex m_BackVertices[BUFFER_NUM];                // 0x0F38
    nn::gr::CTR::Vertex::IndexStream m_FrontStream;                // 0x1E58
    nn::gr::CTR::Vertex::IndexStream m_BackStream;                 // 0x1E64
    SetupCommand m_SetupCommand;                                   // 0x1E70
    nn::math::MTX34 m_Matrix;                                      // 0x1E78
    s32 m_Buffer;                                                  // 0x1EA8 the buffer written last
    nn::math::VEC3 m_Wind;                                         // 0x1EAC
    nn::math::VEC3 m_Positions[BUFFER_NUM][POINT_CAPACITY];        // 0x1EB8
    nn::math::VEC3 m_Normals[BUFFER_NUM][POINT_CAPACITY];          // 0x21B8
    nn::math::VEC3 m_BackNormals[BUFFER_NUM][POINT_CAPACITY];      // 0x24B8
    nn::math::VEC2 m_TexCoords[POINT_CAPACITY];                    // 0x27B8
    u8 m_FrontIndices[INDEX_NUM];                                  // 0x28B8
    u8 m_BackIndices[INDEX_NUM];                                   // 0x28EE
    nn::math::VEC3 m_Velocities[POINT_NUM];                        // 0x2924
    math::Angle16 m_WindAngle;                                     // 0x29E4
    math::Angle16 m_Unknown29E6;                                   // 0x29E6
    math::Angle16 m_WaveAngles[4];                                 // 0x29E8 (only the first one is used)
    f32 m_ColorScale;                                              // 0x29F0 the first value of the uniform IrScale
    nn::math::VEC3 m_Center;                                       // 0x29F4 the sphere around the cloth
    f32 m_Radius;                                                  // 0x2A00
    u8 m_Flags;                                                    // 0x2A04 Flag
    u8 _unk2A05[3];
};
ASSERT_OFFSET(FlagFunctor, m_FrontStream, 0x1E58);
ASSERT_OFFSET(FlagFunctor, m_Positions, 0x1EB8);
ASSERT_OFFSET(FlagFunctor, m_FrontIndices, 0x28B8);
ASSERT_OFFSET(FlagFunctor, m_Velocities, 0x2924);
ASSERT_OFFSET(FlagFunctor, m_ColorScale, 0x29F0);
ASSERT_SIZE(FlagFunctor, 0x2A08);

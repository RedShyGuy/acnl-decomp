#pragma once

#include "decomp.h"
#include "Bs/dBsGrRenderer.h"
#include "Bs/dBsGrRenderer_Functor.h"
#include "math/dAngle16.h"
#include "nn/gr/CTR/gr_Combiner.h"
#include "nn/gr/CTR/gr_Fog.h"
#include "nn/gr/CTR/gr_FragmentLight.h"
#include "nn/gr/CTR/gr_RenderState.h"
#include "nn/gr/CTR/gr_Vertex.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Quaternion.h"
#include "nn/math/math_Vector3.h"
#include "nn/nstd/nstd_String.h"
#include "sead/seadMathCalcCommon.h"
#include "ssys/ma/dHeapAllocator.h"

namespace sead {
class Heap;
} // namespace sead

class GrShader;

// The string of a balloon in the hand of a human (class name from the RTTI; the members and the non-virtual functions
// are ours and only named where ToolBank shows them).
// RTTI 13BalloonString @ 0x008CB888
// vtable 0x008EEC50 (vptr 0x008EEC58), offset_to_top 0, 7 entries
class BalloonString : public ::BsGrRenderer::Functor
{
public:
    // (the vector type of this file: its constructors are defined in another file, next to ssys::ma::Normalize, and
    // armlink put the single instruction of Vec3(x, y, z) in the place of its calls. It is most likely ssys::ma::Vec3,
    // which is still a placeholder in forward.h; move it to ssys/ma when that one is known.)
    struct Vec3 : public nn::math::VEC3
    {
        Vec3(); // 0x003041A4
        Vec3(f32 fx, f32 fy, f32 fz); // 0x0056AEB8

        void Set(f32 fx, f32 fy, f32 fz)
        {
            x = fx;
            y = fy;
            z = fz;
        }
        f32 GetLength() const
        {
            f32 square = x * x;
            square += y * y;
            square += z * z;
            return __sqrtf(square);
        }

        Vec3 operator*(f32 f) const { return Vec3(x * f, y * f, z * f); }
        Vec3 operator-(const nn::math::VEC3& v) const { return Vec3(x - v.x, y - v.y, z - v.z); }
        Vec3& operator=(const Vec3& v)
        {
            x = v.x;
            y = v.y;
            z = v.z;
            return *this;
        }
        Vec3& operator+=(const Vec3& v)
        {
            x += v.x;
            y += v.y;
            z += v.z;
            return *this;
        }
        Vec3& operator-=(const Vec3& v)
        {
            x -= v.x;
            y -= v.y;
            z -= v.z;
            return *this;
        }
        Vec3& operator*=(f32 f)
        {
            x *= f;
            y *= f;
            z *= f;
            return *this;
        }
    };

    // the matrix of the uniform UnivReg
    struct Matrix : public nn::math::MTX34
    {
        explicit Matrix(const nn::math::MTX34& matrix) : nn::math::MTX34(matrix) {}

        // no rotation, the translation is left
        Matrix& ResetBases()
        {
            m[0][0] = 1.0f;
            m[0][1] = 0.0f;
            m[0][2] = 0.0f;
            m[1][0] = 0.0f;
            m[1][1] = 1.0f;
            m[1][2] = 0.0f;
            m[2][0] = 0.0f;
            m[2][1] = 0.0f;
            m[2][2] = 1.0f;
            return *this;
        }
        void Scale(const nn::math::VEC3& scale)
        {
            sead::Matrix34CalcCtr<f32>::scaleBases(*this, scale.x, scale.y, scale.z);
        }
    };

    // the commands that are the same in every frame: the shader and its uniforms (compare FlagFunctor::SetupCommand)
    struct SetupCommand
    {
        SetupCommand() : pCommand(NULL), num(0) {}
        // returns the end of the copy
        u32* Copy(u32* command) const
        {
            nnnstdMemCpy(command, pCommand, num * sizeof(u32));
            return command + num;
        }

        u32* pCommand; // 0x0
        s32 num;       // 0x4 in words
    };

    // (an angle with a constructor: math::Angle16 is an aggregate)
    struct Direction : public math::Angle16
    {
        Direction() { value = 0; }
        using math::Angle16::operator=;
    };

    // the points of the string (0: the hand) and the corners of the ribbon drawn through them (two corners for each of
    // the first four points, in two buffers that alternate)
    static const s32 POINT_NUM = 5;
    static const s32 RIBBON_POINT_NUM = 4;
    static const s32 BUFFER_NUM = 2;
    static const s32 INDEX_NUM = (RIBBON_POINT_NUM - 1) * 6;

    // (inline in Create)
    BalloonString();

    // a new string in heap (alignment 4)
    static BalloonString* Create(sead::Heap* heap); // 0x00213160

    virtual ~BalloonString(); // 0x00213808 slot 0x00
    // 0x002137C0 slot 0x04 (deleting dtor)
    void Draw(nw::gfx::MeshRenderer* renderer); // 0x00213358 slot 0x08
    // the matrix of the balloon at the end of the string from the matrix of the hand (slot 0x10/0x14/0x18 by the state)
    virtual const nn::math::MTX34* vf_0x0C(const nn::math::MTX34* matrix); // 0x002134C4 slot 0x0C
    virtual const nn::math::MTX34* vf_0x10(const nn::math::MTX34* matrix); // 0x00213518 slot 0x10 the first call: a straight string
    virtual const nn::math::MTX34* vf_0x14(const nn::math::MTX34* matrix); // 0x002115FC slot 0x14 held: the string follows the hand
    virtual const nn::math::MTX34* vf_0x18(); // 0x00212040 slot 0x18 released: it flies away

    // (true; adds the string to the renderer when it is shown)
    bool Func21348C(); // 0x0021348C
    // destroys the string in place (the memory is freed by the caller; ToolBank calls it)
    void Destroy(); // 0x0021350C
    // the string is released in direction (60 frames)
    void Release(math::Angle16 direction); // 0x00213790

    // the render state, the saved commands of the shader, the vertex attributes and the indices
    void Setup(); // 0x002111E8
    // the corners of the ribbon in the current buffer
    void UpdateRibbon(); // 0x00211420
    // the commands of the combiner, the fog and the render state
    u32* MakeStateCommand(u32* command); // 0x00212B38
    // the commands that draw the ribbon
    u32* MakeDrawCommand(u32* command); // 0x00212DB0
    // turns the balloon towards the end of the string step by step / at once
    void UpdateRotation(const Vec3& up); // 0x00212EEC
    void ResetRotation(const Vec3& up); // 0x00213090

    // (inline) the string is released
    bool IsReleased() const { return m_IsReleased; }

    nn::gr::CTR::RenderState m_RenderState;         // 0x0008
    nn::gr::CTR::Fog m_Fog;                         // 0x0088
    nn::gr::CTR::Combiner m_Combiner;               // 0x02A0
    nn::gr::CTR::FragmentLight m_FragmentLight;     // 0x0334 (not used)
    nn::gr::CTR::Vertex m_Vertices[BUFFER_NUM];     // 0x04E4
    nn::gr::CTR::Vertex::IndexStream m_IndexStream; // 0x1404
    nn::gr::CTR::Vertex::InterleaveInfo m_InterleaveInfo; // 0x1410 (not used)
    SetupCommand m_SetupCommand;                    // 0x1450
    ssys::ma::HeapAllocator m_Allocator;            // 0x1458
    nn::math::QUAT m_Rotation;                      // 0x1460 of the balloon
    nn::math::MTX34 m_HandMatrix;                   // 0x1470
    nn::math::MTX34 m_BalloonMatrix;                // 0x14A0
    Vec3 m_Points[POINT_NUM];             // 0x14D0 relative to the hand
    Vec3 m_Directions[POINT_NUM];         // 0x150C of the string at the points
    Vec3 m_Velocities[POINT_NUM];         // 0x1548
    nn::math::VEC3 m_Scale;               // 0x1584 of the matrix of the hand
    Vec3 m_Corners[BUFFER_NUM][RIBBON_POINT_NUM * 2]; // 0x1590
    u8 m_Indices[INDEX_NUM];                        // 0x1650
    u8 m_BufferIndex;                               // 0x1662
    s16 m_ReleaseFrames;                            // 0x1664
    Direction m_Direction;                          // 0x1666
    u8 m_Color;                                     // 0x1668 (0xFF: the color of the model)
    bool m_IsInitialized;                           // 0x1669 vf_0x10 was called
    bool m_IsReleased;                              // 0x166A
};
ASSERT_OFFSET(BalloonString, m_Fog, 0x88);
ASSERT_OFFSET(BalloonString, m_Vertices, 0x4E4);
ASSERT_OFFSET(BalloonString, m_InterleaveInfo, 0x1410);
ASSERT_OFFSET(BalloonString, m_Allocator, 0x1458);
ASSERT_OFFSET(BalloonString, m_Points, 0x14D0);
ASSERT_OFFSET(BalloonString, m_Scale, 0x1584);
ASSERT_OFFSET(BalloonString, m_ReleaseFrames, 0x1664);
ASSERT_SIZE(BalloonString, 0x166C);

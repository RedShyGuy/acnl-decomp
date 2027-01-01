#include "Other/dBalloonString.h"
#include "Bs/dBsGrRenderer.h"
#include "Bs/dBsGrRenderer_Functor.h"
#include "g3d/g3d_System.h"
#include "nn/gx/gx_Api.h"
#include "nn/math/math_Api.h"
#include "Other/dGrShader.h"
#include "sead/seadMathCalcCommon.h"
#include "sead/seadNew.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Extern.h"
#include <math.h>

namespace {
// the parameter of nngxGetCmdlistParameteri: the current address of the command buffer
const GLenum CMDLIST_CURRENT_ADDRESS = 0x208;
// the heap of the commands
const u32 HEAP_SIZE = 0x1000;
// the frames of the flight after the release, those with wind and the last ones in which the string fades out
const s32 RELEASE_FRAMES = 60;
const s32 WIND_FRAMES = 30;
const s32 FADE_FRAMES = 15;
// the distance of two points of the string at rest and the largest one
const f32 SEGMENT_LENGTH = 9.0f;
const f32 SEGMENT_LENGTH_MAX = 10.8f;
// how strongly the string pulls its points together
const f32 STIFFNESS = 0.35f;
// the part of the velocity that is left after a frame
const f32 DAMPING = 0.75f;

// the current address of the command buffer
inline u32* GetCurrentCommand(u32** command)
{
    nngxGetCmdlistParameteri(CMDLIST_CURRENT_ADDRESS, reinterpret_cast<GLint*>(command));
    return *command;
}

// the direction up at the position of matrix: the world is curved around the x axis
inline BalloonString::Vec3 GetUp(const nn::math::MTX34& matrix)
{
    BalloonString::Vec3 up(0.0f, matrix.m[1][3], matrix.m[2][3]);
    if (!ssys::ma::Normalize(&up)) {
        up.Set(0.0f, 1.0f, 0.0f);
    }
    return up;
}

// point is at most SEGMENT_LENGTH_MAX away from anchor
inline void LimitDistance(BalloonString::Vec3* point, const BalloonString::Vec3& anchor)
{
    BalloonString::Vec3 offset = *point;
    offset -= anchor;
    const f32 length = offset.GetLength();
    if (length > SEGMENT_LENGTH_MAX) {
        *point = anchor;
        offset *= SEGMENT_LENGTH_MAX / length;
        *point += offset;
    }
}
} // namespace

// (inline in Create)
inline BalloonString::BalloonString()
    : BsGrRenderer::Functor(-1), m_BufferIndex(0), m_ReleaseFrames(0), m_Color(255), m_IsInitialized(false),
      m_IsReleased(false)
{
}

// 0x00213808 slot 0x00
// 0x002137C0 (deleting dtor)
BalloonString::~BalloonString()
{
    if (m_Allocator.m_pHeap != NULL) {
        m_Allocator.DestroyHeap();
    }
}

// 0x00213160 (name is ours)
BalloonString* BalloonString::Create(sead::Heap* heap)
{
    BalloonString* string = new (heap, 4) BalloonString();
    string->m_Allocator.CreateExpHeap(HEAP_SIZE, heap, sead::SafeStringBase<char>("BalloonString"),
                                      sead::Heap::HEAP_DIRECTION_FORWARD, false);
    string->Setup();
    return string;
}

// 0x0021350C (name is ours)
void BalloonString::Destroy()
{
    this->~BalloonString();
}

// 0x00213358 slot 0x08 | virtual slot, introduced by BalloonString
void BalloonString::Draw(nw::gfx::MeshRenderer* renderer)
{
    (void)renderer;
    GrShader* shader = BsGrRenderer::GetInstance()->GetShader();
    g3d::SetupRenderContext();
    u32* command;
    u32* start = GetCurrentCommand(&command);
    command = m_SetupCommand.Copy(start);

    // the scale and the translation of the hand
    Matrix matrix(m_HandMatrix);
    matrix.ResetBases().Scale(m_Scale);
    command = GrShader::PutMatrixUniform(command, shader->m_pFloatUniforms[GrShader::FLOAT_UNIFORM_UNIV_REG], &matrix);
    command = MakeStateCommand(command);
    command = MakeDrawCommand(command);
    nngxMoveCommandbufferPointer((reinterpret_cast<uptr>(command) - reinterpret_cast<uptr>(start)) & ~3);
    if (m_BufferIndex != 0) {
        m_BufferIndex = 0;
    } else {
        m_BufferIndex = 1;
    }
}

// 0x0021348C (name after the address)
bool BalloonString::Func21348C()
{
    if (!m_IsInitialized) {
        return false;
    }
    if (BsGrRenderer::GetInstance() != NULL) {
        BsGrRenderer::GetInstance()->AddOpaque(this);
    }
    return true;
}

// 0x002134C4 slot 0x0C
const nn::math::MTX34* BalloonString::vf_0x0C(const nn::math::MTX34* matrix)
{
    if (m_IsInitialized) {
        if (m_IsReleased) {
            return vf_0x18();
        }
        return vf_0x14(matrix);
    }
    m_IsInitialized = true;
    return vf_0x10(matrix);
}

// 0x00213790 (name is ours)
void BalloonString::Release(math::Angle16 direction)
{
    m_IsReleased = true;
    m_Direction = direction;
    m_ReleaseFrames = RELEASE_FRAMES;
}

// 0x00213518 slot 0x10
const nn::math::MTX34* BalloonString::vf_0x10(const nn::math::MTX34* matrix)
{
    Vec3 handUp = GetUp(*matrix);
    nn::math::MTX34 hand(*matrix);
    hand.m[1][3] += handUp.y * 2.0f;
    hand.m[2][3] += handUp.z * 2.0f;
    const nn::math::MTX34& handMatrix = hand;
    sead::Matrix34CalcCtr<f32>::copy(m_HandMatrix, handMatrix);

    Vec3* points = m_Points;
    Vec3* directions = m_Directions;
    Vec3* velocities = m_Velocities;
    Vec3 axisX(hand.m[0][0], hand.m[1][0], hand.m[2][0]);
    Vec3 axisY(hand.m[0][1], hand.m[1][1], hand.m[2][1]);
    Vec3 axisZ(hand.m[0][2], hand.m[1][2], hand.m[2][2]);
    Vec3& scale = static_cast<Vec3&>(m_Scale);
    scale.Set(axisX.GetLength(), axisY.GetLength(), axisZ.GetLength());

    Vec3 point = static_cast<const Vec3&>(VEC3_ZERO);
    Vec3 up(0.0f, hand.m[1][3], hand.m[2][3]);
    if (!ssys::ma::Normalize(&up)) {
        up.Set(0.0f, 1.0f, 0.0f);
    }
    Vec3 step(up.x * SEGMENT_LENGTH, up.y * SEGMENT_LENGTH, up.z * SEGMENT_LENGTH);
    for (s32 i = 0; i < POINT_NUM; i++) {
        points[i] = point;
        directions[i] = up;
        velocities[i] = static_cast<const Vec3&>(VEC3_ZERO);
        point += step;
    }

    point = points[3];
    ResetRotation(up);
    m_BalloonMatrix.m[0][3] = m_HandMatrix.m[0][3] + point.x * m_Scale.x;
    m_BalloonMatrix.m[1][3] = m_HandMatrix.m[1][3] + point.y * m_Scale.y;
    m_BalloonMatrix.m[2][3] = m_HandMatrix.m[2][3] + point.z * m_Scale.z;
    return &m_BalloonMatrix;
}

// 0x002115FC slot 0x14
const nn::math::MTX34* BalloonString::vf_0x14(const nn::math::MTX34* matrix)
{
    Vec3 handUp = GetUp(*matrix);
    nn::math::MTX34 hand(*matrix);
    hand.m[1][3] += handUp.y * 2.0f;
    hand.m[2][3] += handUp.z * 2.0f;
    {
        Vec3 axisX(hand.m[0][0], hand.m[1][0], hand.m[2][0]);
        Vec3 axisY(hand.m[0][1], hand.m[1][1], hand.m[2][1]);
        Vec3 axisZ(hand.m[0][2], hand.m[1][2], hand.m[2][2]);
        Vec3& scale = static_cast<Vec3&>(m_Scale);
        scale.Set(axisX.GetLength(), axisY.GetLength(), axisZ.GetLength());
    }

    // the points are relative to the hand: they stay behind when it moves
    Vec3 move(hand.m[0][3] - m_HandMatrix.m[0][3], hand.m[1][3] - m_HandMatrix.m[1][3],
                              hand.m[2][3] - m_HandMatrix.m[2][3]);
    sead::Matrix34CalcCtr<f32>::copy(m_HandMatrix, hand);
    Vec3 up = GetUp(hand);
    Vec3 gravity = up * -0.075f;

    m_Points[0] = static_cast<const Vec3&>(VEC3_ZERO);
    Vec3 forward(0.0f, 0.0f, 1.0f);
    math::Angle16 tilt = {0x400};
    ssys::ma::RotateX(&forward, tilt);
    math::Angle16 turn = {static_cast<u16>(-0x400)};
    ssys::ma::RotateY(&forward, turn);
    sead::Vector3CalcCtr<f32>::rotate(m_Directions[0], hand, forward);
    for (s32 i = 1; i < POINT_NUM; i++) {
        m_Points[i] -= move;
    }

    for (s32 i = 1; i < POINT_NUM - 1; i++) {
        Vec3& point = m_Points[i];
        Vec3& direction = m_Directions[i];
        Vec3& velocity = m_Velocities[i];
        const Vec3& previous = m_Points[i - 1];
        Vec3 toPrevious = previous;
        toPrevious -= point;
        const f32 previousLength = toPrevious.GetLength();
        Vec3 toNext = m_Points[i + 1];
        toNext -= point;
        const f32 nextLength = toNext.GetLength();
        if (!ssys::ma::Normalize(&toPrevious)) {
            toPrevious = up * -1.0f;
        }
        if (!ssys::ma::Normalize(&toNext)) {
            toNext = up;
        }
        direction.Set((toNext.x - toPrevious.x) * 0.5f, (toNext.y - toPrevious.y) * 0.5f,
                      (toNext.z - toPrevious.z) * 0.5f);
        if (!ssys::ma::Normalize(&direction)) {
            direction = up;
        }
        toPrevious *= (previousLength - SEGMENT_LENGTH) * STIFFNESS;
        toNext *= (nextLength - SEGMENT_LENGTH) * STIFFNESS;
        velocity += toPrevious;
        velocity += toNext;
        velocity += gravity;
        // the hand bends the string at its start, the balloon pulls it up at its end
        velocity += m_Directions[0] * 0.05f * static_cast<f32>(POINT_NUM - i) * 0.2f;
        const f32 rate = static_cast<f32>(i) * 0.25f;
        velocity += up * 1.25f * (rate * rate);
        velocity *= DAMPING;
        point += velocity;
        LimitDistance(&point, previous);
    }

    {
        Vec3& point = m_Points[POINT_NUM - 1];
        Vec3& velocity = m_Velocities[POINT_NUM - 1];
        const Vec3& previous = m_Points[POINT_NUM - 2];
        Vec3 toPrevious = previous - point;
        const f32 length = toPrevious.GetLength();
        if (!ssys::ma::Normalize(&toPrevious)) {
            toPrevious = up * -1.0f;
        }
        m_Directions[POINT_NUM - 1].Set(-toPrevious.x, -toPrevious.y, -toPrevious.z);
        toPrevious *= (length - SEGMENT_LENGTH) * STIFFNESS;
        velocity += toPrevious;
        velocity += up * 1.25f;
        velocity *= DAMPING;
        point += velocity;
        LimitDistance(&point, previous);
    }

    UpdateRotation(up);
    m_BalloonMatrix.m[0][3] = m_HandMatrix.m[0][3] + m_Points[3].x * m_Scale.x;
    m_BalloonMatrix.m[1][3] = m_HandMatrix.m[1][3] + m_Points[3].y * m_Scale.y;
    m_BalloonMatrix.m[2][3] = m_HandMatrix.m[2][3] + m_Points[3].z * m_Scale.z;
    return &m_BalloonMatrix;
}

// 0x00212040 slot 0x18
const nn::math::MTX34* BalloonString::vf_0x18()
{
    if (m_ReleaseFrames != 0) {
        m_ReleaseFrames--;
    }
    if (m_ReleaseFrames < FADE_FRAMES) {
        m_Color = static_cast<u8>(static_cast<f32>(m_ReleaseFrames) * 255.0f / 15.0f);
    }
    Vec3 up = GetUp(m_HandMatrix);

    // the direction of the wind along the ground
    Vec3 right(1.0f, 0.0f, 0.0f);
    nn::math::MTX34 ground;
    ground.m[0][0] = 1.0f;
    ground.m[1][0] = 0.0f;
    ground.m[2][0] = 0.0f;
    ground.m[0][1] = up.x;
    ground.m[1][1] = up.y;
    ground.m[2][1] = up.z;
    ground.m[0][2] = right.y * up.z - right.z * up.y;
    ground.m[1][2] = right.z * up.x - right.x * up.z;
    ground.m[2][2] = right.x * up.y - right.y * up.x;
    ground.m[0][3] = 0.0f;
    ground.m[1][3] = 0.0f;
    ground.m[2][3] = 0.0f;
    ssys::ma::RotateY(&ground, m_Direction);
    Vec3 wind(1.0f, 0.0f, 0.0f);
    sead::Vector3CalcCtr<f32>::rotate(wind, ground, wind);
    f32 strength = 0.0f;
    const s32 frame = RELEASE_FRAMES - m_ReleaseFrames;
    if (frame < WIND_FRAMES) {
        strength = static_cast<f32>(WIND_FRAMES - frame) / 30.0f;
    }
    Vec3 gravity = up * -0.075f;

    {
        Vec3& point = m_Points[POINT_NUM - 1];
        Vec3& velocity = m_Velocities[POINT_NUM - 1];
        Vec3 toPrevious = m_Points[POINT_NUM - 2] - point;
        const f32 length = toPrevious.GetLength();
        if (!ssys::ma::Normalize(&toPrevious)) {
            toPrevious = up * -1.0f;
        }
        m_Directions[POINT_NUM - 1].Set(-toPrevious.x, -toPrevious.y, -toPrevious.z);
        toPrevious *= (length - SEGMENT_LENGTH) * STIFFNESS;
        velocity += toPrevious;
        velocity += up * 1.15f;
        velocity += wind * 0.6f * strength;
        velocity *= DAMPING;
        point += velocity;
    }

    for (s32 i = POINT_NUM - 2; i > 0; i--) {
        Vec3& point = m_Points[i];
        Vec3& direction = m_Directions[i];
        Vec3& velocity = m_Velocities[i];
        const Vec3& next = m_Points[i + 1];
        Vec3 toPrevious = m_Points[i - 1];
        toPrevious -= point;
        const f32 previousLength = toPrevious.GetLength();
        Vec3 toNext = next;
        toNext -= point;
        const f32 nextLength = toNext.GetLength();
        if (!ssys::ma::Normalize(&toPrevious)) {
            toPrevious = up * -1.0f;
        }
        if (!ssys::ma::Normalize(&toNext)) {
            toNext = up;
        }
        direction.Set((toNext.x - toPrevious.x) * 0.5f, (toNext.y - toPrevious.y) * 0.5f,
                      (toNext.z - toPrevious.z) * 0.5f);
        if (!ssys::ma::Normalize(&direction)) {
            direction = up;
        }
        toPrevious *= (previousLength - SEGMENT_LENGTH) * STIFFNESS;
        toNext *= (nextLength - SEGMENT_LENGTH) * STIFFNESS;
        velocity += toPrevious;
        velocity += toNext;
        velocity += gravity;
        strength *= 0.8f;
        velocity += wind * 0.6f * strength;
        velocity *= DAMPING;
        point += velocity;
        LimitDistance(&point, next);
    }

    {
        Vec3& point = m_Points[0];
        Vec3& velocity = m_Velocities[0];
        const Vec3& next = m_Points[1];
        Vec3 toNext = next - point;
        const f32 length = toNext.GetLength();
        if (!ssys::ma::Normalize(&toNext)) {
            toNext = up * -1.0f;
        }
        m_Directions[0].Set(toNext.x, toNext.y, toNext.z);
        toNext *= (length - SEGMENT_LENGTH) * STIFFNESS;
        velocity += toNext;
        velocity += gravity;
        velocity *= DAMPING;
        // (the velocity is not used)
        LimitDistance(&point, next);
    }

    // the first point is the new origin
    Vec3 move = m_Points[0];
    for (s32 i = 0; i < POINT_NUM; i++) {
        m_Points[i] -= move;
    }
    m_HandMatrix.m[0][3] += move.x;
    m_HandMatrix.m[1][3] += move.y;
    m_HandMatrix.m[2][3] += move.z;

    UpdateRotation(up);
    m_BalloonMatrix.m[0][3] = m_HandMatrix.m[0][3] + m_Points[3].x * m_Scale.x;
    m_BalloonMatrix.m[1][3] = m_HandMatrix.m[1][3] + m_Points[3].y * m_Scale.y;
    m_BalloonMatrix.m[2][3] = m_HandMatrix.m[2][3] + m_Points[3].z * m_Scale.z;
    return &m_BalloonMatrix;
}

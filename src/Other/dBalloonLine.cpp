#include "Other/dBalloonLine.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsGrRenderer.h"
#include "Bs/dBsGrRenderer_Functor.h"
#include "hobj/hobj_Extern.h"
#include "nn/gx/gx_Api.h"
#include "nn/math/math_Api.h"
#include "Other/dGrShader.h"
#include "Other/dWorldCurve.h"
#include "sead/seadHeapMgr.h"
#include "sead/seadMathCalcCommon.h"
#include "sead/seadNew.h"
#include "ssys/ma/dFlushCache.h"
#include "ssys/ma/ma_Math.h"
#include <math.h>
#include <string.h>

namespace {
// the parameter of nngxGetCmdlistParameteri: the current address of the command buffer
const GLenum CMDLIST_CURRENT_ADDRESS = 0x208;
// the program of the default shader
const s32 SHADER_INDEX = 2;
// the heap of the commands
const u32 HEAP_SIZE = 0x1000;
// a quarter turn in radians and radians to the index of SinCosFIdx (256 = a full turn)
const f32 QUARTER_TURN = 0x1.921FB6p+0f;
const f32 RAD_TO_FIDX = 0x1.45F306p+5f;
// the width of the prism in the width of the line
const f32 WIDTH_SCALE = 0x1.99999Ap-2f;
// the blue of the light color is made stronger
const f32 BLUE_SCALE = 0x1.666666p+0f;

// the heap of the allocator, else the current one
inline sead::Heap* GetHeap(ssys::ma::Allocator* allocator)
{
    sead::Heap* heap = allocator->m_pHeap;
    if (heap == NULL) {
        heap = sead::HeapMgr::s_pInstance->getCurrentHeap();
    }
    return heap;
}

// a color value clamped to 255
inline u8 ClampColor(f32 value)
{
    return static_cast<u8>(value > 255.0f ? 255.0f : value);
}
} // namespace

// 0x001C23DC slot 0x00
// 0x001C23A4 (deleting dtor)
BalloonLine::~BalloonLine()
{
    if (m_Allocator.m_pHeap != NULL) {
        m_Allocator.DestroyHeap();
    }
}

// 0x001C1C94 (name is ours)
BalloonLine* BalloonLine::Create(sead::Heap* heap)
{
    BalloonLine* line = new (heap, 4) BalloonLine();
    line->m_Allocator.CreateExpHeap(HEAP_SIZE, heap, sead::SafeStringBase<char>("BalloonString"),
                                    sead::Heap::HEAP_DIRECTION_FORWARD, false);
    line->Setup();
    return line;
}

// 0x001C15B8 (name is ours)
void BalloonLine::Setup()
{
    m_RenderState.m_Blend.m_IsEnable = true;
    m_RenderState.m_AlphaTest.m_IsEnable = true;
    m_RenderState.m_AlphaTest.m_Func = 1;
    m_RenderState.m_AlphaTest.m_RefValue = 26;
    m_RenderState.m_Blend.m_EquationRgb = 0;
    m_RenderState.m_Blend.m_DstRgb = 7;
    m_RenderState.m_Blend.m_SrcRgb = 6;
    m_RenderState.m_Blend.m_EquationAlpha = 0;
    m_RenderState.m_Blend.m_DstAlpha = 7;
    m_RenderState.m_Blend.m_SrcAlpha = 6;
    m_RenderState.m_WBuffer.m_IsEnablePolygonOffset = true;
    m_RenderState.m_WBuffer.m_PolygonOffsetUnit = 0.0f;
    m_RenderState.m_DepthTest.m_IsEnable = true;
    m_RenderState.m_DepthTest.m_IsEnableWrite = true;
    m_RenderState.m_DepthTest.m_Func = 4;
    m_RenderState.m_Culling.m_IsEnable = false;
    m_Combiner.m_Stages[0].m_Alpha.m_Operand[0] = 0;
    m_Combiner.m_Stages[0].m_Alpha.m_Operand[1] = 0;

    GrShader* shader = &BsGrRenderer::GetInstance()->m_Shader;
    if (shader->m_pInputs[0] == NULL) {
        shader->Setup(SHADER_INDEX);
    }
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_UV_MAP_0, true);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_VERT_A, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_VERT_L, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_SMO_SK, false);

    // (the largest block, made smaller when the commands are known)
    sead::Heap* heap = GetHeap(&m_Allocator);
    m_pSetupCommands = static_cast<u32*>(heap->tryAlloc(heap->getMaxAllocatableSize(4), 4));

    // 0x00987AC0 (guard 0x0094F468)
    static const nn::math::MTX34 s_BalloonLineIdentity(nn::math::MTX34::Identity());
    // 0x00987AF0 (guard 0x0094F464)
    static const f32 s_BalloonLinePositionOffset[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    // (unused: a vector of ones at 0x00987B00 (guard 0x0094F460) and of zeros at 0x00987B10 (guard 0x0094F45C))
    // 0x00987B20 (guard 0x0094F458)
    static const nn::math::MTX34 s_BalloonLineScales(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f,
                                                     1.0f);
    (void)s_BalloonLineIdentity;

    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_SMO_SK, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_RGD_SK, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_HEMI_L, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_HEMI_O, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_VERT_A, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_UV_MAP_0, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_UV_MAP_1, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_UV_MAP_2, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_VERT_L, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_TEX_1, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_TEX_2, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_QUATE, false);
    u32* command = shader->m_pShader->MakeFullCommand(m_pSetupCommands);
    command = GrShader::PutVectorUniform(command, shader->m_pFloatUniforms[GrShader::FLOAT_UNIFORM_POS_OFFS],
                                         s_BalloonLinePositionOffset);
    command = GrShader::PutMatrixUniform(command, shader->m_pFloatUniforms[GrShader::FLOAT_UNIFORM_IR_SCALE],
                                         &s_BalloonLineScales);

    heap = GetHeap(&m_Allocator);
    m_SetupCommandCount = command - m_pSetupCommands;
    m_pSetupCommands = static_cast<u32*>(heap->resizeBack(m_pSetupCommands, m_SetupCommandCount * sizeof(u32)));

    SetupShape(shader);
    // (only the points are flushed)
    ssys::ma::FlushCache::AddEntry(reinterpret_cast<uptr>(m_Positions), sizeof(m_Positions));
}

// 0x001C1A5C (name is ours)
void BalloonLine::SetupShape(GrShader* shader)
{
    std::memset(&m_Positions[POINT_BOTTOM_CENTER], 0, sizeof(ssys::ma::Vec3));
    std::memset(&m_Normals[POINT_BOTTOM_CENTER], 0, sizeof(ssys::ma::Vec3));
    m_Normals[POINT_BOTTOM_CENTER].y = -1.0f;
    std::memset(&m_Positions[POINT_TOP_CENTER], 0, sizeof(ssys::ma::Vec3));
    m_Positions[POINT_TOP_CENTER].y = 1.0f;
    m_Normals[POINT_TOP_CENTER] = m_Positions[POINT_TOP_CENTER];

    for (s32 i = 0; i < SIDE_NUM; i++) {
        f32 sin;
        f32 cos;
        nn::math::SinCosFIdx(&sin, &cos, static_cast<f32>(i) * QUARTER_TURN * RAD_TO_FIDX);
        ssys::ma::Vec3* points = &m_Positions[i * 4];
        points[0].x = cos;
        points[0].y = 0.0f;
        points[0].z = sin;
        points[1] = points[0];
        points[2] = points[0];
        points[2].y = 1.0f;
        points[3] = points[2];
        ssys::ma::Vec3* normals = &m_Normals[i * 4];
        normals[0] = m_Normals[POINT_BOTTOM_CENTER];
        normals[1] = points[0];
        normals[2] = points[0];
        normals[3] = m_Normals[POINT_TOP_CENTER];
    }

    for (s32 i = 0; i < SIDE_NUM; i++) {
        // the corners of this side and of the next one
        const u16 side = i * 4;
        const u16 next = (side + 4) % (SIDE_NUM * 4);
        u16* indices = &m_Indices[i * 12];
        indices[0] = POINT_BOTTOM_CENTER;
        indices[1] = side;
        indices[2] = next;
        indices[3] = next + 1;
        indices[4] = side + 1;
        indices[5] = side + 2;
        indices[6] = side + 2;
        indices[7] = next + 2;
        indices[8] = next + 1;
        indices[9] = next + 3;
        indices[10] = side + 3;
        indices[11] = POINT_TOP_CENTER;
    }

    m_Vertex.EnableAttrAsArray(*shader->m_pInputs[GrShader::INPUT_POSITION],
                               nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_Positions)), PICA_DATA_VERTEX_ATTR_FLOAT_3);
    m_Vertex.EnableAttrAsArray(*shader->m_pInputs[GrShader::INPUT_NORMAL],
                               nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_Normals)), PICA_DATA_VERTEX_ATTR_FLOAT_3);
    m_IndexStream.m_PhysicalAddr = nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_Indices));
    m_IndexStream.m_DrawVertexCount = INDEX_NUM;
    m_IndexStream.m_IsUnsignedByte = false;
}

// 0x001C1E18 slot 0x08
void BalloonLine::Draw(nw::gfx::MeshRenderer* renderer)
{
    (void)renderer;
    GrShader* shader = &BsGrRenderer::GetInstance()->m_Shader;
    u32* command;
    nngxGetCmdlistParameteri(CMDLIST_CURRENT_ADDRESS, reinterpret_cast<GLint*>(&command));
    u32* start = command;
    command = nn::gr::CTR::Vertex::MakeDisableAttrCommand(command);
    command = m_RenderState.MakeCommand(command, true);
    std::memcpy(command, m_pSetupCommands, m_SetupCommandCount * sizeof(u32));
    command += m_SetupCommandCount;

    // turned towards the end and scaled to it
    m_Matrix.m[0][0] = 1.0f;
    m_Matrix.m[0][1] = 0.0f;
    m_Matrix.m[0][2] = 0.0f;
    m_Matrix.m[1][0] = 0.0f;
    m_Matrix.m[1][1] = 1.0f;
    m_Matrix.m[1][2] = 0.0f;
    m_Matrix.m[2][0] = 0.0f;
    m_Matrix.m[2][1] = 0.0f;
    m_Matrix.m[2][2] = 1.0f;
    m_Matrix.m[0][3] = m_Position.x;
    m_Matrix.m[1][3] = m_Position.y;
    m_Matrix.m[2][3] = m_Position.z;
    if (m_RotationY.value != 0) {
        ssys::ma::RotateY(&m_Matrix, m_RotationY);
    }
    if (m_RotationX.value != 0) {
        ssys::ma::RotateX(&m_Matrix, m_RotationX);
    }
    sead::Matrix34CalcCtr<f32>::scaleBases(m_Matrix, m_Scale.x, m_Scale.y, m_Scale.z);
    command = GrShader::PutMatrixUniform(command, shader->m_pFloatUniforms[GrShader::FLOAT_UNIFORM_UNIV_REG], &m_Matrix);

    // stage 0: the color of the line; stage 1: times the light color (1..3: blue, green, red)
    nn::gr::CTR::Combiner::Stage& stage0 = m_Combiner.m_Stages[0];
    stage0.m_ColorR = m_ColorR;
    stage0.m_ColorG = m_ColorG;
    stage0.m_ColorB = m_ColorB;
    stage0.m_ColorA = m_Alpha;
    stage0.m_Rgb.m_Combine = 0;
    stage0.m_Rgb.m_Source[0] = 14;
    stage0.m_Rgb.m_Source[1] = 14;
    stage0.m_Rgb.m_Source[2] = 14;
    sead::Color4u8 light;
    env::GetColor4u8(&light, env::COLOR_UNKNOWN_0);
    nn::gr::CTR::Combiner::Stage& stage1 = m_Combiner.m_Stages[1];
    stage1.m_ColorR = ClampColor(static_cast<f32>(light.r));
    stage1.m_ColorG = ClampColor(static_cast<f32>(light.g));
    stage1.m_ColorB = ClampColor(static_cast<f32>(light.b) * BLUE_SCALE);
    stage1.m_Rgb.m_Combine = 1;
    stage1.m_Rgb.m_Source[0] = 14;
    stage1.m_Rgb.m_Source[1] = 15;
    stage1.m_Rgb.m_Source[2] = 15;
    stage0.m_Alpha.m_Combine = 0;
    stage0.m_Alpha.m_Source[0] = 14;
    stage0.m_Alpha.m_Source[1] = 14;
    stage0.m_Alpha.m_Source[2] = 14;
    command = m_Combiner.MakeCommand(command);

    command = m_Vertex.MakeEnableAttrCommand(command);
    command = m_Vertex.MakeDrawCommand(command, m_IndexStream);
    command = m_Vertex.MakeDisableEnabledAttrCommand(command);
    command = nn::gr::CTR::Vertex::MakeDisableAttrCommand(command);
    nngxMoveCommandbufferPointer((reinterpret_cast<uptr>(command) - reinterpret_cast<uptr>(start)) & ~3);
}

// 0x001C2250 (name is ours)
bool BalloonLine::AddToRenderer()
{
    if (BsGrRenderer::GetInstance() == NULL) {
        return false;
    }
    if (m_Alpha != 255) {
        BsGrRenderer::GetInstance()->AddTranslucent(this);
    } else {
        BsGrRenderer::GetInstance()->AddOpaque(this);
    }
    return true;
}

// 0x001C22A4 (name is ours)
void BalloonLine::Destroy()
{
    this->~BalloonLine();
}

// 0x001C22B0 (name is ours)
void BalloonLine::SetLine(const ssys::ma::Vec3& end, const ssys::ma::Vec3& origin, f32 width)
{
    ssys::ma::Vec3 curvedEnd;
    GetWorldCurvePositionFromCamera(&curvedEnd, end);
    ssys::ma::Vec3 curvedOrigin;
    GetWorldCurvePositionFromCamera(&curvedOrigin, origin);
    const f32 dx = curvedEnd.x - curvedOrigin.x;
    const f32 dy = curvedEnd.y - curvedOrigin.y;
    const f32 dz = curvedEnd.z - curvedOrigin.z;
    m_Scale.x = width * WIDTH_SCALE;
    m_Scale.y = std::sqrt(dx * dx + dy * dy + dz * dz);
    m_Scale.z = width * WIDTH_SCALE;
    m_Position = curvedOrigin;
    // the prism stands along y: tilted by the elevation, turned by the direction in xz
    const math::Angle16 elevation = math::Angle16::Atan2(dy, std::sqrt(dx * dx + dz * dz));
    const math::Angle16 direction = math::Angle16::Atan2(dx, dz);
    m_RotationX.value = 0x4000 - static_cast<s16>(elevation.value);
    m_RotationY = direction;
    m_RotationZ.value = 0;
}

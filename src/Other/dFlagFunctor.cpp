#include "Other/dFlagFunctor.h"
#include "math/dAngle16.h"
#include "ssys/ma/dVec3.h"
#include "nn/nstd/nstd_String.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsGrRenderer.h"
#include "g3d/g3d_System.h"
#include "graphic/dScreenCamera.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"
#include "nn/gx/gx_Api.h"
#include "nn/math/math_Api.h"
#include "nw/gfx/gfx_MeshRenderer.h"
#include "nw/gfx/gfx_Model.h"
#include "nw/gfx/gfx_RenderContext.h"
#include "nw/gfx/internal/internal_Api.h"
#include "nw/gfx/res/gfx_ResMesh.h"
#include "nw/gfx/res/gfx_ResModel.h"
#include "Other/dFlagFunctorTable.h"
#include "Other/dGrShader.h"
#include "sead/seadCommandBufferCtr.h"
#include "sead/seadHeapMgr.h"
#include "sead/seadMathCalcCommon.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/dFlushCache.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Extern.h"
#include <math.h>
#include <string.h>

extern const nn::math::VEC3 VEC3_ZERO;

namespace {

// the distance of two neighbours at rest, also diagonally
const f32 POINT_DISTANCE = 10.0f;
const f32 POINT_DISTANCE_DIAGONAL = 14.142136f;
// the stretch of a spring counts up to this part of its length
const f32 STRETCH_LIMIT = 0.5f;
const f32 SPRING_FACTOR = 0.4f;
const f32 GRAVITY = -0.2f;
const f32 DAMPING = 0.85f;
// a longer movement of the flag (its square) counts as MOVE_MAX; the part of it that acts as wind
const f32 MOVE_MAX_SQUARE = 2.0f;
const f32 MOVE_MAX = 2.0f;
const f32 MOVE_WIND_FACTOR = 0.6f;

// the wave: the angle of a row in a step, the angle for a distance and the parts of the amplitude
const u16 WAVE_ANGLE_STEP = 853;
const f32 WAVE_DISTANCE_FACTOR = 0.075f;
const f32 WAVE_DISTANCE_ANGLE = 24549.0f;
const f32 WAVE_AMPLITUDE_Z = 0.58f;
const f32 WAVE_AMPLITUDE_Y = 0.03f;
// the cloth hangs down by this from column to column
const f32 WAVE_COLUMN_DROP = -2.0f;

// the radius of the sphere around the cloth
const f32 DEFAULT_RADIUS = 32.0f;
// the draw mode of the left image
const u32 DRAW_MODE_LEFT = 0x400;
// the float uniform of the matrix palette (nw::gfx::MeshRenderer)
const u32 FLOAT_UNIFORM_F32 = 0x80000000;
const u32 UNIFORM_MATRIX_PALETTE = 25;

// the heap of the allocator, else the current one
inline sead::Heap* GetHeap(ssys::ma::Allocator* allocator)
{
    sead::Heap* heap = allocator->m_pHeap;
    if (heap == NULL) {
        heap = sead::HeapMgr::s_pInstance->getCurrentHeap();
    }
    return heap;
}

// the normals of a point from its neighbours (the point itself at the edges)
inline void CalcNormal(ssys::ma::Vec3* normal, ssys::ma::Vec3* backNormal, const ssys::ma::Vec3* positions,
                                     s32 index, s32 left, s32 right, s32 top, s32 bottom)
{
    const ssys::ma::Vec3& pointTop = positions[index + top * FlagFunctor::SIDE_NUM];
    const ssys::ma::Vec3& pointBottom = positions[index + bottom * FlagFunctor::SIDE_NUM];
    const ssys::ma::Vec3& pointLeft = positions[index + left];
    const ssys::ma::Vec3& pointRight = positions[index + right];
    const f32 ax = pointTop.x - pointBottom.x;
    const f32 ay = pointTop.y - pointBottom.y;
    const f32 az = pointTop.z - pointBottom.z;
    const f32 bx = pointRight.x - pointLeft.x;
    const f32 by = pointRight.y - pointLeft.y;
    const f32 bz = pointRight.z - pointLeft.z;
    normal->x = by * az - bz * ay;
    normal->y = bz * ax - bx * az;
    normal->z = bx * ay - by * ax;
    ssys::ma::NormalizeIfPossible(normal);
    backNormal->x = -normal->x;
    backNormal->y = -normal->y;
    backNormal->z = -normal->z;
}

inline u32 GetPhysicalAddr(const void* address)
{
    return nngxGetPhysicalAddr(reinterpret_cast<uptr>(address));
}

} // namespace

// The globals of the original file (its static initializer 0x0078518C also makes those of BsFlag and an f32 at 0x009502DC
// that nothing reads). The wind at rest lies between the first two (by the sine of FlagFunctor::m_WindAngle).
// 0x0098BF0C (name is ours)
nn::math::VEC3 g_FlagWindMin(0.0f, 0.0f, -0.6f);
// 0x0098BF18 (name is ours)
nn::math::VEC3 g_FlagWindMax(0.0f, 0.0f, -0.8f);
// 0x0098BEDC (name is ours)
nn::math::VEC3 g_FlagCenter(0.0f, -16.0f, 0.0f);

// 0x00170ACC (name is ours)
void FlagFunctor::SetupCommand::Create(GrShader* shader, ssys::ma::Allocator* allocator)
{
    // (the largest block, made smaller when the commands are known)
    sead::Heap* heap = GetHeap(allocator);
    pCommand = static_cast<u32*>(heap->tryAlloc(heap->getMaxAllocatableSize(4), 4));

    // 0x0098BE4C (guard 0x009502D8)
    static const nn::math::MTX34 s_FlagIdentity(nn::math::MTX34::Identity());
    // (an unused vector of ones follows at 0x0098BE7C)
    // 0x0098BE8C (guard 0x009502D0)
    static const f32 s_FlagPositionOffset[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    // 0x0098BE9C (guard 0x009502CC)
    static const f32 s_FlagTexCoordMap[4] = {0.0f, 1.0f, 2.0f, 0.0f};
    // 0x0098BEAC (guard 0x009502C8)
    static const nn::math::MTX34 s_FlagScales(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);

    u32* command = pCommand;
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_SMO_SK, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_RGD_SK, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_HEMI_L, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_HEMI_O, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_VERT_A, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_BONE_W, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_UV_MAP_0, true);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_UV_MAP_1, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_UV_MAP_2, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_VERT_L, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_TEX_1, true);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_TEX_2, false);
    shader->SetBoolUniform(GrShader::BOOL_UNIFORM_IS_QUATE, true);
    nn::gr::CTR::BindSymbolVSFloat** uniforms = shader->m_pFloatUniforms;
    command = shader->m_pShader->MakeFullCommand(command);
    command = GrShader::PutMatrixUniform(command, uniforms[GrShader::FLOAT_UNIFORM_WRLD_MTX], &s_FlagIdentity);
    command = GrShader::PutVectorUniform(command, uniforms[GrShader::FLOAT_UNIFORM_POS_OFFS], s_FlagPositionOffset);
    command = GrShader::PutMatrixUniform(command, uniforms[GrShader::FLOAT_UNIFORM_IR_SCALE], &s_FlagScales);
    command = GrShader::PutVectorUniform(command, uniforms[GrShader::FLOAT_UNIFORM_TEXC_MAP], s_FlagTexCoordMap);
    command = GrShader::PutMatrixUniform(command, uniforms[GrShader::FLOAT_UNIFORM_TEX_MTX_0], &s_FlagIdentity);
    command = GrShader::PutMatrixUniform(command, uniforms[GrShader::FLOAT_UNIFORM_TEX_MTX_1], &s_FlagIdentity);
    command = GrShader::PutMatrixUniform(command, uniforms[GrShader::FLOAT_UNIFORM_TEX_MTX_2], &s_FlagIdentity);

    heap = GetHeap(allocator);
    num = command - pCommand;
    pCommand = static_cast<u32*>(heap->resizeBack(pCommand, num * sizeof(u32)));
}

// 0x0018837C (name is ours)
void FlagFunctor::DrawOpaque(nw::gfx::MeshRenderer* renderer, void* userData)
{
    FlagFunctor* functor = static_cast<FlagFunctor*>(userData);
    if (functor == NULL) {
        return;
    }
    nn::math::MTX34 viewMatrix;
    viewMatrix = graphic::ScreenCamera::s_Instance.GetViewMatrix(DRAW_MODE_LEFT);
    functor->Draw(renderer, viewMatrix);
}

// 0x001C8878 (name is ours)
bool FlagFunctor::CreateModel(nw::gfx::res::ResSceneObject resource, ssys::ma::Allocator* allocator)
{
    if (!m_Model.Create(resource, allocator, allocator, 0, true, 1)) {
        return false;
    }
    m_Model.SetMatrix(m_Matrix);
    return true;
}

// 0x001C88C8 (name is ours)
void FlagFunctor::Update(const nn::math::MTX34& matrix, const ssys::ma::Vec3& wind)
{
    const f32 oldX = m_Matrix.m[0][3];
    const f32 oldY = m_Matrix.m[1][3];
    const f32 oldZ = m_Matrix.m[2][3];
    sead::Matrix34CalcCtr<f32>::copy(m_Matrix, matrix);
    m_Model.SetMatrix(m_Matrix);
    if (!(m_Flags & FLAG_VISIBLE)) {
        return;
    }

    ssys::ma::Vec3 move(matrix.m[0][3], matrix.m[1][3], matrix.m[2][3]);
    move.x -= oldX;
    move.y -= oldY;
    move.z -= oldZ;
    if (move.x * move.x + move.y * move.y + move.z * move.z >= MOVE_MAX_SQUARE) {
        ssys::ma::NormalizeIfPossible(&move);
        sead::Vector3CalcCtr<f32>::multScalar(move, move, MOVE_MAX);
    }
    nn::math::MTX34 inverse;
    sead::Matrix34CalcCtr<f32>::transposeTo(inverse, matrix);

    const s32 old = m_Buffer;
    m_Buffer = old == 0 ? 1 : 0;
    const ssys::ma::Vec3* oldPositions = m_Positions[old];
    const ssys::ma::Vec3* oldNormals = m_Normals[old];
    ssys::ma::Vec3* positions = m_Positions[m_Buffer];
    ssys::ma::Vec3* normals = m_Normals[m_Buffer];
    ssys::ma::Vec3* backNormals = m_BackNormals[m_Buffer];

    // the wind and the gravity in the space of the flag
    m_Wind.x = wind.x;
    m_Wind.y = wind.y;
    m_Wind.z = wind.z;
    const ssys::ma::Vec3 moveWind(move.x * MOVE_WIND_FACTOR, move.y * MOVE_WIND_FACTOR, move.z * MOVE_WIND_FACTOR);
    m_Wind.x -= moveWind.x;
    m_Wind.y -= moveWind.y;
    m_Wind.z -= moveWind.z;
    sead::Vector3CalcCtr<f32>::rotate(m_Wind, inverse, m_Wind);
    ssys::ma::Vec3 gravity(0.0f, GRAVITY, 0.0f);
    sead::Vector3CalcCtr<f32>::rotate(gravity, inverse, gravity);

    std::memcpy(positions, oldPositions, POINT_NUM * sizeof(ssys::ma::Vec3));
    std::memcpy(normals, oldNormals, POINT_NUM * sizeof(ssys::ma::Vec3));
    for (s32 row = 0; row < SIDE_NUM; row++) {
        for (s32 column = 0; column < SIDE_NUM; column++) {
            const s32 index = column + row * SIDE_NUM;
            f32 forceX = VEC3_ZERO.x;
            f32 forceY = VEC3_ZERO.y;
            f32 forceZ = VEC3_ZERO.z;
            const ssys::ma::Vec3& point = oldPositions[index];
            const s32 left = column == 0 ? 0 : -1;
            const s32 right = column == SIDE_NUM - 1 ? 0 : 1;
            const s32 top = row == 0 ? 0 : -1;
            const s32 bottom = row == SIDE_NUM - 1 ? 0 : 1;
            // the two corners at the pole do not move
            if (column != 0 || (row != 0 && row != SIDE_NUM - 1)) {
                for (s32 y = top; y <= bottom; y++) {
                    for (s32 x = left; x <= right; x++) {
                        if (x == 0 && y == 0) {
                            continue;
                        }
                        const ssys::ma::Vec3& neighbour = oldPositions[index + y * SIDE_NUM + x];
                        ssys::ma::Vec3 direction(point.x, point.y, point.z);
                        direction.x -= neighbour.x;
                        direction.y -= neighbour.y;
                        direction.z -= neighbour.z;
                        const f32 rest = (x != 0 && y != 0) ? POINT_DISTANCE_DIAGONAL : POINT_DISTANCE;
                        const f32 length = std::sqrt(direction.x * direction.x + direction.y * direction.y +
                                                     direction.z * direction.z);
                        if (!ssys::ma::Normalize(&direction)) {
                            direction.x = 0.0f;
                            direction.y = 0.0f;
                            direction.z = 1.0f;
                        }
                        f32 stretch = rest - length;
                        if (stretch < rest * -STRETCH_LIMIT) {
                            stretch = rest * -STRETCH_LIMIT;
                        } else if (stretch > rest * STRETCH_LIMIT) {
                            stretch = rest * STRETCH_LIMIT;
                        }
                        stretch *= SPRING_FACTOR;
                        forceX += direction.x * stretch;
                        forceY += direction.y * stretch;
                        forceZ += direction.z * stretch;
                    }
                }
                // the wind acts along the normal
                const ssys::ma::Vec3& normal = oldNormals[index];
                const f32 pressure = m_Wind.x * normal.x + m_Wind.y * normal.y + m_Wind.z * normal.z;
                const ssys::ma::Vec3 windForce(normal.x * pressure, normal.y * pressure, normal.z * pressure);
                ssys::ma::Vec3& velocity = m_Velocities[index];
                velocity.x += forceX + gravity.x + windForce.x;
                velocity.y += forceY + gravity.y + windForce.y;
                velocity.z += forceZ + gravity.z + windForce.z;
                velocity.x *= DAMPING;
                velocity.y *= DAMPING;
                velocity.z *= DAMPING;
                positions[index].x += velocity.x;
                positions[index].y += velocity.y;
                positions[index].z += velocity.z;
            }
            CalcNormal(&normals[index], &backNormals[index], oldPositions, index, left, right, top, bottom);
        }
    }
    ssys::ma::FlushCache::AddEntry(reinterpret_cast<uptr>(this), sizeof(*this));
}

// 0x001C8F18 (name is ours)
void FlagFunctor::UpdateWave(const nn::math::MTX34& matrix)
{
    sead::Matrix34CalcCtr<f32>::copy(m_Matrix, matrix);
    if (!(m_Flags & FLAG_VISIBLE)) {
        return;
    }
    const s32 old = m_Buffer;
    m_Buffer = old == 0 ? 1 : 0;
    const ssys::ma::Vec3* oldPositions = m_Positions[old];
    const ssys::ma::Vec3* oldNormals = m_Normals[old];
    ssys::ma::Vec3* positions = m_Positions[m_Buffer];
    ssys::ma::Vec3* normals = m_Normals[m_Buffer];
    ssys::ma::Vec3* backNormals = m_BackNormals[m_Buffer];
    std::memcpy(positions, oldPositions, POINT_NUM * sizeof(ssys::ma::Vec3));
    std::memcpy(normals, oldNormals, POINT_NUM * sizeof(ssys::ma::Vec3));

    ssys::ma::Vec3 point(0.0f, 0.0f, 0.0f);
    for (s32 row = 0; row < SIDE_NUM; row++) {
        point.x = 0.0f;
        point.y = static_cast<f32>(row) * -POINT_DISTANCE;
        // (the same angle for all rows: it moves four times in a step)
        m_WaveAngles[0].value -= WAVE_ANGLE_STEP;
        const s32 waveAngle = static_cast<s16>(m_WaveAngles[0].value);
        for (s32 column = 0; column < SIDE_NUM; column++) {
            const s32 index = column + row * SIDE_NUM;
            const u8 level = g_FlagWaveLevels[index];
            if (level != 0) {
                const f32 amplitude = g_FlagWaveAmplitudes[level];
                ssys::ma::Vec3& position = positions[index];
                position.x = point.x;
                position.y = point.y;
                position.z = point.z;
                const s32 angle =
                    waveAngle + static_cast<s32>(g_FlagWaveDistances[index] * WAVE_DISTANCE_FACTOR * WAVE_DISTANCE_ANGLE);
                position.z += amplitude * WAVE_AMPLITUDE_Z * math::SinIdx(static_cast<u16>(angle));
                position.y += amplitude * WAVE_AMPLITUDE_Y * math::CosIdx(static_cast<u16>(angle));
            }
            CalcNormal(&normals[index], &backNormals[index], oldPositions, index, column == 0 ? 0 : -1,
                       column == SIDE_NUM - 1 ? 0 : 1, row == 0 ? 0 : -1, row == SIDE_NUM - 1 ? 0 : 1);
            point.x += POINT_DISTANCE;
            point.y += WAVE_COLUMN_DROP;
        }
    }
    ssys::ma::FlushCache::AddEntry(reinterpret_cast<uptr>(this), sizeof(*this));
}

// 0x001C9290 (name is ours)
void FlagFunctor::SetupVertices(ssys::ma::Allocator* allocator)
{
    GrShader* shader = &BsGrRenderer::GetInstance()->m_Shader;
    nn::gr::CTR::BindSymbolVSInput** inputs = shader->m_pInputs;
    m_SetupCommand.Create(shader, allocator);
    for (s32 i = 0; i < BUFFER_NUM; i++) {
        nn::gr::CTR::Vertex& front = m_FrontVertices[i];
        front.EnableAttrAsArray(*inputs[GrShader::INPUT_POSITION], GetPhysicalAddr(m_Positions[i]), PICA_DATA_VERTEX_ATTR_FLOAT_3);
        front.EnableAttrAsArray(*inputs[GrShader::INPUT_NORMAL], GetPhysicalAddr(m_Normals[i]), PICA_DATA_VERTEX_ATTR_FLOAT_3);
        front.EnableAttrAsArray(*inputs[GrShader::INPUT_TEX_COORD_0], GetPhysicalAddr(m_TexCoords), PICA_DATA_VERTEX_ATTR_FLOAT_2);
        nn::gr::CTR::Vertex& back = m_BackVertices[i];
        back.EnableAttrAsArray(*inputs[GrShader::INPUT_POSITION], GetPhysicalAddr(m_Positions[i]), PICA_DATA_VERTEX_ATTR_FLOAT_3);
        back.EnableAttrAsArray(*inputs[GrShader::INPUT_NORMAL], GetPhysicalAddr(m_BackNormals[i]), PICA_DATA_VERTEX_ATTR_FLOAT_3);
        back.EnableAttrAsArray(*inputs[GrShader::INPUT_TEX_COORD_0], GetPhysicalAddr(m_TexCoords), PICA_DATA_VERTEX_ATTR_FLOAT_2);
    }
    for (s32 row = 0; row < SIDE_NUM - 1; row++) {
        for (s32 column = 0; column < SIDE_NUM - 1; column++) {
            const s32 point = column + row * SIDE_NUM;
            const s32 cell = (column + row * (SIDE_NUM - 1)) * 6;
            m_BackIndices[cell + 0] = point;
            m_BackIndices[cell + 1] = point + 1;
            m_BackIndices[cell + 2] = point + SIDE_NUM + 1;
            m_BackIndices[cell + 3] = point + SIDE_NUM + 1;
            m_BackIndices[cell + 4] = point + SIDE_NUM;
            m_BackIndices[cell + 5] = point;
            m_FrontIndices[cell + 0] = point + 1;
            m_FrontIndices[cell + 1] = point;
            m_FrontIndices[cell + 2] = point + SIDE_NUM + 1;
            m_FrontIndices[cell + 3] = point + SIDE_NUM;
            m_FrontIndices[cell + 4] = point + SIDE_NUM + 1;
            m_FrontIndices[cell + 5] = point;
        }
    }
    m_FrontStream.m_PhysicalAddr = GetPhysicalAddr(m_FrontIndices);
    m_FrontStream.m_DrawVertexCount = INDEX_NUM;
    m_FrontStream.m_IsUnsignedByte = true;
    m_BackStream.m_PhysicalAddr = GetPhysicalAddr(m_BackIndices);
    m_BackStream.m_DrawVertexCount = INDEX_NUM;
    m_BackStream.m_IsUnsignedByte = true;
}

// 0x001C94E0 (name is ours)
u32* FlagFunctor::MakeDrawCommand(u32* command)
{
    command = m_FrontVertices[m_Buffer].MakeEnableAttrCommand(command);
    command = m_FrontVertices[m_Buffer].MakeDrawCommand(command, m_FrontStream);
    command = m_FrontVertices[m_Buffer].MakeDisableEnabledAttrCommand(command);
    command = m_BackVertices[m_Buffer].MakeEnableAttrCommand(command);
    command = m_BackVertices[m_Buffer].MakeDrawCommand(command, m_BackStream);
    return m_BackVertices[m_Buffer].MakeDisableEnabledAttrCommand(command);
}

// 0x001C9730 slot 0x08 (name is ours)
void FlagFunctor::Draw(nw::gfx::MeshRenderer* renderer, const nn::math::MTX34& viewMatrix)
{
    nw::gfx::Model* model = m_Model.GetModel();
    const nw::gfx::res::ResModelData* resource = m_Model.GetModel()->GetResModel().ptr();
    const nw::gfx::res::ResMesh mesh(resource->meshes.array.To<nw::ut::Offset>()->To<nw::gfx::res::ResMeshData>());
    model->UpdateNormalMatrix(viewMatrix, false);
    renderer->ActivateMaterial(mesh, m_Model.GetModel());

    u32* command = sead::getCurrentCommand();
    nnnstdMemCpy(command, m_SetupCommand.pCommand, m_SetupCommand.num * sizeof(u32));
    sead::moveCommandBufferPointer(command, command + m_SetupCommand.num);
    renderer->ActivateVertexAttribute(mesh);
    g3d::GetRenderContext()->SetModelMatrixForModel(model);

    // the world matrix and the bool uniforms (like nw::gfx::MeshRenderer without skinning)
    nw::gfx::ShaderProgram* program = g3d::GetRenderContext()->GetShaderProgram();
    program->m_VertexBoolUniformCommand[0] &=
        ~(nw::gfx::ShaderProgram::BOOL_USAGE3_HAS_4_COMPONENTS | nw::gfx::ShaderProgram::BOOL_USAGE8_HAS_4_COMPONENTS |
          nw::gfx::ShaderProgram::BOOL_SMOOTH_SKINNING | nw::gfx::ShaderProgram::BOOL_RIGID_SKINNING);
    u32* matrixCommand = nn::gx::detail::s_pCommandBufferCurrent;
    matrixCommand[0] = FLOAT_UNIFORM_F32 | UNIFORM_MATRIX_PALETTE;
    matrixCommand[1] = PICA_COMMAND_HEADER(REG_VSH_FLOATUNIFORM_INDEX);
    nw::gfx::internal::NWCopyMtx34WithHeader(reinterpret_cast<f32*>(matrixCommand + 2),
                                             reinterpret_cast<const f32*>(&model->m_WorldMatrix),
                                             PICA_COMMAND_HEADER_BURST(REG_VSH_FLOATUNIFORM_DATA, 0xF, 11));
    nn::gx::detail::s_pCommandBufferCurrent += 16;
    nn::gx::detail::s_pCommandBufferCurrent =
        nw::gfx::internal::FastWordCopyAsm_6(nn::gx::detail::s_pCommandBufferCurrent, program->m_VertexBoolUniformCommand);
    if (program->m_ActiveDescription.ptr()->geometryShaderIndex >= 0) {
        nn::gx::detail::s_pCommandBufferCurrent = nw::gfx::internal::FastWordCopyAsm_6(
            nn::gx::detail::s_pCommandBufferCurrent, program->m_GeometryBoolUniformCommand);
    }

    u32* start = sead::getCurrentCommand();
    GrShader* shader = &BsGrRenderer::GetInstance()->m_Shader;
    command = GrShader::PutMatrixUniform(start, shader->m_pFloatUniforms[GrShader::FLOAT_UNIFORM_UNIV_REG], &m_Matrix);
    if (m_ColorScale != 1.0f) {
        const nn::math::MTX34 scales(m_ColorScale, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
        command = GrShader::PutMatrixUniform(command, shader->m_pFloatUniforms[GrShader::FLOAT_UNIFORM_IR_SCALE], &scales);
    }
    command = MakeDrawCommand(command);
    sead::moveCommandBufferPointer(start, command);
    renderer->DeactivateVertexAttribute(mesh);
}

// 0x001C99F4 (name is ours)
void FlagFunctor::Initialize(ssys::ma::Allocator* allocator, const nn::math::MTX34& matrix, bool isMirrored)
{
    m_Func.Initialize(allocator);
    m_Func.SetFunctions(DrawOpaque, NULL, this);
    m_ColorScale = 1.0f;
    SetupVertices(allocator);
    sead::Matrix34CalcCtr<f32>::copy(m_Matrix, matrix);
    m_Buffer = 0;
    m_WindAngle.value = 0;
    const f32 rate = math::SinIdx(m_WindAngle.value);
    m_Wind.x = g_FlagWindMax.x * rate + g_FlagWindMin.x * (1.0f - rate);
    m_Wind.y = g_FlagWindMax.y * rate + g_FlagWindMin.y * (1.0f - rate);
    m_Wind.z = g_FlagWindMax.z * rate + g_FlagWindMin.z * (1.0f - rate);

    const ssys::ma::Vec3 columnStep(POINT_DISTANCE, 0.0f, 0.0f);
    const ssys::ma::Vec3 rowStep(0.0f, -POINT_DISTANCE, 0.0f);
    for (s32 row = 0; row < SIDE_NUM; row++) {
        for (s32 column = 0; column < SIDE_NUM; column++) {
            const s32 index = column + row * SIDE_NUM;
            const f32 x = static_cast<f32>(column);
            const f32 y = static_cast<f32>(row);
            m_Positions[0][index].x = columnStep.x * x + rowStep.x * y;
            m_Positions[0][index].y = columnStep.y * x + rowStep.y * y;
            m_Positions[0][index].z = columnStep.z * x + rowStep.z * y;
            m_Normals[0][index].x = 0.0f;
            m_Normals[0][index].y = 0.0f;
            m_Normals[0][index].z = 1.0f;
            const f32 velocity = GetRandomF(0.02f) + -0.01f;
            m_Velocities[index].x = 0.0f;
            m_Velocities[index].y = 0.0f;
            m_Velocities[index].z = velocity;
            m_TexCoords[index].x = static_cast<f32>(column) * (1.0f / 3.0f);
            m_TexCoords[index].y = static_cast<f32>(SIDE_NUM - 1 - row) * (1.0f / 3.0f);
            if (isMirrored) {
                m_TexCoords[index].x = 1.0f - m_TexCoords[index].x;
            }
        }
    }
    std::memcpy(m_Positions[1], m_Positions[0], POINT_NUM * sizeof(ssys::ma::Vec3));
    std::memcpy(m_Normals[1], m_Normals[0], POINT_NUM * sizeof(ssys::ma::Vec3));
    ssys::ma::FlushCache::AddEntry(reinterpret_cast<uptr>(this), sizeof(*this));
    m_Center.x = g_FlagCenter.x;
    m_Center.y = g_FlagCenter.y;
    m_Center.z = g_FlagCenter.z;
    m_Radius = DEFAULT_RADIUS;
}

// 0x001C9D28 (name is ours)
void FlagFunctor::AddToScene()
{
    if (m_Flags & FLAG_ENABLED) {
        const ssys::ma::Vec3 center = m_Center;
        const f32 radius = m_Radius;
        ssys::ma::Vec3 position;
        sead::Vector3CalcCtr<f32>::mul(position, m_Matrix, center);
        BsCamera* camera = BsCamera::s_pInstance;
        if (camera != NULL) {
            nw::math::SPHERE sphere;
            sphere.center = position;
            sphere.radius = radius;
            if (camera->m_Frustum.IntersectSphere(sphere)) {
                m_Func.AddToScene(0);
                m_Flags |= FLAG_VISIBLE;
                return;
            }
        }
    }
    m_Flags &= ~FLAG_VISIBLE;
}

// 0x001C9E14 slot 0x00
// 0x001C9DEC (deleting dtor)
FlagFunctor::~FlagFunctor()
{
    // (only the members are destroyed)
}

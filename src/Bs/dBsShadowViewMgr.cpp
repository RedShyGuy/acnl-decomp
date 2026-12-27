#include "Bs/dBsShadowViewMgr.h"
#include "nn/nstd/nstd_String.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsLightExtern.h"
#include "Bs/dBsShadowExtern.h"
#include "Bs/dBsShadowMapMgr.h"
#include "g3d/g3d_System.h"
#include "graphic/dMemoryMgr.h"
#include "nn/gr/CTR/CTR_Api.h"
#include "nn/gr/CTR/detail/gr_Command.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"
#include "nn/gr/CTR/gr_RenderState.h"
#include "nn/gr/CTR/gr_Texture.h"
#include "nn/gr/CTR/gr_Vertex.h"
#include "nn/gx/gx_Api.h"
#include "nn/gxlow/CTR/CTR_Api.h"
#include "nn/math/math_ARMv6.h"
#include "nw/gfx/res/gfx_ResGraphicsFile.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "Other/dGrShader.h"
#include "Other/dHeapInit.h"
#include "Other/dProcMgr.h"
#include "oml/framework/dProcess.h"
#include "sead/seadExpHeap.h"
#include "sead/seadHeapMgr.h"
#include "sead/seadMathCalcCommon.h"
#include "sead/seadNew.h"
#include "sead/seadSafeStringBase.h"
#include "ssys/ma/dVramHeap.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "time/time_Api.h"
#include <math.h>
#include <string.h>


// the state of the shadows (one block of globals; the light values are written by Func529694)
// 0x009515B8 (name is ours)
bool BsShadowViewMgr::s_IsShaderSetup = false;
// 0x009515BA (name is ours)
u16 BsShadowViewMgr::s_CommandTime = 0xFFFF;
// 0x009515BC
u16 g_ShadowLightRotateY = 0;
// 0x009515C0 (name is ours)
BsShadowViewMgr* BsShadowViewMgr::s_pInstance = NULL;
// 0x009515D4 (name is ours)
BsShadowViewMgr::Model* BsShadowViewMgr::s_pExtraModels[BsShadowViewMgr::LIST_NUM - BsShadowViewMgr::MODEL_NUM] = {
    &BsShadowViewMgr::s_Models[0],
};
// 0x009515E4
f32 g_ShadowLightLength = 0.0f;
// 0x009515E8
f32 g_ShadowLightShiftX = 0.0f;
// 0x009515EC
f32 g_ShadowLightShiftZ = 0.0f;
// 0x009515F0 (name is ours)
ssys::ma::HeapAllocator BsShadowViewMgr::s_ModelAllocator;
// 0x009515F8 (name is ours)
f32 BsShadowViewMgr::s_FalloffCurveValues[11] = {1.0f,         1.0f,         0.982758582f, 0.944444418f, 0.883141816f, 0.802681983f,
                                                  0.703065217f, 0.576628327f, 0.423371613f, 0.231800795f, 0.0f};

// 0x0099663C (name is ours)
sead::hostio::Curve<f32> BsShadowViewMgr::s_FalloffCurve;
// 0x00996648 (name is ours)
BsShadowViewMgr::Model BsShadowViewMgr::s_Models[BsShadowViewMgr::MODEL_NUM];

namespace {
// 0x00998A70
GrShader s_Shader;
// 0x00998AE0
nn::gr::CTR::RenderState s_RenderState;
// 0x00998B60
nn::gr::CTR::Vertex::InterleaveInfo s_InterleaveInfo;
} // namespace

// 0x00998BA0 (name is ours)
BsShadowViewMgr::MeshCommand BsShadowViewMgr::s_MeshCommands[BsShadowViewMgr::MESH_NUM];

// the curve, the shadow models, the shader, the render state and the mesh commands
// 0x0079A920 (static initializer)

namespace {
// the parameter of nngxGetCmdlistParameteri: the current address of the command buffer
const GLenum CMDLIST_CURRENT_ADDRESS = 0x208;
// the heap of the manager and of the shadow models
const u32 HEAP_SIZE = 0x19000;
const u32 MODEL_HEAP_SIZE = 0x100;
const u32 MODEL_AREA_SIZE = 0x30000;
// the shadow program of the default shader
const s32 SHADER_INDEX = 2;
// the falloff with the distance from the camera target (indoors 0.6 of the distance)
const f32 FALLOFF_INDOOR_FACTOR = 0.6f;
const f32 FALLOFF_START = 100.0f;
const f32 FALLOFF_LENGTH_INV = 1.0f / 150.0f;
// the height of the quads indoors (over the floor)
const f32 INDOOR_HEIGHT = 0.05f;
// the alpha of the shadows: the light value plus this, times 128
const f32 ALPHA_OFFSET = 0.2f;
const f32 ALPHA_SCALE = 128.0f;
// the shift of a shadow with the light (at most this far)
const f32 LIGHT_SHIFT_MAX = 3.0f;
// the vertex types of the interleaved quad (position xyz, texture coordinate uv)
const u8 VERTEX_TYPE_POSITION = 11;
const u8 VERTEX_TYPE_TEXCOORD = 7;
} // namespace

// 0x0028E9A0 (name is ours)
void BsShadowViewMgr::DrawFunc(nw::gfx::MeshRenderer* /*renderer*/, void* userData)
{
    BsShadowViewMgr* mgr = static_cast<BsShadowViewMgr*>(userData);
    g3d::SetupRenderContext();
    g3d::SetFogDirty();
    u32* start;
    nngxGetCmdlistParameteri(CMDLIST_CURRENT_ADDRESS, reinterpret_cast<GLint*>(&start));
    nnnstdMemCpy(start, mgr->m_pCommands, mgr->m_CommandWords * sizeof(u32));
    u32* command = start + mgr->m_CommandWords;
    command = mgr->PutShadows(command);
    command = nn::gr::CTR::Vertex::MakeDisableAttrCommand(command);
    nngxMoveCommandbufferPointer((reinterpret_cast<uptr>(command) - reinterpret_cast<uptr>(start)) & ~3);
    graphic::ClearShadowLists();
}

// 0x0028EA88 (name is ours)
u32* BsShadowViewMgr::PutShadows(u32* command)
{
    if (BsCamera::s_pInstance == NULL) {
        return command;
    }
    const f32* target = &BsCamera::s_pInstance->m_MainG3dCamera.m_pViewData->targetPosition.y;
    const f32 targetY = target[0];
    const f32 targetZ = target[1];
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    const u16 time = static_cast<u16>((now->hour << 8) + now->minute);
    if (time != s_CommandTime) {
        Func529694();
        s_CommandTime = time;
    }
    for (s32 list = 0; list < LIST_NUM; list++) {
        Model* model = (list < MODEL_NUM) ? &s_Models[list] : s_pExtraModels[list - MODEL_NUM];
        graphic::Shadow* shadow = graphic::Shadow::s_pLists[static_cast<u8>(list)];
        const MeshCommand* mesh = &s_MeshCommands[model->meshIndex - 1];
        std::memcpy(command, mesh->enable, mesh->enableWords * sizeof(u32));
        command += mesh->enableWords;
        std::memcpy(command, model->textureCommand, sizeof(model->textureCommand));
        command += 20;
        for (; shadow != NULL; shadow = shadow->m_pNext) {
            const u8 index = static_cast<u8>(list);
            if ((m_Mode & 1) && (index == 0 || index == 2 || index == 3 || index == 4 || index == MODEL_NUM)) {
                const f32 dy = targetY - shadow->m_Matrix.m[1][3];
                const f32 dz = targetZ - shadow->m_Matrix.m[2][3];
                f32 distance = std::sqrt(dy * dy + dz * dz);
                if (!(m_Mode & 2)) {
                    distance *= FALLOFF_INDOOR_FACTOR;
                }
                f32 t = (distance - FALLOFF_START) * FALLOFF_LENGTH_INV;
                if (t < 0.0f) {
                    t = 0.0f;
                } else if (t > 1.0f) {
                    t = 1.0f;
                }
                const f32 falloff = s_FalloffCurve.interpolateToF32(t);
                m_Combiner.m_Stages[0].m_ColorA = static_cast<u8>(falloff * m_Alpha * shadow->m_Alpha);
            } else {
                m_Combiner.m_Stages[0].m_ColorA = static_cast<u8>(m_Alpha * shadow->m_Alpha);
            }
            if (m_Combiner.m_Stages[0].m_ColorA == 0) {
                continue;
            }
            u32 color;
            std::memcpy(&color, &m_Combiner.m_Stages[0].m_ColorR, sizeof(color));
            *command++ = (color & 0x00FFFFFF) | (m_Combiner.m_Stages[0].m_ColorA << 24);
            *command++ = PICA_COMMAND_HEADER(m_Combiner.m_Stages[0].m_Register + 3);
            if ((shadow->m_Flags & graphic::Shadow::FLAG_CACHED) && !(shadow->m_Flags & graphic::Shadow::FLAG_MOVED)) {
                std::memcpy(command, shadow->m_UniformCommand, sizeof(shadow->m_UniformCommand));
                command += 16;
            } else {
                nn::math::MTX34 matrix = shadow->m_Matrix;
                MakeShadowMatrix(&matrix, shadow, (shadow->m_Flags & graphic::Shadow::FLAG_LIGHT) != 0);
                *command++ = s_Shader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_UNIV_REG]->m_Start | 0x80000000;
                *command++ = PICA_COMMAND_HEADER(REG_VSH_FLOATUNIFORM_INDEX);
                nn::gr::CTR::CopyMtx34WithHeader(reinterpret_cast<f32*>(command), &matrix,
                                                 PICA_COMMAND_HEADER_BURST(REG_VSH_FLOATUNIFORM_DATA, 0xF, 11));
                command += 14;
            }
            std::memcpy(command, mesh->draw, mesh->drawWords * sizeof(u32));
            command += mesh->drawWords;
        }
        std::memcpy(command, mesh->disable, mesh->disableWords * sizeof(u32));
        command += mesh->disableWords;
    }
    return command;
}

// 0x0028EDBC (name is ours)
void BsShadowViewMgr::CreateMeshes()
{
    for (s32 i = 0; i < MESH_NUM; i++) {
        Mesh* mesh = new (m_Allocator.m_pHeap, 4) Mesh;
        mesh->vramVertices = 0;
        mesh->vramIndices = 0;
        mesh->isVram = false;
        const f32 y = stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) ? INDOOR_HEIGHT : 0.0f;
        // the texture coordinates of the quads: flipped in v from the third quad on, in u for the second and fourth
        const f32 v = static_cast<f32>((i + 1 <= 2) ? 0 : -1);
        const f32 u = static_cast<f32>(((i + 1) & 1) ? 0 : -1);
        mesh->vertices[0][0] = 1.0f;
        mesh->vertices[0][1] = y;
        mesh->vertices[0][2] = 1.0f;
        mesh->vertices[0][3] = 1.0f;
        mesh->vertices[0][4] = v;
        mesh->vertices[1][0] = -1.0f;
        mesh->vertices[1][1] = y;
        mesh->vertices[1][2] = 1.0f;
        mesh->vertices[1][3] = u;
        mesh->vertices[1][4] = v;
        mesh->vertices[2][0] = -1.0f;
        mesh->vertices[2][1] = y;
        mesh->vertices[2][2] = -1.0f;
        mesh->vertices[2][3] = u;
        mesh->vertices[2][4] = 1.0f;
        mesh->vertices[3][0] = 1.0f;
        mesh->vertices[3][1] = y;
        mesh->vertices[3][2] = -1.0f;
        mesh->vertices[3][3] = 1.0f;
        mesh->vertices[3][4] = 1.0f;
        mesh->indices[0] = 0;
        mesh->indices[1] = 3;
        mesh->indices[2] = 1;
        mesh->indices[3] = 3;
        mesh->indices[4] = 2;
        mesh->indices[5] = 1;
        mesh->vramVertices = graphic::MemoryMgr::GetVramBHeap()->Alloc(sizeof(mesh->vertices), 4);
        mesh->vramIndices = graphic::MemoryMgr::GetVramAHeap()->Alloc(sizeof(mesh->indices), 4);
        if (mesh->vramVertices != 0 && mesh->vramIndices != 0) {
            mesh->isVram = true;
            nngxAddVramDmaCommand(mesh->vertices, reinterpret_cast<GLvoid*>(mesh->vramVertices), sizeof(mesh->vertices));
            nngxAddVramDmaCommand(mesh->indices, reinterpret_cast<GLvoid*>(mesh->vramIndices), sizeof(mesh->indices));
        } else {
            if (mesh->vramVertices != 0) {
                graphic::MemoryMgr::GetVramBHeap()->Free(mesh->vramVertices);
            }
            if (mesh->vramIndices != 0) {
                graphic::MemoryMgr::GetVramAHeap()->Free(mesh->vramIndices);
            }
        }
        nn::gr::CTR::Vertex vertex;
        vertex.EnableInterleavedArray(s_InterleaveInfo, nngxGetPhysicalAddr(mesh->isVram ? mesh->vramVertices
                                                                                       : reinterpret_cast<uptr>(mesh->vertices)));
        nn::gr::CTR::Vertex::IndexStream stream;
        stream.m_PhysicalAddr = nngxGetPhysicalAddr(mesh->isVram ? mesh->vramIndices : reinterpret_cast<uptr>(mesh->indices));
        stream.m_DrawVertexCount = 6;
        stream.m_IsUnsignedByte = true;
        MeshCommand* meshCommand = &s_MeshCommands[i];
        meshCommand->enable = new (m_Allocator.m_pHeap, 4) u32[70];
        meshCommand->draw = vertex.MakeEnableAttrCommand(meshCommand->enable);
        meshCommand->disable = vertex.MakeDrawCommand(meshCommand->draw, stream);
        u32* end = vertex.MakeDisableEnabledAttrCommand(meshCommand->disable);
        meshCommand->enableWords = meshCommand->draw - meshCommand->enable;
        meshCommand->drawWords = meshCommand->disable - meshCommand->draw;
        meshCommand->disableWords = end - meshCommand->disable;
        s_MeshCommands[i].mesh = mesh;
    }
}

// 0x0028F1E0 (name is ours)
void BsShadowViewMgr::MakeShadowMatrix(nn::math::MTX34* matrix, const graphic::Shadow* shadow, bool isTurnedWithLight)
{
    if (!(isTurnedWithLight & !stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()))) {
        ssys::ma::RotateY(matrix, math::Angle16::Make(static_cast<u16>(shadow->m_RotateY)));
        sead::Matrix34CalcCtr<f32>::scaleBases(*matrix, shadow->m_ScaleX, 1.0f, shadow->m_ScaleZ);
        return;
    }
    if (shadow->m_List != 0) {
        // shifted with the light
        f32 shiftX = shadow->m_ScaleX * g_ShadowLightShiftX;
        if (-LIGHT_SHIFT_MAX > shiftX) {
            shiftX = -LIGHT_SHIFT_MAX;
        } else if (shiftX > LIGHT_SHIFT_MAX) {
            shiftX = LIGHT_SHIFT_MAX;
        }
        f32 shiftZ = shadow->m_ScaleZ * g_ShadowLightShiftZ;
        if (!(shiftZ >= -LIGHT_SHIFT_MAX)) {
            shiftZ = -LIGHT_SHIFT_MAX;
        }
        const nn::math::MTX34 shift(1.0f, 0.0f, 0.0f, shiftX, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, shiftZ);
        sead::Matrix34CalcCtr<f32>::multiply(*matrix, *matrix, shift);
        ssys::ma::RotateY(matrix, math::Angle16::Make(static_cast<u16>(shadow->m_RotateY)));
        sead::Matrix34CalcCtr<f32>::scaleBases(*matrix, shadow->m_ScaleX, 1.0f, shadow->m_ScaleZ);
        return;
    }
    // stretched away from the light
    ssys::ma::RotateY(matrix, math::Angle16::Make(static_cast<u16>(g_ShadowLightRotateY)));
    const f32 length = shadow->m_ScaleZ * shadow->m_Length * g_ShadowLightLength;
    const nn::math::MTX34 shift(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, length);
    sead::Matrix34CalcCtr<f32>::multiply(*matrix, *matrix, shift);
    sead::Matrix34CalcCtr<f32>::scaleBases(*matrix, shadow->m_ScaleX, 1.0f, shadow->m_ScaleZ - length);
}

// 0x0028F3B8 (name is ours)
bool BsShadowViewMgr::LoadModels()
{
    sead::Heap* heap = sead::HeapMgr::s_pInstance->getCurrentHeap();
    bool isLoaded = true;
    for (s32 i = 0; i < MODEL_NUM; i++) {
        Model* model = &s_Models[i];
        if (s_ModelAllocator.m_pHeap == NULL) {
            s_ModelAllocator.CreateExpHeap(MODEL_HEAP_SIZE, heap, sead::SafeStringBase<char>("TextureMapper"),
                                           sead::Heap::HEAP_DIRECTION_FORWARD, false);
        }
        const bool isModelLoaded = model->loader.LoadAsync(sead::SafeStringBase<char>(model->path), heap, 128);
        isLoaded = isLoaded & isModelLoaded;
        if (isModelLoaded) {
            model->loader.IsLoadFailed();
        }
    }
    if (!isLoaded) {
        return false;
    }
    for (s32 i = 0; i < MODEL_NUM; i++) {
        Model* model = &s_Models[i];
        if (!model->isLoaded) {
            model->loader.Read(MODEL_AREA_SIZE, MODEL_AREA_SIZE, MODEL_AREA_SIZE);
            model->loader.InitializeCgfx(&s_ModelAllocator, NULL, true);
            model->isLoaded = true;
        }
        nn::gr::CTR::Texture texture;
        const nw::gfx::res::ResImageTextureData* data = nw::gfx::res::DynamicCastData<nw::gfx::res::ResImageTextureData>(
            model->loader.GetGraphicsFile().ptr()->textures.GetData(0), nw::gfx::res::ResTexture::TYPE_IMAGE);
        const nw::gfx::res::ResImageData* image = data->image.To<nw::gfx::res::ResImageData>();
        texture.m_Unit0.m_TextureType = 0;
        texture.m_Unit0.m_Format = data->format;
        texture.m_Unit0.m_MagFilter = 1;
        texture.m_Unit0.m_WrapT = 3;
        texture.m_Unit0.m_WrapS = 3;
        texture.m_Unit0.m_Width = image->width;
        texture.m_Unit0.m_Height = image->height;
        texture.m_Unit0.m_PhysicalAddr = nngxGetPhysicalAddr(reinterpret_cast<uptr>(image->data.ToPtr()));
        texture.m_Unit0.m_MinFilter = (data->mipmapLevels > 1) ? 4 : 3;
        texture.m_Unit0.MakeCommand(model->textureCommand, true);
    }
    return true;
}


// 0x0028F5CC (name is ours)
void BsShadowViewMgr::MakeCommands()
{
    // 0x009965BC (guard 0x009515D0)
    static const nn::math::MTX34 s_Identity = nn::math::MTX34::Identity();
    // 0x009965EC (guard 0x009515CC)
    static const f32 s_Zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    // 0x009965FC (guard 0x009515C8)
    static const f32 s_TexcMap[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    // 0x0099660C (guard 0x009515C4)
    static const nn::math::MTX34 s_IrScale(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f);
    sead::Heap* heap = m_Allocator.m_pHeap;
    if (heap == NULL) {
        heap = sead::HeapMgr::s_pInstance->getCurrentHeap();
    }
    m_pCommands = static_cast<u32*>(heap->tryAlloc(heap->getMaxAllocatableSize(4), 4));
    u32* command;
    if (m_SceneIdx == 2) {
        command = nn::gr::CTR::MakeDisableAllCommand(m_pCommands);
    } else {
        command = s_Shader.m_pShader->MakeFullCommand(m_pCommands);
    }
    command = GrShader::PutMatrixUniform(command, s_Shader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_WRLD_MTX], &s_Identity);
    command = GrShader::PutMatrixUniform(command, s_Shader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_NORM_MTX], &s_Identity);
    command = GrShader::PutVectorUniform(command, s_Shader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_POS_OFFS], s_Zero);
    command = GrShader::PutMatrixUniform(command, s_Shader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_IR_SCALE], &s_IrScale);
    command = GrShader::PutVectorUniform(command, s_Shader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_TEXC_MAP], s_TexcMap);
    command = GrShader::PutMatrixUniform(command, s_Shader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_TEX_MTX_0], &s_Identity);
    command = GrShader::PutMatrixUniform(command, s_Shader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_TEX_MTX_1], &s_Identity);
    command = GrShader::PutMatrixUniform(command, s_Shader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_TEX_MTX_2], &s_Identity);
    command = GrShader::PutVectorUniform(command, s_Shader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_TEX_TRAN], s_Zero);
    command = GrShader::PutVectorUniform(command, s_Shader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_MAT_AMBI], s_Zero);
    command = m_Combiner.MakeCommand(command);
    command = nn::gr::CTR::Vertex::MakeDisableAttrCommand(command);
    command = s_RenderState.MakeCommand(command, true);
    sead::Heap* resizeHeap = m_Allocator.m_pHeap;
    if (resizeHeap == NULL) {
        resizeHeap = sead::HeapMgr::s_pInstance->getCurrentHeap();
    }
    m_CommandWords = command - m_pCommands;
    m_pCommands = static_cast<u32*>(resizeHeap->resizeBack(m_pCommands, m_CommandWords * sizeof(u32)));
}

// 0x0028FABC (name is ours)
void BsShadowViewMgr::SetupCombiner()
{
    nn::gr::CTR::Combiner::Stage& stage0 = m_Combiner.m_Stages[0];
    nn::gr::CTR::Combiner::Stage& stage1 = m_Combiner.m_Stages[1];
    if (m_SceneIdx != 0) {
        stage0.m_Rgb.m_Combine = 1;
        stage0.m_Rgb.m_Operand[0] = 0;
        stage0.m_Rgb.m_Source[0] = 3;
        stage0.m_Rgb.m_Operand[1] = 2;
        stage0.m_Rgb.m_Source[1] = 14;
        stage1.m_Rgb.m_Combine = 0;
        stage1.m_Rgb.m_Operand[0] = 1;
        stage1.m_Rgb.m_Source[0] = 15;
        stage0.m_Alpha.m_Combine = 0;
        stage0.m_Alpha.m_Operand[0] = 0;
        stage0.m_Alpha.m_Source[0] = 3;
        s_RenderState.m_Blend.m_EquationRgb = 0;
        s_RenderState.m_Blend.m_SrcRgb = 4;
        s_RenderState.m_Blend.m_DstRgb = 0;
    } else {
        const s32 blendMode = g_ShadowBlendMode;
        if (blendMode == 3) {
            stage0.m_Rgb.m_Combine = 1;
            stage0.m_Rgb.m_Operand[0] = 0;
            stage0.m_Rgb.m_Source[0] = 3;
            stage0.m_Rgb.m_Operand[1] = 2;
            stage0.m_Rgb.m_Source[1] = 14;
            stage1.m_Rgb.m_Combine = 8;
            stage1.m_Rgb.m_Operand[0] = 0;
            stage1.m_Rgb.m_Source[0] = 14;
            stage1.m_Rgb.m_Operand[1] = 0;
            stage1.m_Rgb.m_Source[1] = 15;
            stage1.m_Rgb.m_Operand[2] = 1;
            stage1.m_Rgb.m_Source[2] = 15;
        } else {
            stage0.m_Rgb.m_Combine = 0;
            stage0.m_Rgb.m_Operand[0] = 0;
            stage0.m_Rgb.m_Source[0] = 14;
            stage1.m_Rgb.m_Combine = 0;
            stage1.m_Rgb.m_Operand[0] = 0;
            stage1.m_Rgb.m_Source[0] = 15;
        }
        stage0.m_Alpha.m_Combine = 1;
        stage0.m_Alpha.m_Operand[0] = 0;
        stage0.m_Alpha.m_Source[0] = 14;
        stage0.m_Alpha.m_Operand[1] = 4;
        stage0.m_Alpha.m_Source[1] = 3;
        stage0.m_ColorG = 0;
        switch (g_ShadowBlendMode) {
        case 0:
            s_RenderState.m_Blend.m_EquationRgb = 0;
            s_RenderState.m_Blend.m_SrcRgb = 6;
            s_RenderState.m_Blend.m_DstRgb = 7;
            break;
        case 1:
            s_RenderState.m_Blend.m_EquationRgb = 0;
            s_RenderState.m_Blend.m_SrcRgb = 6;
            s_RenderState.m_Blend.m_DstRgb = 1;
            break;
        case 2:
            s_RenderState.m_Blend.m_EquationRgb = 2;
            s_RenderState.m_Blend.m_SrcRgb = 6;
            s_RenderState.m_Blend.m_DstRgb = 1;
            break;
        case 3:
            s_RenderState.m_Blend.m_EquationRgb = 0;
            s_RenderState.m_Blend.m_SrcRgb = 4;
            s_RenderState.m_Blend.m_DstRgb = 0;
            break;
        }
    }
    stage0.m_ColorB = 38;
    stage0.m_ColorA = 128;
    stage0.m_ColorR = 0;
    stage0.m_ColorG = 0;
}

// 0x0028FCB4 (name is ours)
u8 BsShadowViewMgr::GetMode()
{
    const stage::Name current = stage::GetCurrent();
    if (current == stage::NAME_MINI_GAME_0 || stage::GetCurrent() == stage::NAME_MINI_GAME_1) {
        return MODE_2;
    }
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent()) ? MODE_2 : MODE_3;
    }
    if (stage::GetCurrent() >= stage::NAME_MUSEUM_INSECT_0 && stage::GetCurrent() <= stage::NAME_MUSEUM_INSECT_2) {
        return MODE_1;
    }
    if (stage::GetCurrent() >= stage::NAME_DEPARTMENT_STORE_1F && stage::GetCurrent() <= stage::NAME_DEPARTMENT_STORE_3F) {
        return MODE_0;
    }
    if (stage::GetCurrent() == stage::NAME_MUSEUM_ENTRANCE || stage::GetCurrent() == stage::NAME_MUSEUM_SHOP) {
        return MODE_0;
    }
    if (stage::IsKind(stage::KIND_TRAIN_STATION_ENVIRONMENT, stage::GetCurrent())) {
        return MODE_0;
    }
    if (!stage::IsKind(stage::KIND_CLUB, stage::GetCurrent())) {
        return MODE_4;
    }
    return MODE_0;
}

// 0x0028FDB8 (name is ours)
void BsShadowViewMgr::UpdateInstance(graphic::Shadow* shadow)
{
    if (s_CommandTime == 0xFFFF) {
        Func529694();
        const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
        s_CommandTime = static_cast<u16>(now->minute + (now->hour << 8));
    }
    if (s_IsShaderSetup && shadow->m_CommandTime != s_CommandTime) {
        nn::math::MTX34 matrix = shadow->m_Matrix;
        MakeShadowMatrix(&matrix, shadow, (shadow->m_Flags & graphic::Shadow::FLAG_LIGHT) != 0);
        GrShader::PutMatrixUniform(shadow->m_UniformCommand, s_Shader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_UNIV_REG], &matrix);
        shadow->m_CommandTime = s_CommandTime;
    }
}

// 0x0028FE78 (name is ours)
f32 BsShadowViewMgr::GetFalloff(const nn::math::VEC3* position, const nn::math::VEC3* target)
{
    const f32 dy = position->y - target->y;
    const f32 dz = position->z - target->z;
    f32 t = (std::sqrt(dy * dy + dz * dz) * FALLOFF_INDOOR_FACTOR - FALLOFF_START) * FALLOFF_LENGTH_INV;
    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }
    return s_FalloffCurve.interpolateToF32(t);
}

// 0x0028FF10 (name is ours)
oml::framework::Result BsShadowViewMgr::Draw()
{
    m_Func.AddToScene(m_SceneIdx);
    return oml::framework::RESULT_SUCCESS;
}

// 0x0028FF28 (name is ours)
oml::framework::Result BsShadowViewMgr::Initialize()
{
    if (stage::IsKind(static_cast<stage::Kind>(stage::KIND_SCREEN | stage::KIND_INCLUDE_SAVE), stage::GetCurrent())) {
        return oml::framework::RESULT_FAIL;
    }
    s_pInstance = this;
    graphic::InitializeShadows();
    m_Allocator.CreateExpHeap(HEAP_SIZE, HeapInit::s_pStageHeap, sead::SafeStringBase<char>("BsShadowViewMgr"),
                              sead::Heap::HEAP_DIRECTION_FORWARD, false);
    m_IsIndoor = stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent());
    m_Mode = GetMode();
    SetupShader();
    m_Func.Initialize(&m_Allocator);
    m_Func.SetFunctions(NULL, DrawFunc, this);
    graphic::ClearShadowLists();
    if (m_Mode == MODE_4) {
        m_SceneIdx = 0;
    } else {
        m_SceneIdx = 2;
        ProcMgr::Create(PROC_BS_SHADOW_MAP_MGR, this, 0, PROC_TYPE_BASE);
    }
    f32 alpha = env::GetShadowAlpha(m_IsIndoor) + ALPHA_OFFSET;
    if (stage::GetCurrent() == stage::NAME_MINI_GAME_0) {
        alpha = 1.0f;
    }
    if (stage::GetCurrent() == stage::NAME_MINI_GAME_1) {
        alpha = 1.0f;
    }
    s32 value = static_cast<s32>(alpha * ALPHA_SCALE);
    if (value < 0) {
        value = 0;
    } else if (value > 255) {
        value = 255;
    }
    m_Alpha = value;
    m_Allocator.m_pHeap->adjust();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002901BC (name is ours)
void BsShadowViewMgr::SetupShader()
{
    if (!s_IsShaderSetup) {
        s_Shader.Setup(SHADER_INDEX);
        s_InterleaveInfo.m_Count = 2;
        s_InterleaveInfo.m_Types[0] = static_cast<PicaDataVertexAttrType>(VERTEX_TYPE_POSITION);
        s_InterleaveInfo.m_Types[1] = static_cast<PicaDataVertexAttrType>(VERTEX_TYPE_TEXCOORD);
        s_InterleaveInfo.m_Symbols[0] = s_Shader.m_pInputs[0];
        s_InterleaveInfo.m_Symbols[1] = s_Shader.m_pInputs[4];
        s_RenderState.m_Blend.m_IsEnable = true;
        s_RenderState.m_DepthTest.m_IsEnableWrite = false;
        s_IsShaderSetup = true;
    }
    s_RenderState.m_DepthTest.m_IsEnable = (m_Mode == MODE_4);
    for (s32 i = 0; i < GrShader::BOOL_UNIFORM_NUM; i++) {
        s_Shader.SetBoolUniform(i, i == GrShader::BOOL_UNIFORM_UV_MAP_0 || i == GrShader::BOOL_UNIFORM_IS_VERT_L);
    }
    SetupCombiner();
    CreateMeshes();
    MakeCommands();
}

// 0x00290344 (name is ours)
oml::framework::Result BsShadowViewMgr::Finalize()
{
    if (stage::IsKind(static_cast<stage::Kind>(stage::KIND_SCREEN | stage::KIND_INCLUDE_SAVE), stage::GetCurrent())) {
        return oml::framework::RESULT_SUCCESS;
    }
    if (BsShadowMapMgr::s_pInstance != NULL) {
        BsShadowMapMgr::s_pInstance->Stop();
    }
    for (s32 i = 0; i < MESH_NUM; i++) {
        Mesh* mesh = s_MeshCommands[i].mesh;
        if (mesh != NULL) {
            if (mesh->isVram) {
                graphic::MemoryMgr::GetVramBHeap()->Free(mesh->vramVertices);
                mesh->vramVertices = 0;
                graphic::MemoryMgr::GetVramAHeap()->Free(mesh->vramIndices);
                mesh->vramIndices = 0;
                mesh->isVram = false;
            }
            delete mesh;
        }
        s_MeshCommands[i].mesh = NULL;
    }
    m_Func.Finalize();
    m_Allocator.DestroyHeap();
    graphic::ClearShadowLists();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00290428 (name is ours)
BsShadowViewMgr::BsShadowViewMgr() : m_pCommands(NULL), m_CommandWords(0)
{
}

// 0x00290494 slot 0x00
// 0x00290468 (deleting dtor)
BsShadowViewMgr::~BsShadowViewMgr()
{
    // (only the members are destroyed)
}

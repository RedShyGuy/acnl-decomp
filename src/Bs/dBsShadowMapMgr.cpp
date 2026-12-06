#include "Bs/dBsShadowMapMgr.h"
#include "Ac/dAcRobjTrain.h"
#include "Ac/dAcStrc.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsClub444ViewMgr.h"
#include "Bs/dBsIndoorViewMgr.h"
#include "Bs/dBsOutdoorViewMgr.h"
#include "Bs/dBsShadowExtern.h"
#include "Bs/dBsShadowViewMgr.h"
#include "Bs/dBsStrcMgr.h"
#include "Bs/dBsWeatherExtern.h"
#include "Camera/dCameraBase.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "g3d/dCamera.h"
#include "g3d/dModel.h"
#include "g3d/g3d_System.h"
#include "nn/gr/CTR/CTR_Api.h"
#include "nn/gr/CTR/gr_Combiner.h"
#include "nn/gr/CTR/gr_FrameBuffer.h"
#include "nn/gr/CTR/gr_RenderState.h"
#include "nn/gr/CTR/gr_Texture.h"
#include "nn/gr/CTR/gr_Vertex.h"
#include "nn/gx/gx_Api.h"
#include "nn/gxlow/CTR/CTR_Api.h"
#include "nn/math/math_Api.h"
#include "nw/gfx/gfx_Camera.h"
#include "nw/gfx/gfx_Camera_DynamicBuilder.h"
#include "nw/gfx/gfx_LookAtTargetViewUpdater.h"
#include "nw/gfx/gfx_Model.h"
#include "nw/gfx/gfx_OrthoProjectionUpdater.h"
#include "nw/gfx/gfx_RenderContext.h"
#include "nw/gfx/internal/internal_Api.h"
#include "nw/gfx/res/gfx_ResCamera.h"
#include "nw/gfx/res/gfx_ResMaterial.h"
#include "nw/gfx/res/gfx_ResMesh.h"
#include "nw/gfx/res/gfx_ResModel.h"
#include "nw/gfx/res/gfx_ResPrimitive.h"
#include "nw/gfx/res/gfx_ResPrimitiveSet.h"
#include "nw/gfx/res/gfx_ResShape.h"
#include "nw/gfx/res/gfx_ResVertexAttribute.h"
#include "Other/dFrameBufferShadow.h"
#include "Other/dGrShader.h"
#include "Other/dHeapInit.h"
#include "Other/dWorldCurve.h"
#include "sead/seadExpHeap.h"
#include "sead/seadFrameBuffer.h"
#include "sead/seadHeapMgr.h"
#include "sead/seadMathCalcCommon.h"
#include "sead/seadNew.h"
#include "sead/seadShrinkBuffer.h"
#include "sead/seadViewport.h"
#include "stage/stage_Api.h"
#include "time/time_Api.h"
#include <cstring>

using nn::gr::CTR::detail::CommandHeader;

// the state of the shadow map (one block of globals)
// 0x0095144C (name is ours)
bool BsShadowMapMgr::s_IsStaticSetup = false;
// 0x00951450 (name is ours)
BsShadowMapMgr* BsShadowMapMgr::s_pInstance = NULL;
// 0x00951454 (name is ours)
BsShadowMapMgr::CommandEntry** BsShadowMapMgr::s_pBlockEntries = NULL;
// 0x00951458 (name is ours)
BsShadowMapMgr::MiniGameModel* BsShadowMapMgr::s_pMiniGameModels = NULL;
// 0x0095145C (name is ours)
BsShadowMapMgr::CommandEntry* BsShadowMapMgr::s_pStrcEntries = NULL;
// 0x00951460 (name is ours)
sead::ShrinkBuffer* BsShadowMapMgr::s_pTrainBuffer = NULL;
// 0x00951480 (name is ours)
const sead::FrameBuffer* BsShadowMapMgr::s_pSavedFrameBuffer = NULL;

// the view managers of the modules (written by the modules)
// 0x00951810
void* g_pOutdoorViewMgr = NULL;
// 0x0094EFE4
void* g_pClubViewMgr = NULL;

namespace {
// the program of the default shader, the render states of the caster pass and of the frame buffer of the map, the
// combiner and the texture of the pass, and the frame buffer of the map
// 0x009962C8
GrShader s_ShadowMapShader;
// 0x00996338
nn::gr::CTR::RenderState s_ShadowMapRenderState;
// 0x009963B8
nn::gr::CTR::RenderState s_ShadowMapFrameBufferState;
// 0x00996438
nn::gr::CTR::Combiner s_ShadowMapCombiner;
// 0x009964CC
nn::gr::CTR::Texture s_ShadowMapTexture;
// 0x00996574
nn::gr::CTR::FrameBuffer s_ShadowMapFrameBuffer;
} // namespace

// the shader, the states and the frame buffer
// 0x00799D3C (static initializer)

namespace {
// the parameter of nngxGetCmdlistParameteri: the current address of the command buffer
const GLenum CMDLIST_CURRENT_ADDRESS = 0x208;
// the heap of the manager (the first minigame needs more)
const u32 HEAP_SIZE = 0xF000;
const u32 HEAP_SIZE_MINI_GAME_0 = 0x14000;
// the program of the default shader
const s32 SHADER_INDEX = 2;
// the casters of the field blocks that are made in one frame once the process runs
const u32 MAX_BUILT_PER_FRAME = 2;
// the objects of the minigames
const s32 MINI_GAME_0_OBJECT_NUM = 5;
const s32 MINI_GAME_1_OBJECT_NUM = 8;
// the camera of the map: near and far of the projection, the light above its target
const f32 CAMERA_NEAR = 1.0f;
const f32 CAMERA_FAR = 1000.0f;
const f32 LIGHT_HEIGHT = 100.0f;
const f32 LIGHT_DISTANCE = 200.0f;
// the depth offset of the casters (Func52938C)
const f32 DEPTH_OFFSET_FACTOR = 1.0f;
const f32 DEPTH_OFFSET_BIAS = -2.0f;
const f32 DEPTH_OFFSET_BIAS_GRASS = -2.0f;
// the depth of the map in the matrix of the receiving pass: over the range of the camera, shifted by 1.3
const f32 MAP_DEPTH_SCALE = -1.0f / (CAMERA_FAR - CAMERA_NEAR);
const f32 MAP_DEPTH_SHIFT = 1.3f;
const f32 MAP_DEPTH_BIAS = MAP_DEPTH_SCALE * MAP_DEPTH_SHIFT;
// the material of the grass of the outdoor blocks
const char* const GRASS_MATERIAL_NAME = "m_grass";
// the GL types of the vertex attributes (names after the OpenGL ES API)
enum GLType
{
    GL_TYPE_BYTE = 0x1400,
    GL_TYPE_UNSIGNED_BYTE = 0x1401,
    GL_TYPE_SHORT = 0x1402,
    GL_TYPE_FLOAT = 0x1406,
};
// the usage of an interleaved stream of several attributes
const u32 USAGE_INTERLEAVE = 21;
// the bit of the type info of a constant vertex attribute (ResVertexParamAttributeData)
const u32 TYPE_INFO_PARAM_ATTRIBUTE = 0x80000000;
// the color buffer, the texture filter and format of the map
const u32 CLEAR_COLOR_BUFFER = 1;
const u8 TEXTURE_WRAP_CLAMP_TO_BORDER = 1;
const u8 TEXTURE_FILTER_LINEAR = 1;
const u8 TEXTURE_MIN_FILTER_LINEAR = 3;
const u8 TEXTURE_FORMAT_RGB565 = 3;
const u8 COLOR_FORMAT_RGB565 = 3;

// a mesh in the order of the render priority (the highest first)
struct MeshOrder
{
    s32 index;
    u8 priority;
};

// (inline) the resource of a g3d model (NULL: none)
DECOMP_ALWAYS_INLINE const nw::gfx::res::ResModelData* GetResModel(const g3d::Model* model)
{
    const nw::gfx::Model* node = model->GetModel();
    return (node != NULL) ? node->GetResModel().ptr() : NULL;
}

// (inline) the meshes of a model that cast a shadow (Func5291AC), by render priority; their number
DECOMP_ALWAYS_INLINE s32 CollectMeshes(const nw::gfx::res::ResModelData* model, s32* meshes)
{
    MeshOrder order[g3d::Model::MAX_MESHES];
    s32 num = 0;
    nw::gfx::res::ResModel resModel(model);
    for (s32 i = 0; i < model->meshes.count; i++) {
        const nw::gfx::res::ResMeshData* mesh = static_cast<const nw::gfx::res::ResMeshData*>(model->meshes.GetData(i));
        if (!Func5291AC(resModel.GetMaterial(mesh->materialIndex).ptr())) {
            continue;
        }
        u8 priority = mesh->renderPriority;
        s32 j;
        for (j = 0; j < num; j++) {
            if (order[j].priority < priority) {
                memmove(&order[j + 1], &order[j], (num - j) * sizeof(MeshOrder));
                order[j].priority = priority;
                order[j].index = i;
                break;
            }
        }
        if (j == num) {
            order[num].priority = priority;
            order[num].index = i;
        }
        num++;
    }
    for (s32 j = 0; j < num; j++) {
        meshes[j] = order[j].index;
    }
    return num;
}

// (inline) the start of a command list on a heap (the largest block; shrunk when it is written)
DECOMP_ALWAYS_INLINE u32* AllocCommands(sead::Heap* heap)
{
    if (heap == NULL) {
        heap = sead::HeapMgr::s_pInstance->getCurrentHeap();
    }
    return static_cast<u32*>(heap->tryAlloc(heap->getMaxAllocatableSize(4), 4));
}
// (inline) a command list shrunk to its end
DECOMP_ALWAYS_INLINE void ShrinkCommands(sead::Heap* heap, BsShadowMapMgr::CommandEntry* entry, u32* end)
{
    if (heap == NULL) {
        heap = sead::HeapMgr::s_pInstance->getCurrentHeap();
    }
    entry->words = end - entry->command;
    entry->command = static_cast<u32*>(heap->resizeBack(entry->command, entry->words * sizeof(u32)));
}

// the commands of a mesh of a caster: the attributes of its shape (as for nw::gfx::res::ResMesh::Setup), the position
// offset and the attribute scales as uniforms, the depth offset, the draw command and the attributes off again
class MeshCommandMaker
{
public:
    DECOMP_ALWAYS_INLINE MeshCommandMaker() : m_IsSetup(false)
    {
        for (s32 i = 0; i < BsShadowMapMgr::ATTRIBUTE_NUM; i++) {
            m_Scales[i] = 1.0f;
        }
    }

    DECOMP_ALWAYS_INLINE void Setup(const nw::gfx::res::ResSeparateDataShapeData* shape);
    template <bool IS_ENABLED_OFFSET, typename TSource>
    DECOMP_ALWAYS_INLINE u32* MakeCommand(u32* command, const TSource& source, const nw::gfx::res::ResMeshData* mesh,
                                          const void* entry, s32 meshIndex, f32 bias);

    bool m_IsSetup;
    nn::gr::CTR::Vertex m_Vertex;
    nn::gr::CTR::Vertex::IndexStream m_IndexStream;
    f32 m_Scales[BsShadowMapMgr::ATTRIBUTE_NUM]; // the IrScale matrix: the scale of each attribute (s_ScaleIndices)
};

// (inline) the physical address of a stream (its uploaded copy, else its data)
DECOMP_ALWAYS_INLINE uptr GetStreamAddress(const nw::gfx::res::ResVertexStreamBaseData* stream)
{
    const void* data = (stream->pLocationAddress != NULL) ? stream->pLocationAddress : stream->data.ToPtr();
    return nngxGetPhysicalAddr(reinterpret_cast<uptr>(data));
}

// (inline) the values of a constant attribute
DECOMP_ALWAYS_INLINE void GetParamValues(const nw::gfx::res::ResVertexParamAttributeData* param, f32* values)
{
    values[0] = 0.0f;
    values[1] = 0.0f;
    values[2] = 0.0f;
    values[3] = 0.0f;
    for (s32 i = 0; i < param->valueCount; i++) {
        values[i] = param->values.To<f32>()[i];
    }
}

// (inline) the bytes of a component of a GL type
DECOMP_ALWAYS_INLINE u32 GetTypeSize(u32 type)
{
    switch (type) {
    case GL_TYPE_BYTE:
    case GL_TYPE_UNSIGNED_BYTE:
        return 1;
    case GL_TYPE_SHORT:
        return 2;
    case GL_TYPE_FLOAT:
        return 4;
    default:
        return 1;
    }
}

void MeshCommandMaker::Setup(const nw::gfx::res::ResSeparateDataShapeData* shape)
{
    // the first index stream of the first primitive of the first primitive set
    const nw::gfx::res::ResPrimitiveSetData* primitiveSet =
        static_cast<const nw::gfx::res::ResPrimitiveSetData*>(shape->primitiveSets.GetData(0));
    const nw::gfx::res::ResPrimitiveData* primitive =
        static_cast<const nw::gfx::res::ResPrimitiveData*>(primitiveSet->primitives.GetData(0));
    const nw::gfx::res::ResIndexStreamData* indexStream =
        static_cast<const nw::gfx::res::ResIndexStreamData*>(primitive->indexStreams.GetData(0));
    const void* indices = (indexStream->pLocationAddress != NULL) ? indexStream->pLocationAddress : indexStream->data.ToPtr();
    m_IndexStream.m_PhysicalAddr = nngxGetPhysicalAddr(reinterpret_cast<uptr>(indices));
    m_IndexStream.m_IsUnsignedByte = indexStream->format == GL_TYPE_UNSIGNED_BYTE;
    m_IndexStream.m_DrawVertexCount = indexStream->size >> (m_IndexStream.m_IsUnsignedByte ? 0 : 1);

    const s32 attributeNum = shape->vertexAttributes.count;
    for (s32 a = 0; a < attributeNum; a++) {
        const nw::gfx::res::ResVertexAttributeData* attribute =
            static_cast<const nw::gfx::res::ResVertexAttributeData*>(shape->vertexAttributes.GetData(a));
        const u32 usage = attribute->usage;
        // (an attribute of an interleaved stream of a usage from 12 on keeps the scale of the one before)
        f32 scale = 1.0f;
        if (usage == USAGE_INTERLEAVE) {
            // (the iterator goes through all attributes of the shape: the constant ones are set again)
            nn::gr::CTR::Vertex::InterleaveInfo info;
            info.m_Count = 0;
            for (s32 i = 0; i < BsShadowMapMgr::ATTRIBUTE_NUM; i++) {
                info.m_Types[i] = static_cast<PicaDataVertexAttrType>(0);
            }
            for (s32 i = 0; i < BsShadowMapMgr::ATTRIBUTE_NUM; i++) {
                info.m_Symbols[i] = NULL;
            }
            u32 end = 0;
            u32 alignment = 0;
            s32 num = 0;
            for (nw::gfx::internal::VertexAttributeIterator it(shape); !it.IsEnd(); ++it) {
                const nw::gfx::res::ResVertexAttributeData* sub = *it;
                const u32 subUsage = sub->usage;
                if (sub->typeInfo & TYPE_INFO_PARAM_ATTRIBUTE) {
                    const nw::gfx::res::ResVertexParamAttributeData* param =
                        static_cast<const nw::gfx::res::ResVertexParamAttributeData*>(sub);
                    f32 values[4];
                    GetParamValues(param, values);
                    m_Vertex.EnableAttrAsConst(*s_ShadowMapShader.GetInput(subUsage & 0xFF), param->dimension, values);
                    scale = param->scale;
                } else if (subUsage < BsShadowMapMgr::ATTRIBUTE_NUM) {
                    const nw::gfx::res::ResVertexStreamData* stream = static_cast<const nw::gfx::res::ResVertexStreamData*>(sub);
                    info.m_Types[num] = Func529318(stream->formatType, stream->dimension);
                    scale = stream->scale;
                    info.m_Symbols[num] = s_ShadowMapShader.GetInput(subUsage & 0xFF);
                    num++;
                    const u32 size = GetTypeSize(stream->formatType);
                    end = stream->offset + size * stream->dimension;
                    if (alignment < size) {
                        alignment = size;
                    }
                }
                // (an attribute of a usage from 12 on reads the table past its end: so in the original)
                const s32 index = BsShadowMapMgr::s_ScaleIndices[subUsage];
                if (index >= 0) {
                    m_Scales[index] = scale;
                }
            }
            // padding up to the alignment of the largest component
            const u32 rest = end & (alignment - 1);
            if (rest != 0) {
                info.m_Types[num] = Func529318(GL_TYPE_BYTE, static_cast<u8>(alignment - rest));
                info.m_Symbols[num] = s_ShadowMapShader.GetInput(GrShader::INPUT_USER_ATTRIBUTE_2);
                num++;
            }
            info.m_Count = num;
            m_Vertex.EnableInterleavedArray(
                info, GetStreamAddress(static_cast<const nw::gfx::res::ResVertexStreamBaseData*>(attribute)));
            continue;
        }
        if (usage >= BsShadowMapMgr::ATTRIBUTE_NUM) {
            continue;
        }
        if (attribute->typeInfo & TYPE_INFO_PARAM_ATTRIBUTE) {
            const nw::gfx::res::ResVertexParamAttributeData* param =
                static_cast<const nw::gfx::res::ResVertexParamAttributeData*>(attribute);
            f32 values[4];
            GetParamValues(param, values);
            m_Vertex.EnableAttrAsConst(*s_ShadowMapShader.GetInput(usage & 0xFF), param->dimension, values);
            scale = param->scale;
        } else {
            const nw::gfx::res::ResVertexStreamData* stream = static_cast<const nw::gfx::res::ResVertexStreamData*>(attribute);
            const PicaDataVertexAttrType type = Func529318(stream->formatType, stream->dimension);
            const uptr address = GetStreamAddress(stream);
            m_Vertex.EnableAttrAsArray(*s_ShadowMapShader.GetInput(usage & 0xFF), address, type);
            scale = stream->scale;
        }
        const s32 index = BsShadowMapMgr::s_ScaleIndices[usage];
        if (index >= 0) {
            m_Scales[index] = scale;
        }
    }
    m_IsSetup = true;
}

// (the polygon offset of the material: with or without its enable flag)
template <bool IS_ENABLED_OFFSET, typename TSource>
u32* MeshCommandMaker::MakeCommand(u32* command, const TSource& source, const nw::gfx::res::ResMeshData* mesh,
                                   const void* entry, s32 meshIndex, f32 bias)
{
    const nw::gfx::res::ResSeparateDataShapeData* shape =
        static_cast<const nw::gfx::res::ResSeparateDataShapeData*>(source.Get()->shapes.GetData(mesh->shapeIndex));
    const f32 offset[4] = {shape->positionOffset.x, shape->positionOffset.y, shape->positionOffset.z, 0.0f};
    command = GrShader::PutVectorUniform(command, s_ShadowMapShader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_POS_OFFS], offset);
    command = GrShader::PutMatrixUniform(command, s_ShadowMapShader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_IR_SCALE],
                                         reinterpret_cast<const nn::math::MTX34*>(m_Scales));
    const nw::gfx::res::ResMaterialData* material =
        nw::gfx::res::ResModel(source.Get()).GetMaterial(mesh->materialIndex).ptr();
    const f32 units = IS_ENABLED_OFFSET ? g3d::GetEnabledPolygonOffsetUnits(material) : g3d::GetPolygonOffsetUnits(material);
    command = Func52938C(entry, meshIndex, command, units, DEPTH_OFFSET_FACTOR, bias);
    command = m_Vertex.MakeEnableAttrCommand(command);
    command = m_Vertex.MakeDrawCommand(command, m_IndexStream);
    return m_Vertex.MakeDisableEnabledAttrCommand(command);
}

// the model of a caster: a resource, or a g3d model whose resource is looked up at every use
struct ResModelSource
{
    const nw::gfx::res::ResModelData* Get() const { return model; }

    const nw::gfx::res::ResModelData* model;
};
struct G3dModelSource
{
    const nw::gfx::res::ResModelData* Get() const { return GetResModel(model); }

    const g3d::Model* model;
};

// (inline) the commands of the meshes of a caster (the outdoor blocks test for the grass)
template <bool IS_ENABLED_OFFSET, bool IS_GRASS_TEST, typename TSource>
DECOMP_ALWAYS_INLINE u32* PutMeshes(u32* command, const TSource& source, const s32* meshes, s32 num, const void* entry)
{
    for (s32 j = 0; j < num; j++) {
        const nw::gfx::res::ResMeshData* mesh =
            static_cast<const nw::gfx::res::ResMeshData*>(source.Get()->meshes.GetData(meshes[j]));
        MeshCommandMaker maker;
        if (!maker.m_IsSetup) {
            maker.Setup(static_cast<const nw::gfx::res::ResSeparateDataShapeData*>(
                source.Get()->shapes.GetData(mesh->shapeIndex)));
        }
        f32 bias = DEPTH_OFFSET_BIAS;
        if (IS_GRASS_TEST) {
            const nw::gfx::res::ResMaterialData* material =
                nw::gfx::res::ResModel(source.Get()).GetMaterial(mesh->materialIndex).ptr();
            const bool isGrass = strcmp(material->name.To<char>(), GRASS_MATERIAL_NAME) == 0;
            bias = isGrass ? DEPTH_OFFSET_BIAS_GRASS : DEPTH_OFFSET_BIAS;
        }
        command = maker.MakeCommand<IS_ENABLED_OFFSET>(command, source, mesh, entry, j, bias);
    }
    return command;
}

// the source of the casters of the field blocks: the view manager of the module of the stage
template <typename T>
struct FieldCasterSource;
template <>
struct FieldCasterSource<BsIndoorViewMgr>
{
    static void* Get() { return Func285104(); }
    static void GetCaster(void* view, BsShadowMapMgr::CasterInfo* info, s32 x, s32 z) { Func150468(view, info, x, z); }
};
template <>
struct FieldCasterSource<BsClub444ViewMgr>
{
    static void* Get() { return g_pClubViewMgr; }
    static void GetCaster(void* view, BsShadowMapMgr::CasterInfo* info, s32 x, s32 z) { Func150470(view, info, x, z); }
};
template <>
struct FieldCasterSource<BsOutdoorViewMgr>
{
    static void* Get() { return g_pOutdoorViewMgr; }
    static void GetCaster(void* view, BsShadowMapMgr::CasterInfo* info, s32 x, s32 z) { Func150478(view, info, x, z); }
};

// (inline) the rectangle of the orthographic projection of the map
DECOMP_ALWAYS_INLINE void SetProjectionRect(nw::gfx::res::ResRectProjectionUpdaterData* projection, f32 aspectRatio,
                                            f32 height)
{
    // 0x009832B0 (guard 0x009832AC)
    static const nn::math::VEC2 s_Center(0.0f, 0.0f);
    projection->aspectRatio = aspectRatio;
    projection->height = height;
    projection->center = s_Center;
}
} // namespace

// 0x00719338 (name is ours)
inline bool BsShadowMapMgr::AreCastersReady()
{
    if (BsCamera::s_pInstance == NULL) {
        return false;
    }
    const stage::ProcessEntry* processes = NULL;
    u16 processNum = 0;
    const stage::ActorEntry* actors = NULL;
    u16 actorNum = 0;
    const stage::Info* info = stage::GetInfo(stage::NAME_NONE);
    for (u32 i = 0; i < info->commandCount; i++) {
        const stage::Command& command = info->commands[i];
        if (command.id == stage::COMMAND_PROCESS_ENTRY) {
            processes = static_cast<const stage::ProcessEntry*>(command.data);
            processNum = command.count;
        } else if (command.id == stage::COMMAND_ACTOR_ENTRY) {
            actors = static_cast<const stage::ActorEntry*>(command.data);
            actorNum = command.count;
        }
    }
    if (processNum != 0 && processes != NULL) {
        for (u32 i = 0; i < processNum; i++) {
            const u16 name = processes[i].name;
            if (name == PROC_BS_OUTDOOR_VIEW_MGR) {
                if (g_pOutdoorViewMgr == NULL) {
                    return false;
                }
            } else if (name == PROC_BS_CLUB_444_VIEW_MGR) {
                if (g_pClubViewMgr == NULL) {
                    return false;
                }
            } else if (name == PROC_BS_INDOOR_VIEW_MGR) {
                if (Func285104() == NULL) {
                    return false;
                }
            } else if (name == PROC_BS_STRC_MGR) {
                if (BsStrcMgr::s_InitState != 255 || BsStrcMgr::s_pInstance == NULL) {
                    return false;
                }
            }
        }
    }
    if (actorNum != 0 && actors != NULL) {
        for (u32 i = 0; i < actorNum; i++) {
            if (actors[i].name == PROC_AC_ROBJ_TRAIN && g_pTrain == NULL) {
                return false;
            }
        }
    }
    return true;
}

// 0x002647F0 (name is ours)
void BsShadowMapMgr::MakeCommands()
{
    // 0x00996298 (guard 0x00951470)
    static const f32 s_TexTran[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    // 0x009962A8 (guard 0x0095146C)
    static const f32 s_MatDiff[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    // 0x009962B8 (guard 0x00951468)
    static const f32 s_TexcMap[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    m_pCommands = AllocCommands(m_Allocator.m_pHeap);
    u32* command = s_ShadowMapShader.m_pShader->MakeFullCommand(m_pCommands);
    command = s_ShadowMapRenderState.MakeCommand(command, true);
    command = s_ShadowMapTexture.MakeCommand(command, true);
    command = GrShader::PutVectorUniform(command, s_ShadowMapShader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_TEXC_MAP], s_TexcMap);
    command = GrShader::PutVectorUniform(command, s_ShadowMapShader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_TEX_TRAN], s_TexTran);
    command = GrShader::PutVectorUniform(command, s_ShadowMapShader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_MAT_DIFF], s_MatDiff);
    command = nn::gr::CTR::Vertex::MakeDisableAttrCommand(command);
    command = s_ShadowMapCombiner.MakeCommand(command);
    sead::Heap* heap = m_Allocator.m_pHeap;
    if (heap == NULL) {
        heap = sead::HeapMgr::s_pInstance->getCurrentHeap();
    }
    m_CommandWords = command - m_pCommands;
    m_pCommands = static_cast<u32*>(heap->resizeBack(m_pCommands, m_CommandWords * sizeof(u32)));
}

// 0x00264AD8 (name is ours)
void BsShadowMapMgr::SetupStatics()
{
    // the texture of the map: white outside
    s_ShadowMapTexture.m_Unit0.m_BorderColorA = 0xFF;
    s_ShadowMapTexture.m_Unit0.m_BorderColorB = 0xFF;
    s_ShadowMapTexture.m_Unit0.m_BorderColorG = 0xFF;
    s_ShadowMapTexture.m_Unit0.m_BorderColorR = 0xFF;
    // the casters in the constant color; the alpha of the texture
    nn::gr::CTR::Combiner::Stage& stage0 = s_ShadowMapCombiner.m_Stages[0];
    nn::gr::CTR::Combiner::Stage& stage1 = s_ShadowMapCombiner.m_Stages[1];
    stage0.m_Rgb.m_Combine = 0;
    stage0.m_Rgb.m_Operand[0] = 0;
    stage0.m_Rgb.m_Source[0] = 14;
    stage1.m_Rgb.m_Combine = 0;
    stage1.m_Rgb.m_Operand[0] = 0;
    stage1.m_Rgb.m_Source[0] = 15;
    stage0.m_Alpha.m_Combine = 0;
    stage0.m_Alpha.m_Operand[0] = 5;
    stage0.m_Alpha.m_Source[0] = 3;
    s_ShadowMapRenderState.m_Blend.m_EquationRgb = 0;
    s_ShadowMapRenderState.m_Blend.m_SrcRgb = 6;
    s_ShadowMapRenderState.m_Blend.m_DstRgb = 7;
    stage0.m_ColorR = s_ShadowColor[0];
    stage0.m_ColorG = s_ShadowColor[1];
    stage0.m_ColorB = s_ShadowColor[2];
    stage0.m_ColorA = 0xFF;
}

// 0x00264B8C (name is ours)
void BsShadowMapMgr::ResetMiniGameModel(s32 index)
{
    if (s_pMiniGameModels == NULL || s_pInstance == NULL) {
        return;
    }
    if (index >= s_pInstance->m_BlockHeight) {
        return;
    }
    if (index >= 0) {
        s_pMiniGameModels[index].model = NULL;
        return;
    }
    for (s32 i = 0; i < s_pInstance->m_BlockHeight; i++) {
        s_pMiniGameModels[i].model = NULL;
    }
}

// 0x00264C24 (name is ours)
void BsShadowMapMgr::EndDraw(nw::gfx::RenderContext* context)
{
    context->m_RenderModeFlags = 0;
    context->ResetState();
    s_pSavedFrameBuffer->bind();
    m_IsDrawing = false;
}

// 0x00264C54 (name is ours)
void BsShadowMapMgr::BeginDraw(nw::gfx::RenderContext* context)
{
    m_IsDrawing = true;
    context->m_SceneEnvironment.Clear();
    g3d::SetupRenderContext();
    context->SetCameraMatrix(context->m_SceneEnvironment.m_pCamera, true);
    context->ActivateContext(NULL);
    context->m_RenderModeFlags = 1;
    s_pSavedFrameBuffer = sead::FrameBuffer::s_pBoundFrameBuffer;
    m_pFrameBuffer->bind();
    sead::Viewport viewport(*m_pFrameBuffer);
    viewport.apply();
}

// 0x00264CD4
oml::framework::Result BsShadowMapMgr::Draw()
{
    m_Func.AddToScene(0);
    return oml::framework::RESULT_SUCCESS;
}

// 0x00264CEC
oml::framework::Result BsShadowMapMgr::Initialize()
{
    if (s_pInstance != NULL) {
        return oml::framework::RESULT_FAIL;
    }
    if (!AreCastersReady()) {
        return oml::framework::RESULT_RETRY;
    }
    sead::ExpHeap* parent = HeapInit::s_pStageHeap;
    u32 size = HEAP_SIZE;
    if (stage::GetCurrent() == stage::NAME_MINI_GAME_0) {
        size = HEAP_SIZE_MINI_GAME_0;
    }
    if (stage::GetCurrent() == stage::NAME_MINI_GAME_1) {
        size = HEAP_SIZE;
    }
    m_Allocator.CreateExpHeap(size, parent, sead::SafeStringBase<char>("BsShadowMapMgr"),
                              sead::Heap::HEAP_DIRECTION_FORWARD, false);
    m_Mode = BsShadowViewMgr::GetMode();
    if (stage::GetCurrent() == stage::NAME_MINI_GAME_0) {
        m_Mode = BsShadowViewMgr::MODE_4;
    }
    nw::gfx::res::ResImageTexture::DynamicDescription description;
    description.height = MAP_SIZE;
    description.width = MAP_SIZE;
    description.mipmapLevels = 1;
    description.locationFlag = nw::gfx::res::ResTexture::LOCATION_VRAM_A;
    description.pLocationAddress = NULL;
    description.format = nw::gfx::res::ResTexture::FORMAT_RGB565;
    description.isCleared = true;
    description.isAllocated = false;
    m_Texture = nw::gfx::res::ResImageTexture::CreateDynamic(description, &m_Allocator);
    m_Texture.Setup(&m_Allocator, nw::gfx::res::ResGraphicsFile(NULL));
    SetupCamera();
    SetupRenderTarget();
    if (stage::GetCurrent() == stage::NAME_MINI_GAME_0) {
        BuildMiniGame0Casters();
    } else if (stage::GetCurrent() == stage::NAME_MINI_GAME_1) {
        BuildMiniGame1Casters();
    } else if (stage::IsKind(stage::KIND_CLUB, stage::GetCurrent())) {
        BuildFieldCasters<BsClub444ViewMgr>();
    } else if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        BuildFieldCasters<BsIndoorViewMgr>();
    } else {
        BuildFieldCasters<BsOutdoorViewMgr>();
    }
    BuildStrcCasters();
    BuildTrainCasters();
    m_Func.Initialize(&m_Allocator);
    m_Func.SetFunctions(NULL, DrawFunc, this);
    s_pInstance = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00264EF0
oml::framework::Result BsShadowMapMgr::Calc()
{
    if (!m_IsBuilt) {
        if (stage::GetCurrent() == stage::NAME_MINI_GAME_0) {
            BuildMiniGame0Casters();
        } else if (stage::GetCurrent() == stage::NAME_MINI_GAME_1) {
            BuildMiniGame1Casters();
        } else if (g_pOutdoorViewMgr != NULL && Func150038(g_pOutdoorViewMgr)) {
            BuildFieldCasters<BsOutdoorViewMgr>();
        }
    }
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    nn::math::VEC3 up;
    if (stage::GetCurrent() == stage::NAME_MINI_GAME_0) {
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = -1.0f;
    } else {
        up = BsCamera::s_pInstance->m_MainG3dCamera.m_pViewData->upwardVector;
    }
    const nn::math::VEC3 lastTarget = m_Target;
    m_ViewTarget = BsCamera::s_pInstance->m_pCamera->m_Target;
    m_Target = m_ViewTarget;
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        m_Target.z += m_TargetDistance * nn::math::CosIdx(BsCamera::s_pInstance->m_pCamera->m_Rotation[1]);
        m_Target.x += m_TargetDistance * nn::math::SinIdx(BsCamera::s_pInstance->m_pCamera->m_Rotation[1]);
    } else {
        m_Target.z += m_TargetDistance;
    }
    const u16 time = static_cast<u16>(now->minute + (now->hour << 8));
    if (m_Time != time) {
        m_Time = time;
    } else if (lastTarget.x == m_Target.x && lastTarget.y == m_Target.y && lastTarget.z == m_Target.z) {
        return oml::framework::RESULT_SUCCESS;
    }
    const math::Angle16 curve = GetWorldCurvePosition(&m_Target, m_Target);
    const f32 curveSin = nn::math::SinIdx(curve.value);
    const f32 curveCos = nn::math::CosIdx(curve.value);
    const f32 lightX = 0.0f;
    if (!stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        // the angle of the sun at the hour (the result is not used in the original)
        nn::math::SinFIdx((now->hour + now->minute * (1.0f / 60.0f)) * 15.0f * (256.0f / 360.0f));
    }
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) || stage::GetCurrent() == stage::NAME_MINI_GAME_0) {
        m_LightOffset.x = lightX;
        m_LightOffset.y = LIGHT_HEIGHT;
        m_LightOffset.z = lightX;
    } else {
        // the light high above, turned with the curve of the world
        m_LightOffset.x = lightX;
        m_LightOffset.y = curveCos * LIGHT_DISTANCE - curveSin * LIGHT_HEIGHT;
        m_LightOffset.z = curveSin * LIGHT_DISTANCE + curveCos * LIGHT_HEIGHT;
    }
    if (stage::GetCurrent() == stage::NAME_MINI_GAME_0) {
        m_AspectRatio = m_ViewWidth / m_ViewHeight;
        SetProjectionRect(const_cast<nw::gfx::res::ResRectProjectionUpdaterData*>(
                              static_cast<const nw::gfx::res::ResRectProjectionUpdaterData*>(
                                  m_pCamera->m_ProjectionUpdater->GetResource().ptr())),
                          m_AspectRatio, m_ViewHeight);
    }
    if (stage::GetCurrent() == stage::NAME_MINI_GAME_1) {
        m_AspectRatio = m_ViewWidth / m_ViewHeight;
        SetProjectionRect(const_cast<nw::gfx::res::ResRectProjectionUpdaterData*>(
                              static_cast<const nw::gfx::res::ResRectProjectionUpdaterData*>(
                                  m_pCamera->m_ProjectionUpdater->GetResource().ptr())),
                          m_AspectRatio, m_ViewHeight);
    }
    const f32 x = m_Target.x + m_LightOffset.x;
    const f32 y = m_Target.y + m_LightOffset.y;
    const f32 z = m_Target.z + m_LightOffset.z;
    m_pCamera->SetTargetPosition(m_Target);
    m_pCamera->SetUpwardVector(up);
    m_pCamera->m_WorldMatrix.m[0][3] = x;
    m_pCamera->m_WorldMatrix.m[1][3] = y;
    m_pCamera->m_WorldMatrix.m[2][3] = z;
    m_pCamera->UpdateCameraMatrix();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00264500 (name is ours)
void BsShadowMapMgr::SetupCamera()
{
    m_TargetDistance = s_TargetDistances[m_Mode];
    m_ViewHeight = s_ViewHeights[m_Mode];
    m_ViewWidth = s_ViewWidths[m_Mode];
    m_AspectRatio = m_ViewWidth / m_ViewHeight;
    nw::gfx::LookAtTargetViewUpdater* viewUpdater = nw::gfx::LookAtTargetViewUpdater::Create(&m_Allocator);
    nw::gfx::res::ResLookAtTargetViewUpdaterData* view = const_cast<nw::gfx::res::ResLookAtTargetViewUpdaterData*>(
        static_cast<const nw::gfx::res::ResLookAtTargetViewUpdaterData*>(viewUpdater->GetResource().ptr()));
    view->targetPosition = BsCamera::s_pInstance->m_MainG3dCamera.m_pViewData->targetPosition;
    view->upwardVector = nn::math::VEC3(0.0f, 1.0f, 0.0f);
    nw::gfx::OrthoProjectionUpdater* projectionUpdater = nw::gfx::OrthoProjectionUpdater::Create(&m_Allocator);
    projectionUpdater->m_Pivot = nn::math::PIVOT_DIRECTION_0;
    nw::gfx::res::ResRectProjectionUpdaterData* projection = const_cast<nw::gfx::res::ResRectProjectionUpdaterData*>(
        static_cast<const nw::gfx::res::ResRectProjectionUpdaterData*>(projectionUpdater->GetResource().ptr()));
    projection->near = CAMERA_NEAR;
    projection->far = CAMERA_FAR;
    SetProjectionRect(projection, m_AspectRatio, m_ViewHeight);
    nw::gfx::Camera::DynamicBuilder builder;
    builder.m_Description.isFixedSizeMemory = true;
    builder.m_Description.isAnimationEnabled = true;
    builder.m_Description.maxCallbacks = 0;
    builder.m_Description.maxChildren = 0;
    builder.m_Description.maxAnimObjectsPerGroup = 1;
    nw::gfx::GfxPtr<nw::gfx::CameraViewUpdater> viewUpdaterPtr(viewUpdater);
    builder.m_ViewUpdater = viewUpdaterPtr;
    nw::gfx::GfxPtr<nw::gfx::CameraProjectionUpdater> projectionUpdaterPtr(projectionUpdater);
    builder.m_ProjectionUpdater = projectionUpdaterPtr;
    m_pCamera = builder.Create(&m_Allocator);
    m_pCamera->m_WScale = 1.0f;
}

// 0x0026535C (name is ours)
void BsShadowMapMgr::SetupRenderTarget()
{
    if (!s_IsStaticSetup) {
        s_ShadowMapShader.Setup(SHADER_INDEX);
        // the casters: depth test without writing, alpha test, blending, polygon offset
        nn::gr::CTR::RenderState& state = s_ShadowMapRenderState;
        state.m_AlphaTest.m_RefValue = 0;
        state.m_AlphaTest.m_Func = 2;
        state.m_DepthTest.m_IsEnable = true;
        state.m_DepthTest.m_IsEnableWrite = false;
        state.m_DepthTest.m_Func = 5;
        state.m_Blend.m_IsEnable = true;
        state.m_WBuffer.m_IsEnablePolygonOffset = true;
        state.m_WBuffer.m_PolygonOffsetUnit = -2.0f;
        // the frame buffer of the map: blending, no depth test
        nn::gr::CTR::RenderState& frameBufferState = s_ShadowMapFrameBufferState;
        frameBufferState.m_Blend.m_IsEnable = true;
        frameBufferState.m_Blend.m_EquationRgb = 0;
        frameBufferState.m_Blend.m_SrcRgb = 6;
        frameBufferState.m_Blend.m_DstRgb = 7;
        frameBufferState.m_DepthTest.m_IsEnable = false;
        SetupStatics();
        nn::gr::CTR::Texture::Unit0& unit = s_ShadowMapTexture.m_Unit0;
        unit.m_TextureType = 0;
        unit.m_Width = MAP_SIZE;
        unit.m_Height = MAP_SIZE;
        unit.m_WrapT = TEXTURE_WRAP_CLAMP_TO_BORDER;
        unit.m_WrapS = TEXTURE_WRAP_CLAMP_TO_BORDER;
        unit.m_MagFilter = TEXTURE_FILTER_LINEAR;
        unit.m_MinFilter = TEXTURE_MIN_FILTER_LINEAR;
        unit.m_Format = TEXTURE_FORMAT_RGB565;
        unit.m_BorderColorA = 0xFF;
        unit.m_BorderColorB = 0xFF;
        unit.m_BorderColorG = 0xFF;
        unit.m_BorderColorR = 0xFF;
        nn::gr::CTR::FrameBuffer::ColorBuffer& color = s_ShadowMapFrameBuffer.m_ColorBuffer;
        color.m_Format = static_cast<PicaDataColor>(COLOR_FORMAT_RGB565);
        color.m_Unknown5 = 0;
        color.m_Width = MAP_SIZE;
        s_ShadowMapFrameBuffer.m_Width = MAP_SIZE;
        color.m_Height = MAP_SIZE;
        s_ShadowMapFrameBuffer.m_Height = MAP_SIZE;
        color.m_ClearColorA = 1.0f;
        color.m_ClearColorB = 1.0f;
        color.m_ClearColorG = 1.0f;
        color.m_ClearColorR = 1.0f;
        s_IsStaticSetup = true;
    }
    // the image of the texture is the color buffer
    const nw::gfx::res::ResImageData* image = m_Texture.ptr()->image.To<nw::gfx::res::ResImageData>();
    const void* pixels = (image->pLocationAddress != NULL) ? image->pLocationAddress : image->data.ToPtr();
    s_ShadowMapFrameBuffer.m_ColorBuffer.m_VirtualAddr = reinterpret_cast<uptr>(pixels);
    s_ShadowMapTexture.m_Unit0.m_PhysicalAddr = nngxGetPhysicalAddr(reinterpret_cast<uptr>(pixels));
    m_pFrameBuffer = new (m_Allocator.m_pHeap, 4) FrameBufferShadow(
        s_ShadowMapFrameBuffer, *s_ShadowMapShader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_MAT_DIFF],
        s_ShadowMapFrameBufferState, static_cast<f32>(MAP_SIZE), static_cast<f32>(MAP_SIZE));
    s_ShadowMapShader.SetBoolUniform(GrShader::BOOL_UNIFORM_UV_MAP_0, false);
    MakeCommands();
}

// 0x0026551C
oml::framework::Result BsShadowMapMgr::Finalize()
{
    if (m_Texture.ptr() != NULL) {
        m_Texture.Cleanup();
        m_Texture.DestroyDynamic();
    }
    if (m_pCamera != NULL) {
        nw::gfx::SafeDestroy(m_pCamera);
    }
    if (m_pFrameBuffer != NULL) {
        delete m_pFrameBuffer;
        m_pFrameBuffer = NULL;
    }
    if (s_pBlockEntries != NULL) {
        delete[] s_pBlockEntries[0];
        delete[] s_pBlockEntries;
        s_pBlockEntries = NULL;
        if (s_pMiniGameModels != NULL) {
            delete[] s_pMiniGameModels;
            s_pMiniGameModels = NULL;
        }
    }
    if (s_pStrcEntries != NULL) {
        delete[] s_pStrcEntries;
        s_pStrcEntries = NULL;
    }
    if (s_pTrainBuffer != NULL) {
        delete s_pTrainBuffer;
        s_pTrainBuffer = NULL;
    }
    m_Func.Finalize();
    m_Allocator.DestroyHeap();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00266274 (name is ours)
BsShadowMapMgr::BsShadowMapMgr()
    : m_IsDrawing(false), m_Unknown0x59(false), m_pCommands(NULL), m_CommandWords(0), m_Time(0xFF), m_Texture(NULL)
{
}

// 0x002662E8 slot 0x00
// 0x002662BC (deleting dtor)
BsShadowMapMgr::~BsShadowMapMgr()
{
    // (only the members and the base are destroyed)
}

// 0x00262768 (name is ours)
void BsShadowMapMgr::ClearMap()
{
    s_ShadowMapFrameBuffer.MakeClearRequest(CLEAR_COLOR_BUFFER, true);
}

// 0x0026277C (name is ours)
void BsShadowMapMgr::DrawFunc(nw::gfx::MeshRenderer* /*renderer*/, void* userData)
{
    static_cast<BsShadowMapMgr*>(userData)->DrawCasters();
}

// 0x00262784 (name is ours)
void BsShadowMapMgr::DrawCasters()
{
    g3d::SetupRenderContext();
    g3d::SetFogDirty();
    // the texture matrix of the receivers: the projection of the map (the depth to the third row) times the view
    const nn::math::MTX34& textureProjection = m_pCamera->m_TextureProjectionMatrix;
    nn::math::MTX34 matrix;
    matrix.m[0][0] = textureProjection.m[0][0];
    matrix.m[0][1] = textureProjection.m[0][1];
    matrix.m[0][2] = textureProjection.m[0][2];
    matrix.m[0][3] = textureProjection.m[0][3];
    matrix.m[1][0] = textureProjection.m[1][0];
    matrix.m[1][1] = textureProjection.m[1][1];
    matrix.m[1][2] = textureProjection.m[1][2];
    matrix.m[1][3] = textureProjection.m[1][3];
    matrix.m[2][0] = 0.0f;
    matrix.m[2][1] = 0.0f;
    matrix.m[2][2] = MAP_DEPTH_SCALE;
    matrix.m[2][3] = MAP_DEPTH_BIAS;
    nn::math::MTX34 view;
    view = m_pCamera->m_ViewMatrix;
    sead::Matrix34CalcCtr<f32>::multiply(matrix, matrix, view);

    u32* command;
    nngxGetCmdlistParameteri(CMDLIST_CURRENT_ADDRESS, reinterpret_cast<GLint*>(&command));
    u32* start = command;
    memcpy(command, m_pCommands, m_CommandWords * sizeof(u32));
    command += m_CommandWords;
    command = GrShader::PutMatrixUniform(command, s_ShadowMapShader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_TEX_MTX_0], &matrix);
    if (s_pBlockEntries != NULL) {
        command = PutFieldCasters(command);
    }
    if (s_pStrcEntries != NULL) {
        BsStrcMgr* strcMgr = (BsStrcMgr::s_InitState == 255) ? BsStrcMgr::s_pInstance : NULL;
        if (strcMgr != NULL) {
            for (s32 i = 0; i < m_StrcNum; i++) {
                if (s_pStrcEntries[i].words != 0 && strcMgr->IsShadowCaster(i)) {
                    const CommandEntry& entry = s_pStrcEntries[i];
                    memcpy(command, entry.command, entry.words * sizeof(u32));
                    command += entry.words;
                }
            }
        }
    }
    if (s_pTrainBuffer != NULL) {
        command = GrShader::PutMatrixUniform(command, s_ShadowMapShader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_UNIV_REG],
                                             &g_pTrain->m_ShadowMatrix);
        const sead::ShrinkBuffer* buffer = s_pTrainBuffer;
        if (buffer->mWordNum != 0) {
            memcpy(command, buffer->mBuffer, buffer->mWordNum * sizeof(u32));
            command += buffer->mWordNum;
        }
    }
    command = nn::gr::CTR::Vertex::MakeDisableAttrCommand(command);
    nngxMoveCommandbufferPointer((reinterpret_cast<uptr>(command) - reinterpret_cast<uptr>(start)) & ~3);
}

// 0x00260C98 (name is ours)
u32* BsShadowMapMgr::PutFieldCasters(u32* command)
{
    if (stage::GetCurrent() == stage::NAME_MINI_GAME_0) {
        void* mgr = g_pEscProjectionShadowModelMgr;
        for (u32 i = 0; i < static_cast<u32>(m_BlockHeight); i++) {
            if (mgr == NULL || !Func150010(mgr, i)) {
                continue;
            }
            u32 set = s_pMiniGameModels[i].set & 1;
            const g3d::Model* model = Func150018(mgr, i);
            MiniGameModel& cache = s_pMiniGameModels[i];
            if (cache.model != model) {
                // the model changed: its commands into the other set
                cache.model = model;
                cache.set ^= 1;
                set = cache.set & 1;
                if (model == NULL) {
                    continue;
                }
                u32 words = 0;
                u32* buffer = AllocCommands(HeapInit::s_pWorkHeap);
                const G3dModelSource source = {model};
                s32 meshes[g3d::Model::MAX_MESHES];
                const s32 num = CollectMeshes(source.Get(), meshes);
                if (num != 0) {
                    u32* end = PutMeshes<false, false>(buffer, source, meshes, num, &s_pBlockEntries[set][i]);
                    sead::Heap* workHeap = HeapInit::s_pWorkHeap;
                    if (workHeap == NULL) {
                        workHeap = sead::HeapMgr::s_pInstance->getCurrentHeap();
                    }
                    words = end - buffer;
                    buffer = static_cast<u32*>(workHeap->resizeBack(buffer, words * sizeof(u32)));
                }
                if (s_pBlockEntries[set][i].command != NULL) {
                    m_Allocator.Free(s_pBlockEntries[set][i].command);
                }
                CommandEntry* entry = &s_pBlockEntries[set][i];
                sead::Heap* heap = m_Allocator.m_pHeap;
                if (heap == NULL) {
                    heap = sead::HeapMgr::s_pInstance->getCurrentHeap();
                }
                u32 size = words * sizeof(u32);
                if (size == 0) {
                    size = heap->getMaxAllocatableSize(4);
                }
                entry->command = static_cast<u32*>(heap->tryAlloc(size, 4));
                memcpy(s_pBlockEntries[set][i].command, buffer, words * sizeof(u32));
                u32* end = s_pBlockEntries[set][i].command + words;
                ShrinkCommands(m_Allocator.m_pHeap, &s_pBlockEntries[set][i], end);
                HeapInit::s_pWorkHeap->free(buffer);
            }
            const CommandEntry& entry = s_pBlockEntries[set][i];
            if (entry.words == 0) {
                continue;
            }
            command = GrShader::PutMatrixUniform(command, s_ShadowMapShader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_UNIV_REG],
                                                 Func150020(mgr, i));
            memcpy(command, entry.command, entry.words * sizeof(u32));
            command += entry.words;
        }
        return command;
    }
    if (stage::GetCurrent() == stage::NAME_MINI_GAME_1) {
        UnknownMiniGame1399BC* mg = g_pUnknownMiniGame1399BC;
        for (u32 i = 0; i < static_cast<u32>(m_BlockHeight); i++) {
            if (mg != NULL && static_cast<u32>(mg->m_ShownModel) == i) {
                const CommandEntry& entry = s_pBlockEntries[0][i];
                memcpy(command, entry.command, entry.words * sizeof(u32));
                command += entry.words;
            }
        }
        return command;
    }
    void* view = g_pOutdoorViewMgr;
    for (s32 x = 0; x < m_BlockWidth; x++) {
        for (s32 z = m_BlockHeight - 1; z >= 0; z--) {
            const CommandEntry& entry = s_pBlockEntries[x][z];
            if (entry.words == 0) {
                continue;
            }
            if (view != NULL && !Func150008(view, x, z)) {
                continue;
            }
            memcpy(command, entry.command, entry.words * sizeof(u32));
            command += entry.words;
        }
    }
    return command;
}

// 0x00261C4C (name is ours)
void BsShadowMapMgr::BuildTrainCasters()
{
    AcRobjTrain* train = g_pTrain;
    if (train == NULL) {
        return;
    }
    const nw::gfx::res::ResModelData* model = NULL;
    s_pTrainBuffer = new (m_Allocator.m_pHeap, 4) sead::ShrinkBuffer();
    Func150028(train, &model);
    const ResModelSource source = {model};
    s32 meshes[g3d::Model::MAX_MESHES];
    const s32 num = CollectMeshes(model, meshes);
    if (num <= 0) {
        return;
    }
    s_pTrainBuffer->allocate(m_Allocator.m_pHeap, 0);
    u32* end = PutMeshes<false, false>(s_pTrainBuffer->mBuffer, source, meshes, num, s_pTrainBuffer);
    s_pTrainBuffer->shrink(m_Allocator.m_pHeap, end);
}

// 0x00265628 (name is ours)
void BsShadowMapMgr::BuildStrcCasters()
{
    if (BsStrcMgr::s_InitState != 255) {
        return;
    }
    BsStrcMgr* strcMgr = BsStrcMgr::s_pInstance;
    if (strcMgr == NULL) {
        return;
    }
    m_StrcNum = strcMgr->GetStrcNum();
    if (m_StrcNum == 0) {
        return;
    }
    CasterInfo info;
    info.model = NULL;
    CommandEntry* entries = new (m_Allocator.m_pHeap, 4) CommandEntry[m_StrcNum];
    s_pStrcEntries = entries;
    for (s32 i = 0; i < m_StrcNum; i++) {
        strcMgr->GetStrcInfo(&info, i);
        s32 meshes[g3d::Model::MAX_MESHES];
        const s32 num = CollectMeshes(info.model, meshes);
        if (num <= 0) {
            continue;
        }
        CommandEntry* entry = &entries[i];
        entry->command = AllocCommands(m_Allocator.m_pHeap);
        u32* command = GrShader::PutMatrixUniform(
            entry->command, s_ShadowMapShader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_UNIV_REG], &info.matrix);
        const ResModelSource source = {info.model};
        command = PutMeshes<false, false>(command, source, meshes, num, entry);
        ShrinkCommands(m_Allocator.m_pHeap, entry, command);
    }
}

// 0x00262A8C (name is ours)
void BsShadowMapMgr::BuildMiniGame0Casters()
{
    void* mgr = g_pEscProjectionShadowModelMgr;
    if (mgr == NULL || !Func150030(mgr)) {
        m_IsBuilt = false;
        return;
    }
    m_BlockWidth = 1;
    m_BlockHeight = MINI_GAME_0_OBJECT_NUM;
    if (s_pBlockEntries == NULL) {
        // two sets of commands: a changed model gets the other one
        CommandEntry* entries = new (m_Allocator.m_pHeap, 4) CommandEntry[MINI_GAME_0_OBJECT_NUM * 2];
        s_pBlockEntries = new (m_Allocator.m_pHeap, 4) CommandEntry*[2];
        s_pBlockEntries[0] = entries;
        s_pBlockEntries[1] = entries + m_BlockHeight;
        s_pMiniGameModels = new (m_Allocator.m_pHeap, 4) MiniGameModel[m_BlockHeight];
        memset(s_pMiniGameModels, 0, m_BlockHeight * sizeof(MiniGameModel));
    }
    for (u32 i = 0; i < static_cast<u32>(m_BlockHeight); i++) {
        CommandEntry* entry = &s_pBlockEntries[0][i];
        const g3d::Model* model = Func150018(mgr, i);
        s_pMiniGameModels[i].model = model;
        const G3dModelSource source = {model};
        s32 meshes[g3d::Model::MAX_MESHES];
        const s32 num = CollectMeshes(source.Get(), meshes);
        if (num == 0) {
            continue;
        }
        entry->command = AllocCommands(m_Allocator.m_pHeap);
        u32* command = PutMeshes<false, false>(entry->command, source, meshes, num, entry);
        ShrinkCommands(m_Allocator.m_pHeap, entry, command);
    }
    s_ShadowMapRenderState.m_DepthTest.m_IsEnableWrite = false;
    m_IsBuilt = true;
}

// 0x002637AC (name is ours)
void BsShadowMapMgr::BuildMiniGame1Casters()
{
    UnknownMiniGame1399BC* mg = g_pUnknownMiniGame1399BC;
    if (mg == NULL || !mg->m_IsReady) {
        m_IsBuilt = false;
        return;
    }
    m_BlockWidth = 1;
    m_BlockHeight = MINI_GAME_1_OBJECT_NUM;
    if (s_pBlockEntries == NULL) {
        CommandEntry* entries = new (m_Allocator.m_pHeap, 4) CommandEntry[MINI_GAME_1_OBJECT_NUM];
        s_pBlockEntries = new (m_Allocator.m_pHeap, 4) CommandEntry*[1];
        s_pBlockEntries[0] = entries;
    }
    for (u32 i = 0; i < static_cast<u32>(m_BlockHeight); i++) {
        CommandEntry* entry = &s_pBlockEntries[0][i];
        g3d::Model* model = &mg->m_Models[i];
        const G3dModelSource source = {model};
        s32 meshes[g3d::Model::MAX_MESHES];
        const s32 num = CollectMeshes(source.Get(), meshes);
        if (num == 0) {
            continue;
        }
        entry->command = AllocCommands(m_Allocator.m_pHeap);
        const nn::math::MTX34 matrix = model->GetLocalTransform().m_TransformMatrix;
        u32* command = GrShader::PutMatrixUniform(
            entry->command, s_ShadowMapShader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_UNIV_REG], &matrix);
        command = PutMeshes<true, false>(command, source, meshes, num, entry);
        ShrinkCommands(m_Allocator.m_pHeap, entry, command);
    }
    s_ShadowMapRenderState.m_DepthTest.m_IsEnableWrite = false;
    m_IsBuilt = true;
}

template <typename T>
void BsShadowMapMgr::BuildFieldCasters()
{
    u32 builtNum = 0;
    void* view = FieldCasterSource<T>::Get();
    if (view == NULL) {
        return;
    }
    Field* field = FdInfo::GetCurrentField();
    m_BlockWidth = field->GetBlockWidth();
    m_BlockHeight = field->GetBlockHeight();
    CasterInfo info;
    info.model = NULL;
    CommandEntry* entries;
    if (s_pBlockEntries == NULL) {
        entries = new (m_Allocator.m_pHeap, 4) CommandEntry[m_BlockWidth * m_BlockHeight];
        s_pBlockEntries = new (m_Allocator.m_pHeap, 4) CommandEntry*[m_BlockWidth];
    } else {
        entries = s_pBlockEntries[0];
    }
    m_IsBuilt = true;
    for (s32 x = 0; x < m_BlockWidth; x++) {
        s_pBlockEntries[x] = &entries[m_BlockHeight * x];
        for (s32 z = 0; z < m_BlockHeight; z++) {
            CommandEntry* entry = &s_pBlockEntries[x][z];
            if (entry->words != 0) {
                continue;
            }
            FieldCasterSource<T>::GetCaster(view, &info, x, z);
            if (info.model == NULL || builtNum >= MAX_BUILT_PER_FRAME) {
                // made in a later frame
                m_IsBuilt = false;
                continue;
            }
            s32 meshes[g3d::Model::MAX_MESHES];
            const s32 num = CollectMeshes(info.model, meshes);
            if (num > 0) {
                entry->command = AllocCommands(m_Allocator.m_pHeap);
                u32* command = GrShader::PutMatrixUniform(
                    entry->command, s_ShadowMapShader.m_pFloatUniforms[GrShader::FLOAT_UNIFORM_UNIV_REG], &info.matrix);
                const ResModelSource source = {info.model};
                command = PutMeshes<false, true>(command, source, meshes, num, entry);
                ShrinkCommands(m_Allocator.m_pHeap, entry, command);
            }
            // (all at once while the process initializes)
            if (GetState() != 0) {
                builtNum++;
            }
        }
    }
    s_ShadowMapRenderState.m_DepthTest.m_IsEnableWrite = false;
}

// 0x007CC4C0
template void BsShadowMapMgr::BuildFieldCasters<BsIndoorViewMgr>();
// 0x007CD2C0
template void BsShadowMapMgr::BuildFieldCasters<BsClub444ViewMgr>();
// 0x007CE0C8
template void BsShadowMapMgr::BuildFieldCasters<BsOutdoorViewMgr>();

// 0x007702E4 (name is ours)
inline s32 BsStrcMgr::GetStrcNum() const
{
    return m_Strcs.size();
}

// 0x007703A8 (name is ours)
inline bool BsStrcMgr::IsShadowCaster(u32 index) const
{
    AcStrc* strc = (index < static_cast<u32>(m_Strcs.size())) ? m_Strcs.at(index) : NULL;
    return strc->vf_0xA0();
}

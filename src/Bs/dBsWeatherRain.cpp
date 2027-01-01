#include "Bs/dBsWeatherRain.h"
#include "ssys/ma/dVec3.h"
#include "Ac/dAcRobjTrain.h"
#include "Bs/dBsWeatherExtern.h"
#include "Bs/dBsWeatherRainHioNode.h"
#include "Bs/dBsCamera.h"
#include "field/dFdInfo.h"
#include "g3d/g3d_System.h"
#include "nn/gr/CTR/CTR_Api.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"
#include "nn/gr/CTR/gr_Shader.h"
#include "nn/gr/CTR/detail/gr_Command.h"
#include "nn/gx/gx_Api.h"
#include "nn/gxlow/CTR/CTR_Api.h"
#include "nw/gfx/res/gfx_ResCommon.h"
#include "nw/gfx/res/gfx_ResGraphicsFile.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "Other/dActor.h"
#include "Other/dHeapInit.h"
#include "Other/dWorldCurve.h"
#include "script/dScriptExtern.h"
#include "sead/seadExpHeap.h"
#include "sead/seadHeapMgr.h"
#include "sead/seadNew.h"
#include "sead/seadSafeStringBase.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "time/time_Api.h"
#include "weather/weather_Api.h"


// 0x00951844
const char* BsWeatherRain::s_ResourcePath = "Weather/ame_model.bcres";
// 0x00951848
BsWeatherRain* BsWeatherRain::s_pInstance = NULL;
// 0x0095184C
const void* BsWeatherRain::s_pTextureImage = NULL;
// 0x009994BC
ssys::ma::FileData BsWeatherRain::s_ShaderFile;

namespace {
// 0x00951850
BsWeatherRainHioNode s_RainHioNode;
} // namespace

// the shader file and the node
// 0x007988C8 (static initializer)

namespace {
// the parameter of nngxGetCmdlistParameteri: the current address of the command buffer
const GLenum CMDLIST_CURRENT_ADDRESS = 0x208;
// the heap of the effect (the resource and the saved commands)
const u32 HEAP_SIZE = 0x1B50;
// the vertex buffer: positions, texture coordinates and indices
const u32 VERTEX_BUFFER_SIZE = 432;
const u32 TEXCOORD_OFFSET = sizeof(BsWeatherRain::s_Positions);
const u32 INDEX_OFFSET = TEXCOORD_OFFSET + sizeof(BsWeatherRain::s_TexCoords);
// the areas of ResourceLoader::Read
const u32 TEXTURE_AREA_SIZE = 0x20000;
const u32 VERTEX_AREA_SIZE = 0x10000;
const u32 INDEX_AREA_SIZE = 0x10000;
// the texture of the drops: 64x16 (four images side by side)
const u16 TEXTURE_WIDTH = 64;
const u16 TEXTURE_HEIGHT = 16;
const u8 TEXTURE_FORMAT = 8;
// the drops start this high above their end
const f32 FALL_HEIGHT = 200.0f;
// the area of the drops around the camera
const f32 AREA_SIZE = 320.0f;
const f32 AREA_HALF_X = 160.0f;
const f32 AREA_OFFSET_Z = 200.0f;
// (train station) the area along the platform
const f32 STATION_AREA_SIZE_Z = 660.0f;
const f32 STATION_AREA_OFFSET_Z = 380.0f;
// the weather blends with the one of the hour before in its first seconds
const s8 BLEND_SECONDS = 30;
// the splash matrices and the view are not turned
const math::Angle16 ZERO_ANGLE = {0};

// the drops of a weather
inline s32 GetDropCountOf(weather::Weather weather)
{
    if (weather == weather::WEATHER_RAIN) {
        return BsWeatherRain::DROP_COUNT_RAIN;
    }
    if (weather == weather::WEATHER_HEAVY_RAIN) {
        return BsWeatherRain::DROP_COUNT_HEAVY_RAIN;
    }
    return 0;
}
} // namespace

// 0x00857EEC (name is ours)
const nn::math::VEC3_ BsWeatherRain::s_Positions[20] = {
    {2.0f, 30.0f, 0.0f}, {-2.0f, 30.0f, 0.0f}, {-2.0f, -30.0f, 0.0f}, {2.0f, -30.0f, 0.0f},
    {3.0f, 70.0f, 0.0f}, {-3.0f, 70.0f, 0.0f}, {-3.0f, -70.0f, 0.0f}, {3.0f, -70.0f, 0.0f},
    {3.0f, 6.0f, 0.0f},  {-3.0f, 6.0f, 0.0f},  {-3.0f, 0.0f, 0.0f},   {3.0f, 0.0f, 0.0f},
    {3.0f, 6.0f, 0.0f},  {-3.0f, 6.0f, 0.0f},  {-3.0f, 0.0f, 0.0f},   {3.0f, 0.0f, 0.0f},
    {3.0f, 6.0f, 0.0f},  {-3.0f, 6.0f, 0.0f},  {-3.0f, 0.0f, 0.0f},   {3.0f, 0.0f, 0.0f},
};
// 0x00857FDC (name is ours)
const nn::math::VEC2 BsWeatherRain::s_TexCoords[20] = {
    nn::math::VEC2(0.25f, 1.0f), nn::math::VEC2(0.0f, 1.0f), nn::math::VEC2(0.0f, 0.0f), nn::math::VEC2(0.25f, 0.0f),
    nn::math::VEC2(0.25f, 1.0f), nn::math::VEC2(0.0f, 1.0f), nn::math::VEC2(0.0f, 0.0f), nn::math::VEC2(0.25f, 0.0f),
    nn::math::VEC2(0.5f, 1.0f),  nn::math::VEC2(0.25f, 1.0f), nn::math::VEC2(0.25f, 0.0f), nn::math::VEC2(0.5f, 0.0f),
    nn::math::VEC2(0.75f, 1.0f), nn::math::VEC2(0.5f, 1.0f),  nn::math::VEC2(0.5f, 0.0f),  nn::math::VEC2(0.75f, 0.0f),
    nn::math::VEC2(1.0f, 1.0f),  nn::math::VEC2(0.75f, 1.0f), nn::math::VEC2(0.75f, 0.0f), nn::math::VEC2(1.0f, 0.0f),
};
// 0x0085807C (name is ours)
const u8 BsWeatherRain::s_Indices[QUAD_NUM * 6] = {
    0, 1, 2, 3, 0, 2, 4, 5, 6, 7, 4, 6, 8, 9, 10, 11, 8, 10, 12, 13, 14, 15, 12, 14, 16, 17, 18, 19, 16, 18,
};

// 0x00229530 (name is ours)
void BsWeatherRain::LoadShader()
{
    s_ShaderFile.Load("Shader/RainShader.shbin", HeapInit::s_pWeatherHeap, 128);
}

// 0x0022A5A8
BsWeatherRain::BsWeatherRain()
    : m_pCommands(NULL), m_CommandCount(0), m_ActiveCount(0), m_FrameCount(0), m_Unknown3B3C(0),
      m_pVertexBuffer(NULL), m_GetHeight(FdInfo::GetSurfaceHeight)
{
}

// 0x0022A7DC
// 0x0022A7A8 (deleting dtor)
BsWeatherRain::~BsWeatherRain()
{
    // (only the members are destroyed)
}

// 0x00229C18
bool BsWeatherRain::StartInitialize()
{
    s_pInstance = this;
    m_IsTrainStation = stage::IsKind(stage::KIND_TRAIN_STATION_ENVIRONMENT, stage::GetCurrent());
    return m_Allocator.CreateExpHeap(HEAP_SIZE, HeapInit::s_pWeatherHeap, sead::SafeStringBase<char>("BsWeatherRain"),
                                     sead::Heap::HEAP_DIRECTION_FORWARD, false);
}

// 0x00229BB4
oml::framework::Result BsWeatherRain::UpdateInitialize()
{
    if (BsCamera::s_pInstance == NULL) {
        return oml::framework::RESULT_RETRY;
    }
    if (m_ResourceLoader.LoadAsync(sead::SafeStringBase<char>(s_ResourcePath), m_Allocator.m_pHeap, 128)) {
        return oml::framework::RESULT_SUCCESS;
    }
    return oml::framework::RESULT_RETRY;
}

// 0x00229568
bool BsWeatherRain::EndInitialize()
{
    // on the auto camp the drops end on the ground of the camp
    if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        m_GetHeight = FdInfo::Func6C880C;
    } else {
        m_GetHeight = FdInfo::GetSurfaceHeight;
    }

    nn::gr::CTR::Shader* shader = new (HeapInit::s_pWorkHeap, 4) nn::gr::CTR::Shader();
    if (shader == NULL) {
        return false;
    }
    shader->SetupBinary(s_ShaderFile.m_pData, 0, -1);
    shader->SearchBindSymbol(&m_World, "world");

    // the vertex buffer
    nn::gr::CTR::BindSymbolVSInput input;
    m_pVertexBuffer = static_cast<u8*>(m_Allocator.Alloc(VERTEX_BUFFER_SIZE, 128));
    memcpy(m_pVertexBuffer, s_Positions, sizeof(s_Positions));
    memcpy(m_pVertexBuffer + TEXCOORD_OFFSET, s_TexCoords, sizeof(s_TexCoords));
    memcpy(m_pVertexBuffer + INDEX_OFFSET, s_Indices, sizeof(s_Indices));
    nngxUpdateBuffer(m_pVertexBuffer, VERTEX_BUFFER_SIZE);
    shader->SearchBindSymbol(&input, "Position");
    m_Vertex.EnableAttrAsArray(input, nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_pVertexBuffer)),
                               PICA_DATA_VERTEX_ATTR_FLOAT_3);
    shader->SearchBindSymbol(&input, "TexCoord0");
    m_Vertex.EnableAttrAsArray(input, nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_pVertexBuffer + TEXCOORD_OFFSET)),
                               PICA_DATA_VERTEX_ATTR_FLOAT_2);
    for (s32 i = 0; i < QUAD_NUM; i++) {
        m_Quads[i].m_PhysicalAddr =
            nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_pVertexBuffer + INDEX_OFFSET + i * 6));
        m_Quads[i].m_DrawVertexCount = 6;
        m_Quads[i].m_IsUnsignedByte = true;
    }

    // the texture of the resource
    m_ResourceLoader.Read(TEXTURE_AREA_SIZE, VERTEX_AREA_SIZE, INDEX_AREA_SIZE);
    m_ResourceLoader.InitializeCgfx(&m_Allocator, NULL, false);
    const void* texture = m_ResourceLoader.GetGraphicsFile().ptr()->textures.GetData(0);
    const nw::gfx::res::ResImageTextureData* imageTexture =
        nw::gfx::res::DynamicCastData<nw::gfx::res::ResImageTextureData>(texture, nw::gfx::res::ResTexture::TYPE_IMAGE);
    if (texture == NULL) {
        return false;
    }
    s_pTextureImage = imageTexture->image.To<nw::gfx::res::ResImageData>()->data.ToPtr();

    // drawn over the scene, without writing the depth
    m_RenderState.m_Blend.m_IsEnable = true;
    m_RenderState.m_Blend.m_EquationRgb = 0;
    m_RenderState.m_Blend.m_SrcRgb = 6;
    m_RenderState.m_Blend.m_DstRgb = 7;
    m_RenderState.m_Blend.m_EquationAlpha = 0;
    m_RenderState.m_Blend.m_SrcAlpha = 6;
    m_RenderState.m_Blend.m_DstAlpha = 7;
    m_RenderState.m_DepthTest.m_IsEnable = true;
    m_RenderState.m_DepthTest.m_IsEnableWrite = false;
    m_RenderState.m_DepthTest.m_Func = 4;
    m_RenderState.m_Culling.m_IsEnable = false;
    m_RenderState.m_WBuffer.m_WScale = 0.0f;

    m_Texture.m_Unit0.m_TextureType = 0;
    m_Texture.m_Unit0.m_PhysicalAddr = nngxGetPhysicalAddr(reinterpret_cast<uptr>(s_pTextureImage));
    m_Texture.m_Unit0.m_Width = TEXTURE_WIDTH;
    m_Texture.m_Unit0.m_Height = TEXTURE_HEIGHT;
    m_Texture.m_Unit0.m_Format = TEXTURE_FORMAT;

    // the color of the constant (white), the alpha of the texture
    nn::gr::CTR::Combiner::Stage& stage = m_Combiner.m_Stages[0];
    stage.m_Rgb.m_Combine = 0;
    stage.m_Rgb.m_Source[0] = 14;
    stage.m_Rgb.m_Operand[0] = 0;
    stage.m_ColorR = 0xFF;
    stage.m_ColorG = 0xFF;
    stage.m_ColorB = 0xFF;
    stage.m_Alpha.m_Combine = 1;
    stage.m_Alpha.m_Source[0] = 3;
    stage.m_Alpha.m_Operand[0] = 0;
    stage.m_Alpha.m_Source[1] = 0;
    stage.m_Alpha.m_Operand[1] = 0;

    m_Fog.m_IsEnable = false;
    m_Fog.m_IsZFlip = false;
    m_Fog.m_ColorR = 0xFF;
    m_Fog.m_ColorG = 0xFF;
    m_Fog.m_ColorB = 0xFF;

    m_Func.Initialize(&m_Allocator);
    m_Func.SetFunctions(DrawFunc, NULL, this);

    // the commands of the setup, saved for the subroutine call of every frame
    sead::Heap* heap = m_Allocator.m_pHeap;
    if (heap == NULL) {
        heap = sead::HeapMgr::s_pInstance->getCurrentHeap();
    }
    m_pCommands = static_cast<u32*>(heap->tryAlloc(heap->getMaxAllocatableSize(16), 16));
    u32* command = shader->MakeFullCommand(m_pCommands);
    command = m_RenderState.MakeCommand(command, true);
    command = m_Texture.MakeCommand(command, true);
    command = m_Combiner.MakeCommand(command);
    command = m_Fog.MakeCommand(command);
    command = m_FragmentLight.MakeAllCommand(command, true);
    command = m_Vertex.MakeEnableAttrCommand(command);
    // with the kick command the subroutine ends on 16 bytes
    u32 size = ((reinterpret_cast<uptr>(command) - reinterpret_cast<uptr>(m_pCommands)) & ~3) + 8;
    if ((size & 15) != 0) {
        s32 padding = 4 - ((size & 15) >> 2);
        for (s32 i = 0; i < padding; i++) {
            *command++ = 0;
        }
    }
    command = nn::gr::CTR::MakeChannelKickCommand(command, nn::gr::CTR::COMMAND_BUFFER_CHANNEL_1);
    heap = m_Allocator.m_pHeap;
    if (heap == NULL) {
        heap = sead::HeapMgr::s_pInstance->getCurrentHeap();
    }
    m_CommandCount = command - m_pCommands;
    m_pCommands = static_cast<u32*>(heap->resizeBack(m_pCommands, m_CommandCount * sizeof(u32)));

    m_ActiveCount = m_TargetCount = CalcDropCount();
    for (s32 i = 0; i < DROP_NUM; i++) {
        ResetDrop(i, m_IsTrainStation);
        m_Counters[i] = GetRandom(16);
        m_IsActive[i] = m_ActiveCount > i;
    }
    UpdateDrops(m_ActiveCount, m_IsTrainStation);
    delete shader;
    return true;
}

// 0x00229CAC (name is ours)
void BsWeatherRain::DrawFunc(nw::gfx::MeshRenderer* renderer, void* userData)
{
    static_cast<BsWeatherRain*>(userData)->DrawDrops(renderer);
}

// 0x00229CBC (name is ours)
void BsWeatherRain::DrawDrops(nw::gfx::MeshRenderer* /*renderer*/)
{
    nngxAddSubroutineCall(m_pCommands, m_CommandCount * sizeof(u32));
    u32* command;
    nngxGetCmdlistParameteri(CMDLIST_CURRENT_ADDRESS, reinterpret_cast<GLint*>(&command));
    u32* start = command;
    // (the matrix of a drop starts as a copy of the view; every drop overwrites all of it)
    nn::math::MTX34 mtx(m_ViewMtx);
    const nn::gr::CTR::Vertex::IndexStream& drop =
        m_Quads[weather::GetCurrentWeather() == weather::WEATHER_HEAVY_RAIN ? QUAD_DROP_HEAVY_RAIN : QUAD_DROP];
    s32 drawn = 0;
    for (s32 i = 0; i < DROP_NUM; i++) {
        if (!m_IsActive[i]) {
            continue;
        }
        if (m_Counters[i] >= FALL_FRAME_NUM) {
            // the splash: an image for two frames each
            *command++ = m_World.m_Start | 0x80000000;
            *command++ = PICA_COMMAND_HEADER(REG_VSH_FLOATUNIFORM_INDEX);
            nn::gr::CTR::CopyMtx34WithHeader(reinterpret_cast<f32*>(command), &m_SplashMtxs[i],
                                             PICA_COMMAND_HEADER_BURST(REG_VSH_FLOATUNIFORM_DATA, 0xF, 11));
            command += 14;
            command = m_Vertex.MakeDrawCommand(command, m_Quads[m_Counters[i] / 2 + QUAD_SPLASH_0 - FALL_FRAME_NUM / 2]);
        } else {
            // the fall, on the curve of the world
            f32 rate = m_Counters[i] * (1.0f / (FALL_FRAME_NUM - 1));
            ssys::ma::Vec3 position;
            position.x = m_Starts[i].x * (1.0f - rate) + m_Ends[i].x * rate;
            position.y = m_Starts[i].y * (1.0f - rate) + m_Ends[i].y * rate;
            position.z = m_Starts[i].z * (1.0f - rate) + m_Ends[i].z * rate;
            ssys::ma::Vec3 curved;
            math::Angle16 angle = GetWorldCurvePositionFromCamera(&curved, position);
            mtx.m[0][0] = 1.0f;
            mtx.m[0][1] = 0.0f;
            mtx.m[0][2] = 0.0f;
            mtx.m[0][3] = curved.x;
            mtx.m[1][0] = 0.0f;
            mtx.m[1][1] = 1.0f;
            mtx.m[1][2] = 0.0f;
            mtx.m[1][3] = curved.y;
            mtx.m[2][0] = 0.0f;
            mtx.m[2][1] = 0.0f;
            mtx.m[2][2] = 1.0f;
            mtx.m[2][3] = curved.z;
            ssys::ma::RotateX(&mtx, angle);
            *command++ = m_World.m_Start | 0x80000000;
            *command++ = PICA_COMMAND_HEADER(REG_VSH_FLOATUNIFORM_INDEX);
            nn::gr::CTR::CopyMtx34WithHeader(reinterpret_cast<f32*>(command), &mtx,
                                             PICA_COMMAND_HEADER_BURST(REG_VSH_FLOATUNIFORM_DATA, 0xF, 11));
            command += 14;
            command = m_Vertex.MakeDrawCommand(command, drop);
        }
        drawn++;
        if (drawn >= m_ActiveCount) {
            break;
        }
    }
    command = nn::gr::CTR::Vertex::MakeDisableAttrCommand(command);
    nngxMoveCommandbufferPointer((reinterpret_cast<uptr>(command) - reinterpret_cast<uptr>(start)) & ~3);
    g3d::SetupRenderContext();
}

// 0x00229FA8
bool BsWeatherRain::EndFinalize()
{
    if (m_Allocator.m_pHeap != NULL) {
        m_Allocator.DestroyHeap();
    }
    s_pInstance = NULL;
    return true;
}

// 0x00229FD4 (name is ours)
void BsWeatherRain::ResetDrop(s32 index, bool isTrainStation)
{
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera == NULL) {
        return;
    }
    ssys::ma::Vec3& end = m_Ends[index];
    if (isTrainStation) {
        m_Counters[index] = 0;
        end.x = GetRandomF(AREA_SIZE) - AREA_HALF_X;
        end.x += camera->m_pCamera->m_Target.x;
        end.z = GetRandomF(STATION_AREA_SIZE_Z) - STATION_AREA_OFFSET_Z;
        end.y = 0.0f;
        nw::math::AABB box = g_TrainStationBox;
        if (g_pTrain != NULL) {
            const nn::math::VEC3_& position = g_pTrain->m_Position;
            box.m_Min.x += position.x;
            box.m_Min.z += position.z;
            box.m_Max.x += position.x;
            box.m_Max.y += position.y;
            box.m_Max.z += position.z;
        }
        if (end.x >= box.m_Min.x && end.x <= box.m_Max.x && end.z >= box.m_Min.z && end.z <= box.m_Max.z) {
            end.y = box.m_Max.y;
        }
    } else {
        m_Counters[index] = 0;
        end.x = GetRandomF(AREA_SIZE) - AREA_HALF_X;
        end.x += camera->m_pCamera->m_Target.x;
        end.z = GetRandomF(AREA_SIZE) - AREA_OFFSET_Z;
        end.z += camera->m_pCamera->m_Target.z;
        end.y = FALL_HEIGHT;
        end.y = m_GetHeight(end, FIELD_NAME_CURRENT);
    }
    m_Starts[index] = end;
    m_Starts[index].y += FALL_HEIGHT;
    MakeWorldCurveMatrix(&m_SplashMtxs[index], &end, ZERO_ANGLE);
}

// 0x0022A20C
s32 BsWeatherRain::GetDropCount()
{
    if (s_pInstance != NULL && s_pInstance->m_State == STATE_RUNNING) {
        return s_pInstance->m_TargetCount;
    }
    return GetDropCountOf(weather::GetCurrentWeather());
}

// 0x0022A264
oml::framework::Result BsWeatherRain::UpdateFinalize()
{
    m_ResourceLoader.Unload();
    m_Func.Finalize();
    if (m_pVertexBuffer != NULL) {
        m_Allocator.Free(m_pVertexBuffer);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0022A29C
bool BsWeatherRain::StartFinalize()
{
    return true;
}

// 0x0022A2A4 (name is ours)
s32 BsWeatherRain::CalcDropCount() const
{
    if (stage::IsKind(stage::KIND_ISLAND_DEMO, stage::GetCurrent())) {
        f32 town = GetDropCountOf(weather::GetWeatherAt(time::GetNow()));
        f32 island = GetDropCountOf(weather::GetIslandWeatherAt(time::GetNow()));
        return town + (island - town) * env::GetIslandWeatherFade();
    }
    s32 count = GetDropCountOf(weather::GetCurrentWeather());
    if (time::GetCurrentDate()->minute != 0 || time::GetCurrentDate()->second >= BLEND_SECONDS) {
        return count;
    }
    s32 prev = GetDropCountOf(weather::GetPrevHourWeather());
    f32 rate = time::GetCurrentDate()->second * (1.0f / BLEND_SECONDS);
    return count * rate + prev * (1.0f - rate);
}

// 0x0022A3F4
oml::framework::Result BsWeatherRain::Draw()
{
    if (m_ActiveCount > 0) {
        m_Func.AddToScene(0);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0022A420
oml::framework::Result BsWeatherRain::Calc()
{
    m_FrameCount++;
    if ((m_FrameCount & 3) == 2) {
        m_TargetCount = CalcDropCount();
    }
    if (m_ActiveCount > 0 || m_TargetCount > 0) {
        UpdateDrops(m_TargetCount, m_IsTrainStation);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0022A49C (name is ours)
void BsWeatherRain::UpdateDrops(s32 count, bool isTrainStation)
{
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera == NULL) {
        return;
    }
    ssys::ma::Vec3 point = camera->m_pCamera->m_Target;
    MakeWorldCurveMatrix(&m_ViewMtx, &point, ZERO_ANGLE);
    for (u32 i = 0; i < DROP_NUM; i++) {
        m_Counters[i] = (m_Counters[i] + 1) & 15;
        if (m_Counters[i] != 0) {
            continue;
        }
        ResetDrop(i, isTrainStation);
        if (i < static_cast<u32>(count)) {
            if (m_IsActive[i] != true) {
                m_IsActive[i] = true;
                m_ActiveCount++;
            }
        } else if (m_IsActive[i] == true) {
            m_IsActive[i] = false;
            m_ActiveCount--;
        }
    }
}

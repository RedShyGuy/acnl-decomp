#include "Bs/dBsWeatherSnow.h"
#include "Ac/dAcRobjTrain.h"
#include "Bs/dBsWeatherExtern.h"
#include "Bs/dBsWeatherSnowHioNode.h"
#include "Bs/dBsCamera.h"
#include "field/dFdInfo.h"
#include "g3d/g3d_System.h"
#include "math/dAngle16.h"
#include "nn/gr/CTR/CTR_Api.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"
#include "nn/gr/CTR/gr_Shader.h"
#include "nn/gr/CTR/detail/gr_Command.h"
#include "nn/gx/gx_Api.h"
#include "nn/gxlow/CTR/CTR_Api.h"
#include "nn/math/math_Api.h"
#include "nn/math/math_MTX34.h"
#include "nn/nstd/nstd_String.h"
#include "nw/gfx/gfx_Camera.h"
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
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "time/time_Api.h"
#include "weather/weather_Api.h"


// 0x00951868
const char* BsWeatherSnow::s_ResourcePath = "Weather/snow_model.bcres";
// 0x0095186C
const void* BsWeatherSnow::s_pTextureImage = NULL;
// 0x00951870
BsWeatherSnow* BsWeatherSnow::s_pInstance = NULL;
// 0x009994DC
ssys::ma::FileData BsWeatherSnow::s_ShaderFile;

namespace {
// 0x00951874
BsWeatherSnowHioNode s_SnowHioNode;
} // namespace

// the shader file and the node
// 0x00798904 (static initializer)

namespace {
// the parameter of nngxGetCmdlistParameteri: the current address of the command buffer
const GLenum CMDLIST_CURRENT_ADDRESS_SNOW = 0x208;
// the heap of the effect (the resource and the saved commands)
const u32 HEAP_SIZE_SNOW = 0x16E0;
// the vertex buffer: positions, texture coordinates and indices
const u32 VERTEX_BUFFER_SIZE_SNOW = 88;
const u32 TEXCOORD_OFFSET_SNOW = sizeof(BsWeatherSnow::s_Positions);
const u32 INDEX_OFFSET_SNOW = TEXCOORD_OFFSET_SNOW + sizeof(BsWeatherSnow::s_TexCoords);
// the areas of ResourceLoader::Read
const u32 TEXTURE_AREA_SIZE_SNOW = 0x20000;
const u32 VERTEX_AREA_SIZE_SNOW = 0x20000;
const u32 INDEX_AREA_SIZE_SNOW = 0x30000;
// the texture of the flakes: 16x16
const u16 TEXTURE_SIZE_SNOW = 16;
const u8 TEXTURE_FORMAT_SNOW = 12;
// the flakes start this high above the ground
const f32 START_HEIGHT = 350.0f;
// and up to this much higher
const f32 START_HEIGHT_RANDOM = 21.875f;
// the flakes land this high above the ground
const f32 GROUND_OFFSET = 2.5f;
// the swing around the center
const f32 SWING_RADIUS = 10.0f;
const u16 SWING_SPEED = 210;
// the fall per frame
const f32 FALL_SPEED = 1.0f;
// the area of the flakes around the camera
const f32 AREA_SIZE_X = 320.0f;
const f32 AREA_HALF_X = 160.0f;
const f32 AREA_SIZE_Z = 500.0f;
const f32 AREA_OFFSET_Z = 300.0f;
// a flake that leaves the area moves to the other side
const f32 AREA_LIMIT_X = 170.0f;
const f32 AREA_LIMIT_FRONT_Z = 210.0f;
const f32 AREA_LIMIT_BACK_Z = -310.0f;
// (train station) the area along the platform
const f32 STATION_CENTER_X = 256.0f;
const f32 STATION_AREA_SIZE_Z = 660.0f;
const f32 STATION_AREA_OFFSET_Z = 380.0f;
// the weather blends with the one of the hour before in its first seconds
const s8 BLEND_SECONDS_SNOW = 30;
// the flakes tested against the area per frame (one eighth)
const u32 AREA_TEST_NUM = BsWeatherSnow::FLAKE_NUM / 8;

// the flakes of a weather
inline s32 GetFlakeCountOf(weather::Weather weather)
{
    if (weather == weather::WEATHER_SNOW) {
        return BsWeatherSnow::FLAKE_COUNT_SNOW;
    }
    if (weather == weather::WEATHER_HEAVY_SNOW) {
        return BsWeatherSnow::FLAKE_COUNT_HEAVY_SNOW;
    }
    return 0;
}

// the swing of a flake around its center
inline void SwingFlake(BsWeatherSnow::Flake* flake, f32 centerX, f32 centerZ)
{
    flake->m_Position.x = centerX + math::CosIdx(flake->m_SwingAngle) * SWING_RADIUS;
    flake->m_Position.z = centerZ + math::SinIdx(flake->m_SwingAngle) * SWING_RADIUS;
}
} // namespace

// 0x00858214 (name is ours)
const nn::math::VEC3_ BsWeatherSnow::s_Positions[4] = {
    {2.5f, 2.5f, 0.0f}, {-2.5f, 2.5f, 0.0f}, {-2.5f, -2.5f, 0.0f}, {2.5f, -2.5f, 0.0f},
};
// 0x00858244 (name is ours)
const nn::math::VEC2 BsWeatherSnow::s_TexCoords[4] = {
    nn::math::VEC2(1.0f, 1.0f), nn::math::VEC2(0.0f, 1.0f), nn::math::VEC2(0.0f, 0.0f), nn::math::VEC2(1.0f, 0.0f),
};
// 0x0085820C (name is ours)
const u8 BsWeatherSnow::s_Indices[6] = {0, 1, 2, 3, 0, 2};

// 0x0022A80C (name is ours)
void BsWeatherSnow::LoadShader()
{
    s_ShaderFile.Load("Shader/SnowShader.shbin", HeapInit::s_pWeatherHeap, 128);
}

// 0x0022BB5C
BsWeatherSnow::BsWeatherSnow()
    : m_ActiveCount(0), m_FrameCount(0), m_pCommands(NULL), m_CommandCount(0), m_pVertexBuffer(NULL),
      m_GetHeight(FdInfo::GetSurfaceHeight)
{
}

// 0x0022BD5C
// 0x0022BD28 (deleting dtor)
BsWeatherSnow::~BsWeatherSnow()
{
    // (only the members are destroyed)
}

// 0x0022A844
bool BsWeatherSnow::EndInitialize()
{
    // on the auto camp the flakes land on the ground of the camp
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
    shader->SearchBindSymbol(&m_Trans, "trans");

    // the vertex buffer
    nn::gr::CTR::BindSymbolVSInput input;
    m_pVertexBuffer = static_cast<u8*>(m_Allocator.Alloc(VERTEX_BUFFER_SIZE_SNOW, 128));
    memcpy(m_pVertexBuffer, s_Positions, sizeof(s_Positions));
    memcpy(m_pVertexBuffer + TEXCOORD_OFFSET_SNOW, s_TexCoords, sizeof(s_TexCoords));
    memcpy(m_pVertexBuffer + INDEX_OFFSET_SNOW, s_Indices, sizeof(s_Indices));
    nngxUpdateBuffer(m_pVertexBuffer, VERTEX_BUFFER_SIZE_SNOW);
    shader->SearchBindSymbol(&input, "Position");
    m_Vertex.EnableAttrAsArray(input, nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_pVertexBuffer)),
                               PICA_DATA_VERTEX_ATTR_FLOAT_3);
    shader->SearchBindSymbol(&input, "TexCoord0");
    m_Vertex.EnableAttrAsArray(input,
                               nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_pVertexBuffer + TEXCOORD_OFFSET_SNOW)),
                               PICA_DATA_VERTEX_ATTR_FLOAT_2);
    m_Quad.m_PhysicalAddr = nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_pVertexBuffer + INDEX_OFFSET_SNOW));
    m_Quad.m_DrawVertexCount = 6;
    m_Quad.m_IsUnsignedByte = true;

    // the texture of the resource
    m_ResourceLoader.Read(TEXTURE_AREA_SIZE_SNOW, VERTEX_AREA_SIZE_SNOW, INDEX_AREA_SIZE_SNOW);
    m_ResourceLoader.InitializeCgfx(&m_Allocator, NULL, false);
    const void* texture = m_ResourceLoader.GetGraphicsFile().ptr()->textures.dic.GetData(0);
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
    m_Texture.m_Unit0.m_Width = TEXTURE_SIZE_SNOW;
    m_Texture.m_Unit0.m_Height = TEXTURE_SIZE_SNOW;
    m_Texture.m_Unit0.m_Format = TEXTURE_FORMAT_SNOW;

    // the texture times the vertex color
    nn::gr::CTR::Combiner::Stage& stage = m_Combiner.m_Stages[0];
    stage.m_Rgb.m_Combine = 1;
    stage.m_Rgb.m_Source[0] = 3;
    stage.m_Rgb.m_Operand[0] = 0;
    stage.m_Rgb.m_Source[1] = 0;
    stage.m_Rgb.m_Operand[1] = 0;
    stage.m_Alpha.m_Combine = 1;
    stage.m_Alpha.m_Source[0] = 3;
    stage.m_Alpha.m_Operand[0] = 2;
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

    m_ActiveCount = m_TargetCount = CalcFlakeCount();
    RestartParticles();
    m_DrawCommandCount = m_Vertex.MakeDrawCommand(m_DrawCommand, m_Quad) - m_DrawCommand;
    delete shader;
    return true;
}

// 0x0022AEF8
oml::framework::Result BsWeatherSnow::UpdateInitialize()
{
    if (BsCamera::s_pInstance == NULL) {
        return oml::framework::RESULT_RETRY;
    }
    if (m_ResourceLoader.LoadAsync(sead::SafeStringBase<char>(s_ResourcePath), m_Allocator.m_pHeap, 128)) {
        return oml::framework::RESULT_SUCCESS;
    }
    return oml::framework::RESULT_RETRY;
}

// 0x0022AF5C
bool BsWeatherSnow::StartInitialize()
{
    s_pInstance = this;
    m_IsTrainStation = stage::IsKind(stage::KIND_TRAIN_STATION_ENVIRONMENT, stage::GetCurrent());
    return m_Allocator.CreateExpHeap(HEAP_SIZE_SNOW, HeapInit::s_pWeatherHeap, sead::SafeStringBase<char>("BsWeatherSnow"),
                                     sead::Heap::HEAP_DIRECTION_FORWARD, false);
}

// 0x0022AFF0
BsWeatherSnow* BsWeatherSnow::GetInstance()
{
    return s_pInstance;
}

// 0x0022B000 (name is ours)
void BsWeatherSnow::DrawFunc(nw::gfx::MeshRenderer* renderer, void* userData)
{
    BsWeatherSnow* weather = static_cast<BsWeatherSnow*>(userData);
    weather->DrawFlakes(renderer);
}

// 0x0022B010 (name is ours)
void BsWeatherSnow::DrawFlakes(nw::gfx::MeshRenderer* /*renderer*/)
{
    nngxAddSubroutineCall(m_pCommands, m_CommandCount * sizeof(u32));
    u32* command;
    nngxGetCmdlistParameteri(CMDLIST_CURRENT_ADDRESS_SNOW, reinterpret_cast<GLint*>(&command));
    u32* start = command;
    const bool hasWorldCurve = stage::HasWorldCurve(stage::GetCurrent());
    if (BsCamera::s_pInstance != NULL) {
        // the rotation of the view: the flakes face the camera
        nw::gfx::Camera* camera = nw::gfx::DynamicCast<nw::gfx::Camera>(BsCamera::s_pInstance->m_MainG3dCamera.GetNode());
        nn::math::MTX34 world;
        world = camera->m_InverseViewMatrix; // (an assignment: the original copies the words)
        s32 drawn = 0;
        const f32 degreesPerUnit = WorldCurve::GetDegreesPerUnit();
        const f32 radius = WorldCurve::GetRadius();
        world.m[0][3] = 0.0f;
        world.m[1][3] = 0.0f;
        world.m[2][3] = 0.0f;
        *command++ = m_World.m_Start | 0x80000000;
        *command++ = PICA_COMMAND_HEADER(REG_VSH_FLOATUNIFORM_INDEX);
        nn::gr::CTR::CopyMtx34WithHeader(reinterpret_cast<f32*>(command), &world,
                                         PICA_COMMAND_HEADER_BURST(REG_VSH_FLOATUNIFORM_DATA, 0xF, 11));
        command += 14;
        Flake* flake = m_Flakes;
        for (s32 i = 0; i < FLAKE_NUM; i++, flake++) {
            if (!flake->m_IsActive) {
                continue;
            }
            f32 x, y, z;
            if (hasWorldCurve) {
                // on the curve of the world: turned about x by the depth
                u16 angle = static_cast<s32>(flake->m_Position.z * degreesPerUnit * math::DEG_TO_ANGLE16);
                f32 distance = flake->m_Position.y + radius;
                x = flake->m_Position.x;
                y = math::CosIdx(angle) * distance;
                z = math::SinIdx(angle) * distance;
            } else {
                x = flake->m_Position.x;
                y = flake->m_Position.y;
                z = flake->m_Position.z;
            }
            f32 scale = flake->m_IsMelting ? flake->m_MeltFrame * (1.0f / MELT_FRAME_NUM) : 1.0f;
            // the vector (x, y, z, size): the uniform registers take w first
            *command++ = m_Trans.m_Start | 0x80000000;
            *command++ = PICA_COMMAND_HEADER_SEQUENCE(REG_VSH_FLOATUNIFORM_INDEX, 0xF, 4);
            f32* values = reinterpret_cast<f32*>(command);
            values[0] = scale;
            values[1] = z;
            values[2] = y;
            values[3] = x;
            command += 4;
            nnnstdMemCpy(command, m_DrawCommand, m_DrawCommandCount * sizeof(u32));
            command += m_DrawCommandCount;
            drawn++;
            if (drawn >= m_ActiveCount) {
                break;
            }
        }
    }
    command = nn::gr::CTR::Vertex::MakeDisableAttrCommand(command);
    nngxMoveCommandbufferPointer((reinterpret_cast<uptr>(command) - reinterpret_cast<uptr>(start)) & ~3);
    g3d::SetupRenderContext();
}

// 0x0022B2D8
bool BsWeatherSnow::EndFinalize()
{
    if (m_Allocator.m_pHeap != NULL) {
        m_Allocator.DestroyHeap();
    }
    s_pInstance = NULL;
    return true;
}

// 0x0022B304 (name is ours)
void BsWeatherSnow::ResetFlake(Flake* flake, bool isTrainStation)
{
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera == NULL) {
        return;
    }
    flake->m_IsMelting = false;
    flake->m_MeltFrame = 0;
    if (isTrainStation) {
        flake->m_Position.y = START_HEIGHT;
        flake->m_Position.x = GetRandomF(AREA_SIZE_X) - AREA_HALF_X + STATION_CENTER_X;
        flake->m_Position.z = GetRandomF(STATION_AREA_SIZE_Z) - STATION_AREA_OFFSET_Z;
        flake->m_CenterX = flake->m_Position.x;
        flake->m_CenterZ = flake->m_Position.z;
        flake->m_GroundY = GROUND_OFFSET;
        flake->m_Position.y += GROUND_OFFSET;
        flake->m_Position.y += GetRandomF(START_HEIGHT_RANDOM);
        flake->m_SwingAngle = GetRandom(0x10000);
        SwingFlake(flake, flake->m_CenterX, flake->m_CenterZ);
    } else {
        flake->m_Position.x = GetRandomF(AREA_SIZE_X) - AREA_HALF_X;
        flake->m_Position.x += camera->m_pCamera->m_Target.x;
        flake->m_Position.z = GetRandomF(AREA_SIZE_Z) - AREA_OFFSET_Z;
        flake->m_Position.z += camera->m_pCamera->m_Target.z;
        flake->m_CenterX = flake->m_Position.x;
        flake->m_CenterZ = flake->m_Position.z;
        flake->m_Position.y = START_HEIGHT;
        flake->m_GroundY = m_GetHeight(flake->m_Position, FIELD_NAME_CURRENT) + GROUND_OFFSET;
        flake->m_Position.y += flake->m_GroundY;
        flake->m_Position.y += GetRandomF(START_HEIGHT_RANDOM);
        flake->m_SwingAngle = GetRandom(0x10000);
        SwingFlake(flake, flake->m_Position.x, flake->m_Position.z);
    }
}

// 0x0022B4F4
oml::framework::Result BsWeatherSnow::UpdateFinalize()
{
    m_ResourceLoader.Unload();
    m_Func.Finalize();
    if (m_pVertexBuffer != NULL) {
        m_Allocator.Free(m_pVertexBuffer);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0022B52C
bool BsWeatherSnow::StartFinalize()
{
    return true;
}

// 0x0022B534 (name is ours)
s32 BsWeatherSnow::CalcFlakeCount() const
{
    if (stage::IsKind(stage::KIND_ISLAND_DEMO, stage::GetCurrent())) {
        f32 town = GetFlakeCountOf(weather::GetWeatherAt(time::GetNow()));
        f32 island = GetFlakeCountOf(weather::GetIslandWeatherAt(time::GetNow()));
        return town + (island - town) * env::GetIslandWeatherFade();
    }
    s32 count = GetFlakeCountOf(weather::GetCurrentWeather());
    if (time::GetCurrentDate()->minute != 0 || time::GetCurrentDate()->second >= BLEND_SECONDS_SNOW) {
        return count;
    }
    s32 prev = GetFlakeCountOf(weather::GetPrevHourWeather());
    f32 rate = time::GetCurrentDate()->second * (1.0f / BLEND_SECONDS_SNOW);
    return count * rate + prev * (1.0f - rate);
}

// 0x0022B684
oml::framework::Result BsWeatherSnow::Draw()
{
    if (m_ActiveCount > 0) {
        m_Func.AddToScene(0);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0022B6B0
oml::framework::Result BsWeatherSnow::Calc()
{
    m_FrameCount++;
    if ((m_FrameCount & 3) == 1) {
        m_TargetCount = CalcFlakeCount();
    }
    if (m_ActiveCount > 0 || m_TargetCount > 0) {
        UpdateFlakes(m_TargetCount, m_IsTrainStation);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0022B714
void BsWeatherSnow::RestartParticles()
{
    for (s32 i = 0; i < FLAKE_NUM; i++) {
        Flake* flake = &m_Flakes[i];
        ResetFlake(flake, m_IsTrainStation);
        flake->m_Position.y -= GetRandomF(START_HEIGHT);
        flake->m_IsActive = m_ActiveCount > i;
    }
    UpdateFlakes(m_ActiveCount, m_IsTrainStation);
}

// 0x0022B7A0 (name is ours)
void BsWeatherSnow::UpdateFlakes(s32 count, bool isTrainStation)
{
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera == NULL) {
        return;
    }
    Flake* flake = m_Flakes;
    for (u32 i = 0; i < FLAKE_NUM; i++, flake++) {
        if (flake->m_IsMelting) {
            if (--flake->m_MeltFrame == 0) {
                ResetFlake(flake, isTrainStation);
                if (i >= static_cast<u32>(count)) {
                    flake->m_IsActive = false;
                    m_ActiveCount--;
                }
            }
            continue;
        }
        flake->m_Position.y -= FALL_SPEED;
        if (flake->m_Position.y < flake->m_GroundY) {
            if (flake->m_IsActive) {
                flake->m_IsMelting = true;
                flake->m_MeltFrame = MELT_FRAME_NUM;
            } else {
                ResetFlake(flake, isTrainStation);
                if (i < static_cast<u32>(count)) {
                    flake->m_IsActive = true;
                    m_ActiveCount++;
                }
            }
        } else {
            flake->m_SwingAngle += SWING_SPEED;
            SwingFlake(flake, flake->m_CenterX, flake->m_CenterZ);
        }
    }

    // an eighth of the flakes per frame: the ones in the box start again, or the ones that left the area move over
    u32 first = (m_FrameCount & 7) * FLAKE_NUM / 8;
    u32 last = first + AREA_TEST_NUM;
    flake = &m_Flakes[first];
    if (isTrainStation) {
        nw::math::AABB box = g_TrainStationBox;
        if (g_pTrain != NULL) {
            const nn::math::VEC3_& position = g_pTrain->m_Position;
            box.m_Min.x += position.x;
            box.m_Min.y += position.y;
            box.m_Min.z += position.z;
            box.m_Max.x += position.x;
            box.m_Max.y += position.y;
            box.m_Max.z += position.z;
        }
        for (u32 i = first; i < last; i++, flake++) {
            if (flake->m_IsActive && box.m_Min.x <= flake->m_Position.x && flake->m_Position.x <= box.m_Max.x &&
                flake->m_Position.y >= box.m_Min.y && flake->m_Position.y <= box.m_Max.y &&
                flake->m_Position.z >= box.m_Min.z && flake->m_Position.z <= box.m_Max.z) {
                ResetFlake(flake, isTrainStation);
            }
        }
        return;
    }
    for (u32 i = first; i < last; i++, flake++) {
        if (!flake->m_IsActive) {
            continue;
        }
        const nn::math::VEC3_& point = camera->m_pCamera->m_Target;
        if (flake->m_Position.x >= point.x + AREA_LIMIT_X) {
            flake->m_Position.x -= AREA_SIZE_X;
            flake->m_CenterX = flake->m_Position.x;
            flake->m_GroundY = m_GetHeight(flake->m_Position, FIELD_NAME_CURRENT) + GROUND_OFFSET;
        } else if (flake->m_Position.x < point.x - AREA_LIMIT_X) {
            flake->m_Position.x += AREA_SIZE_X;
            flake->m_CenterX = flake->m_Position.x;
            flake->m_GroundY = m_GetHeight(flake->m_Position, FIELD_NAME_CURRENT) + GROUND_OFFSET;
        }
        if (flake->m_Position.z >= camera->m_pCamera->m_Target.z + AREA_LIMIT_FRONT_Z) {
            flake->m_Position.z -= AREA_SIZE_Z;
            flake->m_CenterZ = flake->m_Position.z;
            flake->m_GroundY = m_GetHeight(flake->m_Position, FIELD_NAME_CURRENT) + GROUND_OFFSET;
        } else if (flake->m_Position.z < camera->m_pCamera->m_Target.z + AREA_LIMIT_BACK_Z) {
            flake->m_Position.z += AREA_SIZE_Z;
            flake->m_CenterZ = flake->m_Position.z;
            flake->m_GroundY = m_GetHeight(flake->m_Position, FIELD_NAME_CURRENT) + GROUND_OFFSET;
        }
    }
}

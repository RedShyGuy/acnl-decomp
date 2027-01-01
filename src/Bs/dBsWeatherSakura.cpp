#include "Bs/dBsWeatherSakura.h"
#include "ssys/ma/dVec3.h"
#include "Player/dPlayerApi.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "Ac/dAcRobjTrain.h"
#include "Bs/dBsWeatherExtern.h"
#include "Bs/dBsWeatherSakuraHioNode.h"
#include "Bs/dBsCamera.h"
#include "demo/demo_Extern.h"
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
#include "nw/gfx/res/gfx_ResCommon.h"
#include "nw/gfx/res/gfx_ResGraphicsFile.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "Other/dActor.h"
#include "Other/dHeapInit.h"
#include "Other/dWorldCurve.h"
#include "script/dScriptExtern.h"
#include "sead/seadExpHeap.h"
#include "sead/seadHeapMgr.h"
#include "sead/seadMathCalcCommon.h"
#include "sead/seadNew.h"
#include "sead/seadSafeStringBase.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "weather/weather_Api.h"


// 0x00951854
s32 BsWeatherSakura::s_PetalCount = 0;
// 0x00951858
const char* BsWeatherSakura::s_ResourcePath = "Weather/cherryblossoms_model.bcres";
// 0x0095185C
const void* BsWeatherSakura::s_pTextureImage = NULL;
// 0x00951860
BsWeatherSakura* BsWeatherSakura::s_pInstance = NULL;
// 0x009994CC
ssys::ma::FileData BsWeatherSakura::s_ShaderFile;

namespace {
// 0x00951864
BsWeatherSakuraHioNode s_SakuraHioNode;
} // namespace

// the shader file and the node
// 0x0079B1D8 (static initializer)

namespace {
// the parameter of nngxGetCmdlistParameteri: the current address of the command buffer
const GLenum CMDLIST_CURRENT_ADDRESS_SAKURA = 0x208;
// the heap of the effect (the resource and the saved commands)
const u32 HEAP_SIZE_SAKURA = 0x1CA0;
// the vertex buffer: positions, texture coordinates and indices
const u32 VERTEX_BUFFER_SIZE_SAKURA = 344;
const u32 TEXCOORD_OFFSET_SAKURA = sizeof(BsWeatherSakura::s_Positions);
const u32 INDEX_OFFSET_SAKURA = TEXCOORD_OFFSET_SAKURA + sizeof(BsWeatherSakura::s_TexCoords);
// the indices of a quad
const u32 QUAD_INDEX_NUM = 6;
// the areas of ResourceLoader::Read
const u32 TEXTURE_AREA_SIZE_SAKURA = 0x20000;
const u32 VERTEX_AREA_SIZE_SAKURA = 0x20000;
const u32 INDEX_AREA_SIZE_SAKURA = 0x30000;
// the texture of the petals: four pictures side by side, 64x16
const u16 TEXTURE_WIDTH_SAKURA = 64;
const u16 TEXTURE_HEIGHT_SAKURA = 16;
const u8 TEXTURE_FORMAT_SAKURA = 13;
// the petals of the cherry petal days (April 7 to 9, April 10)
const s32 PETAL_COUNT_DAY = 60;
const s32 PETAL_COUNT_LAST_DAY = 120;
const s8 FIRST_PETAL_DAY = 7;
const s8 LAST_PETAL_DAY = 10;
const s8 PETAL_MONTH = 4;
// the size of a petal (the quads are 2x2)
const f32 PETAL_SCALE = 4.0f;
// the petals start this high above the ground, or at a random height below it
const f32 START_HEIGHT = 256.0f;
// and up to this much higher
const f32 START_HEIGHT_RANDOM = 16.0f;
// the area of the petals around the camera
const f32 AREA_SIZE_X = 320.0f;
const f32 AREA_HALF_X = 160.0f;
const f32 AREA_SIZE_Z = 500.0f;
const f32 AREA_OFFSET_Z = 300.0f;
const f32 AREA_LIMIT_FRONT_Z = 200.0f;
// (train station) the area along the platform
const f32 STATION_AREA_SIZE_Z = 660.0f;
const f32 STATION_AREA_OFFSET_Z = 380.0f;
const f32 STATION_AREA_LIMIT_FRONT_Z = 280.0f;
// the wind: the swing of the angle per frame (random in [-512, 512)), its strength and the drift to +x and down
const u16 SWING_SPEED_RANGE = 1024;
const u16 SWING_SPEED_HALF = 512;
const f32 WIND_STRENGTH = 0.03f;
const f32 WIND_DRIFT_X = 0.05f;
const f32 WIND_DRIFT_Y = -0.06f;
// the velocity keeps this much per frame
const f32 VELOCITY_DAMPING = 0.95f;
// the turn per frame of each axis: 6 to 18 degrees
const f32 ROTATION_SPEED_MIN_DEGREES = 6.0f;
const f32 ROTATION_SPEED_MAX_DEGREES = 18.0f;
// a petal is on the ground below these heights
const f32 GROUND_UNIT_OFFSET = 32.0f;
const f32 GROUND_SURFACE_OFFSET = 4.0f;
// (train station) the ground of the platform
const f32 STATION_GROUND_Y = 0.0f;

// the petals of the day (not while a weather is forced: the count stays)
inline void UpdatePetalCount()
{
    if (weather::IsWeatherForced()) {
        return;
    }
    BsWeatherSakura::s_PetalCount = 0;
    if (!weather::IsCherryPetalDay()) {
        return;
    }
    nn::fnd::DateTimeParameters today = *time::GetCurrentDate();
    time::Func308EF0(&today);
    if (static_cast<u8>(today.month) != PETAL_MONTH) {
        return;
    }
    if (today.day >= FIRST_PETAL_DAY && today.day < LAST_PETAL_DAY) {
        BsWeatherSakura::s_PetalCount = PETAL_COUNT_DAY;
    } else if (today.day == LAST_PETAL_DAY) {
        BsWeatherSakura::s_PetalCount = PETAL_COUNT_LAST_DAY;
    }
}

// the swing, the turn and the turn speed of a new petal
inline void SetupMotion(BsWeatherSakura::Petal* petal)
{
    petal->m_Velocity = VEC3_ZERO;
    petal->m_SwingAngle = GetRandom(0x10000);
    petal->m_SwingSpeed = GetRandom(SWING_SPEED_RANGE) - SWING_SPEED_HALF;
    u16 x = GetRandom(0x10000);
    u16 y = GetRandom(0x10000);
    petal->m_Rotation[2] = GetRandom(0x10000);
    petal->m_Rotation[0] = x;
    petal->m_Rotation[1] = y;
    s16 max = static_cast<s32>(ROTATION_SPEED_MAX_DEGREES * math::DEG_TO_ANGLE16);
    s16 min = static_cast<s32>(ROTATION_SPEED_MIN_DEGREES * math::DEG_TO_ANGLE16);
    u16 speedX = static_cast<s32>(GetRandomF(max - min) + min);
    u16 speedY = static_cast<s32>(GetRandomF(max - min) + min);
    petal->m_RotationSpeed[0] = speedX;
    petal->m_RotationSpeed[1] = speedY;
    petal->m_RotationSpeed[2] = static_cast<s32>(GetRandomF(max - min) + min);
    petal->m_Quad = GetRandom(BsWeatherSakura::QUAD_NUM);
}

// the turn and the drift on the wind
inline void MovePetal(BsWeatherSakura::Petal* petal)
{
    petal->m_Rotation[0] += petal->m_RotationSpeed[0];
    petal->m_Rotation[1] += petal->m_RotationSpeed[1];
    petal->m_Rotation[2] += petal->m_RotationSpeed[2];
    petal->m_SwingAngle += petal->m_SwingSpeed;
    f32 windX = nn::math::SinIdx(petal->m_SwingAngle) * WIND_STRENGTH;
    f32 windY = WIND_DRIFT_Y;
    windY += nn::math::CosIdx(static_cast<u16>(petal->m_SwingAngle * 2)) * WIND_STRENGTH;
    f32 windZ = nn::math::CosIdx(static_cast<u16>(petal->m_SwingAngle * 3)) * WIND_STRENGTH;
    petal->m_Velocity.x += windX + WIND_DRIFT_X;
    petal->m_Velocity.y += windY;
    petal->m_Velocity.z += windZ;
    petal->m_Velocity.x *= VELOCITY_DAMPING;
    petal->m_Velocity.y *= VELOCITY_DAMPING;
    petal->m_Velocity.z *= VELOCITY_DAMPING;
    petal->m_Position.x += petal->m_Velocity.x;
    petal->m_Position.y += petal->m_Velocity.y;
    petal->m_Position.z += petal->m_Velocity.z;
}
} // namespace

// 0x008580B4 (name is ours)
const nn::math::VEC3_ BsWeatherSakura::s_Positions[QUAD_NUM * 4] = {
    {1.0f, 1.0f, 0.0f}, {-1.0f, 1.0f, 0.0f}, {-1.0f, -1.0f, 0.0f}, {1.0f, -1.0f, 0.0f},
    {1.0f, 1.0f, 0.0f}, {-1.0f, 1.0f, 0.0f}, {-1.0f, -1.0f, 0.0f}, {1.0f, -1.0f, 0.0f},
    {1.0f, 1.0f, 0.0f}, {-1.0f, 1.0f, 0.0f}, {-1.0f, -1.0f, 0.0f}, {1.0f, -1.0f, 0.0f},
    {1.0f, 1.0f, 0.0f}, {-1.0f, 1.0f, 0.0f}, {-1.0f, -1.0f, 0.0f}, {1.0f, -1.0f, 0.0f},
};
// 0x00858174 (name is ours)
const nn::math::VEC2 BsWeatherSakura::s_TexCoords[QUAD_NUM * 4] = {
    nn::math::VEC2(0.25f, 1.0f), nn::math::VEC2(0.0f, 1.0f),  nn::math::VEC2(0.0f, 0.0f),  nn::math::VEC2(0.25f, 0.0f),
    nn::math::VEC2(0.5f, 1.0f),  nn::math::VEC2(0.25f, 1.0f), nn::math::VEC2(0.25f, 0.0f), nn::math::VEC2(0.5f, 0.0f),
    nn::math::VEC2(0.75f, 1.0f), nn::math::VEC2(0.5f, 1.0f),  nn::math::VEC2(0.5f, 0.0f),  nn::math::VEC2(0.75f, 0.0f),
    nn::math::VEC2(1.0f, 1.0f),  nn::math::VEC2(0.75f, 1.0f), nn::math::VEC2(0.75f, 0.0f), nn::math::VEC2(1.0f, 0.0f),
};
// 0x008581F4 (name is ours)
const u8 BsWeatherSakura::s_Indices[QUAD_NUM * 6] = {
    0, 1, 2, 3, 0, 2, 4, 5, 6, 7, 4, 6, 8, 9, 10, 11, 8, 10, 12, 13, 14, 15, 12, 14,
};

// 0x00295F48 (name is ours)
void BsWeatherSakura::LoadShader()
{
    s_ShaderFile.Load("Shader/CherryShader.shbin", HeapInit::s_pWeatherHeap, 128);
}

// 0x00295F84
bool BsWeatherSakura::EndInitialize()
{
    nn::gr::CTR::Shader* shader = new (HeapInit::s_pWorkHeap, 4) nn::gr::CTR::Shader();
    if (shader == NULL) {
        return false;
    }
    shader->SetupBinary(s_ShaderFile.m_pData, 0, -1);
    shader->SearchBindSymbol(&m_World, "world");
    shader->SearchBindSymbol(&m_Color, "color");

    // the vertex buffer
    nn::gr::CTR::BindSymbolVSInput input;
    m_pVertexBuffer = static_cast<u8*>(m_Allocator.Alloc(VERTEX_BUFFER_SIZE_SAKURA, 128));
    memcpy(m_pVertexBuffer, s_Positions, sizeof(s_Positions));
    memcpy(m_pVertexBuffer + TEXCOORD_OFFSET_SAKURA, s_TexCoords, sizeof(s_TexCoords));
    memcpy(m_pVertexBuffer + INDEX_OFFSET_SAKURA, s_Indices, sizeof(s_Indices));
    nngxUpdateBuffer(m_pVertexBuffer, VERTEX_BUFFER_SIZE_SAKURA);
    shader->SearchBindSymbol(&input, "Position");
    m_Vertex.EnableAttrAsArray(input, nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_pVertexBuffer)),
                               PICA_DATA_VERTEX_ATTR_FLOAT_3);
    shader->SearchBindSymbol(&input, "TexCoord0");
    m_Vertex.EnableAttrAsArray(input,
                               nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_pVertexBuffer + TEXCOORD_OFFSET_SAKURA)),
                               PICA_DATA_VERTEX_ATTR_FLOAT_2);
    for (s32 i = 0; i < QUAD_NUM; i++) {
        m_Quads[i].m_PhysicalAddr =
            nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_pVertexBuffer + INDEX_OFFSET_SAKURA + i * QUAD_INDEX_NUM));
        m_Quads[i].m_DrawVertexCount = QUAD_INDEX_NUM;
        m_Quads[i].m_IsUnsignedByte = true;
    }

    // the texture of the resource
    m_ResourceLoader.Read(TEXTURE_AREA_SIZE_SAKURA, VERTEX_AREA_SIZE_SAKURA, INDEX_AREA_SIZE_SAKURA);
    m_ResourceLoader.InitializeCgfx(&m_Allocator, NULL, false);
    const void* texture = m_ResourceLoader.GetGraphicsFile().ptr()->textures.GetData(0);
    const nw::gfx::res::ResImageTextureData* imageTexture =
        nw::gfx::res::DynamicCastData<nw::gfx::res::ResImageTextureData>(texture, nw::gfx::res::ResTexture::TYPE_IMAGE);
    if (texture == NULL) {
        return false;
    }
    s_pTextureImage = imageTexture->image.To<nw::gfx::res::ResImageData>()->data.ToPtr();

    // drawn over the scene, without writing the depth
    m_RenderState.m_Culling.m_IsEnable = false;
    m_RenderState.m_WBuffer.m_WScale = 0.0f;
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

    m_Texture.m_Unit0.m_TextureType = 0;
    m_Texture.m_Unit0.m_PhysicalAddr = nngxGetPhysicalAddr(reinterpret_cast<uptr>(s_pTextureImage));
    m_Texture.m_Unit0.m_Width = TEXTURE_WIDTH_SAKURA;
    m_Texture.m_Unit0.m_Height = TEXTURE_HEIGHT_SAKURA;
    m_Texture.m_Unit0.m_Format = TEXTURE_FORMAT_SAKURA;

    // the color of the texture, its alpha times the vertex color
    nn::gr::CTR::Combiner::Stage& stage = m_Combiner.m_Stages[0];
    stage.m_Rgb.m_Combine = 0;
    stage.m_Rgb.m_Source[0] = 3;
    stage.m_Rgb.m_Operand[0] = 0;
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

    UpdatePetalCount();
    m_PetalCount = s_PetalCount;
    m_Alpha = 1.0f;
    RestartParticles();
    delete shader;
    return true;
}

// 0x00296624
oml::framework::Result BsWeatherSakura::UpdateInitialize()
{
    if (BsCamera::s_pInstance == NULL) {
        return oml::framework::RESULT_RETRY;
    }
    if (m_ResourceLoader.LoadAsync(sead::SafeStringBase<char>(s_ResourcePath), m_Allocator.m_pHeap, 128)) {
        return oml::framework::RESULT_SUCCESS;
    }
    return oml::framework::RESULT_RETRY;
}

// 0x00296688
bool BsWeatherSakura::StartInitialize()
{
    s_pInstance = this;
    m_IsTrainStation = stage::IsKind(stage::KIND_TRAIN_STATION_ENVIRONMENT, stage::GetCurrent());
    m_IsAutoCamp = stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent());
    m_UpdatePetal = m_IsAutoCamp ? &Petal::UpdateOnAutoCamp : &Petal::Update;
    return m_Allocator.CreateExpHeap(HEAP_SIZE_SAKURA, HeapInit::s_pWeatherHeap,
                                     sead::SafeStringBase<char>("BsWeatherSakura"), sead::Heap::HEAP_DIRECTION_FORWARD,
                                     false);
}

// 0x00296758
BsWeatherSakura* BsWeatherSakura::GetInstance()
{
    return s_pInstance;
}

// 0x00296768 (name is ours)
void BsWeatherSakura::DrawFunc(nw::gfx::MeshRenderer* renderer, void* userData)
{
    static_cast<BsWeatherSakura*>(userData)->DrawPetals(renderer);
}

// 0x00296778 (name is ours)
void BsWeatherSakura::DrawPetals(nw::gfx::MeshRenderer* /*renderer*/)
{
    nngxAddSubroutineCall(m_pCommands, m_CommandCount * sizeof(u32));
    u32* command;
    nngxGetCmdlistParameteri(CMDLIST_CURRENT_ADDRESS_SAKURA, reinterpret_cast<GLint*>(&command));
    u32* start = command;
    if (BsCamera::s_pInstance != NULL) {
        // the color (1, 1, 1, alpha): the uniform registers take w first
        *command++ = m_Color.m_Start | 0x80000000;
        *command++ = PICA_COMMAND_HEADER_SEQUENCE(REG_VSH_FLOATUNIFORM_INDEX, 0xF, 4);
        f32* values = reinterpret_cast<f32*>(command);
        values[0] = m_Alpha;
        values[1] = 1.0f;
        values[2] = 1.0f;
        values[3] = 1.0f;
        command += 4;
        Petal* petal = m_Petals;
        for (s32 i = 0; i < m_PetalCount; i++, petal++) {
            const math::Angle16 zero = {0};
            nn::math::MTX34 mtx;
            MakeWorldCurveMatrix(&mtx, &petal->m_Position, zero);
            ssys::ma::RotateX(&mtx, math::Angle16::Make(static_cast<u16>(petal->m_Rotation[0])));
            ssys::ma::RotateY(&mtx, math::Angle16::Make(static_cast<u16>(petal->m_Rotation[1])));
            ssys::ma::RotateZ(&mtx, math::Angle16::Make(static_cast<u16>(petal->m_Rotation[2])));
            sead::Matrix34CalcCtr<f32>::scaleBases(mtx, PETAL_SCALE, PETAL_SCALE, PETAL_SCALE);
            *command++ = m_World.m_Start | 0x80000000;
            *command++ = PICA_COMMAND_HEADER(REG_VSH_FLOATUNIFORM_INDEX);
            nn::gr::CTR::CopyMtx34WithHeader(reinterpret_cast<f32*>(command), &mtx,
                                             PICA_COMMAND_HEADER_BURST(REG_VSH_FLOATUNIFORM_DATA, 0xF, 11));
            command += 14;
            command = m_Vertex.MakeDrawCommand(command, m_Quads[petal->m_Quad]);
        }
    }
    command = nn::gr::CTR::Vertex::MakeDisableAttrCommand(command);
    nngxMoveCommandbufferPointer((reinterpret_cast<uptr>(command) - reinterpret_cast<uptr>(start)) & ~3);
    g3d::SetupRenderContext();
}

// 0x002969B0
bool BsWeatherSakura::EndFinalize()
{
    if (m_Allocator.m_pHeap != NULL) {
        m_Allocator.DestroyHeap();
    }
    s_pInstance = NULL;
    return true;
}

// 0x002969DC
oml::framework::Result BsWeatherSakura::UpdateFinalize()
{
    m_ResourceLoader.Unload();
    m_Func.Finalize();
    if (m_pVertexBuffer != NULL) {
        m_Allocator.Free(m_pVertexBuffer);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00296A14
bool BsWeatherSakura::StartFinalize()
{
    return true;
}

// 0x00296A1C
oml::framework::Result BsWeatherSakura::Draw()
{
    if (m_PetalCount > 0) {
        m_Func.AddToScene(0);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00296A48
oml::framework::Result BsWeatherSakura::Calc()
{
    if (m_PetalCount <= 0) {
        return oml::framework::RESULT_SUCCESS;
    }
    UpdatePetalCount();
    m_PetalCount = s_PetalCount;
    m_Alpha = 1.0f;
    // in the village the petals fade (with my player there)
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) &&
        PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false) != NULL) {
        m_Alpha = 1.0f - g_PlayerWork.unk_0x2AA08;
    }
    m_FrameCount++;
    UpdatePetals();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00296B74
void BsWeatherSakura::RestartParticles()
{
    if (m_IsAutoCamp) {
        for (s32 i = 0; i < PETAL_NUM; i++) {
            m_Petals[i].ResetOnAutoCamp(true);
        }
    } else {
        for (s32 i = 0; i < PETAL_NUM; i++) {
            m_Petals[i].Reset(true, stage::IsKind(stage::KIND_TRAIN_STATION_ENVIRONMENT, stage::GetCurrent()));
        }
    }
    UpdatePetals();
}

// 0x00296BF8 (name is ours)
void BsWeatherSakura::UpdatePetals()
{
    if (BsCamera::s_pInstance == NULL) {
        return;
    }
    Petal* petal = m_Petals;
    for (u32 i = 0; i < static_cast<u32>(m_PetalCount); i++, petal++) {
        (petal->*m_UpdatePetal)(m_IsTrainStation);
    }

    // a quarter of the petals per frame
    u32 first = (m_FrameCount & 3) * m_PetalCount / 4;
    u32 last = first + m_PetalCount / 4;
    petal = &m_Petals[first];
    if (m_IsTrainStation) {
        if (g_pTrain == NULL) {
            return;
        }
        nw::math::AABB box = g_TrainStationBox;
        const nn::math::VEC3_& position = g_pTrain->m_Position;
        box.m_Min.x += position.x;
        box.m_Min.y += position.y;
        box.m_Min.z += position.z;
        box.m_Max.x += position.x;
        box.m_Max.y += position.y;
        box.m_Max.z += position.z;
        for (u32 i = first; i < last; i++, petal++) {
            BsCamera* camera = BsCamera::s_pInstance;
            if (camera == NULL) {
                continue;
            }
            if (box.m_Min.x <= petal->m_Position.x && petal->m_Position.x <= box.m_Max.x &&
                petal->m_Position.y >= box.m_Min.y && petal->m_Position.y <= box.m_Max.y &&
                petal->m_Position.z >= box.m_Min.z && petal->m_Position.z <= box.m_Max.z) {
                petal->Reset(false, true);
            }
            const f32 cameraX = camera->m_pCamera->m_Target.x;
            if (petal->m_Position.x >= cameraX + AREA_HALF_X) {
                petal->m_Position.x -= AREA_SIZE_X;
            } else if (petal->m_Position.x < cameraX - AREA_HALF_X) {
                petal->m_Position.x += AREA_SIZE_X;
            }
            if (petal->m_Position.z >= STATION_AREA_LIMIT_FRONT_Z) {
                petal->m_Position.z -= STATION_AREA_SIZE_Z;
            } else if (petal->m_Position.z < -STATION_AREA_OFFSET_Z) {
                petal->m_Position.z += STATION_AREA_SIZE_Z;
            }
        }
        return;
    }
    for (u32 i = first; i < last; i++, petal++) {
        BsCamera* camera = BsCamera::s_pInstance;
        if (camera == NULL) {
            continue;
        }
        const f32 cameraX = camera->m_pCamera->m_Target.x;
        if (petal->m_Position.x >= cameraX + AREA_HALF_X) {
            petal->m_Position.x -= AREA_SIZE_X;
        } else if (petal->m_Position.x < cameraX - AREA_HALF_X) {
            petal->m_Position.x += AREA_SIZE_X;
        }
        const f32 cameraZ = camera->m_pCamera->m_Target.z;
        if (petal->m_Position.z >= cameraZ + AREA_LIMIT_FRONT_Z) {
            petal->m_Position.z -= AREA_SIZE_Z;
        } else if (petal->m_Position.z < cameraZ - AREA_OFFSET_Z) {
            petal->m_Position.z += AREA_SIZE_Z;
        }
    }
}

// 0x00296EF4 (name is ours)
void BsWeatherSakura::Petal::ResetOnAutoCamp(bool randomHeight)
{
    BsCamera* camera = BsCamera::s_pInstance;
    ssys::ma::Vec3 position;
    position.x = GetRandomF(AREA_SIZE_X) - AREA_HALF_X + camera->m_pCamera->m_Target.x;
    position.z = GetRandomF(AREA_SIZE_Z) - AREA_OFFSET_Z;
    position.z += camera->m_pCamera->m_Target.z;
    position.y = randomHeight ? GetRandomF(START_HEIGHT) : START_HEIGHT;
    position.y += FdInfo::Func6C880C(position, FIELD_NAME_CURRENT);
    position.y += GetRandomF(START_HEIGHT_RANDOM);
    m_Position = position;
    SetupMotion(this);
}

// 0x00297144 (name is ours)
void BsWeatherSakura::Petal::UpdateOnAutoCamp(bool /*isTrainStation*/)
{
    MovePetal(this);
    if (m_Position.y > START_HEIGHT) {
        return;
    }
    if (m_Position.y > FdInfo::Func6C880C(m_Position, FIELD_NAME_CURRENT) - GROUND_SURFACE_OFFSET) {
        return;
    }
    ResetOnAutoCamp(false);
}

// 0x002972E4 (name is ours)
void BsWeatherSakura::Petal::Reset(bool randomHeight, bool isTrainStation)
{
    BsCamera* camera = BsCamera::s_pInstance;
    ssys::ma::Vec3 position;
    if (isTrainStation) {
        position.x = GetRandomF(AREA_SIZE_X) - AREA_HALF_X + camera->m_pCamera->m_Target.x;
        position.z = GetRandomF(STATION_AREA_SIZE_Z) - STATION_AREA_OFFSET_Z;
    } else {
        position.x = GetRandomF(AREA_SIZE_X) - AREA_HALF_X + camera->m_pCamera->m_Target.x;
        position.z = GetRandomF(AREA_SIZE_Z) - AREA_OFFSET_Z;
        position.z += camera->m_pCamera->m_Target.z;
    }
    position.y = randomHeight ? GetRandomF(START_HEIGHT) : START_HEIGHT;
    if (!isTrainStation) {
        position.y += FdInfo::GetSurfaceHeight(position, FIELD_NAME_CURRENT);
    }
    position.y += GetRandomF(START_HEIGHT_RANDOM);
    m_Position = position;
    SetupMotion(this);
}

// 0x00297578 (name is ours)
void BsWeatherSakura::Petal::Update(bool isTrainStation)
{
    MovePetal(this);
    if (isTrainStation) {
        if (m_Position.y > STATION_GROUND_Y) {
            return;
        }
    } else {
        if (m_Position.y > START_HEIGHT) {
            return;
        }
        if (m_Position.y > FdInfo::GetUnitHeight(m_Position, FIELD_NAME_CURRENT) + GROUND_UNIT_OFFSET) {
            return;
        }
        if (FdInfo::GetSurfaceHeight(m_Position, FIELD_NAME_CURRENT) - GROUND_SURFACE_OFFSET < m_Position.y) {
            return;
        }
    }
    Reset(false, isTrainStation);
}

// 0x00297790
BsWeatherSakura::BsWeatherSakura()
    : m_PetalCount(0), m_FrameCount(0), m_pCommands(NULL), m_CommandCount(0), m_pVertexBuffer(NULL),
      m_IsAutoCamp(false), m_UpdatePetal(&Petal::Update)
{
}

// 0x002979BC
// 0x00297988 (deleting dtor)
BsWeatherSakura::~BsWeatherSakura()
{
    // (only the members are destroyed)
}

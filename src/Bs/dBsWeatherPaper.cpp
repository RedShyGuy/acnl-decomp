#include "Bs/dBsWeatherPaper.h"
#include "ssys/ma/dVec3.h"
#include "Ac/dAcRobjTrain.h"
#include "Bs/dBsWeatherExtern.h"
#include "Bs/dBsWeatherPaperHioNode.h"
#include "Bs/dBsCamera.h"
#include "event/event_Api.h"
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
#include "weather/weather_Api.h"


// 0x00951830
s32 BsWeatherPaper::s_PieceCount = 0;
// 0x00951834
const char* BsWeatherPaper::s_ResourcePath = "Weather/paper_model.bcres";
// 0x00951838
const void* BsWeatherPaper::s_pTextureImage = NULL;
// 0x0095183C
BsWeatherPaper* BsWeatherPaper::s_pInstance = NULL;
// 0x009994AC
ssys::ma::FileData BsWeatherPaper::s_ShaderFile;

namespace {
// 0x00951840
BsWeatherPaperHioNode s_PaperHioNode;
} // namespace

// the shader file and the node
// 0x00799DCC (static initializer)

namespace {
// the parameter of nngxGetCmdlistParameteri: the current address of the command buffer
const GLenum CMDLIST_CURRENT_ADDRESS_PAPER = 0x208;
// the heap of the effect (the resource and the saved commands)
const u32 HEAP_SIZE_PAPER = 0x19C0;
// the vertex buffer: positions, texture coordinates and indices
const u32 VERTEX_BUFFER_SIZE_PAPER = 344;
const u32 TEXCOORD_OFFSET_PAPER = sizeof(BsWeatherPaper::s_Positions);
const u32 INDEX_OFFSET_PAPER = TEXCOORD_OFFSET_PAPER + sizeof(BsWeatherPaper::s_TexCoords);
// the indices of a quad
const u32 QUAD_INDEX_NUM = 6;
// the areas of ResourceLoader::Read
const u32 TEXTURE_AREA_SIZE_PAPER = 0x20000;
const u32 VERTEX_AREA_SIZE_PAPER = 0x20000;
const u32 INDEX_AREA_SIZE_PAPER = 0x30000;
// the texture of the pieces: four pictures side by side, 32x8
const u16 TEXTURE_WIDTH_PAPER = 32;
const u16 TEXTURE_HEIGHT_PAPER = 8;
const u8 TEXTURE_FORMAT_PAPER = 13;
// the pieces during Festivale
const s32 PIECE_COUNT_FESTIVALE = 120;
// the size of a piece (the quads are 2x2)
const f32 PIECE_SCALE = 2.0f;
// the pieces start this high above the ground, or at a random height below it
const f32 START_HEIGHT = 256.0f;
// and up to this much higher
const f32 START_HEIGHT_RANDOM = 16.0f;
// the area of the pieces around the camera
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
// a piece is on the ground below these heights
const f32 GROUND_UNIT_OFFSET = 32.0f;
const f32 GROUND_SURFACE_OFFSET = 2.0f;
// (train station) the ground of the platform
const f32 STATION_GROUND_Y = 0.0f;

// the pieces of the day (not while a weather is forced: the count stays)
inline s32 UpdatePieceCount()
{
    if (weather::IsWeatherForced()) {
        return BsWeatherPaper::s_PieceCount;
    }
    return BsWeatherPaper::s_PieceCount = event::IsActive(event::EVENT_ID_FESTIVALE) ? PIECE_COUNT_FESTIVALE : 0;
}

// the swing, the turn and the turn speed of a new piece
inline void SetupPieceMotion(BsWeatherPaper::Piece* piece)
{
    piece->m_Velocity = VEC3_ZERO;
    piece->m_SwingAngle = GetRandom(0x10000);
    piece->m_SwingSpeed = GetRandom(SWING_SPEED_RANGE) - SWING_SPEED_HALF;
    u16 x = GetRandom(0x10000);
    u16 y = GetRandom(0x10000);
    piece->m_Rotation[2] = GetRandom(0x10000);
    piece->m_Rotation[0] = x;
    piece->m_Rotation[1] = y;
    s16 max = static_cast<s32>(ROTATION_SPEED_MAX_DEGREES * math::DEG_TO_ANGLE16);
    s16 min = static_cast<s32>(ROTATION_SPEED_MIN_DEGREES * math::DEG_TO_ANGLE16);
    u16 speedX = static_cast<s32>(GetRandomF(max - min) + min);
    u16 speedY = static_cast<s32>(GetRandomF(max - min) + min);
    piece->m_RotationSpeed[0] = speedX;
    piece->m_RotationSpeed[1] = speedY;
    piece->m_RotationSpeed[2] = static_cast<s32>(GetRandomF(max - min) + min);
    piece->m_Quad = GetRandom(BsWeatherPaper::QUAD_NUM);
}

// the turn and the drift on the wind
inline void MovePiece(BsWeatherPaper::Piece* piece)
{
    piece->m_Rotation[0] += piece->m_RotationSpeed[0];
    piece->m_Rotation[1] += piece->m_RotationSpeed[1];
    piece->m_Rotation[2] += piece->m_RotationSpeed[2];
    piece->m_SwingAngle += piece->m_SwingSpeed;
    f32 windX = nn::math::SinIdx(piece->m_SwingAngle) * WIND_STRENGTH;
    f32 windY = WIND_DRIFT_Y;
    windY += nn::math::CosIdx(static_cast<u16>(piece->m_SwingAngle * 2)) * WIND_STRENGTH;
    f32 windZ = nn::math::CosIdx(static_cast<u16>(piece->m_SwingAngle * 3)) * WIND_STRENGTH;
    piece->m_Velocity.x += windX + WIND_DRIFT_X;
    piece->m_Velocity.y += windY;
    piece->m_Velocity.z += windZ;
    piece->m_Velocity.x *= VELOCITY_DAMPING;
    piece->m_Velocity.y *= VELOCITY_DAMPING;
    piece->m_Velocity.z *= VELOCITY_DAMPING;
    piece->m_Position.x += piece->m_Velocity.x;
    piece->m_Position.y += piece->m_Velocity.y;
    piece->m_Position.z += piece->m_Velocity.z;
}
} // namespace

// 0x00857D94 (name is ours)
const nn::math::VEC3_ BsWeatherPaper::s_Positions[QUAD_NUM * 4] = {
    {1.0f, 1.0f, 0.0f}, {-1.0f, 1.0f, 0.0f}, {-1.0f, -1.0f, 0.0f}, {1.0f, -1.0f, 0.0f},
    {1.0f, 1.0f, 0.0f}, {-1.0f, 1.0f, 0.0f}, {-1.0f, -1.0f, 0.0f}, {1.0f, -1.0f, 0.0f},
    {1.0f, 1.0f, 0.0f}, {-1.0f, 1.0f, 0.0f}, {-1.0f, -1.0f, 0.0f}, {1.0f, -1.0f, 0.0f},
    {1.0f, 1.0f, 0.0f}, {-1.0f, 1.0f, 0.0f}, {-1.0f, -1.0f, 0.0f}, {1.0f, -1.0f, 0.0f},
};
// 0x00857E54 (name is ours)
const nn::math::VEC2 BsWeatherPaper::s_TexCoords[QUAD_NUM * 4] = {
    nn::math::VEC2(0.25f, 1.0f), nn::math::VEC2(0.0f, 1.0f),  nn::math::VEC2(0.0f, 0.0f),  nn::math::VEC2(0.25f, 0.0f),
    nn::math::VEC2(0.5f, 1.0f),  nn::math::VEC2(0.25f, 1.0f), nn::math::VEC2(0.25f, 0.0f), nn::math::VEC2(0.5f, 0.0f),
    nn::math::VEC2(0.75f, 1.0f), nn::math::VEC2(0.5f, 1.0f),  nn::math::VEC2(0.5f, 0.0f),  nn::math::VEC2(0.75f, 0.0f),
    nn::math::VEC2(1.0f, 1.0f),  nn::math::VEC2(0.75f, 1.0f), nn::math::VEC2(0.75f, 0.0f), nn::math::VEC2(1.0f, 0.0f),
};
// 0x00857ED4 (name is ours)
const u8 BsWeatherPaper::s_Indices[QUAD_NUM * 6] = {
    0, 1, 2, 3, 0, 2, 4, 5, 6, 7, 4, 6, 8, 9, 10, 11, 8, 10, 12, 13, 14, 15, 12, 14,
};

// 0x00266310 (name is ours)
void BsWeatherPaper::LoadShader()
{
    s_ShaderFile.Load("Shader/PaperShader.shbin", HeapInit::s_pWeatherHeap, 128);
}

// 0x0026634C
bool BsWeatherPaper::EndInitialize()
{
    nn::gr::CTR::Shader* shader = new (HeapInit::s_pWorkHeap, 4) nn::gr::CTR::Shader();
    if (shader == NULL) {
        return false;
    }
    shader->SetupBinary(s_ShaderFile.m_pData, 0, -1);
    shader->SearchBindSymbol(&m_World, "world");

    // the vertex buffer
    nn::gr::CTR::BindSymbolVSInput input;
    m_pVertexBuffer = static_cast<u8*>(m_Allocator.Alloc(VERTEX_BUFFER_SIZE_PAPER, 128));
    memcpy(m_pVertexBuffer, s_Positions, sizeof(s_Positions));
    memcpy(m_pVertexBuffer + TEXCOORD_OFFSET_PAPER, s_TexCoords, sizeof(s_TexCoords));
    memcpy(m_pVertexBuffer + INDEX_OFFSET_PAPER, s_Indices, sizeof(s_Indices));
    nngxUpdateBuffer(m_pVertexBuffer, VERTEX_BUFFER_SIZE_PAPER);
    shader->SearchBindSymbol(&input, "Position");
    m_Vertex.EnableAttrAsArray(input, nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_pVertexBuffer)),
                               PICA_DATA_VERTEX_ATTR_FLOAT_3);
    shader->SearchBindSymbol(&input, "TexCoord0");
    m_Vertex.EnableAttrAsArray(input,
                               nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_pVertexBuffer + TEXCOORD_OFFSET_PAPER)),
                               PICA_DATA_VERTEX_ATTR_FLOAT_2);
    for (s32 i = 0; i < QUAD_NUM; i++) {
        m_Quads[i].m_PhysicalAddr =
            nngxGetPhysicalAddr(reinterpret_cast<uptr>(m_pVertexBuffer + INDEX_OFFSET_PAPER + i * QUAD_INDEX_NUM));
        m_Quads[i].m_DrawVertexCount = QUAD_INDEX_NUM;
        m_Quads[i].m_IsUnsignedByte = true;
    }

    // the texture of the resource
    m_ResourceLoader.Read(TEXTURE_AREA_SIZE_PAPER, VERTEX_AREA_SIZE_PAPER, INDEX_AREA_SIZE_PAPER);
    m_ResourceLoader.InitializeCgfx(&m_Allocator, NULL, false);
    const void* texture = m_ResourceLoader.GetGraphicsFile().ptr()->textures.GetData(0);
    const nw::gfx::res::ResImageTextureData* imageTexture =
        nw::gfx::res::DynamicCastData<nw::gfx::res::ResImageTextureData>(texture, nw::gfx::res::ResTexture::TYPE_IMAGE);
    if (texture == NULL) {
        // (unlike the other weather effects the shader is freed here)
        delete shader;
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
    m_Texture.m_Unit0.m_Width = TEXTURE_WIDTH_PAPER;
    m_Texture.m_Unit0.m_Height = TEXTURE_HEIGHT_PAPER;
    m_Texture.m_Unit0.m_Format = TEXTURE_FORMAT_PAPER;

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

    m_PieceCount = UpdatePieceCount();
    RestartParticles();
    delete shader;
    return true;
}

// 0x00266944
oml::framework::Result BsWeatherPaper::UpdateInitialize()
{
    if (BsCamera::s_pInstance == NULL) {
        return oml::framework::RESULT_RETRY;
    }
    if (m_ResourceLoader.LoadAsync(sead::SafeStringBase<char>(s_ResourcePath), m_Allocator.m_pHeap, 128)) {
        return oml::framework::RESULT_SUCCESS;
    }
    return oml::framework::RESULT_RETRY;
}

// 0x002669A8
bool BsWeatherPaper::StartInitialize()
{
    s_pInstance = this;
    m_IsTrainStation = stage::IsKind(stage::KIND_TRAIN_STATION_ENVIRONMENT, stage::GetCurrent());
    return m_Allocator.CreateExpHeap(HEAP_SIZE_PAPER, HeapInit::s_pWeatherHeap,
                                     sead::SafeStringBase<char>("BsWeatherPaper"), sead::Heap::HEAP_DIRECTION_FORWARD,
                                     false);
}

// 0x00266A38
BsWeatherPaper* BsWeatherPaper::GetInstance()
{
    return s_pInstance;
}

// 0x00266A48 (name is ours)
void BsWeatherPaper::DrawFunc(nw::gfx::MeshRenderer* renderer, void* userData)
{
    static_cast<BsWeatherPaper*>(userData)->DrawPieces(renderer);
}

// 0x00266A58 (name is ours)
void BsWeatherPaper::DrawPieces(nw::gfx::MeshRenderer* /*renderer*/)
{
    nngxAddSubroutineCall(m_pCommands, m_CommandCount * sizeof(u32));
    u32* command;
    nngxGetCmdlistParameteri(CMDLIST_CURRENT_ADDRESS_PAPER, reinterpret_cast<GLint*>(&command));
    u32* start = command;
    if (BsCamera::s_pInstance != NULL) {
        Piece* piece = m_Pieces;
        for (s32 i = 0; i < m_PieceCount; i++, piece++) {
            const math::Angle16 zero = {0};
            nn::math::MTX34 mtx;
            MakeWorldCurveMatrix(&mtx, &piece->m_Position, zero);
            ssys::ma::RotateX(&mtx, math::Angle16::Make(static_cast<u16>(piece->m_Rotation[0])));
            ssys::ma::RotateY(&mtx, math::Angle16::Make(static_cast<u16>(piece->m_Rotation[1])));
            ssys::ma::RotateZ(&mtx, math::Angle16::Make(static_cast<u16>(piece->m_Rotation[2])));
            sead::Matrix34CalcCtr<f32>::scaleBases(mtx, PIECE_SCALE, PIECE_SCALE, PIECE_SCALE);
            *command++ = m_World.m_Start | 0x80000000;
            *command++ = PICA_COMMAND_HEADER(REG_VSH_FLOATUNIFORM_INDEX);
            nn::gr::CTR::CopyMtx34WithHeader(reinterpret_cast<f32*>(command), &mtx,
                                             PICA_COMMAND_HEADER_BURST(REG_VSH_FLOATUNIFORM_DATA, 0xF, 11));
            command += 14;
            command = m_Vertex.MakeDrawCommand(command, m_Quads[piece->m_Quad]);
        }
    }
    command = nn::gr::CTR::Vertex::MakeDisableAttrCommand(command);
    nngxMoveCommandbufferPointer((reinterpret_cast<uptr>(command) - reinterpret_cast<uptr>(start)) & ~3);
    g3d::SetupRenderContext();
}

// 0x00266C48
bool BsWeatherPaper::EndFinalize()
{
    if (m_Allocator.m_pHeap != NULL) {
        m_Allocator.DestroyHeap();
    }
    s_pInstance = NULL;
    return true;
}

// 0x00266C74
oml::framework::Result BsWeatherPaper::UpdateFinalize()
{
    m_ResourceLoader.Unload();
    m_Func.Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00266C94
bool BsWeatherPaper::StartFinalize()
{
    return true;
}

// 0x00266C9C
oml::framework::Result BsWeatherPaper::Draw()
{
    if (m_PieceCount > 0) {
        m_Func.AddToScene(0);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00266CC8
oml::framework::Result BsWeatherPaper::Calc()
{
    if (m_PieceCount <= 0) {
        return oml::framework::RESULT_SUCCESS;
    }
    m_PieceCount = UpdatePieceCount();
    m_FrameCount++;
    UpdatePieces();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002671F0
void BsWeatherPaper::RestartParticles()
{
    for (s32 i = 0; i < PIECE_NUM; i++) {
        m_Pieces[i].Reset(true, stage::IsKind(stage::KIND_TRAIN_STATION_ENVIRONMENT, stage::GetCurrent()));
    }
    UpdatePieces();
}

// 0x00267240 (name is ours)
void BsWeatherPaper::UpdatePieces()
{
    if (BsCamera::s_pInstance == NULL) {
        return;
    }
    Piece* piece = m_Pieces;
    for (u32 i = 0; i < static_cast<u32>(m_PieceCount); i++, piece++) {
        piece->Update(m_IsTrainStation);
    }

    // a quarter of the pieces per frame
    u32 first = (m_FrameCount & 3) * m_PieceCount / 4;
    u32 last = first + m_PieceCount / 4;
    piece = &m_Pieces[first];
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
        for (u32 i = first; i < last; i++, piece++) {
            BsCamera* camera = BsCamera::s_pInstance;
            if (camera == NULL) {
                continue;
            }
            if (box.m_Min.x <= piece->m_Position.x && piece->m_Position.x <= box.m_Max.x &&
                piece->m_Position.y >= box.m_Min.y && piece->m_Position.y <= box.m_Max.y &&
                piece->m_Position.z >= box.m_Min.z && piece->m_Position.z <= box.m_Max.z) {
                piece->Reset(false, true);
            }
            const f32 cameraX = camera->m_pCamera->m_Target.x;
            if (piece->m_Position.x >= cameraX + AREA_HALF_X) {
                piece->m_Position.x -= AREA_SIZE_X;
            } else if (piece->m_Position.x < cameraX - AREA_HALF_X) {
                piece->m_Position.x += AREA_SIZE_X;
            }
            if (piece->m_Position.z >= STATION_AREA_LIMIT_FRONT_Z) {
                piece->m_Position.z -= STATION_AREA_SIZE_Z;
            } else if (piece->m_Position.z < -STATION_AREA_OFFSET_Z) {
                piece->m_Position.z += STATION_AREA_SIZE_Z;
            }
        }
        return;
    }
    for (u32 i = first; i < last; i++, piece++) {
        BsCamera* camera = BsCamera::s_pInstance;
        if (camera == NULL) {
            continue;
        }
        const f32 cameraX = camera->m_pCamera->m_Target.x;
        if (piece->m_Position.x >= cameraX + AREA_HALF_X) {
            piece->m_Position.x -= AREA_SIZE_X;
        } else if (piece->m_Position.x < cameraX - AREA_HALF_X) {
            piece->m_Position.x += AREA_SIZE_X;
        }
        const f32 cameraZ = camera->m_pCamera->m_Target.z;
        if (piece->m_Position.z >= cameraZ + AREA_LIMIT_FRONT_Z) {
            piece->m_Position.z -= AREA_SIZE_Z;
        } else if (piece->m_Position.z < cameraZ - AREA_OFFSET_Z) {
            piece->m_Position.z += AREA_SIZE_Z;
        }
    }
}

// 0x00266D40 (name is ours)
void BsWeatherPaper::Piece::Reset(bool randomHeight, bool isTrainStation)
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
    SetupPieceMotion(this);
}

// 0x00266FD4 (name is ours)
void BsWeatherPaper::Piece::Update(bool isTrainStation)
{
    MovePiece(this);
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

// 0x00267510
BsWeatherPaper::BsWeatherPaper()
    : m_PieceCount(0), m_FrameCount(0), m_pCommands(NULL), m_CommandCount(0), m_pVertexBuffer(NULL)
{
}

// 0x00267714
// 0x002676E0 (deleting dtor)
BsWeatherPaper::~BsWeatherPaper()
{
    // (only the members are destroyed)
}

#pragma once

#include "decomp.h"
#include "field/dFieldTypes.h"
#include "g3d/dFunc.h"
#include "g3d/dResourceLoader.h"
#include "nn/gr/CTR/gr_BindSymbol.h"
#include "nn/gr/CTR/gr_BindSymbolVSFloat.h"
#include "nn/gr/CTR/gr_Combiner.h"
#include "nn/gr/CTR/gr_Fog.h"
#include "nn/gr/CTR/gr_FragmentLight.h"
#include "nn/gr/CTR/gr_RenderState.h"
#include "nn/gr/CTR/gr_Texture.h"
#include "nn/gr/CTR/gr_Vertex.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Vector3.h"
#include "nn/math/math_Vector2.h"
#include "Other/dBase.h"
#include "ssys/ma/dFileData.h"
#include "ssys/ma/dHeapAllocator.h"
#include "Utl/dUtlBase.h"

namespace nw {
namespace gfx {
class MeshRenderer;
} // namespace gfx
} // namespace nw

// The rain: up to 200 drops around the camera, drawn as quads with the rain shader (Shader/RainShader.shbin) from saved
// commands. A drop falls from 200 above its point on the ground in ten frames, then splashes in three images (the
// counter runs to 15); the number of drops follows the weather (32 rain, 128 heavy rain) and fades in during the first 30
// seconds of an hour. Member and function names are ours.
// RTTI 13BsWeatherRain @ 0x008CB988
// vtable 0x008EF14C (vptr 0x008EF154), offset_to_top 0, 22 entries
class BsWeatherRain : public ::UtlBase<Base>
{
public:
    static const s32 DROP_NUM = 200;
    static const s32 FALL_FRAME_NUM = 10; // the counter values of the fall; then the splash
    // the drops of the weathers
    static const s32 DROP_COUNT_RAIN = 32;
    static const s32 DROP_COUNT_HEAVY_RAIN = 128;
    // the index streams of the quad (6 indices each)
    enum Quad
    {
        QUAD_DROP = 0,
        QUAD_DROP_HEAVY_RAIN = 1,
        QUAD_SPLASH_0 = 2, // the splash: counter 10..11, 12..13, 14..15
        QUAD_SPLASH_1 = 3,
        QUAD_SPLASH_2 = 4,
        QUAD_NUM = 5,
    };
    // the height of the ground at a position (FdInfo)
    typedef f32 (*GetHeightFunc)(const nn::math::VEC3& position, FieldName field);

    BsWeatherRain(); // 0x0022A5A8
    virtual ~BsWeatherRain(); // 0x0022A7DC slot 0x00
    // 0x0022A7A8 (deleting dtor)
    oml::framework::Result Calc() override; // 0x0022A420 slot 0x24
    oml::framework::Result Draw() override; // 0x0022A3F4 slot 0x30
    bool StartInitialize() override; // 0x00229C18 slot 0x40
    oml::framework::Result UpdateInitialize() override; // 0x00229BB4 slot 0x44
    bool EndInitialize() override; // 0x00229568 slot 0x48
    bool StartFinalize() override; // 0x0022A29C slot 0x4C
    oml::framework::Result UpdateFinalize() override; // 0x0022A264 slot 0x50
    bool EndFinalize() override; // 0x00229FA8 slot 0x54

    // loads the shader into s_ShaderFile (at the start of the game)
    static void LoadShader(); // 0x00229530
    // the number of drops: of the running effect, else after the current weather
    static s32 GetDropCount(); // 0x0022A20C

private:
    // the drops of the weather now (blended on the island demo and in the first 30 seconds of an hour)
    s32 CalcDropCount() const; // 0x0022A2A4
    // the node function of the draw passes (userData: the effect)
    static void DrawFunc(nw::gfx::MeshRenderer* renderer, void* userData); // 0x00229CAC
    void DrawDrops(nw::gfx::MeshRenderer* renderer); // 0x00229CBC
    // a new drop at a random point around the camera
    void ResetDrop(s32 index, bool isTrainStation); // 0x00229FD4
    // the view, the counters of the drops and the drops in use (the first count)
    void UpdateDrops(s32 count, bool isTrainStation); // 0x0022A49C

public:
    static const char* s_ResourcePath;
    static BsWeatherRain* s_pInstance;
    static const void* s_pTextureImage; // the pixels of the texture of the resource
    // the quads of the drops and the splash images (four vertices each; all but the first two in one strip of the texture)
    static const nn::math::VEC3_ s_Positions[20];
    static const nn::math::VEC2 s_TexCoords[20];
    static const u8 s_Indices[QUAD_NUM * 6];
    static ssys::ma::FileData s_ShaderFile;

    g3d::ResourceLoader m_ResourceLoader;             // 0x0014 Weather/ame_model.bcres
    g3d::Func m_Func;                                 // 0x011C
    ssys::ma::HeapAllocator m_Allocator;              // 0x0124
    u32* m_pCommands;                                 // 0x012C the saved commands of the setup
    s32 m_CommandCount;                               // 0x0130 words
    nn::math::VEC3 m_Starts[DROP_NUM];                // 0x0134 200 above the end
    nn::math::VEC3 m_Ends[DROP_NUM];                  // 0x0A94 the point on the ground
    nn::math::MTX34 m_SplashMtxs[DROP_NUM];           // 0x13F4 at the end, on the curve of the world
    nn::math::MTX34 m_ViewMtx;                        // 0x3974 at the camera, on the curve of the world (unused)
    u8 m_IsActive[DROP_NUM];                          // 0x39A4
    u8 m_Counters[DROP_NUM];                          // 0x3A6C 0..15: the frame of the fall and the splash
    s32 m_ActiveCount;                                // 0x3B34
    u32 m_FrameCount;                                 // 0x3B38
    u8 m_Unknown3B3C;                                 // 0x3B3C
    nn::gr::CTR::BindSymbolVSFloat m_World;           // 0x3B40 the matrix of a drop
    u8* m_pVertexBuffer;                              // 0x3B48 positions, texture coordinates and indices
    nn::gr::CTR::Vertex m_Vertex;                     // 0x3B4C
    nn::gr::CTR::Vertex::IndexStream m_Quads[QUAD_NUM]; // 0x42DC
    nn::gr::CTR::RenderState m_RenderState;           // 0x4318
    nn::gr::CTR::Texture m_Texture;                   // 0x4398
    nn::gr::CTR::Combiner m_Combiner;                 // 0x4440
    nn::gr::CTR::FragmentLight m_FragmentLight;       // 0x44D4
    nn::gr::CTR::Fog m_Fog;                           // 0x4684
    bool m_IsTrainStation;                            // 0x489C the drops end on the top of g_TrainStationBox
    s32 m_TargetCount;                                // 0x48A0 after the weather (CalcDropCount every 4 frames)
    GetHeightFunc m_GetHeight;                        // 0x48A4
};
ASSERT_OFFSET(BsWeatherRain, m_ResourceLoader, 0x14);
ASSERT_OFFSET(BsWeatherRain, m_Starts, 0x134);
ASSERT_OFFSET(BsWeatherRain, m_ViewMtx, 0x3974);
ASSERT_OFFSET(BsWeatherRain, m_World, 0x3B40);
ASSERT_OFFSET(BsWeatherRain, m_Vertex, 0x3B4C);
ASSERT_OFFSET(BsWeatherRain, m_RenderState, 0x4318);
ASSERT_OFFSET(BsWeatherRain, m_Fog, 0x4684);
ASSERT_OFFSET(BsWeatherRain, m_GetHeight, 0x48A4);
ASSERT_SIZE(BsWeatherRain, 0x48A8);

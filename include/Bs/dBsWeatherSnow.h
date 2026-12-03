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
#include "nn/math/math_Vector2.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "ssys/ma/dFileData.h"
#include "ssys/ma/dHeapAllocator.h"
#include "Utl/dUtlBase.h"

namespace nw {
namespace gfx {
class MeshRenderer;
} // namespace gfx
} // namespace nw

// The snow: up to 400 flakes around the camera, drawn as one quad each with the snow shader (Shader/SnowShader.shbin)
// from saved commands: the setup once as a subroutine, then per flake its position and size ("trans") and the draw
// command. A flake falls one unit per frame, swinging on a circle of radius 10 around its center; on the ground it melts
// for 16 frames (shrinking) and starts again at the top. The number of flakes follows the weather (100 snow, 400 heavy
// snow) and fades in during the first 30 seconds of an hour. Member and function names are ours.
// RTTI 13BsWeatherSnow @ 0x008CB994
// vtable 0x008EF1AC (vptr 0x008EF1B4), offset_to_top 0, 22 entries
class BsWeatherSnow : public ::UtlBase<Base>
{
public:
    static const s32 FLAKE_NUM = 400;
    // the flakes of the weathers
    static const s32 FLAKE_COUNT_SNOW = 100;
    static const s32 FLAKE_COUNT_HEAVY_SNOW = 400;
    // the frames a flake melts on the ground
    static const u8 MELT_FRAME_NUM = 16;
    // the height of the ground at a position (FdInfo)
    typedef f32 (*GetHeightFunc)(const nn::math::VEC3& position, FieldName field);

    // a flake
    struct Flake
    {
        DECOMP_EMIT_COPY Flake() {} // 0x0022B79C

        nn::math::VEC3 m_Position; // 0x00
        f32 m_CenterX;             // 0x0C the center of the swing
        f32 m_GroundY;             // 0x10 the flake lands below it
        f32 m_CenterZ;             // 0x14
        u16 m_SwingAngle;          // 0x18
        u8 m_IsActive;             // 0x1A
        u8 m_IsMelting;            // 0x1B
        u8 m_MeltFrame;            // 0x1C counts down from MELT_FRAME_NUM; the size of the flake
    };

    BsWeatherSnow(); // 0x0022BB5C
    virtual ~BsWeatherSnow(); // 0x0022BD5C slot 0x00
    // 0x0022BD28 (deleting dtor)
    oml::framework::Result Calc() override; // 0x0022B6B0 slot 0x24
    oml::framework::Result Draw() override; // 0x0022B684 slot 0x30
    bool StartInitialize() override; // 0x0022AF5C slot 0x40
    oml::framework::Result UpdateInitialize() override; // 0x0022AEF8 slot 0x44
    bool EndInitialize() override; // 0x0022A844 slot 0x48
    bool StartFinalize() override; // 0x0022B52C slot 0x4C
    oml::framework::Result UpdateFinalize() override; // 0x0022B4F4 slot 0x50
    bool EndFinalize() override; // 0x0022B2D8 slot 0x54

    // loads the shader into s_ShaderFile (at the start of the game)
    static void LoadShader(); // 0x0022A80C
    // the instance (NULL without one)
    static BsWeatherSnow* GetInstance(); // 0x0022AFF0
    // all flakes start again at random heights (weather::RestartWeatherEffects)
    void RestartParticles(); // 0x0022B714

private:
    // the flakes of the weather now (blended on the island demo and in the first 30 seconds of an hour)
    s32 CalcFlakeCount() const; // 0x0022B534
    // the node function of the draw passes (userData: the effect)
    static void DrawFunc(nw::gfx::MeshRenderer* renderer, void* userData); // 0x0022B000
    void DrawFlakes(nw::gfx::MeshRenderer* renderer); // 0x0022B010
    // a flake starts again above a random point around the camera
    void ResetFlake(Flake* flake, bool isTrainStation); // 0x0022B304
    // the fall, the melting and the flakes in use (the first count); then a part of the flakes that left the area
    void UpdateFlakes(s32 count, bool isTrainStation); // 0x0022B7A0

public:
    static const char* s_ResourcePath;
    static const void* s_pTextureImage; // the pixels of the texture of the resource
    static BsWeatherSnow* s_pInstance;
    static ssys::ma::FileData s_ShaderFile;
    // the quad of a flake
    static const nn::math::VEC3_ s_Positions[4];
    static const nn::math::VEC2 s_TexCoords[4];
    static const u8 s_Indices[6];

    g3d::ResourceLoader m_ResourceLoader;          // 0x0014 Weather/snow_model.bcres
    g3d::Func m_Func;                              // 0x011C
    ssys::ma::HeapAllocator m_Allocator;           // 0x0124
    Flake m_Flakes[FLAKE_NUM];                     // 0x012C
    s32 m_ActiveCount;                             // 0x332C
    u32 m_FrameCount;                              // 0x3330
    s32 m_DrawCommandCount;                        // 0x3334 words
    u32 m_DrawCommand[32];                         // 0x3338 the draw command of the quad
    u32* m_pCommands;                              // 0x33B8 the saved commands of the setup
    s32 m_CommandCount;                            // 0x33BC words
    nn::gr::CTR::BindSymbolVSFloat m_World;        // 0x33C0 "world": the rotation of the view (the flakes face the camera)
    nn::gr::CTR::BindSymbolVSFloat m_Trans;        // 0x33C8 "trans": the position and the size of a flake
    u8* m_pVertexBuffer;                           // 0x33D0 positions, texture coordinates and indices
    nn::gr::CTR::Vertex m_Vertex;                  // 0x33D4
    nn::gr::CTR::Vertex::IndexStream m_Quad;       // 0x3B64
    nn::gr::CTR::RenderState m_RenderState;        // 0x3B70
    nn::gr::CTR::Texture m_Texture;                // 0x3BF0
    nn::gr::CTR::Combiner m_Combiner;              // 0x3C98
    nn::gr::CTR::FragmentLight m_FragmentLight;    // 0x3D2C
    nn::gr::CTR::Fog m_Fog;                        // 0x3EDC
    bool m_IsTrainStation;                         // 0x40F4 the flakes in g_TrainStationBox start again
    s32 m_TargetCount;                             // 0x40F8 after the weather (CalcFlakeCount every 4 frames)
    GetHeightFunc m_GetHeight;                     // 0x40FC
};
ASSERT_SIZE(BsWeatherSnow::Flake, 0x20);
ASSERT_OFFSET(BsWeatherSnow, m_Flakes, 0x12C);
ASSERT_OFFSET(BsWeatherSnow, m_DrawCommand, 0x3338);
ASSERT_OFFSET(BsWeatherSnow, m_World, 0x33C0);
ASSERT_OFFSET(BsWeatherSnow, m_Vertex, 0x33D4);
ASSERT_OFFSET(BsWeatherSnow, m_RenderState, 0x3B70);
ASSERT_OFFSET(BsWeatherSnow, m_Fog, 0x3EDC);
ASSERT_OFFSET(BsWeatherSnow, m_GetHeight, 0x40FC);
ASSERT_SIZE(BsWeatherSnow, 0x4100);

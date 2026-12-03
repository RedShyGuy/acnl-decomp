#pragma once

#include "decomp.h"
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

// The cherry petals (weather::IsCherryPetalDay: April 7 to 9 60 petals, April 10 120; the count stays while a weather is
// forced): up to 400 petals around the camera, drawn as one of four quads (the four pictures of the texture of
// Weather/cherryblossoms_model.bcres) with the shader Shader/CherryShader.shbin from saved commands. A petal drifts on
// a wind that swings with its own angle, turns about all three axes and starts again above the camera when it reached
// the ground. In the village the petals fade with a value of another object. Member and function names are ours.
// RTTI 15BsWeatherSakura @ 0x008CC000
// vtable 0x008F17F0 (vptr 0x008F17F8), offset_to_top 0, 22 entries
class BsWeatherSakura : public ::UtlBase<Base>
{
public:
    static const s32 PETAL_NUM = 400;
    // the quads of the petals (the pictures of the texture)
    static const s32 QUAD_NUM = 4;

    // a petal
    struct Petal
    {
        DECOMP_EMIT_COPY Petal() // 0x00297768
            : m_SwingAngle(0), m_SwingSpeed(0)
        {
            m_Rotation[0] = 0;
            m_Rotation[1] = 0;
            m_Rotation[2] = 0;
            m_RotationSpeed[0] = 0;
            m_RotationSpeed[1] = 0;
            m_RotationSpeed[2] = 0;
        }

        // the drift on the wind; on the ground the petal starts again
        void Update(bool isTrainStation); // 0x00297578
        // the same on the auto camp (the ground of the camp)
        void UpdateOnAutoCamp(bool isTrainStation); // 0x00297144
        // the petal starts again above a random point around the camera (randomHeight: anywhere below the top)
        void Reset(bool randomHeight, bool isTrainStation); // 0x002972E4
        void ResetOnAutoCamp(bool randomHeight); // 0x00296EF4

        nn::math::VEC3 m_Position; // 0x00
        nn::math::VEC3 m_Velocity; // 0x0C
        u8 m_Unknown18[0xC];       // 0x18 (not used)
        u16 m_SwingAngle;          // 0x24 the angle of the wind
        u16 m_SwingSpeed;          // 0x26
        u16 m_Rotation[3];         // 0x28 x, y, z
        u16 m_RotationSpeed[3];    // 0x2E
        s32 m_Quad;                // 0x34 0..QUAD_NUM-1
    };
    // the update of the petals of the stage
    typedef void (Petal::*UpdateFunc)(bool isTrainStation);

    BsWeatherSakura(); // 0x00297790
    virtual ~BsWeatherSakura(); // 0x002979BC slot 0x00
    // 0x00297988 (deleting dtor)
    oml::framework::Result Calc() override; // 0x00296A48 slot 0x24
    oml::framework::Result Draw() override; // 0x00296A1C slot 0x30
    bool StartInitialize() override; // 0x00296688 slot 0x40
    oml::framework::Result UpdateInitialize() override; // 0x00296624 slot 0x44
    bool EndInitialize() override; // 0x00295F84 slot 0x48
    bool StartFinalize() override; // 0x00296A14 slot 0x4C
    oml::framework::Result UpdateFinalize() override; // 0x002969DC slot 0x50
    bool EndFinalize() override; // 0x002969B0 slot 0x54

    // loads the shader into s_ShaderFile (at the start of the game)
    static void LoadShader(); // 0x00295F48
    // the instance (NULL without one)
    static BsWeatherSakura* GetInstance(); // 0x00296758
    // all petals start again at random heights (weather::RestartWeatherEffects)
    void RestartParticles(); // 0x00296B74

private:
    // the node function of the draw passes (userData: the effect)
    static void DrawFunc(nw::gfx::MeshRenderer* renderer, void* userData); // 0x00296768
    void DrawPetals(nw::gfx::MeshRenderer* renderer); // 0x00296778
    // the petals in use; then a quarter of them: the ones in g_TrainStationBox start again, the ones that left the area
    // move to the other side
    void UpdatePetals(); // 0x00296BF8

public:
    // the petals of the day (0 without cherry petals; kept while a weather is forced)
    static s32 s_PetalCount;
    static const char* s_ResourcePath;
    static const void* s_pTextureImage; // the pixels of the texture of the resource
    static BsWeatherSakura* s_pInstance;
    static ssys::ma::FileData s_ShaderFile;
    // the quads of the petals: one square per picture, texture coordinates and indices
    static const nn::math::VEC3_ s_Positions[QUAD_NUM * 4];
    static const nn::math::VEC2 s_TexCoords[QUAD_NUM * 4];
    static const u8 s_Indices[QUAD_NUM * 6];

    g3d::ResourceLoader m_ResourceLoader;                 // 0x0014 Weather/cherryblossoms_model.bcres
    g3d::Func m_Func;                                     // 0x011C
    ssys::ma::HeapAllocator m_Allocator;                  // 0x0124
    Petal m_Petals[PETAL_NUM];                            // 0x012C
    s32 m_PetalCount;                                     // 0x58AC s_PetalCount
    u32 m_FrameCount;                                     // 0x58B0
    u32* m_pCommands;                                     // 0x58B4 the saved commands of the setup
    s32 m_CommandCount;                                   // 0x58B8 words
    nn::gr::CTR::BindSymbolVSFloat m_World;               // 0x58BC "world": the matrix of a petal
    nn::gr::CTR::BindSymbolVSFloat m_Color;               // 0x58C4 "color": white with m_Alpha
    u8* m_pVertexBuffer;                                  // 0x58CC positions, texture coordinates and indices
    nn::gr::CTR::Vertex m_Vertex;                         // 0x58D0
    nn::gr::CTR::Vertex::IndexStream m_Quads[QUAD_NUM];   // 0x6060
    nn::gr::CTR::RenderState m_RenderState;               // 0x6090
    nn::gr::CTR::Texture m_Texture;                       // 0x6110
    nn::gr::CTR::Combiner m_Combiner;                     // 0x61B8
    nn::gr::CTR::FragmentLight m_FragmentLight;           // 0x624C
    nn::gr::CTR::Fog m_Fog;                               // 0x63FC
    bool m_IsTrainStation;                                // 0x6614
    bool m_IsAutoCamp;                                    // 0x6615
    f32 m_Alpha;                                          // 0x6618
    UpdateFunc m_UpdatePetal;                             // 0x661C
};
ASSERT_SIZE(BsWeatherSakura::Petal, 0x38);
ASSERT_OFFSET(BsWeatherSakura, m_Petals, 0x12C);
ASSERT_OFFSET(BsWeatherSakura, m_PetalCount, 0x58AC);
ASSERT_OFFSET(BsWeatherSakura, m_World, 0x58BC);
ASSERT_OFFSET(BsWeatherSakura, m_Vertex, 0x58D0);
ASSERT_OFFSET(BsWeatherSakura, m_Quads, 0x6060);
ASSERT_OFFSET(BsWeatherSakura, m_RenderState, 0x6090);
ASSERT_OFFSET(BsWeatherSakura, m_Combiner, 0x61B8);
ASSERT_OFFSET(BsWeatherSakura, m_Fog, 0x63FC);
ASSERT_OFFSET(BsWeatherSakura, m_IsTrainStation, 0x6614);
ASSERT_OFFSET(BsWeatherSakura, m_UpdatePetal, 0x661C);
ASSERT_SIZE(BsWeatherSakura, 0x6624);

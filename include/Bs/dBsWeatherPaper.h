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

// The confetti of Festivale (event::EVENT_ID_FESTIVALE: 120 pieces; the count stays while a weather is forced): up to
// 400 pieces of paper around the camera, drawn as one of four quads (the four pictures of the texture of
// Weather/paper_model.bcres) with the shader Shader/PaperShader.shbin from saved commands. A piece drifts on a wind that
// swings with its own angle, turns about all three axes and starts again above the camera when it reached the ground
// (the same motion as the cherry petals of BsWeatherSakura). Member and function names are ours.
// RTTI 14BsWeatherPaper @ 0x008CBC68
// vtable 0x008F01A8 (vptr 0x008F01B0), offset_to_top 0, 22 entries
class BsWeatherPaper : public ::UtlBase<Base>
{
public:
    static const s32 PIECE_NUM = 400;
    // the quads of the pieces (the pictures of the texture)
    static const s32 QUAD_NUM = 4;

    // a piece of paper
    struct Piece
    {
        DECOMP_EMIT_COPY Piece() // 0x002671C4
            : m_SwingAngle(0), m_SwingSpeed(0), m_Quad(0)
        {
            m_Rotation[0] = 0;
            m_Rotation[1] = 0;
            m_Rotation[2] = 0;
            m_RotationSpeed[0] = 0;
            m_RotationSpeed[1] = 0;
            m_RotationSpeed[2] = 0;
        }

        // the drift on the wind; on the ground the piece starts again
        void Update(bool isTrainStation); // 0x00266FD4
        // the piece starts again above a random point around the camera (randomHeight: anywhere below the top)
        void Reset(bool randomHeight, bool isTrainStation); // 0x00266D40

        nn::math::VEC3 m_Position; // 0x00
        nn::math::VEC3 m_Velocity; // 0x0C
        u8 m_Unknown18[0xC];       // 0x18 (not used)
        u16 m_SwingAngle;          // 0x24 the angle of the wind
        u16 m_SwingSpeed;          // 0x26
        u16 m_Rotation[3];         // 0x28 x, y, z
        u16 m_RotationSpeed[3];    // 0x2E
        s32 m_Quad;                // 0x34 0..QUAD_NUM-1
    };

    BsWeatherPaper(); // 0x00267510
    virtual ~BsWeatherPaper(); // 0x00267714 slot 0x00
    // 0x002676E0 (deleting dtor)
    oml::framework::Result Calc() override; // 0x00266CC8 slot 0x24
    oml::framework::Result Draw() override; // 0x00266C9C slot 0x30
    bool StartInitialize() override; // 0x002669A8 slot 0x40
    oml::framework::Result UpdateInitialize() override; // 0x00266944 slot 0x44
    bool EndInitialize() override; // 0x0026634C slot 0x48
    bool StartFinalize() override; // 0x00266C94 slot 0x4C
    oml::framework::Result UpdateFinalize() override; // 0x00266C74 slot 0x50
    bool EndFinalize() override; // 0x00266C48 slot 0x54

    // loads the shader into s_ShaderFile (at the start of the game)
    static void LoadShader(); // 0x00266310
    // the instance (NULL without one)
    static BsWeatherPaper* GetInstance(); // 0x00266A38
    // all pieces start again at random heights (weather::RestartWeatherEffects)
    void RestartParticles(); // 0x002671F0

private:
    // the node function of the draw passes (userData: the effect)
    static void DrawFunc(nw::gfx::MeshRenderer* renderer, void* userData); // 0x00266A48
    void DrawPieces(nw::gfx::MeshRenderer* renderer); // 0x00266A58
    // the pieces in use; then a quarter of them: the ones in g_TrainStationBox start again, the ones that left the area
    // move to the other side
    void UpdatePieces(); // 0x00267240

public:
    // the pieces of the day (0 outside Festivale; kept while a weather is forced)
    static s32 s_PieceCount;
    static const char* s_ResourcePath;
    static const void* s_pTextureImage; // the pixels of the texture of the resource
    static BsWeatherPaper* s_pInstance;
    static ssys::ma::FileData s_ShaderFile;
    // the quads of the pieces: one square per picture, texture coordinates and indices
    static const nn::math::VEC3_ s_Positions[QUAD_NUM * 4];
    static const nn::math::VEC2 s_TexCoords[QUAD_NUM * 4];
    static const u8 s_Indices[QUAD_NUM * 6];

    g3d::ResourceLoader m_ResourceLoader;                 // 0x0014 Weather/paper_model.bcres
    g3d::Func m_Func;                                     // 0x011C
    ssys::ma::HeapAllocator m_Allocator;                  // 0x0124
    Piece m_Pieces[PIECE_NUM];                            // 0x012C
    s32 m_PieceCount;                                     // 0x58AC s_PieceCount
    u32 m_FrameCount;                                     // 0x58B0
    u32* m_pCommands;                                     // 0x58B4 the saved commands of the setup
    s32 m_CommandCount;                                   // 0x58B8 words
    nn::gr::CTR::BindSymbolVSFloat m_World;               // 0x58BC "world": the matrix of a piece
    u8* m_pVertexBuffer;                                  // 0x58C4 positions, texture coordinates and indices
    nn::gr::CTR::Vertex m_Vertex;                         // 0x58C8
    nn::gr::CTR::Vertex::IndexStream m_Quads[QUAD_NUM];   // 0x6058
    nn::gr::CTR::RenderState m_RenderState;               // 0x6088
    nn::gr::CTR::Texture m_Texture;                       // 0x6108
    nn::gr::CTR::Combiner m_Combiner;                     // 0x61B0
    nn::gr::CTR::FragmentLight m_FragmentLight;           // 0x6244
    nn::gr::CTR::Fog m_Fog;                               // 0x63F4
    bool m_IsTrainStation;                                // 0x660C
};
ASSERT_SIZE(BsWeatherPaper::Piece, 0x38);
ASSERT_OFFSET(BsWeatherPaper, m_Pieces, 0x12C);
ASSERT_OFFSET(BsWeatherPaper, m_PieceCount, 0x58AC);
ASSERT_OFFSET(BsWeatherPaper, m_World, 0x58BC);
ASSERT_OFFSET(BsWeatherPaper, m_Vertex, 0x58C8);
ASSERT_OFFSET(BsWeatherPaper, m_Quads, 0x6058);
ASSERT_OFFSET(BsWeatherPaper, m_RenderState, 0x6088);
ASSERT_OFFSET(BsWeatherPaper, m_Combiner, 0x61B0);
ASSERT_OFFSET(BsWeatherPaper, m_Fog, 0x63F4);
ASSERT_OFFSET(BsWeatherPaper, m_IsTrainStation, 0x660C);
ASSERT_SIZE(BsWeatherPaper, 0x6610);

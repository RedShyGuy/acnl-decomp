#pragma once

#include "decomp.h"
#include "g3d/dFunc.h"
#include "g3d/dResourceLoader.h"
#include "nn/gr/CTR/gr_Combiner.h"
#include "nn/math/math_MTX34.h"
#include "graphic/dShadow.h"
#include "Other/dBase.h"
#include "sead/hostio/seadCurve.h"
#include "ssys/ma/dHeapAllocator.h"

namespace nw {
namespace gfx {
class MeshRenderer;
} // namespace gfx
} // namespace nw

// The blob shadows of the game: each shadow is a textured quad (four meshes with differently flipped texture
// coordinates, in VRAM if there is room) with a shadow texture of one of the shadow model files (Shadow/sdw_*.bcres),
// drawn with program 0 of the default shader (s_Shader) from the shadow lists of the objects (graphic::Shadow::s_pLists;
// one list per shadow model and one more for s_pExtraModels). The fixed commands are built
// in Initialize, the shadows of a frame are appended by the draw function. Not on the stages of the kinds 1 << 4 and
// 1 << 11. Member and function names are ours.
// RTTI 15BsShadowViewMgr @ 0x008CBFD4
// vtable 0x008F174C (vptr 0x008F1754), offset_to_top 0, 16 entries
class BsShadowViewMgr : public ::Base
{
public:
    // the shadow model files
    static const s32 MODEL_NUM = 26;
    // the shadow lists (the models and s_pExtraModels)
    static const s32 LIST_NUM = MODEL_NUM + 1;
    static_assert(LIST_NUM == graphic::Shadow::LIST_NUM, "the lists of the shadows");
    // the quads with their texture coordinates flipped in u and/or v
    static const s32 MESH_NUM = 4;

    // a shadow model file with the texture command of its shadow texture
    struct Model
    {
        const char* path;            // 0x000
        s32 meshIndex;               // 0x004 the quad of s_MeshCommands
        g3d::ResourceLoader loader;  // 0x008
        u32 textureCommand[20];      // 0x110 texture unit 0 with the shadow texture
        bool isLoaded;               // 0x160
    };
    // the vertices (x, y, z, u, v) and indices of a quad
    struct Mesh
    {
        f32 vertices[4][5];      // 0x00
        u8 indices[6];           // 0x50
        u8 _56[2];
        uptr vramVertices;       // 0x58
        uptr vramIndices;        // 0x5C
        bool isVram;             // 0x60
    };
    // the commands of a quad: enable the vertex attributes, draw, disable them (lengths in words)
    struct MeshCommand
    {
        Mesh* mesh;              // 0x00
        u32* enable;             // 0x04
        u32* draw;               // 0x08
        u32* disable;            // 0x0C
        u32 enableWords;         // 0x10
        u32 drawWords;           // 0x14
        u32 disableWords;        // 0x18
    };
    // the render modes (GetMode)
    enum Mode : u8
    {
        MODE_0 = 0,
        MODE_1 = 1,
        MODE_2 = 2,
        MODE_3 = 3,
        MODE_4 = 4,
    };

    BsShadowViewMgr(); // 0x00290428
    virtual ~BsShadowViewMgr(); // 0x00290494 slot 0x00
    // 0x00290468 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x0028FF28 slot 0x0C
    oml::framework::Result Finalize() override; // 0x00290344 slot 0x18
    oml::framework::Result Draw() override; // 0x0028FF10 slot 0x30

    // the function of the draw pass (userData: the manager)
    static void DrawFunc(nw::gfx::MeshRenderer* renderer, void* userData); // 0x0028E9A0
    // the shadows of all lists
    u32* PutShadows(u32* command); // 0x0028EA88
    // the four quads and their commands
    void CreateMeshes(); // 0x0028EDBC
    // the world matrix of a shadow (scaled; turned with the light if isTurnedWithLight and outdoors: list 0 is stretched
    // away from the light, the others are shifted)
    static void MakeShadowMatrix(nn::math::MTX34* matrix, const graphic::Shadow* shadow, bool isTurnedWithLight); // 0x0028F1E0
    // the shadow model files (asynchronously; true when all are loaded) and their texture commands
    static bool LoadModels(); // 0x0028F3B8
    // the fixed commands of the shadows (shader, uniforms, combiner, attribute reset, render state)
    void MakeCommands(); // 0x0028F5CC
    // the combiner and the blending for the mode
    void SetupCombiner(); // 0x0028FABC
    // the render mode of the current stage
    static u8 GetMode(); // 0x0028FCB4
    // the cached uniform of a shadow for the current minute
    static void UpdateInstance(graphic::Shadow* shadow); // 0x0028FDB8
    // the falloff of a shadow at a distance from the camera target (0..1)
    static f32 GetFalloff(const nn::math::VEC3* position, const nn::math::VEC3* target); // 0x0028FE78
    // the shader and its bool uniforms
    void SetupShader(); // 0x002901BC

    static BsShadowViewMgr* s_pInstance;
    static Model s_Models[MODEL_NUM];
    // the models of the lists after the model files (one: the circle again)
    static Model* s_pExtraModels[LIST_NUM - MODEL_NUM];
    static MeshCommand s_MeshCommands[MESH_NUM];
    static ssys::ma::HeapAllocator s_ModelAllocator;
    static sead::hostio::Curve<f32> s_FalloffCurve;
    static f32 s_FalloffCurveValues[11];
    static bool s_IsShaderSetup;
    static u16 s_CommandTime;

    nn::gr::CTR::Combiner m_Combiner;    // 0x14
    g3d::Func m_Func;                    // 0xA8
    u8 m_Alpha;                          // 0xB0 the alpha of the shadows (0..255)
    u32* m_pCommands;                    // 0xB4 the fixed commands
    u32 m_CommandWords;                  // 0xB8
    ssys::ma::HeapAllocator m_Allocator; // 0xBC
    bool m_IsIndoor;                     // 0xC4
    u8 m_Mode;                           // 0xC5 Mode
    s32 m_SceneIdx;                      // 0xC8
};
ASSERT_SIZE(BsShadowViewMgr, 0xCC);

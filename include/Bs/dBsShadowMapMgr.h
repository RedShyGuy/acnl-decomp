#pragma once

#include "decomp.h"
#include "g3d/dFunc.h"
#include "nn/math/math_MTX34.h"
#include "nn/math/math_Vector3.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "Other/dBase.h"
#include "ssys/ma/dHeapAllocator.h"

namespace nw {
namespace gfx {
class Camera;
class MeshRenderer;
class RenderContext;
namespace res {
struct ResModelData;
} // namespace res
} // namespace gfx
} // namespace nw

namespace sead {
class FrameBuffer;
class ShrinkBuffer;
} // namespace sead

class FrameBufferShadow;
namespace g3d {
class Model;
} // namespace g3d

// The shadow map of the game: an orthographic camera of its own looks from the light (the time of the day; bent with the
// world curve) at the target of the game camera and draws the shadow casters into a 256x256 texture (FrameBufferShadow)
// that the models of the scene sample. The casters are the meshes of the models whose material casts a shadow
// (Func5291AC), as command lists made once and copied into the command buffer every frame: the field blocks of the stage
// (from the view manager of the module of the stage: outdoor, indoor or the Club LOL), the structures (BsStrcMgr), the
// train and the objects of the two minigames. A child of BsShadowViewMgr (made unless BsShadowViewMgr::GetMode is
// MODE_4). Formerly declared as graphic::ShadowRenderer for g3d. Member and function names are ours.
// RTTI 14BsShadowMapMgr @ 0x008CBC5C
// vtable 0x008F0160 (vptr 0x008F0168), offset_to_top 0, 16 entries
class BsShadowMapMgr : public ::Base
{
public:
    // the size of the shadow map (the texture and the frame buffer)
    static const s32 MAP_SIZE = 256;
    // the render modes of BsShadowViewMgr (GetMode): the tables of the camera have one entry each
    static const s32 MODE_NUM = 5;
    // the vertex attributes of a mesh (usage < ATTRIBUTE_NUM)
    static const s32 ATTRIBUTE_NUM = 12;

    // the commands of a caster (words of a heap block; the default constructor is game code)
    struct CommandEntry
    {
        CommandEntry(); // 0x005293FC

        u32* command; // 0x0
        u32 words;    // 0x4
    };
    // a caster from the view manager of a module or from BsStrcMgr: its model and world matrix
    struct CasterInfo
    {
        const nw::gfx::res::ResModelData* model; // 0x00 NULL: none
        nn::math::MTX34 matrix;                  // 0x04
    };
    // the model of an object of the first minigame, cached to see when it changes
    struct MiniGameModel
    {
        const g3d::Model* model; // 0x0 the model of the module
        u8 set;            // 0x4 bit 0: the set of commands in use (s_pBlockEntries[0] or [1])
    };

    BsShadowMapMgr(); // 0x00266274
    virtual ~BsShadowMapMgr(); // 0x002662E8 slot 0x00
    // 0x002662BC slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x00264CEC slot 0x0C
    oml::framework::Result Finalize() override; // 0x0026551C slot 0x18
    oml::framework::Result Calc() override; // 0x00264EF0 slot 0x24
    oml::framework::Result Draw() override; // 0x00264CD4 slot 0x30

    // the render context for the shadow pass / back to normal
    void BeginDraw(nw::gfx::RenderContext* context); // 0x00264C54
    void EndDraw(nw::gfx::RenderContext* context); // 0x00264C24

    // (inline; the copy is with the other inline copies) whether the processes and actors of the stage that make
    // casters are there (a view manager, BsStrcMgr, the train)
    bool AreCastersReady(); // 0x00719338
    // the camera with a look-at view and an orthographic projection after the mode
    void SetupCamera(); // 0x00264500
    // the shader, the render states, the texture of the map and its frame buffer (the static parts once)
    void SetupRenderTarget(); // 0x0026535C
    // the fixed commands of the pass (shader, states, texture, uniforms, attribute reset, combiner)
    void MakeCommands(); // 0x002647F0
    // the casters of the field blocks: T is the view manager of the module of the stage
    template <typename T>
    void BuildFieldCasters(); // 0x007CC4C0 (indoor), 0x007CD2C0 (Club LOL), 0x007CE0C8 (outdoor)
    // the casters of the first minigame (five objects of the module, two sets of commands) / of the second one
    void BuildMiniGame0Casters(); // 0x00262A8C
    void BuildMiniGame1Casters(); // 0x002637AC
    // the casters of the structures of BsStrcMgr / of the train
    void BuildStrcCasters(); // 0x00265628
    void BuildTrainCasters(); // 0x00261C4C
    // the commands of the casters of the field blocks and minigame objects (of the first minigame made again when a
    // model changes)
    u32* PutFieldCasters(u32* command); // 0x00260C98
    // the function of the draw pass (userData: the manager)
    static void DrawFunc(nw::gfx::MeshRenderer* renderer, void* userData); // 0x0026277C
    void DrawCasters(); // 0x00262784

    // the shadow map cleared (white)
    static void ClearMap(); // 0x00262768
    // the combiner, the blend state and the texture of the receiving pass (static parts)
    static void SetupStatics(); // 0x00264AD8
    // (ModuleMiniGame0) the cached model of an object of the first minigame forgotten (-1: of all), so that its commands
    // are made again
    static void ResetMiniGameModel(s32 index); // 0x00264B8C

    // the instance (NULL: none)
    static BsShadowMapMgr* s_pInstance;
    // the static parts are set up (SetupRenderTarget)
    static bool s_IsStaticSetup;
    // the commands of the field blocks: one array per block row (the first minigame: two sets of five)
    static CommandEntry** s_pBlockEntries;
    static MiniGameModel* s_pMiniGameModels;
    static CommandEntry* s_pStrcEntries;
    static sead::ShrinkBuffer* s_pTrainBuffer;
    // the frame buffer bound before the pass
    static const sead::FrameBuffer* s_pSavedFrameBuffer;
    // the camera of the modes: the distance of the target in front of the game camera target and the size of the view
    static const f32 s_TargetDistances[MODE_NUM];
    static const f32 s_ViewHeights[MODE_NUM];
    static const f32 s_ViewWidths[MODE_NUM];
    // the column of the scale matrix (uniform) of each vertex attribute (-1: none)
    static const s32 s_ScaleIndices[ATTRIBUTE_NUM];
    // the constant color of the first combiner stage (RGB)
    static const u8 s_ShadowColor[3];

    ssys::ma::HeapAllocator m_Allocator;       // 0x14
    nn::math::VEC3 m_Target;                   // 0x1C the target of the camera
    nn::math::VEC3 m_ViewTarget;               // 0x28 the target of the game camera
    nn::math::VEC3 m_LightOffset;              // 0x34 the camera relative to its target
    u8 m_Unknown0x40[0xC];                     // 0x40
    nw::gfx::Camera* m_pCamera;                // 0x4C
    g3d::Func m_Func;                          // 0x50
    bool m_IsDrawing;                          // 0x58 between BeginDraw and EndDraw
    bool m_Unknown0x59;                        // 0x59
    u8 m_Unknown0x5A;                          // 0x5A
    bool m_IsBuilt;                            // 0x5B the casters of the field blocks are all made
    s32 m_BlockWidth;                          // 0x5C the block rows (the first minigame: 1)
    s32 m_BlockHeight;                         // 0x60 the blocks of a row (the first minigame: 5 objects)
    s32 m_StrcNum;                             // 0x64
    u32* m_pCommands;                          // 0x68 the fixed commands
    u32 m_CommandWords;                        // 0x6C
    f32 m_TargetDistance;                      // 0x70
    f32 m_ViewHeight;                          // 0x74
    f32 m_ViewWidth;                           // 0x78
    f32 m_AspectRatio;                         // 0x7C
    u16 m_Time;                                // 0x80 hour << 8 | minute of the light
    u16 m_Mode;                                // 0x82 BsShadowViewMgr::Mode
    nw::gfx::res::ResImageTexture m_Texture;   // 0x84 the shadow map
    FrameBufferShadow* m_pFrameBuffer;         // 0x88
};
ASSERT_OFFSET(BsShadowMapMgr, m_Target, 0x1C);
ASSERT_OFFSET(BsShadowMapMgr, m_pCamera, 0x4C);
ASSERT_OFFSET(BsShadowMapMgr, m_IsDrawing, 0x58);
ASSERT_OFFSET(BsShadowMapMgr, m_pCommands, 0x68);
ASSERT_OFFSET(BsShadowMapMgr, m_Texture, 0x84);
ASSERT_SIZE(BsShadowMapMgr, 0x8C);

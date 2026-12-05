#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "ssys/ma/dHeapAllocator.h"

namespace nw {
namespace gfx {
class LightSet;
class SceneContext;
class SceneEnvironment;
} // namespace gfx
} // namespace nw
namespace g3d {
class AmbientLight;
class FragmentLight;
class HemiSphereLight;
} // namespace g3d

// The lights of a stage: creates the light processes of the lighting kind of the stage (stage::GetLightKind) as its
// children, collects every frame the g3d lights that they register (Draw clears the lists) and puts them into the four
// light sets of the scene (BaseLight::m_Index is the mask of the sets of a light). Names are ours except the class.
// RTTI 10BsLightMgr @ 0x008CAF78
// vtable 0x008EBD74 (vptr 0x008EBD7C), offset_to_top 0, 16 entries
class BsLightMgr : public ::Base
{
public:
    class LightMgrHioNode;

    static const s32 LIGHT_SET_NUM = 4;
    static const s32 FRAGMENT_LIGHT_NUM = 12;

    DECOMP_NOINLINE BsLightMgr(); // 0x00190F20
    virtual ~BsLightMgr(); // 0x00190FBC slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x00190F98 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x00190DB8 slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x00190EFC slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x00190EF4 slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x00190D58 slot 0x30 | slot vf_0x30 of oml::framework::Process

    // the instance (NULL: none)
    static BsLightMgr* GetInstance(); // 0x0019023C
    // the name of the light files of a stage (NAME_CURRENT: the current one)
    static const char* GetLightFileName(stage::Name name); // 0x0019024C
    // the light sets of the game for the scene instead of the ones of g3d
    void SetupLightSets(nw::gfx::SceneContext* sceneContext, nw::gfx::SceneEnvironment* environment); // 0x00190360
    // the light processes of the stage as children; false if one could not be made
    DECOMP_NOINLINE DECOMP_NOIPA bool CreateLights(); // 0x00190608
    // the lights of this frame (false: the list is full)
    bool RegisterAmbientLight(g3d::AmbientLight* light); // 0x00190AA8
    bool RegisterFragmentLight(g3d::FragmentLight* light); // 0x00190B68
    bool RegisterHemiSphereLight(g3d::HemiSphereLight* light); // 0x00190C28

    // (called by CRO modules) the fixed lights with demos (BsLightFixDemo, BsLightHemiSphereFixDemo, BsLightAmbientFixDemo):
    // fade out over frames / fade in over frames and swing between the first two parameters over swingFrames / the next
    // light state of the amiibo camera (amiibo.dat; with a sound)
    void FadeOutFixDemo(s32 frames); // 0x00190A3C
    void FadeInFixDemo(s32 frames, s32 swingFrames); // 0x00190BB0
    void ChangeAmiiboCameraLight(); // 0x00190C70
    // (the club lights: BsLightAmbientClub and two lights of ModuleClub fade to the preset of mode in frames)
    void SetClubLights(s32 mode, s32 frames); // 0x00190AF0

    static BsLightMgr* s_pInstance;
    static nw::gfx::LightSet* s_LightSets[LIGHT_SET_NUM];

    ssys::ma::HeapAllocator m_Allocator;                         // 0x14
    g3d::FragmentLight* m_FragmentLights[FRAGMENT_LIGHT_NUM];    // 0x1C
    g3d::AmbientLight* m_AmbientLights[LIGHT_SET_NUM];           // 0x4C
    g3d::HemiSphereLight* m_HemiSphereLights[LIGHT_SET_NUM];     // 0x5C
};
ASSERT_OFFSET(BsLightMgr, m_FragmentLights, 0x1C);
ASSERT_SIZE(BsLightMgr, 0x6C);

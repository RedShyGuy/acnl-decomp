#include "Bs/dBsLightMgr.h"
#include "Bs/dBsLightAmbientClub.h"
#include "Bs/dBsLightAmbientFixDemo.h"
#include "Bs/dBsLightBase.h"
#include "Bs/dBsLightFixDemo.h"
#include "Bs/dBsLightHemiSphereFixDemo.h"
#include "Bs/dBsLightMgr_LightMgrHioNode.h"
#include "Bs/dBsLightExtern.h"
#include "Other/dHeapInit.h"
#include "Other/dProcMgr.h"
#include "sead/seadExpHeap.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvGlobals.h"
#include "field/field_Extern.h"
#include "g3d/dAmbientLight.h"
#include "g3d/dFragmentLight.h"
#include "g3d/dHemiSphereLight.h"
#include "nw/gfx/gfx_LightSet.h"
#include "nw/gfx/gfx_SceneEnvironment.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"
#include "ssys/ma/dFile.h"
#include "stage/stage_Api.h"

// (the static initializer of the file: the host I/O node and the lists of the light processes)
// 0x00791AE8 (static initializer)

// 0x0095059C
BsLightMgr* BsLightMgr::s_pInstance;
// 0x009505A0
BsLightMgr::LightMgrHioNode s_LightMgrHioNode;
// 0x0098C29C
nw::gfx::LightSet* BsLightMgr::s_LightSets[BsLightMgr::LIGHT_SET_NUM];

namespace {
// the light processes of the lighting kinds (stage::LightKind)
// 0x009505A4
const ProcName s_FixLights[3] = {PROC_BS_LIGHT_FIX_PARAM, PROC_BS_LIGHT_HEMI_SPHERE_FIX, PROC_BS_LIGHT_AMBIENT_FIX};
// 0x009505AA
const ProcName s_DarkroomLights[3] = {PROC_BS_LIGHT_DIFFUSE_DARKROOM, PROC_BS_LIGHT_HEMI_SPHERE_DARKROOM,
                                      PROC_BS_LIGHT_AMBIENT_FIX};
// 0x009505B0
const ProcName s_ShowroomLights[3] = {PROC_BS_LIGHT_DIFFUSE_SHOWROOM, PROC_BS_LIGHT_HEMI_SPHERE_SHOWROOM,
                                      PROC_BS_LIGHT_AMBIENT_FIX};
// 0x009505B6
const ProcName s_MuseumFishLights[3] = {PROC_BS_LIGHT_FIX_PARAM, PROC_BS_LIGHT_HEMI_SPHERE_FIX, PROC_BS_LIGHT_AMBIENT_FIX};
// 0x009505BC
const ProcName s_ClubLights[3] = {PROC_BS_LIGHT_DIFFUSE_CLUB, PROC_BS_LIGHT_HEMI_SPHERE_CLUB, PROC_BS_LIGHT_AMBIENT_CLUB};
// 0x009505C2
const ProcName s_DemoLights[3] = {PROC_BS_LIGHT_FIX_DEMO, PROC_BS_LIGHT_HEMI_SPHERE_FIX_DEMO,
                                  PROC_BS_LIGHT_AMBIENT_FIX_DEMO};
// 0x009505C8
const ProcName s_OutdoorLights[4] = {PROC_BS_LIGHT_AMBIENT, PROC_BS_LIGHT_DIFFUSE_OUT_OBJ, PROC_BS_LIGHT_DIFFUSE_OUT_BG,
                                     PROC_BS_LIGHT_HEMI_SPHERE_OUT};
// 0x009505D0
const ProcName s_IndoorLights[4] = {PROC_BS_LIGHT_AMBIENT, PROC_BS_LIGHT_DIFFUSE_IN_OBJ, PROC_BS_LIGHT_DIFFUSE_IN_BG,
                                    PROC_BS_LIGHT_HEMI_SPHERE_IN};

// the name of the light files of the fixed lighting kinds ("" for the others)
// 0x009505D8
const char* s_LightFileNames[stage::LIGHT_KIND_NUM] = {
    "", "", "", "PlayerHouse0_BF", "", "Museum_Entrance", "Museum_Fish", "MuseumInsect", "Museum_Fossil",
    "Museum_Picture", "Museum_Entrance", "Museum_Showroom", "", "DepartmentStore", "", "", "", "AwardTent",
    "CLUB444_off", "", "", "", "Camp", "Car", "ChipTutorial",
};

// the lighting kind of a stage (NAME_CURRENT: the current one; kinds out of range: none)
inline u32 GetLightKindOf(stage::Name name)
{
    if (name == stage::NAME_CURRENT) {
        name = stage::GetCurrent();
    } else if (name > stage::NAME_CURRENT) {
        name = static_cast<stage::Name>(0);
    }
    return stage::GetLightKind(name) & 0xFF;
}

// the stages of the fixed lights (the light files Light/<name>.bltpp)
inline bool IsFixedLightKind(u32 kind)
{
    switch (kind) {
    case stage::LIGHT_KIND_PLAYER_BASEMENT:
    case stage::LIGHT_KIND_MUSEUM_ENTRANCE:
    case stage::LIGHT_KIND_MUSEUM_FISH:
    case stage::LIGHT_KIND_MUSEUM_FOSSIL:
    case stage::LIGHT_KIND_MUSEUM_PICTURE:
    case stage::LIGHT_KIND_MUSEUM_SHOP:
    case stage::LIGHT_KIND_MUSEUM_SHOWROOM:
    case stage::LIGHT_KIND_INDOOR_NO_WINDOWS:
    case stage::LIGHT_KIND_DEPARTMENT_STORE:
    case stage::LIGHT_KIND_AWARD_TENT:
    case stage::LIGHT_KIND_CLUB:
    case stage::LIGHT_KIND_INDOOR_NO_WINDOWS_DEMO:
    case stage::LIGHT_KIND_CHIP_TUTORIAL:
        return true;
    default:
        return false;
    }
}

// a light process as a child of the manager, switched on; false if it could not be made
inline bool CreateLight(BsLightMgr* mgr, ProcName name, u32 arg)
{
    BsLightBase* light = static_cast<BsLightBase*>(ProcMgr::Create(name, mgr, arg, static_cast<ProcType>(0)));
    if (light == NULL) {
        return false;
    }
    light->SetEnabled(true);
    return true;
}
} // namespace

// 0x0019023C (name is ours)
BsLightMgr* BsLightMgr::GetInstance()
{
    return s_pInstance;
}

// 0x0019024C (name is ours)
const char* BsLightMgr::GetLightFileName(stage::Name name)
{
    if (name == stage::NAME_CURRENT) {
        name = stage::GetCurrent();
    } else if (name > stage::NAME_CURRENT) {
        name = static_cast<stage::Name>(0);
    }
    u32 kind = stage::GetLightKind(name) & 0xFF;
    if (kind >= stage::LIGHT_KIND_NUM) {
        kind = stage::LIGHT_KIND_NONE;
    }
    if (IsFixedLightKind(GetLightKindOf(name))) {
        if (name == stage::NAME_GARDEN_PLUS_UPDATE || name == stage::NAME_GARDEN_MANUAL_IMPORT) {
            return "Train";
        }
        if (kind == stage::LIGHT_KIND_INDOOR_NO_WINDOWS || kind == stage::LIGHT_KIND_INDOOR_NO_WINDOWS_DEMO) {
            return stage::GetName(name);
        }
    }
    return s_LightFileNames[kind];
}

// 0x00190360 (name is ours)
void BsLightMgr::SetupLightSets(nw::gfx::SceneContext* /*sceneContext*/, nw::gfx::SceneEnvironment* environment)
{
    for (s32 i = 0; i < LIGHT_SET_NUM; i++) {
        nw::gfx::LightSet* set = s_LightSets[i];
        set->m_pAmbientLight = NULL;
        set->m_pHemiSphereLight = NULL;
        set->m_VertexLights.clear();
        set->m_FragmentLights.clear();
    }
    for (u32 i = 0; i < FRAGMENT_LIGHT_NUM; i++) {
        g3d::FragmentLight* light = m_FragmentLights[i];
        if (light == NULL) {
            continue;
        }
        for (s32 j = 0; j < LIGHT_SET_NUM; j++) {
            if (light->m_Index & (1 << j)) {
                s_LightSets[j]->m_FragmentLights.push_back(reinterpret_cast<nw::gfx::Light*>(light->m_pLight));
            }
        }
    }
    nw::gfx::LightSet* set0 = s_LightSets[0];
    nw::gfx::LightSet* set1 = s_LightSets[1];
    nw::gfx::LightSet* set2 = s_LightSets[2];
    nw::gfx::LightSet* set3 = s_LightSets[3];
    for (u32 i = 0; i < LIGHT_SET_NUM; i++) {
        g3d::AmbientLight* light = m_AmbientLights[i];
        if (light != NULL) {
            if (light->m_Index & 1) {
                set0->m_pAmbientLight = light->m_pLight;
            }
            if (light->m_Index & 2) {
                set1->m_pAmbientLight = light->m_pLight;
            }
            if (light->m_Index & 4) {
                set2->m_pAmbientLight = light->m_pLight;
            }
            if (light->m_Index & 8) {
                set3->m_pAmbientLight = light->m_pLight;
            }
        }
    }
    for (u32 i = 0; i < LIGHT_SET_NUM; i++) {
        g3d::HemiSphereLight* light = m_HemiSphereLights[i];
        if (light != NULL) {
            if (light->m_Index & 1) {
                set0->m_pHemiSphereLight = light->m_pLight;
            }
            if (light->m_Index & 2) {
                set1->m_pHemiSphereLight = light->m_pLight;
            }
            if (light->m_Index & 4) {
                set2->m_pHemiSphereLight = light->m_pLight;
            }
            if (light->m_Index & 8) {
                set3->m_pHemiSphereLight = light->m_pLight;
            }
        }
    }
    environment->m_LightSets[0] = set0;
    environment->m_LightSets[1] = set1;
    environment->m_LightSets[2] = set2;
    environment->m_LightSets[3] = set3;
}

// 0x00190608 (name is ours)
bool BsLightMgr::CreateLights()
{
    if (stage::GetCurrent() == stage::NAME_MINI_GAME_0) {
        return true;
    }
    u32 kind = stage::GetLightKind(stage::GetCurrent()) & 0xFF;
    const ProcName* lights;
    s32 num;
    if (kind == stage::LIGHT_KIND_CLUB) {
        lights = s_ClubLights;
        num = 3;
    } else if (kind == stage::LIGHT_KIND_INDOOR_NO_WINDOWS_DEMO) {
        lights = s_DemoLights;
        num = 3;
    } else if (kind == stage::LIGHT_KIND_PLAYER_BASEMENT || kind == stage::LIGHT_KIND_CHIP_TUTORIAL) {
        lights = s_DarkroomLights;
        num = 3;
    } else if (kind == stage::LIGHT_KIND_MUSEUM_SHOWROOM) {
        lights = s_ShowroomLights;
        num = 3;
    } else if (kind == stage::LIGHT_KIND_MUSEUM_FISH) {
        lights = s_MuseumFishLights;
        num = 3;
    } else if (IsFixedLightKind(GetLightKindOf(stage::NAME_CURRENT))) {
        lights = s_FixLights;
        num = 3;
    } else {
        switch (kind) {
        case stage::LIGHT_KIND_OUTDOOR:
        case stage::LIGHT_KIND_AUTO_CAMP:
            lights = s_OutdoorLights;
            break;
        case stage::LIGHT_KIND_PLAYER_HOUSE:
        case stage::LIGHT_KIND_NPC_HOUSE:
        case stage::LIGHT_KIND_MUSEUM_INSECT:
        case stage::LIGHT_KIND_INDOOR_FLUORESCENT:
        case stage::LIGHT_KIND_INDOOR_INCANDESCENT:
        case stage::LIGHT_KIND_TOUR_DESK:
        case stage::LIGHT_KIND_CAMPING_CAR:
            lights = s_IndoorLights;
            break;
        default:
            return true;
        }
        num = 4;
    }
    if (lights != NULL) {
        for (s32 i = 0; i < num; i++) {
            if (!CreateLight(this, lights[i], 0)) {
                return false;
            }
        }
    }
    if (kind == stage::LIGHT_KIND_MUSEUM_FISH) {
        // the second set of the fish room
        for (s32 i = 0; i < 3; i++) {
            if (!CreateLight(this, s_MuseumFishLights[i], 1)) {
                return false;
            }
        }
    }

    // a point light when the stage has a light file for it
    sead::FixedSafeString<256> path;
    if (stage::GetCurrent() == stage::NAME_CAMP_NPC && !Func6CC54C()) {
        sead::StringFormatter formatter(&path);
        formatter.append("Light/Igloo.bltpp").flush();
    } else {
        sead::StringFormatter formatter(&path);
        formatter.append("Light/%s.bltpp").append(stage::GetName(stage::NAME_CURRENT)).flush();
    }
    if (ssys::ma::File::IsExist(path) && !CreateLight(this, PROC_BS_LIGHT_POINT_FIX, 0)) {
        return false;
    }
    if (!CreateLight(this, PROC_BS_LIGHT_DIFFUSE_CATALOG, 0)) {
        return false;
    }
    if (!CreateLight(this, PROC_BS_LIGHT_AMBIENT_CATALOG, 0)) {
        return false;
    }
    if (!CreateLight(this, PROC_BS_LIGHT_HEMI_SPHERE_CATALOG, 0)) {
        return false;
    }
    return true;
}

// 0x00190A3C (name is ours)
void BsLightMgr::FadeOutFixDemo(s32 frames)
{
    if (BsLightFixDemo::GetInstance() != NULL) {
        BsLightFixDemo::GetInstance()->FadeOut(frames);
    }
    if (BsLightHemiSphereFixDemo::GetInstance() != NULL) {
        BsLightHemiSphereFixDemo::GetInstance()->FadeOut(frames);
    }
    if (BsLightAmbientFixDemo::GetInstance() != NULL) {
        BsLightAmbientFixDemo::GetInstance()->FadeOut(frames);
    }
}

// 0x00190AA8 (name is ours)
bool BsLightMgr::RegisterAmbientLight(g3d::AmbientLight* light)
{
    for (u32 i = 0; i < LIGHT_SET_NUM; i++) {
        if (m_AmbientLights[i] == light) {
            return true;
        }
        if (m_AmbientLights[i] == NULL) {
            m_AmbientLights[i] = light;
            return true;
        }
    }
    return false;
}

// 0x00190AF0 (name is ours)
void BsLightMgr::SetClubLights(s32 mode, s32 frames)
{
    if (BsLightAmbientClub::GetInstance() != NULL) {
        BsLightAmbientClub::GetInstance()->SetMode(mode, frames);
    }
    if (Func14FD78() != NULL) {
        Func14FD80(Func14FD78(), mode, frames);
    }
    if (Func14FD88() != NULL) {
        Func14FD90(Func14FD88(), mode, frames);
    }
}

// 0x00190B68 (name is ours)
bool BsLightMgr::RegisterFragmentLight(g3d::FragmentLight* light)
{
    for (u32 i = 0; i < FRAGMENT_LIGHT_NUM; i++) {
        if (m_FragmentLights[i] == light) {
            return true;
        }
        if (m_FragmentLights[i] == NULL) {
            m_FragmentLights[i] = light;
            return true;
        }
    }
    return false;
}

// 0x00190BB0 (name is ours)
void BsLightMgr::FadeInFixDemo(s32 frames, s32 swingFrames)
{
    if (BsLightFixDemo::GetInstance() != NULL) {
        BsLightFixDemo::GetInstance()->FadeIn(frames, swingFrames);
    }
    if (BsLightHemiSphereFixDemo::GetInstance() != NULL) {
        BsLightHemiSphereFixDemo::GetInstance()->FadeIn(frames, swingFrames);
    }
    if (BsLightAmbientFixDemo::GetInstance() != NULL) {
        BsLightAmbientFixDemo::GetInstance()->FadeIn(frames, swingFrames);
    }
}

// 0x00190C28 (name is ours)
bool BsLightMgr::RegisterHemiSphereLight(g3d::HemiSphereLight* light)
{
    for (u32 i = 0; i < LIGHT_SET_NUM; i++) {
        if (m_HemiSphereLights[i] == light) {
            return true;
        }
        if (m_HemiSphereLights[i] == NULL) {
            m_HemiSphereLights[i] = light;
            return true;
        }
    }
    return false;
}

// 0x00190C70 (name is ours)
void BsLightMgr::ChangeAmiiboCameraLight()
{
    if (g_pSvAmiiboData != NULL) {
        u8 state = static_cast<u8>(GetAmiiboCameraLight() + 1);
        if (state >= AMIIBO_CAMERA_LIGHT_NUM) {
            state = AMIIBO_CAMERA_LIGHT_NORMAL;
            SoundMgr::PlaySound(SE_SYS_AMIIBO_CAMERA_LIGHT_NORMAL);
        } else if (state == AMIIBO_CAMERA_LIGHT_NORMAL) {
            SoundMgr::PlaySound(SE_SYS_AMIIBO_CAMERA_LIGHT_NORMAL);
        } else if (state == AMIIBO_CAMERA_LIGHT_RED) {
            SoundMgr::PlaySound(SE_SYS_AMIIBO_CAMERA_LIGHT_RED);
        } else if (state == AMIIBO_CAMERA_LIGHT_BLUE) {
            SoundMgr::PlaySound(SE_SYS_AMIIBO_CAMERA_LIGHT_BLUE);
        }
        SetAmiiboCameraLight(state);
    }
    if (BsLightFixDemo::GetInstance() != NULL) {
        BsLightFixDemo::GetInstance()->ApplyAmiiboCameraLight();
    }
    if (BsLightHemiSphereFixDemo::GetInstance() != NULL) {
        BsLightHemiSphereFixDemo::GetInstance()->ApplyAmiiboCameraLight();
    }
    if (BsLightAmbientFixDemo::GetInstance() != NULL) {
        BsLightAmbientFixDemo::GetInstance()->ApplyAmiiboCameraLight();
    }
}

// 0x00190D58 (name is ours)
oml::framework::Result BsLightMgr::Draw()
{
    // the lights register again in the next frame
    for (u32 i = 0; i < FRAGMENT_LIGHT_NUM; i++) {
        m_FragmentLights[i] = NULL;
    }
    for (u32 i = 0; i < LIGHT_SET_NUM; i++) {
        m_AmbientLights[i] = NULL;
    }
    for (u32 i = 0; i < LIGHT_SET_NUM; i++) {
        m_HemiSphereLights[i] = NULL;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00190DB8 (name is ours)
oml::framework::Result BsLightMgr::Initialize()
{
    s_pInstance = this;
    if (m_Allocator.CreateExpHeap(0x32000, HeapInit::s_pStageHeap, sead::SafeStringBase<char>("BsLightMgr"),
                                  sead::Heap::HEAP_DIRECTION_FORWARD, false)) {
        for (s32 i = 0; i < LIGHT_SET_NUM; i++) {
            nw::gfx::LightSet::Description description;
            description.isFixedSizeMemory = true;
            description.maxVertexLights = 0;
            s_LightSets[i] = nw::gfx::LightSet::Create(description, &m_Allocator);
        }
        if (CreateLights()) {
            m_Allocator.Adjust();
            switch (stage::GetLightKind(stage::GetCurrent()) & 0xFF) {
            case stage::LIGHT_KIND_MUSEUM_ENTRANCE:
            case stage::LIGHT_KIND_INDOOR_INCANDESCENT:
                env::TurnOnIncandescentLight(1, stage::GetCurrent());
                break;
            case stage::LIGHT_KIND_INDOOR_FLUORESCENT:
                env::TurnOnFluorescentLight(1, stage::GetCurrent());
                break;
            default:
                break;
            }
            return oml::framework::RESULT_SUCCESS;
        }
    }
    return oml::framework::RESULT_FAIL;
}

// 0x00190EF4 (name is ours)
oml::framework::Result BsLightMgr::Calc()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00190EFC (name is ours)
oml::framework::Result BsLightMgr::Finalize()
{
    m_Allocator.DestroyHeap();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00190F20 (name is ours)
BsLightMgr::BsLightMgr()
{
    for (u32 i = 0; i < FRAGMENT_LIGHT_NUM; i++) {
        m_FragmentLights[i] = NULL;
    }
    for (u32 i = 0; i < LIGHT_SET_NUM; i++) {
        m_AmbientLights[i] = NULL;
    }
    for (u32 i = 0; i < LIGHT_SET_NUM; i++) {
        m_HemiSphereLights[i] = NULL;
    }
}

// 0x00190FBC
// 0x00190F98 (deleting dtor)
BsLightMgr::~BsLightMgr()
{
    // (only the members are destroyed)
}

// 0x007EC198
template oml::framework::Process* oml::framework::Process::Create<BsLightMgr>();

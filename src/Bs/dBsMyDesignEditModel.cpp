#include "Bs/dBsMyDesignEditModel.h"
#include "Player/dPlayerApi.h"

#include "Bank/bank_Extern.h"
#include "Bs/dBsStrcMgr.h"
#include "g3d/g3d_System.h"
#include "nn/math/math_Api.h"
#include "nw/gfx/res/gfx_ResGraphicsFile.h"
#include "nw/gfx/res/gfx_ResModel.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"
#include "sead/seadMathCalcCommon.h"
#include "sead/seadSafeStringBase.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvMyDesign.h"

extern const nn::math::VEC3 VEC3_ZERO;

namespace {
// the heaps of the textures and of the setup (more at the Able Sisters, where all models are loaded)
const u32 TEXTURE_HEAP_SIZE = 0xA200;
const u32 SETUP_HEAP_SIZE_TAILOR = 0xF000;
const u32 SETUP_HEAP_SIZE = 0x5000;
// the light set of the models
const s32 LIGHT_SET_INDEX = 2;
// the frame of the opened umbrella
const f32 UMBRELLA_OPEN_FRAME = 25.0f;
// the scene of the models
const s32 SCENE_INDEX = 1;
// the textures of the mask file per part of a pro design (dresses / shirts; long / short sleeves)
const s32 MASK_DRESS_FRONT = 7;
const s32 MASK_SHIRT_FRONT = 1;
const s32 MASK_DRESS_BACK = 6;
const s32 MASK_SHIRT_BACK = 0;
const s32 MASK_LONG_SLEEVE_RIGHT = 3;
const s32 MASK_SHORT_SLEEVE_RIGHT = 2;
const s32 MASK_LONG_SLEEVE_LEFT = 5;
const s32 MASK_SHORT_SLEEVE_LEFT = 4;
// the texture of the model without a marked part
const s32 TEXTURE_BASE = 2;
// a bounce: the speed of the angle, the start scale, the end and the damping per half wave
const u16 BOUNCE_SPEED = 15000;
const u16 BOUNCE_SPEED_STEP = 1200;
const f32 BOUNCE_SCALE = 0.5f;
const f32 BOUNCE_SCALE_MIN = 0.008f;
const f32 BOUNCE_DAMPING = 0.7f;
// the textures of the design are loaded for the item of a custom shirt
const SvFgName::ID DESIGN_ITEM = static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_SHIRT);

// the resources of the loader are set up
DECOMP_ALWAYS_INLINE bool IsReady(const g3d::ResourceLoader& loader)
{
    return loader.m_SetupResult != g3d::ResourceSet::SETUP_RESULT_NONE && loader.m_GraphicsFile.IsValid();
}

// the model of the graphics file
DECOMP_ALWAYS_INLINE const nw::gfx::res::ResModelData* GetModel(g3d::ResourceLoader* loader)
{
    return static_cast<const nw::gfx::res::ResModelData*>(loader->GetGraphicsFile().GetModels(0));
}

// the material "cloth" of the model of the loader
DECOMP_ALWAYS_INLINE nw::gfx::res::ResMaterial GetClothMaterial(g3d::ResourceLoader* loader)
{
    return nw::gfx::res::ResModel(GetModel(loader)).FindMaterial("cloth");
}
} // namespace

// 0x009510F8
s16 BsMyDesignEditModel::s_Tilt = 5;
// 0x009510FC
BsMyDesignEditModel* BsMyDesignEditModel::s_pInstance;
// 0x00951100
f32 BsMyDesignEditModel::s_Scales[MODEL_NUM] = {
    0.48f, 0.48f, 0.48f, 0.48f, 0.48f, 0.48f, 0.48f, 0.48f, 0.48f, 0.34f, 0.25f, 0.48f, 0.48f,
};
// (the static initializer of the positions)
// 0x0079D754 (static initializer)
// 0x00993FC8
nn::math::VEC3 BsMyDesignEditModel::s_Positions[MODEL_NUM] = {
    nn::math::VEC3(0.0f, 45.5f, 120.0f), nn::math::VEC3(0.0f, 45.5f, 120.0f), nn::math::VEC3(0.0f, 45.5f, 120.0f),
    nn::math::VEC3(0.0f, 45.5f, 120.0f), nn::math::VEC3(0.0f, 45.5f, 120.0f), nn::math::VEC3(0.0f, 45.5f, 120.0f),
    nn::math::VEC3(0.0f, 45.5f, 120.0f), nn::math::VEC3(0.0f, 45.5f, 120.0f), nn::math::VEC3(0.0f, 48.0f, 120.0f),
    nn::math::VEC3(0.0f, 47.2f, 125.0f), nn::math::VEC3(0.0f, 46.0f, 122.0f), nn::math::VEC3(0.0f, 45.5f, 120.0f),
    nn::math::VEC3(0.0f, 45.5f, 120.0f),
};

// (inline in EndInitialize)
DECOMP_ALWAYS_INLINE void BsMyDesignEditModel::SetupModel(g3d::ResourceLoader* loader, g3d::SkeletalModel* model,
                                                          g3d::ResourceLoader* shared, void* texture)
{
    loader->InitializeCgfx(&m_SetupAllocator, NULL, true);
    loader->InitializeCgfx(&m_SetupAllocator, shared, true);
    g3d::SetLightSetIndex(GetModel(loader), LIGHT_SET_INDEX);
    model->Create(nw::gfx::res::ResSceneObject(loader->GetGraphicsFile().GetModels(0)), &m_SetupAllocator,
                  &m_SetupAllocator, 0, true, 1);
    SetClothTexture(loader, texture);
}

// (inline in EndInitialize)
DECOMP_ALWAYS_INLINE void BsMyDesignEditModel::SetupPartAnim(s32 top, const nw::anim::res::ResAnim& anim)
{
    m_MaterialAnims[top].Build(&m_Models[top], anim, &m_SetupAllocator, false);
    m_Models[top].SetMaterialAnim(&m_MaterialAnims[top], 0);
    m_MaterialAnims[top].SetSpeed(0.0f);
}

// 0x002F3AC4 slot 0x48
bool BsMyDesignEditModel::EndInitialize()
{
    g3d::ResourceLoader* shared = Func536700();
    ssys::ma::HeapAllocator* allocator = &m_SetupAllocator;
    m_PlaceholderLoader.InitializeCgfx(allocator, NULL, true);
    void* placeholder = m_PlaceholderLoader.GetGraphicsFile().GetTextures(0);
    // the umbrella opens
    SetupModel(&m_ModelLoaders[MODE_UMBRELLA], &m_Models[MODE_UMBRELLA], shared, placeholder);
    const nw::gfx::res::ResGraphicsFile umbrella = m_ModelLoaders[MODE_UMBRELLA].GetGraphicsFile();
    if (umbrella.GetSkeletalAnimsCount() != 0) {
        m_UmbrellaAnim.Build(&m_Models[MODE_UMBRELLA], nw::anim::res::ResAnim(umbrella.GetSkeletalAnims(0)), allocator, 0);
        m_Models[MODE_UMBRELLA].SetSkeletalAnim(&m_UmbrellaAnim);
        m_UmbrellaAnim.SetFrame(UMBRELLA_OPEN_FRAME);
        m_UmbrellaAnim.SetSpeed(0.0f);
    }
    SetupModel(&m_ModelLoaders[MODE_SHIRT], &m_Models[MODE_SHIRT], shared, placeholder);
    // the stand and the cone cap on its bone
    m_StandLoader.InitializeCgfx(allocator, NULL, true);
    m_StandLoader.InitializeCgfx(allocator, shared, true);
    g3d::SetLightSetIndex(GetModel(&m_StandLoader), LIGHT_SET_INDEX);
    m_StandModel.Create(nw::gfx::res::ResSceneObject(m_StandLoader.GetGraphicsFile().GetModels(0)), allocator, allocator,
                        0, true, 1);
    g3d::ResourceLoader* cone = &m_ModelLoaders[MODE_CAP_CONE];
    cone->InitializeCgfx(allocator, NULL, true);
    cone->InitializeCgfx(allocator, shared, true);
    cone->InitializeCgfx(allocator, PlayerGetLutLoader(), true);
    m_StandLoader.InitializeCgfx(allocator, cone, true);
    const s32 bone = m_StandModel.GetBoneIndex("set");
    if (static_cast<u32>(bone) >= 128) {
        m_SetBoneIndex = -1;
        return false;
    }
    m_SetBoneIndex = bone;
    m_Models[MODE_CAP_CONE].Create(nw::gfx::res::ResSceneObject(cone->GetGraphicsFile().GetModels(0)), allocator,
                                   allocator, 0, true, 1);
    SetClothTexture(cone, placeholder);
    g3d::SetLightSetIndex(GetModel(cone), LIGHT_SET_INDEX);
    SetupModel(&m_ModelLoaders[MODE_EASEL], &m_Models[MODE_EASEL], shared, placeholder);
    g3d::ResourceLoader* signboard = &m_ModelLoaders[MODE_SIGNBOARD];
    if (m_IsTailor) {
        m_MaskLoader.InitializeCgfx(allocator, NULL, true);
        // the hats
        g3d::ResourceLoader* horn = &m_ModelLoaders[MODE_CAP_HORN];
        horn->InitializeCgfx(allocator, NULL, true);
        horn->InitializeCgfx(allocator, shared, true);
        horn->InitializeCgfx(allocator, PlayerGetLutLoader(), true);
        m_Models[MODE_CAP_HORN].Create(nw::gfx::res::ResSceneObject(horn->GetGraphicsFile().GetModels(0)), allocator,
                                       allocator, 0, true, 1);
        SetClothTexture(horn, placeholder);
        g3d::SetLightSetIndex(GetModel(horn), LIGHT_SET_INDEX);
        g3d::ResourceLoader* sphere = &m_ModelLoaders[MODE_CAP_SPHERE];
        sphere->InitializeCgfx(allocator, NULL, true);
        sphere->InitializeCgfx(allocator, shared, true);
        sphere->InitializeCgfx(allocator, PlayerGetLutLoader(), true);
        g3d::SetLightSetIndex(GetModel(sphere), LIGHT_SET_INDEX);
        m_Models[MODE_CAP_SPHERE].Create(nw::gfx::res::ResSceneObject(sphere->GetGraphicsFile().GetModels(0)),
                                         allocator, allocator, 0, true, 1);
        SetClothTexture(sphere, placeholder);
        // the tops
        SetupModel(&m_ModelLoaders[MODE_DRESS_SHORT], &m_Models[MODE_DRESS_SHORT], shared, placeholder);
        SetupModel(&m_ModelLoaders[MODE_DRESS_LONG], &m_Models[MODE_DRESS_LONG], shared, placeholder);
        SetupModel(&m_ModelLoaders[MODE_DRESS_NONE], &m_Models[MODE_DRESS_NONE], shared, placeholder);
        SetupModel(&m_ModelLoaders[MODE_SHIRT_SHORT], &m_Models[MODE_SHIRT_SHORT], shared, placeholder);
        SetupModel(&m_ModelLoaders[MODE_SHIRT_LONG], &m_Models[MODE_SHIRT_LONG], shared, placeholder);
        SetupModel(&m_ModelLoaders[MODE_SHIRT_NONE], &m_Models[MODE_SHIRT_NONE], shared, placeholder);
        // the design sign
        m_SignboardTextureLoader.InitializeCgfx(allocator, NULL, true);
        m_LutLoader.InitializeCgfx(allocator, NULL, true);
        signboard->InitializeCgfx(allocator, NULL, true);
        signboard->InitializeCgfx(allocator, &m_SignboardTextureLoader, true);
        signboard->InitializeCgfx(allocator, &m_LutLoader, true);
        g3d::SetLightSetIndex(GetModel(signboard), LIGHT_SET_INDEX);
        m_Models[MODE_SIGNBOARD].Create(nw::gfx::res::ResSceneObject(signboard->GetGraphicsFile().GetModels(0)),
                                        allocator, allocator, 0, true, 1);
        SetClothTexture(signboard, placeholder);
        // the part animations of the tops
        const nw::gfx::res::ResGraphicsFile mask = m_MaskLoader.GetGraphicsFile();
        if (mask.GetTextureAnimsCount() != 0) {
            const nw::anim::res::ResAnim anim(mask.GetTextureAnims(0));
            SetupPartAnim(MODE_DRESS_SHORT, anim);
            SetupPartAnim(MODE_DRESS_LONG, anim);
            SetupPartAnim(MODE_DRESS_NONE, anim);
            SetupPartAnim(MODE_SHIRT_LONG, anim);
            SetupPartAnim(MODE_SHIRT_NONE, anim);
            SetupPartAnim(MODE_SHIRT_SHORT, anim);
        }
    } else if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) && BsStrcMgr::s_pInstance != NULL) {
        // the design sign of the town
        m_SignboardTextureLoader.InitializeCgfx(allocator, NULL, true);
        signboard->InitializeCgfx(allocator, NULL, true);
        signboard->InitializeCgfx(allocator, &m_SignboardTextureLoader, true);
        signboard->InitializeCgfx(allocator, BsStrcMgr::s_pInstance->GetFieldObjLut(), true);
        g3d::SetLightSetIndex(GetModel(signboard), LIGHT_SET_INDEX);
        m_Models[MODE_SIGNBOARD].Create(nw::gfx::res::ResSceneObject(signboard->GetGraphicsFile().GetModels(0)),
                                        allocator, allocator, 0, true, 1);
        SetClothTexture(signboard, placeholder);
    }
    s_pInstance = this;
    return true;
}

// 0x002F4724 (name is ours)
void BsMyDesignEditModel::SetView(u8 view)
{
    switch (view) {
    case 0:
        m_Mode = MODE_SHIRT;
        break;
    case 1:
        m_Mode = MODE_CAP_CONE;
        break;
    case 2:
        m_Mode = MODE_UMBRELLA;
        break;
    case 3:
        m_Mode = MODE_EASEL;
        break;
    }
}

// 0x002F4764 slot 0x44
oml::framework::Result BsMyDesignEditModel::UpdateInitialize()
{
    sead::Heap* heap = HeapInit::s_pStageHeap;
    bool isDone = m_PlaceholderLoader.LoadAsync("Strc/hobj/my_house/Textures/season00/wall_mask_00.bcres", heap,
                                                g3d::ResourceLoader::CGFX_ALIGNMENT);
    isDone &= m_ModelLoaders[MODE_UMBRELLA].LoadAsync("Item/Model/myd_umb.bcres", heap,
                                                      g3d::ResourceLoader::CGFX_ALIGNMENT);
    isDone &= m_StandLoader.LoadAsync("Ftr/Mannequin/mq_stndA.bcres", heap, g3d::ResourceLoader::CGFX_ALIGNMENT);
    isDone &= m_ModelLoaders[MODE_SHIRT].LoadAsync("Ftr/Mannequin/mq_tops_shtH_nml.bcres", heap,
                                                   g3d::ResourceLoader::CGFX_ALIGNMENT);
    isDone &= m_ModelLoaders[MODE_CAP_CONE].LoadAsync("Item/Model/myd_cap_cone.bcres", heap,
                                                      g3d::ResourceLoader::CGFX_ALIGNMENT);
    isDone &= m_ModelLoaders[MODE_EASEL].LoadAsync("Item/Model/myd_easel.bcres", heap,
                                                   g3d::ResourceLoader::CGFX_ALIGNMENT);
    if (m_IsTailor) {
        isDone &= m_ModelLoaders[MODE_CAP_HORN].LoadAsync("Item/Model/myd_cap_horn.bcres", heap,
                                                          g3d::ResourceLoader::CGFX_ALIGNMENT);
        isDone &= m_ModelLoaders[MODE_CAP_SPHERE].LoadAsync("Item/Model/myd_cap_sphere.bcres", heap,
                                                            g3d::ResourceLoader::CGFX_ALIGNMENT);
        isDone &= m_ModelLoaders[MODE_DRESS_SHORT].LoadAsync("Ftr/Mannequin/mq_tops_onpH.bcres", heap,
                                                             g3d::ResourceLoader::CGFX_ALIGNMENT);
        isDone &= m_ModelLoaders[MODE_DRESS_LONG].LoadAsync("Ftr/Mannequin/mq_tops_onpL.bcres", heap,
                                                            g3d::ResourceLoader::CGFX_ALIGNMENT);
        isDone &= m_ModelLoaders[MODE_DRESS_NONE].LoadAsync("Ftr/Mannequin/mq_tops_onpN.bcres", heap,
                                                            g3d::ResourceLoader::CGFX_ALIGNMENT);
        isDone &= m_ModelLoaders[MODE_SHIRT_SHORT].LoadAsync("Ftr/Mannequin/mq_tops_shtH.bcres", heap,
                                                             g3d::ResourceLoader::CGFX_ALIGNMENT);
        isDone &= m_ModelLoaders[MODE_SHIRT_LONG].LoadAsync("Ftr/Mannequin/mq_tops_shtL.bcres", heap,
                                                            g3d::ResourceLoader::CGFX_ALIGNMENT);
        isDone &= m_ModelLoaders[MODE_SHIRT_NONE].LoadAsync("Ftr/Mannequin/mq_tops_shtN.bcres", heap,
                                                            g3d::ResourceLoader::CGFX_ALIGNMENT);
        isDone &= m_ModelLoaders[MODE_SIGNBOARD].LoadAsync("Strc/fobj/fobj_myd_signboard/fobj_myd_signboard.bcres",
                                                           heap, g3d::ResourceLoader::CGFX_ALIGNMENT);
        isDone &= m_SignboardTextureLoader.LoadAsync("Strc/fobj/fobj_myd_signboard/Textures/season00.bcres", heap,
                                                     g3d::ResourceLoader::CGFX_ALIGNMENT);
        isDone &= m_LutLoader.LoadAsync("Strc/fobj/lut/Lut_fieldobj.bcres", heap, g3d::ResourceLoader::CGFX_ALIGNMENT);
        isDone &= m_MaskLoader.LoadAsync("Ftr/MyDesignEdit/MyDesignEditMask.bcres", heap,
                                         g3d::ResourceLoader::CGFX_ALIGNMENT);
    } else if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        isDone &= m_ModelLoaders[MODE_SIGNBOARD].LoadAsync("Strc/fobj/fobj_myd_signboard/fobj_myd_signboard.bcres",
                                                           heap, g3d::ResourceLoader::CGFX_ALIGNMENT);
        isDone &= m_SignboardTextureLoader.LoadAsync("Strc/fobj/fobj_myd_signboard/Textures/season00.bcres", heap,
                                                     g3d::ResourceLoader::CGFX_ALIGNMENT);
        isDone &= BsStrcMgr::s_pInstance != NULL;
    }
    return isDone ? oml::framework::RESULT_SUCCESS : oml::framework::RESULT_RETRY;
}

// 0x002F4DA4 slot 0x40
bool BsMyDesignEditModel::StartInitialize()
{
    m_IsTailor = stage::GetCurrent() == stage::NAME_TAILOR;
    sead::Heap* heap = HeapInit::s_pStageHeap;
    m_TextureAllocator.CreateExpHeap(TEXTURE_HEAP_SIZE, heap, sead::SafeStringBase<char>("BsMyDesignEditModelTex"),
                                     sead::Heap::HEAP_DIRECTION_FORWARD, false);
    m_SetupAllocator.CreateExpHeap(m_IsTailor ? SETUP_HEAP_SIZE_TAILOR : SETUP_HEAP_SIZE, heap,
                                   sead::SafeStringBase<char>("BsMyDesignEditModelSetup"),
                                   sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return true;
}

// 0x002F4E90 (name is ours)
void BsMyDesignEditModel::ResetPartMask()
{
    SetEditBaseTexture(&m_ModelLoaders[m_Mode], m_ModelLoaders[m_Mode].GetGraphicsFile().GetTextures(TEXTURE_BASE));
    m_MaterialAnims[m_Mode].SetFrame(0.0f);
    m_MaterialAnims[m_Mode].SetSpeed(0.0f);
}

// 0x002F4F18 slot 0x54
bool BsMyDesignEditModel::EndFinalize()
{
    for (s32 i = 0; i < TOPS_NUM; i++) {
        m_MaterialAnims[i].Finalize();
    }
    m_UmbrellaAnim.Finalize();
    m_SignboardTextureLoader.Unload();
    m_LutLoader.Unload();
    for (s32 i = 0; i < MODEL_NUM; i++) {
        if (m_Models[i].GetNode() != NULL) {
            m_Models[i].Finalize();
        }
        m_ModelLoaders[i].Unload();
    }
    if (m_StandModel.GetNode() != NULL) {
        m_StandModel.Finalize();
    }
    m_StandLoader.Unload();
    if (m_IsTailor) {
        m_MaskLoader.Unload();
    }
    m_PlaceholderLoader.Unload();
    m_TextureLoaders[0].Release();
    m_TextureLoaders[1].Release();
    m_TextureLoaders[2].Release();
    m_TextureLoaders[3].Release();
    m_TextureLoaders[4].Release();
    m_TextureLoaders[5].Release();
    m_TextureAllocator.DestroyHeap();
    m_SetupAllocator.DestroyHeap();
    return true;
}

// 0x002F505C slot 0x50
oml::framework::Result BsMyDesignEditModel::UpdateFinalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x002F5064 slot 0x4C
bool BsMyDesignEditModel::StartFinalize()
{
    s_pInstance = NULL;
    return true;
}

// 0x002F507C (name is ours)
void BsMyDesignEditModel::PlayPartAnim()
{
    m_MaterialAnims[m_Mode].SetFrame(0.0f);
    m_MaterialAnims[m_Mode].SetSpeed(1.0f);
}

// 0x002F50C8 (name is ours)
void BsMyDesignEditModel::ShowPartMask(u8 part)
{
    const nw::gfx::res::ResGraphicsFile mask = m_MaskLoader.GetGraphicsFile();
    s32 texture;
    switch (part) {
    case 0:
        switch (m_Mode) {
        case MODE_DRESS_LONG:
        case MODE_DRESS_SHORT:
        case MODE_DRESS_NONE:
            texture = MASK_DRESS_FRONT;
            break;
        case MODE_SHIRT_LONG:
        case MODE_SHIRT_SHORT:
        case MODE_SHIRT_NONE:
            texture = MASK_SHIRT_FRONT;
            break;
        default:
            return;
        }
        break;
    case 1:
        switch (m_Mode) {
        case MODE_DRESS_LONG:
        case MODE_DRESS_SHORT:
        case MODE_DRESS_NONE:
            texture = MASK_DRESS_BACK;
            break;
        case MODE_SHIRT_LONG:
        case MODE_SHIRT_SHORT:
        case MODE_SHIRT_NONE:
            texture = MASK_SHIRT_BACK;
            break;
        default:
            return;
        }
        break;
    case 2:
        if (m_Mode == MODE_DRESS_LONG || m_Mode == MODE_SHIRT_LONG) {
            texture = MASK_LONG_SLEEVE_RIGHT;
        } else if (m_Mode == MODE_DRESS_SHORT || m_Mode == MODE_SHIRT_SHORT) {
            texture = MASK_SHORT_SLEEVE_RIGHT;
        } else {
            return;
        }
        break;
    case 3:
        if (m_Mode == MODE_DRESS_LONG || m_Mode == MODE_SHIRT_LONG) {
            texture = MASK_LONG_SLEEVE_LEFT;
        } else if (m_Mode == MODE_DRESS_SHORT || m_Mode == MODE_SHIRT_SHORT) {
            texture = MASK_SHORT_SLEEVE_LEFT;
        } else {
            return;
        }
        break;
    default:
        return;
    }
    SetEditBaseTexture(&m_ModelLoaders[m_Mode], mask.GetTextures(texture));
}

// 0x002F52F8 (name is ours)
void BsMyDesignEditModel::SetEditBaseTexture(g3d::ResourceLoader* loader, void* texture)
{
    g3d::SetTexture(GetClothMaterial(loader), "myd_edit_base", nw::gfx::res::ResTexture(texture));
}

// 0x002F5398 (name is ours)
void BsMyDesignEditModel::SetClothTexture(g3d::ResourceLoader* loader, void* texture)
{
    g3d::SetTexture(GetClothMaterial(loader), "cloth", nw::gfx::res::ResTexture(texture));
}

// 0x002F5428 slot 0x30
oml::framework::Result BsMyDesignEditModel::Draw()
{
    if (m_Mode == MODE_NONE) {
        return oml::framework::RESULT_SUCCESS;
    }
    if (m_UmbrellaAnim.m_pAnimObject != NULL && m_Mode != MODE_SIGNBOARD) {
        m_Models[m_Mode].UpdateAnims();
    }
    const nn::math::VEC3 pos(m_Offset.x + s_Positions[m_Mode].x, m_Offset.y + s_Positions[m_Mode].y,
                             m_Offset.z + s_Positions[m_Mode].z);
    nn::math::MTX34* matrix = &m_Matrix;
    matrix->m[0][0] = 1.0f;
    matrix->m[0][1] = 0.0f;
    matrix->m[0][2] = 0.0f;
    matrix->m[0][3] = pos.x;
    matrix->m[1][0] = 0.0f;
    matrix->m[1][1] = 1.0f;
    matrix->m[1][2] = 0.0f;
    matrix->m[1][3] = pos.y;
    matrix->m[2][0] = 0.0f;
    matrix->m[2][1] = 0.0f;
    matrix->m[2][2] = 1.0f;
    matrix->m[2][3] = pos.z;
    const f32 scale = s_Scales[m_Mode];
    sead::Matrix34CalcCtr<f32>::scaleBases(*matrix, scale, scale, scale);
    // the bounce after a new design: the model is squashed and stretched less with each half wave
    if (m_IsBouncing && m_BounceScale >= BOUNCE_SCALE_MIN) {
        const f32 last = nn::math::SinIdx(m_BounceAngle);
        m_BounceAngle += m_BounceSpeed;
        const f32 sin = nn::math::SinIdx(m_BounceAngle);
        if (last * sin < 0.0f) {
            m_BounceScale *= BOUNCE_DAMPING;
            m_BounceSpeed += BOUNCE_SPEED_STEP;
        }
        const f32 delta = m_BounceScale * sin;
        sead::Matrix34CalcCtr<f32>::scaleBases(*matrix, 1.0f - delta, 1.0f + delta, 1.0f - delta);
    }
    if (m_Mode != MODE_SIGNBOARD && m_Mode != MODE_EASEL) {
        ssys::ma::RotateX(matrix, {static_cast<u16>(s_Tilt * 182)});
        ssys::ma::RotateY(matrix, {static_cast<u16>(m_Angle)});
        // the caps sit on the stand
        if (m_Mode == MODE_CAP_CONE || m_Mode == MODE_CAP_HORN || m_Mode == MODE_CAP_SPHERE) {
            m_StandModel.SetMatrix(*matrix);
            m_StandModel.Update();
            m_StandModel.GetBoneWorldMatrix(matrix, m_SetBoneIndex);
            m_StandModel.AddToScene(SCENE_INDEX);
        }
    }
    m_Models[m_Mode].SetMatrix(*matrix);
    m_Models[m_Mode].Update();
    m_Models[m_Mode].AddToScene(SCENE_INDEX);
    return oml::framework::RESULT_SUCCESS;
}

// 0x002F56D4 slot 0x24
oml::framework::Result BsMyDesignEditModel::Calc()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x002F56DC (name is ours)
void BsMyDesignEditModel::SetDesign(const SvMyDesign* design, bool isBouncing)
{
    const u8 type = design->patternType;
    if (type > SvMyDesign::PATTERN_TYPE_SPECIAL) {
        m_Mode = MODE_SHIRT;
    } else if (type == SvMyDesign::PATTERN_TYPE_SPECIAL) {
        m_Mode = MODE_SIGNBOARD;
    } else {
        m_Mode = type;
    }
    const SvFgName item(DESIGN_ITEM);
    sead::Heap* heap = m_TextureAllocator.m_pHeap;
    if (m_Mode == MODE_SIGNBOARD) {
        // the design sign
        item::ResLoader* loader = &m_TextureLoaders[5];
        if (!IsReady(*loader)) {
            loader->Load(&item, heap, 8, 0, design, true, 0);
            loader->InitializeCgfx(&m_SetupAllocator, NULL, true);
        }
        if (IsReady(*loader)) {
            SetClothTexture(&m_ModelLoaders[MODE_SIGNBOARD], loader->GetGraphicsFile().GetTextures(0));
        }
    } else {
        // the cone cap
        item::ResLoader* loader = &m_TextureLoaders[1];
        if (!IsReady(*loader)) {
            loader->Load(&item, heap, 11, 1, design, true, 0);
            loader->InitializeCgfx(&m_SetupAllocator, NULL, true);
        }
        if (IsReady(*loader)) {
            SetClothTexture(&m_ModelLoaders[MODE_CAP_CONE], loader->GetGraphicsFile().GetTextures(0));
        }
        // the hats of the pro designs
        if (m_IsTailor) {
            loader = &m_TextureLoaders[0];
            if (!IsReady(*loader)) {
                loader->Load(&item, heap, 10, 1, design, true, 0);
                loader->InitializeCgfx(&m_SetupAllocator, NULL, true);
            }
            if (IsReady(*loader)) {
                void* texture = loader->GetGraphicsFile().GetTextures(0);
                SetClothTexture(&m_ModelLoaders[MODE_CAP_HORN], texture);
                SetClothTexture(&m_ModelLoaders[MODE_CAP_SPHERE], texture);
            }
        }
        // the umbrella
        loader = &m_TextureLoaders[3];
        if (!IsReady(*loader)) {
            loader->Load(&item, heap, 3, 1, design, true, 0);
            loader->InitializeCgfx(&m_SetupAllocator, NULL, true);
        }
        if (IsReady(*loader)) {
            SetClothTexture(&m_ModelLoaders[MODE_UMBRELLA], loader->GetGraphicsFile().GetTextures(0));
        }
        // the easel
        loader = &m_TextureLoaders[2];
        if (!IsReady(*loader)) {
            loader->Load(&item, heap, 5, 1, design, true, 0);
            loader->InitializeCgfx(&m_SetupAllocator, NULL, true);
        }
        if (IsReady(*loader)) {
            SetClothTexture(&m_ModelLoaders[MODE_EASEL], loader->GetGraphicsFile().GetTextures(0));
        }
        // the shirt and the tops of the pro designs
        loader = &m_TextureLoaders[4];
        if (!IsReady(*loader)) {
            loader->Load(&item, heap, 0, 0, design, true, 0);
            loader->InitializeCgfx(&m_SetupAllocator, NULL, true);
        }
        if (IsReady(*loader)) {
            void* texture = loader->GetGraphicsFile().GetTextures(0);
            SetClothTexture(&m_ModelLoaders[MODE_SHIRT], texture);
            if (m_IsTailor) {
                SetClothTexture(&m_ModelLoaders[MODE_DRESS_SHORT], texture);
                SetClothTexture(&m_ModelLoaders[MODE_DRESS_LONG], texture);
                SetClothTexture(&m_ModelLoaders[MODE_DRESS_NONE], texture);
                SetClothTexture(&m_ModelLoaders[MODE_SHIRT_SHORT], texture);
                SetClothTexture(&m_ModelLoaders[MODE_SHIRT_LONG], texture);
                SetClothTexture(&m_ModelLoaders[MODE_SHIRT_NONE], texture);
            }
        }
    }
    if (isBouncing) {
        m_IsBouncing = isBouncing;
        m_BounceAngle = 0;
        m_BounceSpeed = BOUNCE_SPEED;
        m_BounceScale = BOUNCE_SCALE;
    }
    m_Offset = VEC3_ZERO;
}

// 0x002F5B94 (name after the RTTI)
BsMyDesignEditModel::BsMyDesignEditModel()
    : m_Angle(0), m_Mode(MODE_NONE), m_Offset(VEC3_ZERO), m_SetBoneIndex(-1), m_IsTailor(false), m_IsBouncing(false),
      m_BounceAngle(0), m_BounceSpeed(0), m_BounceScale(0.0f)
{
}

// 0x002F5DF8 slot 0x00
// 0x002F5CF0 (deleting dtor)
BsMyDesignEditModel::~BsMyDesignEditModel()
{
    // (only the members are destroyed)
}

// 0x007F1948
template oml::framework::Process* oml::framework::Process::Create<BsMyDesignEditModel>();

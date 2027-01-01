#include "Bs/dBsStrcCatalog.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsStrcCatalogExtern.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "field/field_Extern.h"
#include "g3d/g3d_System.h"
#include "hobj/hobj_Extern.h"
#include "nw/gfx/gfx_Model.h"
#include "nw/gfx/res/gfx_ResGraphicsFile.h"
#include "nw/gfx/res/gfx_ResModel.h"
#include "Other/dHeapInit.h"
#include "Other/dPWorkList.h"
#include "sead/seadExpHeap.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadMathCalcCommon.h"
#include "sead/seadSafeStringBase.h"
#include "sead/seadStringFormatter.h"
#include "ssys/ma/dFile.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvFgNameExtern.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvStrc.h"

// 0x009516B0
BsStrcCatalog* BsStrcCatalog::s_pInstance;

namespace {
// the light set of the models
const s32 LIGHT_SET_INDEX = 2;
// the scene of the models
const s32 SCENE_INDEX = 1;
// the size of the heaps
const u32 HEAP_SIZE = 0xA000;
const u32 TEXTURE_HEAP_SIZE = 0x6400;
// the heights of the base (field objects / the others)
const f32 FIELD_OBJECT_BASE_Y = -10.0f;
const f32 BASE_Y = -7.0f;
// the design that the custom design sign / the face-cutout standee get before one is chosen (SvMyDesign::LoadTemplate)
const u32 DESIGN_TEMPLATE_SIGN = 20;
const u32 DESIGN_TEMPLATE_STANDEE = 21;
// item::ResLoader::Load for the design of the custom design sign / the face-cutout standee
const u32 DESIGN_KIND_SIGN = 7;
const u32 DESIGN_KIND_STANDEE = 8;

// (inline) the model data of a model
inline const nw::gfx::res::ResModelData* GetResModel(g3d::Model* model)
{
    return model->GetModel()->GetResModel().ptr();
}

// (inline) the constant colors of all materials of a model become the default of the catalog
inline void ResetConstantColors(g3d::Model* model)
{
    const u32 count = GetResModel(model)->materials.count;
    for (u32 i = 0; i < count; i++) {
        nw::gfx::res::ResMaterialData* material =
            static_cast<nw::gfx::res::ResMaterialData*>(GetResModel(model)->materials.GetData(i));
        g3d::SetConstantColor(material, 0, -1, -1, -1, 0);
        g3d::SetConstantColor(material, 3, 0, 0, 0, -1);
    }
}
} // namespace

// 0x002270E0 slot 0x48
bool BsStrcCatalog::EndInitialize()
{
    g3d::ResourceLoader* shared = Func2B6AC4();
    m_StrcLut.InitializeCgfx(&m_Allocator, NULL, true);
    m_FieldObjLut.InitializeCgfx(&m_Allocator, NULL, true);
    m_BaseFile.InitializeCgfx(&m_Allocator, NULL, true);
    m_BaseFile.InitializeCgfx(&m_Allocator, shared, true);
    m_SmallBaseFile.InitializeCgfx(&m_Allocator, NULL, true);
    m_SmallBaseFile.InitializeCgfx(&m_Allocator, shared, true);
    m_BridgeBaseFile.InitializeCgfx(&m_Allocator, NULL, true);
    m_BridgeBaseFile.InitializeCgfx(&m_Allocator, shared, true);
    m_QuestionMarkFile.InitializeCgfx(&m_Allocator, NULL, true);
    m_QuestionMarkFile.InitializeCgfx(&m_Allocator, &m_FieldObjLut, true);
    m_Base.Create(nw::gfx::res::ResSceneObject(m_BaseFile.GetGraphicsFile().GetModels(0)), &m_Allocator, &m_Allocator, 0,
                  true, 1);
    m_SmallBase.Create(nw::gfx::res::ResSceneObject(m_SmallBaseFile.GetGraphicsFile().GetModels(0)), &m_Allocator,
                       &m_Allocator, 0, true, 1);
    m_BridgeBase.Create(nw::gfx::res::ResSceneObject(m_BridgeBaseFile.GetGraphicsFile().GetModels(0)), &m_Allocator,
                        &m_Allocator, 0, true, 1);
    m_QuestionMark.Create(nw::gfx::res::ResSceneObject(m_QuestionMarkFile.GetGraphicsFile().GetModels(0)), &m_Allocator,
                          &m_Allocator, 0, true, 1);
    if (m_QuestionMarkFile.GetGraphicsFile().GetTextureAnimsCount() > 0) {
        m_QuestionMarkMaterialAnim.Build(&m_QuestionMark,
                                         nw::anim::res::ResAnim(m_QuestionMarkFile.GetGraphicsFile().GetTextureAnims(0)),
                                         &m_Allocator, false);
        m_QuestionMark.SetMaterialAnim(&m_QuestionMarkMaterialAnim, 0);
        m_QuestionMarkMaterialAnim.SetFrame(0.0f);
        m_QuestionMarkMaterialAnim.SetSpeed(1.0f);
    }
    if (m_QuestionMarkFile.GetGraphicsFile().GetSkeletalAnimsCount() > 0) {
        m_QuestionMarkSkeletalAnim.Build(&m_QuestionMark,
                                         nw::anim::res::ResAnim(m_QuestionMarkFile.GetGraphicsFile().GetSkeletalAnims(0)),
                                         &m_Allocator, 0);
        m_QuestionMark.SetSkeletalAnim(&m_QuestionMarkSkeletalAnim);
        m_QuestionMarkSkeletalAnim.SetFrame(0.0f);
        m_QuestionMarkSkeletalAnim.SetSpeed(1.0f);
    }
    m_HasRegionTextures[0] = false;
    m_HasRegionTextures[1] = false;
    g3d::SetLightSetIndex(GetResModel(&m_Base), LIGHT_SET_INDEX);
    g3d::SetLightSetIndex(GetResModel(&m_SmallBase), LIGHT_SET_INDEX);
    g3d::SetLightSetIndex(GetResModel(&m_BridgeBase), LIGHT_SET_INDEX);
    g3d::SetLightSetIndex(GetResModel(&m_QuestionMark), LIGHT_SET_INDEX);
    s_pInstance = this;
    return true;
}

// 0x002274A4 (name is ours)
void BsStrcCatalog::Clear()
{
    for (u32 i = 0; i < 2; i++) {
        if (m_MaterialAnims[i].m_pAnimObject != NULL) {
            m_MaterialAnims[i].g3d::MaterialAnim::Finalize();
        }
        if (m_SkeletalAnims[i].m_pAnimObject != NULL) {
            m_SkeletalAnims[i].g3d::SkeletalAnim::Finalize();
        }
        if (m_Models[i].m_pNode != NULL) {
            m_Models[i].g3d::Model::Finalize();
        }
        if (m_SubModels[i].m_pNode != NULL) {
            m_SubModels[i].g3d::Model::Finalize();
        }
        m_ModelFiles[i].Unload();
        m_TextureFiles[i].Unload();
        m_RegionTextureFiles[i].Unload();
        m_DesignFiles[i].Release();
    }
    m_IsQuestionMark = false;
    m_Next = SLOT_NONE;
    m_Current = SLOT_NONE;
}

// 0x00227564 slot 0x44
oml::framework::Result BsStrcCatalog::UpdateInitialize()
{
    sead::Heap* heap = HeapInit::s_pStageHeap;
    bool isLoaded = m_StrcLut.LoadAsync(sead::SafeStringBase<char>("Strc/sobj/lut/Lut_sobj.bcres"), heap, 128);
    isLoaded &= m_FieldObjLut.LoadAsync(sead::SafeStringBase<char>("Strc/fobj/lut/Lut_fieldobj.bcres"), heap, 128);
    isLoaded &= m_BaseFile.LoadAsync(sead::SafeStringBase<char>("Strc/fobj/fobj_base/fobj_base.bcres"), heap, 128);
    isLoaded &= m_SmallBaseFile.LoadAsync(sead::SafeStringBase<char>("Strc/fobj/fobj_base_S/fobj_base_S.bcres"), heap, 128);
    isLoaded &= m_BridgeBaseFile.LoadAsync(
        sead::SafeStringBase<char>("Strc/fobj/fobj_base_bridge/fobj_base_bridge.bcres"), heap, 128);
    if (m_QuestionMarkFile.LoadAsync(sead::SafeStringBase<char>("Strc/fobj/fobj_hatena/fobj_hatena.bcres"), heap, 128) &
        isLoaded) {
        return oml::framework::RESULT_SUCCESS;
    }
    return oml::framework::RESULT_RETRY;
}

// 0x00227764 slot 0x40
bool BsStrcCatalog::StartInitialize()
{
    sead::Heap* heap = HeapInit::s_pStageHeap;
    m_Allocator.CreateExpHeap(HEAP_SIZE, heap, sead::SafeStringBase<char>("BsStrcCatalog"),
                              sead::Heap::HEAP_DIRECTION_FORWARD, false);
    m_TexAllocator.CreateExpHeap(TEXTURE_HEAP_SIZE, heap, sead::SafeStringBase<char>("BsStrcCatalogTex"),
                                 sead::Heap::HEAP_DIRECTION_FORWARD, false);
    return true;
}

// 0x002277FC slot 0x54
bool BsStrcCatalog::EndFinalize()
{
    if (m_QuestionMarkMaterialAnim.m_pAnimObject != NULL) {
        m_QuestionMarkMaterialAnim.g3d::MaterialAnim::Finalize();
    }
    if (m_QuestionMarkSkeletalAnim.m_pAnimObject != NULL) {
        m_QuestionMarkSkeletalAnim.g3d::SkeletalAnim::Finalize();
    }
    if (m_Base.m_pNode != NULL) {
        m_Base.g3d::Model::Finalize();
    }
    if (m_SmallBase.m_pNode != NULL) {
        m_SmallBase.g3d::Model::Finalize();
    }
    if (m_BridgeBase.m_pNode != NULL) {
        m_BridgeBase.g3d::Model::Finalize();
    }
    if (m_QuestionMark.m_pNode != NULL) {
        m_QuestionMark.g3d::Model::Finalize();
    }
    m_StrcLut.Unload();
    m_FieldObjLut.Unload();
    m_BaseFile.Unload();
    m_SmallBaseFile.Unload();
    m_BridgeBaseFile.Unload();
    m_QuestionMarkFile.Unload();
    m_TexAllocator.DestroyHeap();
    m_Allocator.DestroyHeap();
    return true;
}

// 0x002278D4 slot 0x50
oml::framework::Result BsStrcCatalog::UpdateFinalize()
{
    Clear();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002278E4 slot 0x4C
bool BsStrcCatalog::StartFinalize()
{
    s_pInstance = NULL;
    return true;
}

// 0x002278FC slot 0x30 | slot vf_0x30 of oml::framework::Process
oml::framework::Result BsStrcCatalog::Draw()
{
    if (m_Current < SLOT_NONE || m_IsQuestionMark) {
        u8* structures = m_Structures;
        f32 baseY;
        if (!m_IsQuestionMark && !IsBridgeStructure(structures[m_Current]) && Func5CAF84(structures[m_Current])) {
            baseY = FIELD_OBJECT_BASE_Y;
        } else {
            baseY = BASE_Y;
        }
        ssys::ma::Vec3 position;
        s16 rotation = 0;
        f32 scale;
        if (m_IsQuestionMark) {
            Func5CAD7C(&position, &rotation, &scale, STRUCTURE_DREAM_SUITE);
        } else {
            Func5CAD7C(&position, &rotation, &scale, structures[m_Current]);
        }
        position.x *= scale;
        position.y *= scale;
        position.z *= scale;
        position.x += 0.0f;
        position.y += baseY;
        position.z += 0.0f;
        nn::math::MTX34 matrix;
        matrix.m[0][0] = 1.0f;
        matrix.m[0][1] = 0.0f;
        matrix.m[0][2] = 0.0f;
        matrix.m[0][3] = position.x;
        matrix.m[1][0] = 0.0f;
        matrix.m[1][1] = 1.0f;
        matrix.m[1][2] = 0.0f;
        matrix.m[1][3] = position.y;
        matrix.m[2][0] = 0.0f;
        matrix.m[2][1] = 0.0f;
        matrix.m[2][2] = 1.0f;
        matrix.m[2][3] = position.z;
        ssys::ma::RotateX(&matrix, math::Angle16::Make(static_cast<u16>(rotation)));
        sead::Matrix34CalcCtr<f32>::scaleBases(matrix, scale, scale, scale);
        if (m_IsQuestionMark) {
            m_QuestionMark.UpdateAnims();
            m_QuestionMark.SetMatrix(matrix);
            m_QuestionMark.Update();
            m_QuestionMark.AddToScene(SCENE_INDEX);
        } else {
            if (m_SkeletalAnims[m_Current].m_pAnimObject != NULL || m_MaterialAnims[m_Current].m_pAnimObject != NULL) {
                m_Models[m_Current].UpdateAnims();
            }
            m_Models[m_Current].SetMatrix(matrix);
            m_Models[m_Current].Update();
            m_Models[m_Current].AddToScene(SCENE_INDEX);
            if (m_SubModels[m_Current].m_pNode != NULL) {
                m_SubModels[m_Current].SetMatrix(matrix);
                m_SubModels[m_Current].Update();
                m_SubModels[m_Current].AddToScene(SCENE_INDEX);
            }
        }
        matrix.m[0][0] = 1.0f;
        matrix.m[0][1] = 0.0f;
        matrix.m[0][2] = 0.0f;
        matrix.m[0][3] = 0.0f;
        matrix.m[1][0] = 0.0f;
        matrix.m[1][1] = 1.0f;
        matrix.m[1][2] = 0.0f;
        matrix.m[1][3] = baseY;
        matrix.m[2][0] = 0.0f;
        matrix.m[2][1] = 0.0f;
        matrix.m[2][2] = 1.0f;
        matrix.m[2][3] = 0.0f;
        sead::Matrix34CalcCtr<f32>::scaleBases(matrix, scale, scale, scale);
        if (!m_IsQuestionMark && IsBridgeStructure(structures[m_Current])) {
            m_BridgeBase.SetMatrix(matrix);
            m_BridgeBase.Update();
            m_BridgeBase.AddToScene(SCENE_INDEX);
        } else if (!m_IsQuestionMark && Func5CAF84(structures[m_Current])) {
            m_SmallBase.SetMatrix(matrix);
            m_SmallBase.Update();
            m_SmallBase.AddToScene(SCENE_INDEX);
        } else {
            m_Base.SetMatrix(matrix);
            m_Base.Update();
            m_Base.AddToScene(SCENE_INDEX);
        }
        // the model of the other slot goes when this one is shown
        const u32 other = 1 & ~m_Current;
        if (m_Models[other].m_pNode != NULL) {
            m_MaterialAnims[other].g3d::MaterialAnim::Finalize();
            m_SkeletalAnims[other].g3d::SkeletalAnim::Finalize();
            m_Models[other].g3d::Model::Finalize();
            m_SubModels[other].g3d::Model::Finalize();
            m_ModelFiles[other].Unload();
            m_TextureFiles[other].Unload();
            m_RegionTextureFiles[other].Unload();
            m_DesignFiles[other].Release();
            m_HasRegionTextures[other] = false;
            m_Next = SLOT_NONE;
            return oml::framework::RESULT_SUCCESS;
        }
    }
    if (m_Next != SLOT_NONE) {
        if (m_Next < SLOT_NONE) {
            const bool hasModel = m_Models[m_Next].m_pNode != NULL;
            if (m_HasSubModels[m_Next]) {
                if (m_SubModels[m_Next].m_pNode != NULL && hasModel) {
                    return oml::framework::RESULT_SUCCESS;
                }
            } else if (hasModel) {
                return oml::framework::RESULT_SUCCESS;
            }
        }
        LoadModel();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00227DBC (name is ours)
void BsStrcCatalog::LoadModel()
{
    u8* structures = m_Structures;
    sead::Heap* heap = HeapInit::s_pStageHeap;
    bool isLoaded = true;
    if (Func5CAF84(structures[m_Next])) {
        // a field object
        sead::FixedSafeString<64> modelPath;
        sead::FixedSafeString<64> texturePath;
        {
            sead::StringFormatter formatter(&modelPath);
            formatter.append("Strc/fobj/%s/%s.bcres")
                .append(Func5CA20C(structures[m_Next]))
                .append(Func5CA20C(structures[m_Next]))
                .flush();
        }
        {
            sead::StringFormatter formatter(&texturePath);
            formatter.append("Strc/fobj/%s/Textures/season00.bcres").append(Func5CA20C(structures[m_Next])).flush();
        }
        if (structures[m_Next] == STRUCTURE_CUSTOM_DESIGN_SIGN) {
            SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_SHIRT));
            item.Func304EA0(6, 0, Func27A5C0(GetGardenData()->strcData.stands));
            isLoaded = m_DesignFiles[m_Next].Load(&item, m_TexAllocator.m_pHeap, DESIGN_KIND_SIGN, 0, NULL, true, 0);
        } else if (structures[m_Next] == STRUCTURE_FACE_CUTOUT_STANDEE) {
            SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_CUSTOM_SHIRT));
            item.Func304EA0(6, 0, Func27A5C0(GetGardenData()->strcData.stands));
            isLoaded = m_DesignFiles[m_Next].Load(&item, m_TexAllocator.m_pHeap, DESIGN_KIND_STANDEE, 0, NULL, true, 0);
        }
        isLoaded &= m_ModelFiles[m_Next].Load(modelPath.getCString(), heap, 128);
        if (!(m_TextureFiles[m_Next].Load(texturePath.getCString(), heap, 128) & isLoaded)) {
            return;
        }
        m_ModelFiles[m_Next].InitializeCgfx(&m_Allocator, NULL, true);
        m_ModelFiles[m_Next].InitializeCgfx(&m_Allocator, &m_FieldObjLut, true);
        if (structures[m_Next] == STRUCTURE_CUSTOM_DESIGN_SIGN ||
            structures[m_Next] == STRUCTURE_FACE_CUTOUT_STANDEE) {
            m_DesignFiles[m_Next].InitializeCgfx(&m_Allocator, NULL, true);
            m_ModelFiles[m_Next].InitializeCgfx(&m_Allocator, &m_DesignFiles[m_Next], true);
        }
        m_TextureFiles[m_Next].InitializeCgfx(&m_Allocator, NULL, true);
        m_ModelFiles[m_Next].InitializeCgfx(&m_Allocator, &m_TextureFiles[m_Next], true);
        m_Models[m_Next].Create(nw::gfx::res::ResSceneObject(m_ModelFiles[m_Next].GetGraphicsFile().GetModels(0)),
                                &m_Allocator, &m_Allocator, 0, true, 1);
        if (m_ModelFiles[m_Next].GetGraphicsFile().GetTextureAnimsCount() > 0) {
            m_MaterialAnims[m_Next].Build(
                &m_Models[m_Next], nw::anim::res::ResAnim(m_ModelFiles[m_Next].GetGraphicsFile().GetTextureAnims(0)),
                &m_Allocator, false);
            m_Models[m_Next].SetMaterialAnim(&m_MaterialAnims[m_Next], 0);
            m_MaterialAnims[m_Next].SetFrame(0.0f);
            m_MaterialAnims[m_Next].SetSpeed(m_MaterialAnims[m_Next].m_PlayMode == g3d::FrameController::PLAY_MODE_LOOP ? 1.0f
                                                                                                                       : 0.0f);
        }
        if (m_ModelFiles[m_Next].GetGraphicsFile().GetSkeletalAnimsCount() > 0) {
            m_SkeletalAnims[m_Next].Build(
                &m_Models[m_Next], nw::anim::res::ResAnim(m_ModelFiles[m_Next].GetGraphicsFile().GetSkeletalAnims(0)),
                &m_Allocator, 0);
            m_Models[m_Next].SetSkeletalAnim(&m_SkeletalAnims[m_Next]);
            m_SkeletalAnims[m_Next].SetFrame(0.0f);
            m_SkeletalAnims[m_Next].SetSpeed(m_SkeletalAnims[m_Next].m_PlayMode == g3d::FrameController::PLAY_MODE_LOOP ? 1.0f
                                                                                                                       : 0.0f);
        }
        // the light of the field objects stays white
        const nw::gfx::res::ResModelData* model = GetResModel(&m_Models[m_Next]);
        const s32 index = model->materials.GetDic().GetIndex("m_light");
        if (index >= 0) {
            nw::gfx::res::ResMaterialData* material = static_cast<nw::gfx::res::ResMaterialData*>(
                GetResModel(&m_Models[m_Next])->materials.GetData(index));
            g3d::SetConstantColor(material, 0, -1, -1, -1, 0);
        }
        g3d::SetLightSetIndex(GetResModel(&m_Models[m_Next]), LIGHT_SET_INDEX);
        m_Current = m_Next;
        m_IsQuestionMark = false;
        return;
    }
    // a building
    sead::FixedSafeString<64> modelPath;
    sead::FixedSafeString<64> texturePath;
    sead::FixedSafeString<64> regionTexturePath;
    if (structures[m_Next] == STRUCTURE_TOWN_HALL_CLASSIC) {
        const u16 variant = Func6CBA2C();
        {
            sead::StringFormatter formatter(&modelPath);
            formatter.append("Strc/sobj/sobj_officeA%02d/sobj_officeA%02d.bcres")
                .appendValue(variant)
                .appendValue(variant)
                .flush();
        }
        {
            sead::StringFormatter formatter(&texturePath);
            formatter.append("Strc/sobj/sobj_officeA%02d/Textures/season00/season00.bcres").appendValue(variant).flush();
        }
    } else if (structures[m_Next] == STRUCTURE_STATION_CLASSIC) {
        const u16 variant = Func6CBA48();
        {
            sead::StringFormatter formatter(&modelPath);
            formatter.append("Strc/sobj/sobj_stationA%02d/sobj_stationA%02d.bcres")
                .appendValue(variant)
                .appendValue(variant)
                .flush();
        }
        {
            sead::StringFormatter formatter(&texturePath);
            formatter.append("Strc/sobj/sobj_stationA%02d/Textures/season00/season00.bcres").appendValue(variant).flush();
        }
    } else if (structures[m_Next] == STRUCTURE_RESET_CENTER) {
        {
            sead::StringFormatter formatter(&modelPath);
            formatter.append("Strc/sobj/sobj_reset_cls/sobj_reset_cls.bcres").flush();
        }
        {
            sead::StringFormatter formatter(&texturePath);
            formatter.append("Strc/sobj/sobj_reset_cls/Textures/season00/season00.bcres").flush();
        }
    } else {
        {
            sead::StringFormatter formatter(&modelPath);
            formatter.append("Strc/sobj/%s/%s.bcres")
                .append(Func5CA20C(structures[m_Next]))
                .append(Func5CA20C(structures[m_Next]))
                .flush();
        }
        {
            sead::StringFormatter formatter(&texturePath);
            formatter.append("Strc/sobj/%s/Textures/season00/season00.bcres").append(Func5CA20C(structures[m_Next])).flush();
        }
    }
    {
        sead::StringFormatter formatter(&regionTexturePath);
        formatter.append("Strc/sobj/%s/Textures/season00/season00%s.bcres")
            .append(Func5CA20C(structures[m_Next]))
            .append(GetRegionSuffix())
            .flush();
    }
    if (ssys::ma::File::IsExist(regionTexturePath)) {
        isLoaded = m_RegionTextureFiles[m_Next].Load(regionTexturePath.getCString(), heap, 128);
        m_HasRegionTextures[m_Next] = true;
    }
    isLoaded &= m_ModelFiles[m_Next].Load(modelPath.getCString(), heap, 128);
    if (!(m_TextureFiles[m_Next].Load(texturePath.getCString(), heap, 128) & isLoaded)) {
        return;
    }
    m_ModelFiles[m_Next].InitializeCgfx(&m_Allocator, NULL, true);
    m_ModelFiles[m_Next].InitializeCgfx(&m_Allocator, &m_StrcLut, true);
    m_TextureFiles[m_Next].InitializeCgfx(&m_Allocator, NULL, true);
    m_ModelFiles[m_Next].InitializeCgfx(&m_Allocator, &m_TextureFiles[m_Next], true);
    if (m_HasRegionTextures[m_Next]) {
        m_ModelFiles[m_Next].InitializeCgfx(&m_Allocator, &m_RegionTextureFiles[m_Next], true);
    }
    m_Models[m_Next].Create(nw::gfx::res::ResSceneObject(m_ModelFiles[m_Next].GetGraphicsFile().GetModels(0)),
                            &m_Allocator, &m_Allocator, 0, true, 1);
    if (m_ModelFiles[m_Next].GetGraphicsFile().GetTextureAnimsCount() > 0) {
        m_MaterialAnims[m_Next].Build(
            &m_Models[m_Next], nw::anim::res::ResAnim(m_ModelFiles[m_Next].GetGraphicsFile().GetTextureAnims(0)),
            &m_Allocator, false);
        m_Models[m_Next].SetMaterialAnim(&m_MaterialAnims[m_Next], 0);
        m_MaterialAnims[m_Next].SetFrame(0.0f);
        m_MaterialAnims[m_Next].SetSpeed(1.0f);
    }
    ResetConstantColors(&m_Models[m_Next]);
    if (m_ModelFiles[m_Next].GetGraphicsFile().m_pData->models.count > 1) {
        m_SubModels[m_Next].Create(nw::gfx::res::ResSceneObject(m_ModelFiles[m_Next].GetGraphicsFile().GetModels(1)),
                                   &m_Allocator, &m_Allocator, 0, true, 1);
        ResetConstantColors(&m_SubModels[m_Next]);
        g3d::SetLightSetIndex(GetResModel(&m_SubModels[m_Next]), LIGHT_SET_INDEX);
    }
    g3d::SetLightSetIndex(GetResModel(&m_Models[m_Next]), LIGHT_SET_INDEX);
    m_Current = m_Next;
    m_IsQuestionMark = false;
}

// 0x0022904C slot 0x24 | slot vf_0x24 of oml::framework::Process
oml::framework::Result BsStrcCatalog::Calc()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00229054 (name is ours)
void BsStrcCatalog::SetProject(u8 project)
{
    const u8 structure = Func5CAE10(project);
    u8* structures = m_Structures;
    bool isLoad;
    if ((m_Current == SLOT_NONE || structures[m_Current] != structure) && Func5CAF84(structure)) {
        isLoad = true;
    } else {
        isLoad = structure == STRUCTURE_POLICE_STATION_MODERN ||
                 structure == STRUCTURE_POLICE_STATION_CLASSIC || structure == STRUCTURE_CAFE ||
                 structure == STRUCTURE_RESET_CENTER || Func5CAD4C(structure) == 16 || Func5CAD4C(structure) == 17;
    }
    if (isLoad) {
        m_Next = m_Current == SLOT_NONE ? 0 : 1 & ~m_Current;
        structures[m_Next] = structure;
        if (structure == STRUCTURE_CUSTOM_DESIGN_SIGN) {
            SvDesignStand* stands = GetGardenData()->strcData.stands;
            stands[Func27A5C0(stands)].pattern.LoadTemplate(DESIGN_TEMPLATE_SIGN);
        } else if (structure == STRUCTURE_FACE_CUTOUT_STANDEE) {
            SvDesignStand* stands = GetGardenData()->strcData.stands;
            stands[Func27A5C0(stands)].pattern.LoadTemplate(DESIGN_TEMPLATE_STANDEE);
        }
        LoadModel();
    }
    if (structure == STRUCTURE_FORTUNE_SHOP || structure == STRUCTURE_DREAM_SUITE ||
        structure == STRUCTURE_MUSEUM) {
        m_QuestionMarkMaterialAnim.SetFrame(0.0f);
        m_QuestionMarkMaterialAnim.SetSpeed(1.0f);
        m_QuestionMarkSkeletalAnim.SetFrame(0.0f);
        m_QuestionMarkSkeletalAnim.SetSpeed(1.0f);
        m_IsQuestionMark = true;
    } else {
        m_IsQuestionMark = false;
    }
}

// 0x00229204
BsStrcCatalog::BsStrcCatalog() : m_Current(SLOT_NONE), m_Next(SLOT_NONE), m_IsQuestionMark(false)
{
}

// 0x002293A8 slot 0x00 | slot vf_0x00 of oml::framework::Process
// 0x00229398 (deleting dtor)
BsStrcCatalog::~BsStrcCatalog()
{
    // (only the members are destroyed)
}

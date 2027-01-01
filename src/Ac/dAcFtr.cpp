#include "Ac/dAcFtr.h"
#include "ssys/ma/dVec3.h"
#include "ftr/dFtrApi.h"

#include "Ac/dAcFtrExtern.h"
#include "graphic/dShadow.h"
#include "Ac/dAcPlayer.h"
#include <float.h>
#include <stdlib.h>
#include "Audio/dAudioObjFurnitureBase.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsFtrMgr_CommonResLoader.h"
#include "Bs/dBsFtrMgr_Preview.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgr_NpcPosGetCB.h"
#include "Camera/camera_Api.h"
#include "Camera/dCameraBase.h"
#include "Demo/demo_Api.h"
#include "event/event_Extern.h"
#include "Human/dHumanModel.h"
#include "Other/dSeadParticle.h"
#include "Other/dSeadParticleHandle.h"
#include "Other/dToolBankExtern.h"
#include "Other/dWorldCurve.h"
#include "Particle/dParticleId.h"
#include "Player/dPlayerApi.h"
#include "Player/player_Extern.h"
#include "Sc/dScStage.h"
#include "Sc/dScStageExtern.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundObjFurniture.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "bg/bg_Extern.h"
#include "fgobj/fgobj_Api.h"
#include "fgobj/fgobj_Extern.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/dFieldAttribute.h"
#include "field/field_Extern.h"
#include "g3d/g3d_System.h"
#include "item/item_Api.h"
#include "libms/FlowNodeBranch.h"
#include "libms/libms.h"
#include "nn/math/math_Api.h"
#include "netgame/netgame_Api.h"
#include "nw/ut/ut_Color8.h"
#include "nw/ut/ut_FloatColor.h"
#include "script/dIWord.h"
#include "script/dScriptExtern.h"
#include "script/dWordFix.h"
#include "sead/seadMathCalcCommon.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"

// a furniture actor appears (set by StartInitialize, cleared once the sound of the appearance has ended; the movement
// test of the actors reads it; name is ours)
// 0x00950350
bool g_IsFtrAppearing;

namespace {

// the units are being taken for the first time (StartInitialize; name is ours)
// 0x0094E680
bool s_IsFirstUnitUpdate;

// the frames the item flies before the furniture appears (BsFtrMgr::ThrowItem; name is ours)
// 0x008666E4
const u32 THROW_ITEM_FRAMES = 20;

// the shape of the item (ParamItemEntry::shape & 15; 5 and more count as SHAPE_1X1; inline in the original)
inline u8 GetShapeOf(const item::ParamItemEntry* entry)
{
    if (entry == NULL) {
        return AcFtr::SHAPE_1X1;
    }
    const u8 shape = entry->shape & 15;
    if (shape >= AcFtr::SHAPE_NUM) {
        return AcFtr::SHAPE_1X1;
    }
    return shape;
}

// the layer of the furniture (2 and more count as 0; inline in the original)
inline u8 GetLayerOf(const AcFtr* ftr)
{
    const u8 layer = ftr->m_Layer;
    if (layer >= 2) {
        return 0;
    }
    return layer;
}

// the turn of the furniture (on a parent: the turn of the parent and the turn against it; inline in the original)
inline u16 GetAngleOf(const AcFtr* ftr)
{
    const AcFtr* parent = static_cast<const AcFtr*>(ftr::GetFtrActors()->Get(ftr->m_ParentLink.index));
    if (parent == NULL) {
        return ftr->m_Rotation.y.value;
    }
    return parent->m_Rotation.y.value + ftr->m_ParentLink.angle;
}

// the shadow shape of the item (bits 2-3 of the byte 0x1B; GetShadowKind maps them)
inline u32 GetShadowShapeOf(const item::ParamItemEntry* entry)
{
    return (entry->unk_0x1B[0] >> 2) & 3;
}

// a translation matrix written in place (inline in the original)
inline void SetTranslationMatrix(nn::math::MTX34* out, f32 x, f32 y, f32 z)
{
    out->m[0][0] = 1.0f;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = x;
    out->m[1][0] = 0.0f;
    out->m[1][1] = 1.0f;
    out->m[1][2] = 0.0f;
    out->m[1][3] = y;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 1.0f;
    out->m[2][3] = z;
}

// the height of a wall item in a shop above its hang-up point
const f32 HANGUP_HEIGHT = 24.0f;

} // namespace

// 0x0083F6D4
const AcFtr::PlaceTypeInfo AcFtr::s_PlaceTypeInfos[BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN + 1] = {
    {STATE_IDLE, true},     // PLACE_TYPE_DEFAULT
    {STATE_APPEAR, false},  // PLACE_TYPE_DISPLAY
    {STATE_UNKNOWN_10, true}, // PLACE_TYPE_UNKNOWN_INVISIBLE
    {STATE_IDLE, false},    // PLACE_TYPE_DISPLAY_2
    {STATE_APPEAR, false},  // PLACE_TYPE_UNKNOWN
};

// the radius of the players and NPCs around a place (IsFreeOfActors)
// 0x0094E704
f32 AcFtr::s_ActorRadius = FdInfo::UNIT_WORLD_SIZE_XF * 0.33333334f;

// the environment textures of the metal remakes (gold, silver)
// 0x0094E70C
const char* const AcFtr::s_RemakeEnvTextures[2] = {"rmk_env_gold", "rmk_env_silver"};

// 0x0094E728
const char* const AcFtr::s_MaterialNames[MaterialDayNightList::ITEM_NUM] = {"mn_m", "wa_m", "wb_m", "fr_m", "tv_m"};

// --- the other globals of the file (built by the static initializer; nothing in the main program reads them)

// 0x0094E708
f32 g_Unknown94E708 = static_cast<f32>(static_cast<u16>(FdInfo::UNIT_WORLD_SIZE_XF * 0.2f));
// 0x009853F0
AcFtr::FtrUnitList g_Unknown9853F0;
// the corners of the shapes around their center (AcFtr::Shape; name is ours)
// 0x009854C8
ssys::ma::Vec3 g_FtrShapeCorners[AcFtr::SHAPE_NUM][4] = {
    {
        ssys::ma::Vec3(-FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, -FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
        ssys::ma::Vec3(-FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, -FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
    },
    {
        ssys::ma::Vec3(-FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, -FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
        ssys::ma::Vec3(-FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, -FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
    },
    {
        ssys::ma::Vec3(-FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, -FdInfo::UNIT_WORLD_SIZE_ZF),
        ssys::ma::Vec3(-FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, FdInfo::UNIT_WORLD_SIZE_ZF),
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, FdInfo::UNIT_WORLD_SIZE_ZF),
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, -FdInfo::UNIT_WORLD_SIZE_ZF),
    },
    {
        ssys::ma::Vec3(-(FdInfo::UNIT_WORLD_SIZE_XF + FdInfo::UNIT_WORLD_SIZE_HALF_XF), 0.0f,
                       -FdInfo::UNIT_WORLD_SIZE_ZF),
        ssys::ma::Vec3(-(FdInfo::UNIT_WORLD_SIZE_XF + FdInfo::UNIT_WORLD_SIZE_HALF_XF), 0.0f,
                       FdInfo::UNIT_WORLD_SIZE_ZF),
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF + FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, FdInfo::UNIT_WORLD_SIZE_ZF),
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF + FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, -FdInfo::UNIT_WORLD_SIZE_ZF),
    },
    {
        ssys::ma::Vec3(-(FdInfo::UNIT_WORLD_SIZE_XF + FdInfo::UNIT_WORLD_SIZE_HALF_XF), 0.0f,
                       -(FdInfo::UNIT_WORLD_SIZE_ZF + FdInfo::UNIT_WORLD_SIZE_HALF_ZF)),
        ssys::ma::Vec3(-(FdInfo::UNIT_WORLD_SIZE_XF + FdInfo::UNIT_WORLD_SIZE_HALF_XF), 0.0f,
                       FdInfo::UNIT_WORLD_SIZE_ZF + FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF + FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f,
                       FdInfo::UNIT_WORLD_SIZE_ZF + FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF + FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f,
                       -(FdInfo::UNIT_WORLD_SIZE_ZF + FdInfo::UNIT_WORLD_SIZE_HALF_ZF)),
    },
};
// 0x0094E714
ssys::ma::Vec3* g_FtrShapeCornerTable[AcFtr::SHAPE_NUM] = {
    g_FtrShapeCorners[AcFtr::SHAPE_1X1], g_FtrShapeCorners[AcFtr::SHAPE_2X1], g_FtrShapeCorners[AcFtr::SHAPE_2X2],
    g_FtrShapeCorners[AcFtr::SHAPE_3X2], g_FtrShapeCorners[AcFtr::SHAPE_3X3],
};

// the static initializer of the file (the globals above, AcFtr::s_ActorRadius)
// 0x00784318 (static initializer)

// 0x005782F8
void* AcFtr::operator new(size_t size) throw()
{
    if (BsFtrMgr::s_pInstance != NULL) {
        const u32 blockSize = BsFtrMgr::GetWorkPool()->m_BlockSize;
        void* p = BsFtrMgr::GetWorkPool()->Alloc();
        if (p != NULL) {
            memset(p, 0, blockSize);
        }
        return p;
    }
    return oml::framework::Process::operator new(size);
}

// 0x005782C0
void AcFtr::operator delete(void* p)
{
    if (BsFtrMgr::s_pInstance != NULL) {
        BsFtrMgr::GetWorkPool()->Free(p);
        return;
    }
    oml::framework::Process::operator delete(p);
}

// 0x00577F14
AcFtr::AcFtr()
    : ObjTalkRecept(this), m_FtrIndex(-1), m_IsAnimDirty(true), m_IsAnimEvaluated(false), m_pShadow(NULL),
      m_Layer(0), m_IndoorScale(1.0f), m_7BC(-1), m_7C0(VEC3_ZERO), m_7CC(VEC3_ZERO), m_7D8(VEC3_ZERO), m_7E4(0),
      m_7E6(0), m_7E8(0), m_Height(0.0f), m_7F0(0.0f), m_7F4(0), m_TopScale(0.0f), m_7FC(0), m_HeightMode(HEIGHT_MODE_NONE),
      m_BaseHeight(0.0f), m_FinalizeFrames(0)
{
    m_TargetAngle.value = 0;
    m_ParentLink.angle = 0;
    m_Children.num = 0;
    for (s32* p = m_Children.indices; p < m_Children.indices + Children::CHILD_NUM; p++) {
        *p = -1;
    }
    for (u32 i = 0; i < Slots::SLOT_NUM; i++) {
        Slot& slot = m_Slots.m_Items[i & 3];
        slot.item = SvFgName::s_Empty;
        slot.position.x = 0.0f;
        slot.position.y = 0.0f;
        slot.position.z = 0.0f;
        slot.index = 0;
        slot.objectIndex = -1;
    }
    m_Slots.m_IsSetup = false;
    m_TalkPosition.x = 0.0f;
    m_TalkPosition.y = 0.0f;
    m_TalkPosition.z = 0.0f;
    m_ShadowSize.x = 0.0f;
    m_ShadowSize.y = 0.0f;
    m_ShadowSize.z = 0.0f;
    m_IsLocked = false;
}

// 0x005781E4
// 0x005781A4 (deleting dtor)
// 0x00772E64 (thunk 104)
// 0x00772E24 (deleting thunk 104)
// 0x007755A4 (thunk 176)
// 0x00775564 (deleting thunk 176)
// 0x00776418 (thunk 300)
// 0x007763D8 (deleting thunk 300)
AcFtr::~AcFtr()
{
    // (only the members and the bases are destroyed)
}

// 0x0056ED34 slot 0x80
bool AcFtr::EndInitialize()
{
    bool result = PrepareResources();
    SetupResLoader();
    const math::Angle16 angle = {0};
    SetIndexOnly(GetUnitInfo(NULL, &angle));
    result |= OnPrepared();
    bool isBuilt;
    if (m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2) {
        ssys::ma::HeapAllocator* allocator = GetModelAllocator();
        if (!SetupRemake(allocator)) {
            isBuilt = false;
        } else {
            const nw::gfx::res::ResModelData* model = GetResModel(0);
            if (model == NULL) {
                isBuilt = false;
            } else {
                m_Model.Create(nw::gfx::res::ResSceneObject(const_cast<nw::gfx::res::ResModelData*>(model)), allocator,
                               allocator, 0, true, 2);
                if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
                    m_Model.SetScale(m_Scale);
                }
                if (m_CreateArg.item.IsName(SvFgName::NAME_WATER_BIRD)) {
                    m_Model.SortMeshes();
                }
                isBuilt = true;
            }
        }
    } else {
        isBuilt = true;
    }
    result |= isBuilt;
    result |= OnModelBuilt();
    if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent()) &&
        m_ResLoader.m_SetupResult != g3d::ResourceSet::SETUP_RESULT_NONE && m_ResLoader.m_GraphicsFile.IsValid()) {
        g3d::EnableFog(GetResModel(0));
    }
    UpdateModelMatrix();
    if (m_CreateArg.placeType <= BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN) {
        const PlaceTypeInfo& info = s_PlaceTypeInfos[m_CreateArg.placeType];
        m_IndoorScale = 1.0f;
        m_Flags &= ~(FLAG_VISIBLE_2 | FLAG_VISIBLE_3);
        if (info.flag) {
            m_Flags |= FLAG_VISIBLE_2 | FLAG_VISIBLE_3;
        }
        SetState(info.state);
    }
    AttachToParent();
    AddToParent();
    RegisterBg();
    GetDrawTranslation(&m_CenterPosition);
    SetupShadow();
    SetupLight();
    result |= SetupAudio();
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) &&
        m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        Field* field = FdInfo::GetCurrentField();
        BsFtrMgr::CreateFtrArg arg(m_CreateArg);
        SvFgName fg(SvFgName::s_Empty);
        if (field != NULL) {
            const SvFgName* placed = field->GetFg(arg.x, arg.y, arg.layer);
            if (placed != NULL) {
                fg = *placed;
            }
            if (Func2FE704(&fg, &m_CreateArg.item)) {
                goto placed;
            }
        }
        SetState(STATE_SOLD);
    placed:;
    }
    m_Flags |= FLAG_INITIALIZED;
    if (m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY) {
        m_Flags |= FLAG_UNKNOWN_1;
        if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
            g3d::SetLightSetIndex(GetResModel(0), 2);
        }
    }
    m_TalkPosition = m_Position;
    return result;
}

// 0x0056F0AC
bool AcFtr::IsCulled(const ssys::ma::Vec3* position)
{
    if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        return false;
    }
    if (BsCamera::s_pInstance == NULL) {
        return false;
    }
    if (m_pEntry != NULL && Func7491EC(m_pEntry)) {
        if (m_HeightMode == HEIGHT_MODE_ON_FTR) {
            return false;
        }
        const bool isLow = camera::IsWallAlphaLow(position, m_Rotation.y.value);
        return camera::IsBeyondDepthRotated2(position, g_FtrUnitWorldSizeX) | isLow;
    }
    if (m_pEntry == NULL || (m_pEntry->unk_0x1B[1] & 4)) {
        return camera::IsBeyondDepthRotated2(position, g_FtrUnitWorldSizeX);
    }
    return false;
}

// 0x0056F15C slot 0x20
bool AcFtr::CanCalc() const
{
    if (!Actor::CanCalc()) {
        return false;
    }
    return const_cast<AcFtr*>(this)->GetLayer() != LAYER_ON_FTR;
}

// 0x0056F190
void AcFtr::SetAudioKind(u32 kind)
{
    if (m_pAudio != NULL) {
        m_pAudio->SetKind(kind);
    }
}

// 0x0056F1AC slot 0x7C
oml::framework::Result AcFtr::UpdateInitialize()
{
    oml::framework::Result result = oml::framework::RESULT_SUCCESS;
    const u8 placeType = m_CreateArg.placeType;
    if (placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2) {
        return result;
    }
    if (!AudioObjFurnitureBase::IsLoadSignalOn()) {
        return oml::framework::RESULT_RETRY;
    }
    ssys::ma::HeapAllocator* allocator = GetModelAllocator();
    sead::Heap* heap = allocator->m_pHeap;
    if (heap == NULL) {
        return result;
    }
    const SvFgName* item = &m_CreateArg.item;
    if (placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_DEFAULT) {
        const bool isLoaded = LoadModel(item, heap);
        bool isRemakeLoaded = true;
        if (m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2 && item->Func76D664()) {
            sead::Heap* remakeHeap = allocator->m_pHeap;
            if (remakeHeap == NULL) {
                isRemakeLoaded = false;
            } else {
                if (Func76C5F8(item) == 1) {
                    isRemakeLoaded = m_RemakeTexLoaders[0].LoadBody(item, remakeHeap);
                }
                if (Func76A4E0(item) && !Func76D250(item)) {
                    BsFtrMgr::CreateFtrArg arg(m_CreateArg);
                    if (stage::GetCurrent() == stage::NAME_RECYCLE_SHOP && arg.x >= 10) {
                        isRemakeLoaded &= m_RemakeTexLoaders[1].LoadFabric(item, remakeHeap, true);
                    } else {
                        isRemakeLoaded &= m_RemakeTexLoaders[1].LoadFabric(item, remakeHeap, false);
                    }
                }
            }
        }
        if (!(LoadExtra(item, heap) & (isRemakeLoaded & isLoaded))) {
            result = oml::framework::RESULT_FAIL;
        }
        return result;
    }
    const bool isLoaded = LoadModelAsync(item, heap);
    bool isRemakeLoaded = true;
    if (m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2 && item->Func76D664()) {
        sead::Heap* remakeHeap = allocator->m_pHeap;
        if (remakeHeap != NULL) {
            if (Func76C5F8(item) == 1) {
                isRemakeLoaded = m_RemakeTexLoaders[0].LoadBodyAsync(item, remakeHeap);
            }
            if (Func76A4E0(item) && !Func76D250(item)) {
                BsFtrMgr::CreateFtrArg arg(m_CreateArg);
                if (stage::GetCurrent() == stage::NAME_RECYCLE_SHOP && arg.x >= 10) {
                    isRemakeLoaded &= m_RemakeTexLoaders[1].LoadFabricAsync(item, remakeHeap, true);
                } else {
                    isRemakeLoaded &= m_RemakeTexLoaders[1].LoadFabricAsync(item, remakeHeap, false);
                }
            }
        }
    }
    if (!(LoadExtraAsync(item, heap) & (isLoaded & isRemakeLoaded))) {
        return oml::framework::RESULT_RETRY;
    }
    if (m_ResLoader.IsLoadFailed()) {
        return oml::framework::RESULT_FAIL;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0056F4EC slot 0x78
bool AcFtr::StartInitialize()
{
    bool isPlaced = true;
    if (BsFtrMgr::s_pInstance != NULL) {
        g_IsFtrAppearing = true;
    }
    m_Flags |= FLAG_UNKNOWN_10 | FLAG_UNKNOWN_12;
    m_UnitZ = -1;
    m_UnitX = -1;
    const BsFtrMgr::CreateFtrArg* arg = reinterpret_cast<const BsFtrMgr::CreateFtrArg*>(GetArg());
    const item::ParamItemEntry* entry = item::GetParamItemEntry(arg->item);
    const u8* roomParam = Func5360C8(&arg->item);
    stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent());
    m_CreateArg = *arg;
    m_Layer = m_CreateArg.layer;
    m_pEntry = entry;
    m_pRoomParam = roomParam;
    m_CreateArg.item.ClearOrientationIfFurniture();
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) &&
        m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        isPlaced =
            FdInfo::GetCurrentField()->PlaceItem(m_CreateArg.item, m_CreateArg.x, m_CreateArg.y, m_CreateArg.layer);
    }
    const math::Angle16Vec3 rotation = {{0}, {static_cast<u16>(m_CreateArg.rotation << 14)}, {0}};
    m_Rotation = rotation;
    m_PreviewAngle.value = 0xF1C7;
    m_PreviewItem = SvFgName(GetFtrPreview()->m_Name);
    m_ParentLink.index = -1;
    ssys::ma::Vec3 position;
    CalcPosition(&position);
    m_Position = position;
    InitHangupPosition();
    m_AlignOffset2X1.x = 0.0f;
    m_AlignOffset2X1.y = 0.0f;
    m_AlignOffset2X1.z = 0.0f;
    m_AlignOffset3X2.x = 0.0f;
    m_AlignOffset3X2.y = 0.0f;
    m_AlignOffset3X2.z = 0.0f;
    if (GetLayer() == LAYER_FLOOR) {
        if (GetShape() == SHAPE_2X1) {
            if (m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
                m_AlignOffset2X1.x = FdInfo::UNIT_WORLD_SIZE_HALF_XF;
            }
        } else if (GetShape() == SHAPE_3X2) {
            if (m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
                m_AlignOffset3X2.x = FdInfo::UNIT_WORLD_SIZE_HALF_XF;
            }
        }
    }
    m_Scale.x = 1.0f;
    m_Scale.y = 1.0f;
    m_Scale.z = 1.0f;
    if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        f32 scale = 1.0f;
        if (roomParam != NULL) {
            scale = roomParam[1] * 0.01f;
        }
        m_Scale.x = scale;
        m_Scale.y = scale;
        m_Scale.z = scale;
    } else {
        m_FtrIndex = ftr::GetFtrActors()->Add(this);
    }
    const u8 placeType = m_CreateArg.placeType;
    bool isOn = true;
    if (stage::IsHutOfBorrowingRace(stage::GetCurrent()) && GetLightKind() != LIGHT_KIND_NONE) {
        isOn = false;
    } else if (placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY ||
               placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2 ||
               placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        if (m_pEntry != NULL) {
            isOn = !Func749260(m_pEntry);
        }
    } else if (placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN) {
        isOn = false;
    } else {
        s32 x;
        s32 z;
        const math::Angle16 angle = {0};
        if (GetPlacedUnit(&x, &z, NULL, &angle)) {
            isOn = Func583604(x, z, GetLayer(), stage::GetCurrent());
        }
    }
    m_WasOn = isOn;
    m_IsOn = isOn;
    s_IsFirstUnitUpdate = true;
    UpdateUnits(placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY
                    ? !stage::IsKind(stage::KIND_OUTDOOR_OTHER, stage::GetCurrent())
                    : false,
                NULL, math::Angle16::Make(0), false);
    s_IsFirstUnitUpdate = false;
    bool isModelBankAllocated = true;
    if (placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2 && BsFtrMgr::s_pInstance != NULL) {
        isModelBankAllocated = BsFtrMgr::s_pInstance->m_ModelBanks.Alloc(&m_ModelHandle);
    }
    isModelBankAllocated &= isPlaced;
    bool isSoundBankAllocated = true;
    ScStage* scene = stage::GetScene();
    if (scene != NULL) {
        isSoundBankAllocated = scene->m_FtrSoundBanks.Alloc(&m_SoundHandle);
    }
    isSoundBankAllocated &= isModelBankAllocated;
    m_CanSwitch = placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE;
    isSoundBankAllocated &= OnStartInitialize();
    if (m_CanSwitch && stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        Func1501C8(this);
    }
    return isSoundBankAllocated;
}

// 0x0056F9C0
void AcFtr::SetupLight()
{
    m_Flags |= FLAG_LIGHT;
    if (!IsLightOn()) {
        return;
    }
    const stage::Name stage = stage::GetCurrent();
    if (stage::IsKind(stage::KIND_NPC_HOUSE, stage)) {
        m_CanSwitch = false;
        const s32 index = stage::GetNpcHouseIndex(stage::GetCurrent());
        SvGardenPlus* plus = GetGardenPlus();
        const SvNpc* npc = static_cast<const SvNpc*>(event::Func300928(&plus->data.npcData.villagers.npcs, index));
        const bool isAtHome = npc != NULL && npc->unk_0x250F == 2;
        m_WasOn = isAtHome;
        m_IsOn = isAtHome;
    } else if (stage::IsHutOfBorrowingRace(stage) ||
               stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage::GetCurrent())) {
        m_CanSwitch = false;
    }
    nw::gfx::res::ResModel model(const_cast<nw::gfx::res::ResModelData*>(GetResModel(0)));
    const char* name = "lp_m";
    if (!model.FindMaterial(name).IsValid()) {
        name = "lp_m_f";
        if (!model.FindMaterial(name).IsValid()) {
            name = "lp_m_b";
            if (!model.FindMaterial(name).IsValid()) {
                return;
            }
        }
    }
    bool isNight = m_IsOn;
    if (GetLightKind() == 3) {
        isNight = true;
    }
    m_Light.Setup(GetResModel(0), name, isNight);
    if (!BsFtrMgr::IsHouseStage() && !stage::IsKind(stage::KIND_NPC_HOUSE, stage)) {
        return;
    }
    env::CountLightFurniture(stage::GetCurrent());
    if (!isNight) {
        return;
    }
    m_Light.m_DayNight.Set(isNight, true, GetLightKind() == LIGHT_KIND_UNKNOWN_1);
    env::TurnOnLamp(Func769540(&m_CreateArg.item), m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY,
               stage, false, false);
}

// 0x0056FC8C slot 0x38
void AcFtr::OnNotify()
{
    m_Flags |= FLAG_NOTIFIED;
}

// 0x0056FCA0
void AcFtr::UpdateShadow(const ssys::ma::Vec3* position)
{
    if (!(m_Flags & FLAG_SHADOW)) {
        return;
    }
    if (!(m_Flags & FLAG_VISIBLE_3) || m_HeightMode == HEIGHT_MODE_ON_FTR) {
        return;
    }
    if (m_State == STATE_ROTATE || m_State == STATE_PUSH || m_State == STATE_PULL || (m_Flags & FLAG_NO_UNITS) ||
        (m_Flags & FLAG_SHADOW_DIRTY)) {
        m_Flags &= ~FLAG_SHADOW_DIRTY;
        if (m_pShadow == NULL) {
            return;
        }
        m_pShadow->SetOnGround(position, m_Rotation.y.value, false, GetShadowKind(), m_ShadowSize.x, m_ShadowSize.z,
                               position->y);
    }
    if (m_pShadow != NULL) {
        m_pShadow->AddToList();
    }
}

// 0x0056FD94 slot 0xCC
void AcFtr::AddToScene()
{
    if (GetLayer() == LAYER_ON_FTR) {
        ssys::ma::Vec3 scale(m_Scale.x * m_TopScale, m_Scale.y * m_TopScale, m_Scale.z * m_TopScale);
        m_Model.SetScale(scale);
    } else {
        m_Model.SetScale(m_Scale);
    }
    m_Model.AddToScene(m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE ? 1 : 0);
}

// 0x0056FE34
u32 AcFtr::GetUnitInfo(const ssys::ma::Vec3* offset, const math::Angle16* angle)
{
    const stage::Name stage = stage::GetCurrent();
    if (stage::IsKind(stage::KIND_VILLAGE, stage) || stage::IsKind(stage::KIND_DOWNTOWN, stage) ||
        stage::IsKind(stage::KIND_UNKNOWN_30, stage) || stage::IsKind(stage::KIND_CLUB, stage) ||
        stage::IsKind(stage::KIND_AUTO_CAMP, stage)) {
        return (ftr::GetFtrActors()->GetIndex(this) & 0x1FF) | (stage << 9);
    }
    if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        return 49 | (stage << 9) | 0x20000;
    }
    if (!stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        return 0;
    }
    s32 x;
    s32 z;
    if (!GetPlacedUnit(&x, &z, offset, angle)) {
        return stage;
    }
    u32 info = (x & 0xF) | ((z << 4) & 0xF0);
    info = (info & ~0x100) | ((GetLayer() << 8) & 0x100);
    info &= ~0x1FE00;
    return info | (stage << 9);
}

// 0x0056FF7C
bool AcFtr::SetupRemake(nw::os::IAllocator* allocator)
{
    if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2) {
        return true;
    }
    SvFgName item(m_CreateArg.item);
    bool result = true;
    if (!item.Func76D664()) {
        return result;
    }
    nw::gfx::res::ResModel model(const_cast<nw::gfx::res::ResModelData*>(GetResModel(0)));
    if (!model.IsValid()) {
        return false;
    }
    if (Func769B88(&item)) {
        switch (Func76C5F8(&item)) {
        case REMAKE_KIND_GEM: {
            nw::gfx::res::ResMaterial material = model.FindMaterial("m_b_j");
            if (material.IsValid()) {
                g3d::SetConstantColor(material.ptr(), *Func76CBAC(&item), 0);
            }
            break;
        }
        case REMAKE_KIND_METAL: {
            nw::gfx::res::ResMaterial material = model.FindMaterial("m_b_j");
            if (material.IsValid()) {
                const char* name = s_RemakeEnvTextures[Func76CF84(&item) & 1];
                nw::gfx::res::ResTexture texture(BsFtrMgr::GetCommonResLoader()->m_GraphicsFile.ptr()->textures.GetData(name));
                if (texture.IsValid()) {
                    g3d::SetTexture(material, "env_mtl", texture);
                }
            }
            break;
        }
        default: {
            if (m_RemakeTexLoaders[0].IsLoadFailed()) {
                break;
            }
            nw::gfx::res::ResMaterial material = model.FindMaterial("m_b");
            if (m_pEntry != NULL && GetLightKind() != LIGHT_KIND_NONE && !material.IsValid()) {
                material = model.FindMaterial("lp_m_b");
            }
            if (!material.IsValid()) {
                break;
            }
            m_RemakeTexLoaders[0].InitializeCgfx(allocator, NULL, true);
            m_ResLoader.InitializeCgfx(allocator, &m_RemakeTexLoaders[0], true);
            nw::gfx::res::ResTexture texture(m_RemakeTexLoaders[0].m_GraphicsFile.ptr()->textures.GetData(0));
            if (texture.IsValid()) {
                g3d::SetTexture(material, "base_00", texture);
            }
            break;
        }
        }
    }
    if (Func76A4E0(&item)) {
        if (m_RemakeTexLoaders[0].IsLoadFailed()) {
            return result;
        }
        nw::gfx::res::ResMaterial material = model.FindMaterial("m_f");
        if (m_pEntry != NULL && GetLightKind() != LIGHT_KIND_NONE && !material.IsValid()) {
            material = model.FindMaterial("lp_m_f");
        }
        if (!material.IsValid()) {
            return result;
        }
        if (Func76D250(&item)) {
            g3d::SetConstantColor(material.ptr(), 2, -1, -1, -1, 0);
        } else {
            g3d::SetConstantColor(material.ptr(), 2, -1, -1, -1, 255);
            if (!m_RemakeTexLoaders[1].IsLoadFailed()) {
                m_RemakeTexLoaders[1].InitializeCgfx(allocator, NULL, true);
                m_ResLoader.InitializeCgfx(allocator, &m_RemakeTexLoaders[1], true);
                nw::gfx::res::ResTexture texture(m_RemakeTexLoaders[1].m_GraphicsFile.ptr()->textures.GetData(0));
                g3d::SetTexture(material, "fabric_00", texture);
            }
        }
    }
    return result;
}

// 0x0057039C slot 0x104
// 0x00570394 (thunk 176)
// 0x007763D0 (thunk 300)
s32 AcFtr::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = ObjTalkRecept::OnBranch(index, node);
    if (result != 0) {
        return result;
    }
    if (node.GetId() != BRANCH_FURNITURE) {
        return result;
    }
    switch (node.GetParam()) {
    case BRANCH_FURNITURE_IS_PLAYING: {
        SvFgName item(SvFgName::s_Empty);
        SvFgName otherItem(SvFgName::s_Empty);
        BsFtrMgr::GetTalkItems(&item, &otherItem);
        SvFgName word(otherItem);
        if (word.IsEmpty()) {
            word = item;
        }
        *index = !(IsAudio() && m_IsOn);
        if (*index == 0) {
            SetItemWordForStage(&word, 0);
        }
        return 1;
    }
    case BRANCH_FURNITURE_TWO_ITEMS: {
        SvFgName item(SvFgName::s_Empty);
        SvFgName otherItem(SvFgName::s_Empty);
        BsFtrMgr::GetTalkItems(&item, &otherItem);
        *index = otherItem.IsEmpty();
        SetItemWordForStage(&item, 0);
        if (*index == 0) {
            SetItemWordForStage(&otherItem, 1);
        }
        return 1;
    }
    default:
        *index = 0;
        return 1;
    }
}

// 0x00570550
bool AcFtr::CanRotate(const math::Angle16* angle, bool isOnTable)
{
    if (isOnTable && GetLayer() == LAYER_ON_FTR) {
        if (GetShape() == SHAPE_1X1) {
            return true;
        }
        return CanRotateOnTable(angle);
    }
    return CanPlaceAt(NULL, angle, isOnTable);
}

// 0x005705BC
bool AcFtr::CanRotateOnTable(const math::Angle16* angle)
{
    Field* field = FdInfo::GetCurrentField();
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (field == NULL || player == NULL) {
        return false;
    }
    if (m_State != STATE_IDLE || m_IsLocked) {
        return false;
    }
    if (!ftr::CanArrange()) {
        return false;
    }
    if (GetLayer() != LAYER_ON_FTR) {
        return true;
    }
    if (static_cast<s16>(angle->value) == -0x8000) {
        return true;
    }
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, m_Position);
    const s32 area = ftr::GetUnitMap()->GetIndex(x, z, 0);
    if (area < 0) {
        return false;
    }
    FtrUnitList current;
    FtrUnitList rotated;
    FtrUnitList halfway;
    const math::Angle16 zero = {0};
    GetUnits(&current, NULL, &zero, NULL);
    RemoveUnits(false, false);
    GetUnits(&rotated, NULL, angle, NULL);
    math::Angle16 half = {static_cast<u16>(angle->value >> 1)};
    GetUnits(&halfway, NULL, &half, NULL);
    for (u32 i = 0; i < rotated.num; i++) {
        const s32 unitX = rotated.units[i].x;
        const s32 unitZ = rotated.units[i].z;
        if (ftr::GetUnitMap()->GetIndex(unitX, unitZ, 0) != area) {
            goto fail;
        }
        const s32 halfX = halfway.units[i].x;
        const s32 halfZ = halfway.units[i].z;
        if (ftr::GetUnitMap()->GetIndex(halfX, halfZ, 0) != area) {
            goto fail;
        }
        const SvFgName* fg = field->GetFg(halfX, halfZ, 1);
        if (fg != NULL && !fg->IsEmpty()) {
            goto fail;
        }
        if (m_pEntry == NULL || (m_pEntry->unk_0x1B[1] & 4)) {
            if (ftr::IsNextToWallItem(halfX, halfZ)) {
                goto fail;
            }
        }
        fg = field->GetFg(unitX, unitZ, 1);
        if (fg != NULL && !fg->IsEmpty()) {
            goto fail;
        }
        if (!Func3000E8(unitX, unitZ)) {
            goto fail;
        }
    }
    UpdateUnits(false, NULL, math::Angle16::Make(0), false);
    return true;
fail:
    UpdateUnits(false, NULL, math::Angle16::Make(0), false);
    return false;
}

// 0x0057087C
void AcFtr::AddToParent()
{
    if (GetLayer() != LAYER_ON_FTR) {
        return;
    }
    BsFtrMgr::CreateFtrArg arg(m_CreateArg);
    AcFtr* below = static_cast<AcFtr*>(ftr::GetUnitMap()->GetActor(arg.x, arg.y, 0));
    if (below == NULL || below->GetLayer() != LAYER_FLOOR) {
        return;
    }
    if (ftr::GetFtrActors()->GetIndex(below) != m_ParentLink.index) {
        return;
    }
    const s32 self = ftr::GetFtrActors()->GetIndex(this);
    Children& children = below->m_Children;
    for (s32* p = children.indices; p < children.indices + Children::CHILD_NUM; p++) {
        if (*p == self) {
            return;
        }
    }
    if (children.num >= Children::CHILD_NUM) {
        return;
    }
    for (s32* p = children.indices; p < children.indices + Children::CHILD_NUM; p++) {
        if (*p < 0) {
            *p = ftr::GetFtrActors()->GetIndex(this);
            children.num++;
            return;
        }
    }
}

// 0x005709D0
void AcFtr::RemoveFromParent()
{
    if (GetLayer() != LAYER_ON_FTR) {
        return;
    }
    BsFtrMgr::CreateFtrArg arg(m_CreateArg);
    s32 x;
    s32 z;
    const math::Angle16 angle = {0};
    GetPlacedUnit(&x, &z, NULL, &angle);
    AcFtr* below = static_cast<AcFtr*>(ftr::GetUnitMap()->GetActor(x, z, 0));
    if (below == NULL || below->GetLayer() != LAYER_FLOOR) {
        return;
    }
    if (ftr::GetFtrActors()->GetIndex(below) != m_ParentLink.index) {
        return;
    }
    const s32 self = ftr::GetFtrActors()->GetIndex(this);
    Children& children = below->m_Children;
    for (s32* p = children.indices; p < children.indices + Children::CHILD_NUM; p++) {
        if (*p == self) {
            *p = -1;
            children.num--;
            return;
        }
    }
}

// 0x00570B10 slot 0x8C
bool AcFtr::EndFinalize()
{
    if ((m_pEntry == NULL || !Func7491EC(m_pEntry)) && (m_pRoomParam == NULL || !(m_pRoomParam[4] & 4))) {
        if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
            goto destroyModel;
        }
        bgcheck::MoveBg::Remove();
    }
    if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2) {
        goto unregister;
    }
destroyModel:
    m_SkeletalAnim.Finalize();
    m_MaterialAnim.Finalize();
    m_VisibilityAnim.Finalize();
    m_Model.Finalize();
    OnEndFinalize();
    m_ResLoader.Unload();
    m_RemakeTexLoaders[0].Release();
    m_RemakeTexLoaders[1].Release();
    BsFtrMgr::s_pInstance->m_ModelBanks.Free(&m_ModelHandle);
    if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        goto light;
    }
unregister:
    ftr::GetFtrActors()->Remove(this);
light:
    if (IsLightOn() && (BsFtrMgr::IsHouseStage() || stage::IsKind(stage::KIND_NPC_HOUSE, stage::GetCurrent())) &&
        (m_IsOn || GetLightKind() == 3)) {
        env::TurnOffLamp(Func769540(&m_CreateArg.item), m_State != STATE_SOLD, stage::GetCurrent(), true);
    }
    if (m_pShadow != NULL) {
        graphic::FreeShadow(m_pShadow);
        m_pShadow = NULL;
    }
    stage::GetScene()->m_FtrSoundBanks.Free(&m_SoundHandle);
    return true;
}


// (inline in UpdateLight and MaterialDayNight::Setup)
inline void AcFtr::MaterialDayNight::Update()
{
    m_DayNight.Update();
    if (m_pMaterial != NULL) {
        const nw::ut::FloatColor color(1.0f, 1.0f, 1.0f, m_DayNight.m_Value);
        g3d::SetConstantColor(m_pMaterial, color, 3);
    }
}

// 0x00570D28
void AcFtr::UpdateRotation()
{
    const bool isFast = m_Flags >> 15;
    if (m_RotateWait != 0) {
        if (--m_RotateWait == 0) {
            OnRotateEnd();
            if (CanCarry()) {
                for (u32 i = 0; i < m_UnitList.num; i++) {
                    AcFtr* ftr = static_cast<AcFtr*>(
                        ftr::GetUnitMap()->GetActor(m_UnitList.units[i].x, m_UnitList.units[i].z, 1));
                    if (ftr != NULL) {
                        ftr->OnRotateEnd();
                    }
                }
            }
        }
        return;
    }
    const bool isLeft = static_cast<s16>(m_TargetAngle.value - m_Rotation.y.value) < 0;
    OnRotate(isLeft);
    if (CanCarry()) {
        FtrUnitList list;
        const math::Angle16 zero = {0};
        GetUnits(&list, NULL, &zero, NULL);
        for (u32 i = 0; i < list.num; i++) {
            AcFtr* ftr = static_cast<AcFtr*>(ftr::GetUnitMap()->GetActor(list.units[i].x, list.units[i].z, 1));
            if (ftr != NULL) {
                ftr->OnRotate(isLeft);
            }
        }
    }
    s16 angle = m_Rotation.y.value;
    const bool isDone = ssys::ma::ChaseAngle(&angle, m_TargetAngle.value, isFast ? 0xAAA : 0x555);
    const math::Angle16Vec3 rotation = {m_Rotation.x, {static_cast<u16>(angle)}, m_Rotation.z};
    m_Rotation = rotation;
    if (!isDone) {
        return;
    }
    m_UnitZ = -1;
    m_UnitX = -1;
    if (CanCarry()) {
        FtrUnitList list;
        const math::Angle16 zero = {0};
        GetUnits(&list, NULL, &zero, NULL);
        for (u32 i = 0; i < list.num; i++) {
            AcFtr* ftr = static_cast<AcFtr*>(ftr::GetUnitMap()->GetActor(list.units[i].x, list.units[i].z, 1));
            if (ftr != NULL) {
                ftr->m_UnitZ = -1;
                ftr->m_UnitX = -1;
            }
        }
    }
    if (isFast) {
        const ssys::ma::Vec3 position = Func1501D0(this, 0);
        Func1501D8(this, &position, m_7E6, 0);
    }
    SetState(STATE_IDLE);
    m_Slots.Release(this);
    if (IsHutOfFossilTour(stage::GetCurrent()) && IsSameInPreviousStage()) {
        PlayFossilRight();
    }
}

// 0x0057102C
void AcFtr::UpdateLight()
{
    if (IsLightOn() && BsFtrMgr::IsHouseStage() && GetLightKind() != 3) {
        if (m_Light.m_DayNight.Set(m_IsOn, true, GetLightKind() == LIGHT_KIND_UNKNOWN_1)) {
            const u8 index = Func769540(&m_CreateArg.item);
            const stage::Name stage = stage::GetCurrent();
            if (m_IsOn) {
                env::TurnOnLamp(index, false, stage, true, GetLightKind() == LIGHT_KIND_UNKNOWN_1);
            } else {
                env::TurnOffLamp(index, false, stage, true);
            }
        }
    }
    m_Light.Update();
}

// 0x005711E4
f32 AcFtr::GetAnimFrame()
{
    if (m_SkeletalAnim.GetAnimObject() != NULL) {
        return m_SkeletalAnim.GetFrame();
    }
    if (m_MaterialAnim.GetAnimObject() != NULL) {
        return m_MaterialAnim.GetFrame();
    }
    if (m_VisibilityAnim.GetAnimObject() != NULL) {
        return m_VisibilityAnim.GetFrame();
    }
    return 0.0f;
}

// 0x00571234
FtrModelBank* AcFtr::GetModelBank()
{
    return BsFtrMgr::s_pInstance->m_ModelBanks.GetBank(&m_ModelHandle);
}

// 0x005712A0 slot 0xD8
const nw::gfx::res::ResModelData* AcFtr::GetResModel(s32 index)
{
    return static_cast<const nw::gfx::res::ResModelData*>(m_ResLoader.m_GraphicsFile.GetModels(index));
}

// 0x005712D8
bool AcFtr::UpdateAnims(f32 speed, u32 mask)
{
    const bool isSpeedSet = speed != -10.0f;
    if (m_Model.m_pNode == NULL) {
        return true;
    }
    bool isFinished = true;
    if ((mask & 1) && m_SkeletalAnim.GetAnimObject() != NULL) {
        isFinished = m_SkeletalAnim.IsFinished();
        if (isSpeedSet) {
            m_SkeletalAnim.SetSpeed(speed);
        }
    }
    if ((mask & 14) && m_MaterialAnim.GetAnimObject() != NULL) {
        isFinished &= m_MaterialAnim.IsFinished();
        if (isSpeedSet) {
            m_MaterialAnim.SetSpeed(speed);
        }
    }
    if ((mask & 16) && m_VisibilityAnim.GetAnimObject() != NULL) {
        isFinished &= m_VisibilityAnim.IsFinished();
        if (isSpeedSet) {
            m_VisibilityAnim.SetSpeed(speed);
        }
    }
    m_Model.UpdateAnimFrames();
    m_IsAnimDirty = true;
    return isFinished;
}

// 0x005713D0
bool AcFtr::SetStateSold(u32)
{
    // (falls into SetState)
    return SetState(STATE_SOLD);
}

// 0x005713D8
bool AcFtr::SetState(u32 state)
{
    if (state >= STATE_NUM) {
        return false;
    }
    if (!(this->*s_BeginFuncs[state])()) {
        return false;
    }
    m_State = state;
    return true;
}

// 0x00571438 slot 0xD0
void AcFtr::UpdateModelMatrix()
{
    nn::math::MTX34 mtx;
    if (m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        const math::Angle16 zero = {0};
        GetDrawMatrix(&mtx, NULL, &zero);
        const math::Angle16 zero2 = {0};
        GetMatrix(&m_Mtx, NULL, &zero2, false);
    } else {
        // the preview turns
        mtx.m[0][0] = 1.0f;
        mtx.m[0][1] = 0.0f;
        mtx.m[0][2] = 0.0f;
        mtx.m[0][3] = m_Position.x;
        mtx.m[1][0] = 0.0f;
        mtx.m[1][1] = 1.0f;
        mtx.m[1][2] = 0.0f;
        mtx.m[1][3] = m_Position.y;
        mtx.m[2][0] = 0.0f;
        mtx.m[2][1] = 0.0f;
        mtx.m[2][2] = 1.0f;
        mtx.m[2][3] = m_Position.z;
        ssys::ma::RotateY(&mtx, m_PreviewAngle);
        if (m_pEntry == NULL || !Func7491EC(m_pEntry)) {
            m_PreviewAngle.value += 0x100;
        }
    }
    if (m_Model.m_pNode != NULL) {
        m_Model.SetMatrix(mtx);
        if (m_IsAnimDirty | m_IsAnimEvaluated) {
            m_Model.EvaluateAnims();
            if (m_IsAnimEvaluated) {
                m_IsAnimEvaluated = false;
            } else if (m_IsAnimDirty) {
                m_IsAnimDirty = false;
                m_IsAnimEvaluated = true;
            }
        }
        m_Model.Update();
    }
}

// 0x00571590 slot 0xF4
void AcFtr::OnDisappear()
{
    // empty (in the original too)
}

// 0x00571594 slot 0xD4
void AcFtr::vf_0xD4()
{
    // empty (in the original too)
}

// 0x00571598
void AcFtr::ToggleLight(bool keepPrevious)
{
    if (m_CanSwitch) {
        const bool isOn = !m_IsOn;
        if (!keepPrevious) {
            m_WasOn = isOn;
        }
        m_IsOn = isOn;
    }
}

// 0x005715C4
bool AcFtr::MatchesAnimCount(s32 count, u32 mask)
{
    const nw::gfx::res::ResGraphicsFile file = m_ResLoader.m_GraphicsFile;
    if (mask & 1) {
        const s32 num = file.GetSkeletalAnimsCount();
        if (num != 0 && num != count) {
            return false;
        }
    }
    if (mask & 14) {
        const s32 num = file.GetTextureAnimsCount();
        if (num != 0 && num != count) {
            return false;
        }
    }
    if (mask & 16) {
        const s32 num = file.GetVisibilityAnimsCount();
        if (num != 0 && num != count) {
            return false;
        }
    }
    return true;
}

// 0x00571628
void AcFtr::SetupShadow()
{
    m_Flags |= FLAG_SHADOW;
    if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2 ||
        m_CreateArg.item.GetKind() == item::KIND_CLEAR_FTR || (m_pRoomParam != NULL && (m_pRoomParam[4] & 4)) ||
        (m_pEntry != NULL && Func7491EC(m_pEntry)) || GetShadowKind() == SHADOW_KIND_NONE || GetLayer() == LAYER_ON_FTR ||
        m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        m_Flags &= ~FLAG_SHADOW;
    }
    const u32 kind = GetShadowKind();
    if (!(m_Flags & FLAG_SHADOW)) {
        if (m_pShadow != NULL) {
            graphic::FreeShadow(m_pShadow);
            m_pShadow = NULL;
        }
        return;
    }
    GetSize(&m_ShadowSize);
    m_ShadowSize.x *= 0.5f;
    m_ShadowSize.z *= 0.5f;
    if (m_pEntry != NULL && GetShadowShapeOf(m_pEntry) == SHADOW_SHAPE_SMALL) {
        m_ShadowSize.x *= 0.6f;
        m_ShadowSize.z *= 0.6f;
    }
    if (m_pShadow == NULL) {
        m_pShadow = graphic::AllocShadow();
        if (m_pShadow == NULL) {
            m_Flags &= ~FLAG_SHADOW;
            return;
        }
    }
    ssys::ma::Vec3 position;
    GetDrawPosition(&position);
    m_pShadow->SetOnGround(&position, m_Rotation.y.value, false, kind, m_ShadowSize.x, m_ShadowSize.z, position.y);
}

// 0x00571984 slot 0x88
oml::framework::Result AcFtr::UpdateFinalize()
{
    // wait until the furniture on top is gone (at most 60 frames)
    if (GetLayer() != LAYER_ON_FTR) {
        if (++m_FinalizeFrames <= 60) {
            for (u32 i = 0; i < Children::CHILD_NUM; i++) {
                if (ftr::GetFtrActors()->Get(m_Children.indices[i & 3]) != NULL) {
                    return oml::framework::RESULT_RETRY;
                }
            }
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x005719F8 slot 0x84
bool AcFtr::StartFinalize()
{
    if (!OnStartFinalize()) {
        return false;
    }
    m_FinalizeFrames = 0;
    if (m_State != STATE_SOLD && m_State != STATE_VANISHED) {
        const stage::Name stage = stage::GetCurrent();
        if (m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2 &&
            m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
            s32 x;
            s32 z;
            const math::Angle16 zero = {0};
            if (GetPlacedUnit(&x, &z, NULL, &zero)) {
                if (GetIndex() == PROC_AC_FTR_STAND) {
                    Func319770(x, z, GetLayer(), true, stage);
                } else {
                    Func319770(x, z, GetLayer(), m_IsOn, stage);
                }
            }
        }
    }
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        Func1501E0(this);
    }
    RemoveFromParent();
    if ((m_State == STATE_SOLD || m_State == STATE_STOP) &&
        m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        Field* field = FdInfo::GetCurrentField();
        if (field != NULL) {
            s32 x;
            s32 z;
            const math::Angle16 zero = {0};
            const bool isPlaced = GetPlacedUnit(&x, &z, NULL, &zero);
            const stage::Name stage = stage::GetCurrent();
            if (GetIndex() == PROC_AC_FTR_REMAKE_ORGEL) {
                const OrgelSpot* spot = Func203C18(stage);
                if (spot != NULL && isPlaced && x == spot->x && z == spot->z) {
                    const OrgelData none = {0, 0, 0.0f};
                    ftr::SetOrgelSpot(stage, false, none, 0, 0, netgame::IsMultiPlayer());
                }
            }
            if (stage::IsKind(stage::KIND_NPC_HOUSE, stage) ||
                (m_pEntry != NULL && GetItemKind() == item::KIND_MY_DESIGN_OBJECT)) {
                RemoveUnits(false, false);
                return true;
            }
            if (!stage::IsKind(stage::KIND_OUTDOOR_OTHER, stage)) {
                RemoveUnits(true, false);
                return true;
            }
            // the sold-out sign of the shop takes the place
            RemoveUnits(false, false);
            if (!isPlaced) {
                x = m_CreateArg.x;
                z = m_CreateArg.y;
            }
            if (stage == stage::NAME_DEPARTMENT_STORE_3F || stage == stage::NAME_ACCESSORY_SHOP) {
                if (m_pEntry != NULL && Func7491EC(m_pEntry)) {
                    field->PlaceItem(SvFgName(SvFgName::NAME_GRACIE_SOLD_OUT_SIGN_WALL), x, z, 0);
                } else {
                    field->PlaceItem(SvFgName(SvFgName::NAME_GRACIE_SOLD_OUT_SIGN), x, z, 0);
                }
            } else if (stage == stage::NAME_RECYCLE_SHOP) {
                if (x < 10) {
                    if (Func76D5CC(&m_CreateArg.item)) {
                        z++;
                    }
                    field->PlaceItem(SvFgName(SvFgName::NAME_RETAIL_SOLD_OUT_SIGN), x, z, 0);
                }
            } else if (m_pEntry != NULL && Func7491EC(m_pEntry) && !ftr::IsFtrSaleStage(stage)) {
                field->PlaceItem(SvFgName(SvFgName::NAME_NOOKLINGS_SOLD_OUT_SIGN_WALL), x, z, 0);
            } else {
                if (stage::IsKind(stage::KIND_AUTO_CAMP, stage) && Func76D5CC(&m_CreateArg.item)) {
                    z++;
                }
                field->PlaceItem(SvFgName(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN), x, z, 0);
            }
        }
    }
    return true;
}

// 0x00571EAC
void AcFtr::UpdatePull()
{
    // (a nop that falls into UpdateMove)
    UpdateMove();
}

// 0x00571EB0
void AcFtr::UpdateMove()
{
    ssys::ma::Vec3 position;
    if (!BsFtrMgr::s_CommonModel.Update(&position, &m_MoveToken)) {
        m_Position = position;
        return;
    }
    m_UnitZ = -1;
    m_UnitX = -1;
    if (CanCarry()) {
        FtrUnitList list;
        const math::Angle16 zero = {0};
        GetUnits(&list, NULL, &zero, NULL);
        for (u32 i = 0; i < list.num; i++) {
            AcFtr* ftr = static_cast<AcFtr*>(ftr::GetUnitMap()->GetActor(list.units[i].x, list.units[i].z, 1));
            if (ftr != NULL) {
                ftr->m_UnitZ = -1;
                ftr->m_UnitX = -1;
            }
        }
    }
    m_Position = m_MoveTarget;
    SetState(STATE_IDLE);
    m_Slots.Release(this);
    if (IsHutOfFossilTour(stage::GetCurrent()) && IsSameInPreviousStage()) {
        PlayFossilRight();
    }
}

// 0x00571FF8
void AcFtr::UpdateNone()
{
    // empty (in the original too)
}

// 0x00571FFC
bool AcFtr::BeginRotate()
{
    const bool isFast = m_Flags >> 15;
    m_Slots.Setup(this);
    const math::Angle16 delta = {static_cast<u16>(m_TargetAngle.value - m_Rotation.y.value)};
    MoveBy(NULL, delta, true, false);
    m_RotateWait = isFast ? 0 : 3;
    return true;
}

// 0x00572068
void AcFtr::SetSkeletalAnim(u32 index, u8 type, f32 duration)
{
    const u32 i = index & 1;
    const nw::gfx::res::ResGraphicsFile file = m_ResLoader.m_GraphicsFile;
    if (i < static_cast<u32>(file.GetSkeletalAnimsCount())) {
        m_SkeletalAnim.ChangeAnim(nw::anim::res::ResAnim(file.GetSkeletalAnims(i)), type, duration);
    }
}

// 0x005720C4
AcFtr::Unknown804::Unknown804() : position(VEC3_ZERO), unknownC(0), unknownE(0)
{
}

// 0x005720EC
void AcFtr::UpdateBounce()
{
    if (m_BounceWait < THROW_ITEM_FRAMES || m_BounceWait < THROW_ITEM_FRAMES + 6) {
        m_BounceWait++;
        return;
    }
    m_Flags |= FLAG_VISIBLE_2 | FLAG_VISIBLE_3;
    const f32 before = nn::math::SinIdx(m_BounceAngle);
    m_BounceAngle += m_BounceSpeed;
    const f32 after = nn::math::SinIdx(m_BounceAngle);
    if (before * after < 0.0f) {
        m_BounceAmplitude *= 0.7f;
        m_BounceSpeed += 1200;
    }
    const f32 value = m_BounceAmplitude * after;
    m_Scale.y = 1.0f + value;
    m_Scale.z = 1.0f - value;
    m_Scale.x = 1.0f - value;
    if (m_BgScale > 0.99999f && m_BounceAmplitude < 0.008f) {
        SetState(STATE_APPEARED);
        m_Flags |= FLAG_UNKNOWN_1;
    }
    if (m_Flags & FLAG_DUST) {
        return;
    }
    if (!StartDust()) {
        return;
    }
    m_Flags |= FLAG_DUST;
    if (m_pAudio != NULL) {
        if (m_pEntry != NULL && Func7491EC(m_pEntry)) {
            m_pAudio->StartSound(SE_OBJ_FUR_WALL_APPEAR);
        } else {
            m_pAudio->StartSound(SE_OBJ_FUR_CMN_APPEAR);
        }
    }
}

// 0x0057229C
void AcFtr::UpdateTalkEnd()
{
    if (ObjTalkRecept::IsTalking()) {
        return;
    }
    ObjTalkRecept::ReleaseTalk();
    demo::EndTalk(this);
    SetState((m_Flags & FLAG_SOLD_AFTER_TALK) ? STATE_SOLD : STATE_IDLE);
    // the light is switched, except for the furniture with a talk of its own
    const u8 kind = GetFtrKind();
    if (GetIndex() == PROC_AC_FTR_CHEST) {
        return;
    }
    if (GetIndex() == PROC_AC_FTR_AUDIO || kind == FTR_KIND_ATM) {
        return;
    }
    if (kind == FTR_KIND_TELEPHONE_49) {
        return;
    }
    if (GetIndex() == PROC_AC_FTR_BROMIDE || kind == FTR_KIND_CLOTH) {
        return;
    }
    if (kind == FTR_KIND_STAND || kind == FTR_KIND_MY_DESIGN_OBJECT) {
        return;
    }
    if (GetIndex() == PROC_AC_FTR_TRASH_BOX || kind == FTR_KIND_MINI_GAME_3DS) {
        return;
    }
    if (kind == FTR_KIND_MINI_GAME_WII_U || kind == FTR_KIND_YUTARO_LAMP) {
        return;
    }
    if (kind == FTR_KIND_TROPHY || kind == FTR_KIND_GOSSIP_STONE) {
        return;
    }
    if (kind == FTR_KIND_MANUAL_BOOK) {
        return;
    }
    if (!m_IsLocked && m_CanSwitch) {
        m_IsOn = !m_IsOn;
    }
}

// 0x005723E0
AcFtr::Children* AcFtr::GetChildren()
{
    return &m_Children;
}

// 0x005723EC
bool AcFtr::BeginPull()
{
    bool isOrgelSpot = false;
    if (GetIndex() == PROC_AC_FTR_REMAKE_ORGEL) {
        const OrgelSpot* spot = Func203C18(stage::GetCurrent());
        if (spot != NULL) {
            s32 x;
            s32 z;
            const math::Angle16 zero = {0};
            GetPlacedUnit(&x, &z, NULL, &zero);
            if (x == spot->x && z == spot->z) {
                isOrgelSpot = true;
            }
        }
    }
    m_Slots.Setup(this);
    const ssys::ma::Vec3 offset(m_MoveTarget.x - m_Position.x, m_MoveTarget.y - m_Position.y,
                                m_MoveTarget.z - m_Position.z);
    const math::Angle16 zero = {0};
    MoveBy(&offset, zero, true, false);
    if (BsFtrMgr::s_CommonModel.StartPull(static_cast<const ssys::ma::Vec3*>(&m_Position), &m_TargetAngle,
                                          &m_MoveToken)) {
        if (!PlayMoveSound(false)) {
            const s32 sound = Func6C7264(&m_CenterPosition);
            if (sound != -1 && m_pAudio != NULL) {
                m_pAudio->StartSound(sound);
            }
        }
    } else if (isOrgelSpot) {
        const stage::Name stage = stage::GetCurrent();
        const OrgelSpot* spot = Func203C18(stage);
        if (spot != NULL) {
            s32 x;
            s32 z;
            const math::Angle16 zero2 = {0};
            GetPlacedUnit(&x, &z, NULL, &zero2);
            ftr::SetOrgelSpot(stage, true, spot->data, x, z, true);
        }
    }
    return true;
}

// 0x005725B4
bool AcFtr::BeginPush()
{
    bool isOrgelSpot = false;
    if (GetIndex() == PROC_AC_FTR_REMAKE_ORGEL) {
        const OrgelSpot* spot = Func203C18(stage::GetCurrent());
        if (spot != NULL) {
            s32 x;
            s32 z;
            const math::Angle16 zero = {0};
            GetPlacedUnit(&x, &z, NULL, &zero);
            if (x == spot->x && z == spot->z) {
                isOrgelSpot = true;
            }
        }
    }
    m_Slots.Setup(this);
    const ssys::ma::Vec3 offset(m_MoveTarget.x - m_Position.x, m_MoveTarget.y - m_Position.y,
                                m_MoveTarget.z - m_Position.z);
    const math::Angle16 zero = {0};
    MoveBy(&offset, zero, true, false);
    if (BsFtrMgr::s_CommonModel.StartPush(static_cast<const ssys::ma::Vec3*>(&m_Position), &m_TargetAngle,
                                          &m_MoveToken)) {
        if (!PlayMoveSound(true)) {
            const s32 sound = Func6C7264(&m_CenterPosition);
            if (sound != -1 && m_pAudio != NULL) {
                m_pAudio->StartSound(sound);
            }
        }
    } else if (isOrgelSpot) {
        const stage::Name stage = stage::GetCurrent();
        const OrgelSpot* spot = Func203C18(stage);
        if (spot != NULL) {
            s32 x;
            s32 z;
            const math::Angle16 zero2 = {0};
            GetPlacedUnit(&x, &z, NULL, &zero2);
            ftr::SetOrgelSpot(stage, true, spot->data, x, z, true);
        }
    }
    return true;
}

// 0x0057277C (the begin of STATE_IDLE and STATE_VANISHED)
bool AcFtr::BeginIdle()
{
    if (m_State != STATE_VANISH && m_State != STATE_VANISHED) {
        m_Scale.z = 1.0f;
        m_Scale.y = 1.0f;
        m_Scale.x = 1.0f;
    }
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        for (u32 i = 0; i < Children::CHILD_NUM; i++) {
            void* child = ftr::GetFtrActors()->Get(m_Children.indices[i & 3]);
            if (child != NULL) {
                Func1501E8(child, true);
            }
        }
    }
    return true;
}

// 0x00572804 slot 0xE8
bool AcFtr::LoadExtra(const SvFgName* /*item*/, sead::Heap* /*heap*/)
{
    return true;
}

// 0x00572810
bool AcFtr::AttachToParent()
{
    ParentLink link;
    link.angle = 0;
    if (GetLayer() != LAYER_ON_FTR) {
        return false;
    }
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, m_Position);
    AcFtr* parent = static_cast<AcFtr*>(ftr::GetUnitMap()->GetActor(x, z, 0));
    const s32 index = ftr::GetFtrActors()->GetIndex(parent);
    if (parent == NULL || index == -1) {
        return false;
    }
    ssys::ma::Vec3 position(m_Position);
    position.y = parent->GetTopHeight();
    nn::math::MTX34 mtx;
    const math::Angle16 zero = {0};
    parent->GetMatrix(&mtx, NULL, &zero, false);
    sead::Matrix34CalcCtr<f32>::inverse(mtx, mtx);
    sead::Vector3CalcCtr<f32>::mul(link.offset, mtx, position);
    link.angle = m_Rotation.y.value - parent->m_Rotation.y.value;
    link.index = index;
    if (GetLayer() != LAYER_ON_FTR || link.index < 0 || link.index >= 48) {
        return false;
    }
    m_ParentLink = link;
    return true;
}

// 0x0057298C
bool AcFtr::TurnOnAudio()
{
    if (!(m_Flags & FLAG_INITIALIZED)) {
        return false;
    }
    if (m_CanSwitch && m_pAudio != NULL) {
        m_pAudio->TurnOn();
    }
    return true;
}

// 0x005729D0
void AcFtr::UpdateSold()
{
    ssys::ma::Chase(&m_Scale.x, 0.0f, 1.0f / 7.0f);
    m_Scale.z = m_Scale.y = m_Scale.x;
    if (std::fabs(m_Scale.x * m_Scale.x + m_Scale.y * m_Scale.y + m_Scale.z * m_Scale.z) <= FLT_EPSILON) {
        StopSelf();
    }
    if (m_Flags & FLAG_PUFF) {
        return;
    }
    ssys::ma::Vec3 position;
    GetWorldPosition(&position, 0);
    const stage::Name stage = stage::GetCurrent();
    if (stage == stage::NAME_RECYCLE_SHOP || stage::IsKind(stage::KIND_AUTO_CAMP, stage)) {
        if (GetShape() == SHAPE_1X1) {
            position.x += FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
        }
    }
    if (stage == stage::NAME_RECYCLE_SHOP) {
        const u8 shape = GetShape();
        if (shape == SHAPE_3X2) {
            position.x += FdInfo::UNIT_WORLD_SIZE_HALF_XF;
            position.z -= FdInfo::UNIT_WORLD_SIZE_ZF;
        } else if (shape == SHAPE_3X3) {
            position.x += FdInfo::UNIT_WORLD_SIZE_HALF_XF;
            position.z -= FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
        }
    }
    math::Angle16Vec3 rotation = m_Rotation;
    if (m_pEntry != NULL && Func7491EC(m_pEntry)) {
        rotation.x.value = 0x4000;
    }
    SeadParticle::Start(PARTICLE_CG_FNI_OPEN, &position, &rotation, &VEC3_ONE, true, 0);
    m_Flags |= FLAG_PUFF;
}

// 0x00572BBC
bool AcFtr::BeginAppear()
{
    m_BounceWait = 0;
    m_BounceAngle = 0;
    m_BounceSpeed = 15000;
    m_BounceAmplitude = 0.5f;
    m_Scale.x = 0.0f;
    m_Scale.y = 0.0f;
    m_Scale.z = 0.0f;
    m_BgScale = 1.0f / 3.0f;
    GetWorldPosition(&m_AppearPosition, 0);
    if (m_pEntry == NULL || !Func7491EC(m_pEntry)) {
        m_AppearPosition.y = (m_CreateArg.layer != 0) ? ftr::GetTopHeightAt(&m_AppearPosition) : m_Position.y;
        m_AppearPosition.y -= 3.0f;
    }
    // the player looks at the place the item flies to
    ssys::ma::Vec3 target(m_AppearPosition);
    if ((m_pEntry == NULL || !Func7491EC(m_pEntry)) && GetLayer() != LAYER_ON_FTR) {
        target.y += BsFtrMgr::THROW_TARGET_HEIGHT;
    }
    PlayerSetHeadTarget(&target, THROW_ITEM_FRAMES + 20, HumanModel::s_HeadDivisors[0], 12,
                        netgame::PLAYER_NO_MY_NO);
    if (stage::GetCurrent() != stage::NAME_RECYCLE_SHOP) {
        BsFtrMgr::ThrowItem(m_CreateArg.item, m_AppearPosition);
    }
    return true;
}

// 0x00572D38
bool AcFtr::BeginTalkEnd()
{
    return true;
}

// 0x00572D40
bool AcFtr::IsFtrAudio(AcFtr* ftr)
{
    return ftr != NULL && ftr->GetIndex() == PROC_AC_FTR_AUDIO;
}

// 0x00572D6C
bool AcFtr::StartRotate(const math::Angle16* delta, bool isFast)
{
    if (!isFast && !CanPlaceAt(NULL, delta, false)) {
        return false;
    }
    m_TargetAngle.value = m_Rotation.y.value + delta->value;
    if (isFast) {
        m_Flags |= FLAG_FAST_ROTATE;
    } else {
        m_Flags &= ~FLAG_FAST_ROTATE;
    }
    const bool result = SetState(STATE_ROTATE);
    if (!isFast && m_pAudio != NULL) {
        m_pAudio->StartSound(SE_ACT_FUR_CMN_ROTATE);
    }
    return result;
}

// 0x00572E08
void AcFtr::SetAnimSpeed(u32 mask, f32 speed)
{
    if ((mask & 1) && m_SkeletalAnim.GetAnimObject() != NULL) {
        m_SkeletalAnim.SetSpeed(speed);
    }
    if ((mask & 14) && m_MaterialAnim.GetAnimObject() != NULL) {
        m_MaterialAnim.SetSpeed(speed);
    }
    if ((mask & 16) && m_VisibilityAnim.GetAnimObject() != NULL) {
        m_VisibilityAnim.SetSpeed(speed);
    }
}

// 0x00572E88 slot 0xF0
bool AcFtr::OnMessage(u8 message, netgame::PlayerNo /*player*/)
{
    GetDrawTranslation(&m_TalkPosition);
    m_TalkPosition.y = m_Position.y;
    if (GetShape() != SHAPE_1X1) {
        // one unit in front of the player
        AcPlayer* self = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
        if (self != NULL) {
            const u16 angle = self->m_Rotation.y.value;
            const u16 quarter = GetQuarterOfAngle(&angle) << 14;
            m_TalkPosition = m_Position;
            m_TalkPosition.x = self->m_Position.x + FdInfo::UNIT_WORLD_SIZE_ZF * nn::math::SinIdx(quarter);
            m_TalkPosition.z = self->m_Position.z + FdInfo::UNIT_WORLD_SIZE_ZF * nn::math::CosIdx(quarter);
        }
    }
    if (!BsFtrMgr::IsTalkStage(stage::GetCurrent())) {
        return false;
    }
    GetDrawTranslation(&m_TalkPosition);
    m_TalkPosition.y = m_Position.y;
    if (message == 4) {
        SetState(STATE_TALK);
    }
    return true;
}

// 0x00572FD4
bool AcFtr::TurnOffAudio()
{
    if (!(m_Flags & FLAG_INITIALIZED)) {
        return false;
    }
    if (m_CanSwitch && m_pAudio != NULL) {
        m_pAudio->TurnOff();
    }
    return true;
}

// 0x00573018
void AcFtr::DetachFromParent()
{
    if (m_ParentLink.index != -1) {
        AcFtr* parent = static_cast<AcFtr*>(ftr::GetFtrActors()->Get(m_ParentLink.index));
        if (parent != NULL && parent->GetLayer() == LAYER_FLOOR && ftr::GetFtrActors()->GetIndex(parent) == m_ParentLink.index) {
            const s32 self = ftr::GetFtrActors()->GetIndex(this);
            Children& children = parent->m_Children;
            for (u32 i = 0; i < Children::CHILD_NUM; i++) {
                if (children.indices[i] == self) {
                    children.indices[i] = -1;
                    children.num--;
                    break;
                }
            }
        }
    }
    m_ParentLink.index = -1;
    m_ParentLink.angle = 0;
    m_ParentLink.offset = VEC3_ZERO;
}

// 0x0057310C
void AcFtr::ShowHangup()
{
    if (!ftr::IsFtrSaleStage(stage::GetCurrent())) {
        return;
    }
    // 0x009853B8 (guard 0x0094E6F0)
    static SvFgName s_HangupItems[SHAPE_NUM] = {
        SvFgName(SvFgName::NAME_1X1_SHOPS_ITEM_HANGUP),
        SvFgName(SvFgName::NAME_1X2_SHOPS_ITEM_HANGUP),
        SvFgName(SvFgName::NAME_1X2_SHOPS_ITEM_HANGUP),
    };
    // 0x009853CC (guard 0x0094E6EC)
    static ssys::ma::Vec3 s_HangupScale(1.0f, 1.0f, 1.0f);
    const u8 shape = GetShape();
    fgobj::PlaceOther(s_HangupItems[shape], &m_HangupPosition, &s_HangupScale, reinterpret_cast<s32>(this),
                      shape == SHAPE_2X1 ? 24.0f : 16.0f, false, true, 0, false);
}

// 0x00573270
void AcFtr::UpdateUnknown10()
{
    // empty (in the original too)
}

// 0x00573274
bool AcFtr::BeginSold()
{
    OnDisappear();
    if (m_pAudio != NULL) {
        if (m_pEntry != NULL && Func7491EC(m_pEntry)) {
            m_pAudio->StartSound(SE_OBJ_FUR_WALL_DISAPPEAR);
        } else {
            m_pAudio->StartSound(SE_OBJ_FUR_CMN_DISAPPEAR);
        }
    }
    return true;
}

// 0x005732E8
bool AcFtr::IsFtrHaniwa(AcFtr* ftr)
{
    return ftr != NULL && ftr->GetIndex() == PROC_AC_FTR_HANIWA;
}

// 0x00573314
void AcFtr::StartTalk(bool isSit)
{
    if (BsFtrMgr::IsTalkStage(stage::GetCurrent())) {
        return;
    }
    if (GetIndex() == PROC_AC_FTR_CHEST) {
        PlayerMakeOrderDefaultTalk(this);
        return;
    }
    if (isSit && PlayerCanStartSitTalk()) {
        demo::MakeOrderDefaultTalk1(this);
    } else {
        demo::MakeOrderDefaultTalk(this);
    }
}

// 0x0057338C
bool AcFtr::StartPull(s16 angle)
{
    ssys::ma::Vec3 offset(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_XF);
    const math::Angle16 backward = {static_cast<u16>(angle + 0x8000)};
    ssys::ma::RotateY(&offset, backward);
    const math::Angle16 zero = {0};
    if (!CanPlaceAt(&offset, &zero, false)) {
        return false;
    }
    m_MoveTarget.x = m_Position.x + offset.x;
    m_MoveTarget.y = m_Position.y + offset.y;
    m_MoveTarget.z = m_Position.z + offset.z;
    m_TargetAngle.value = angle;
    return SetState(STATE_PULL);
}

// 0x0057344C
bool AcFtr::StartPush(s16 angle)
{
    ssys::ma::Vec3 offset(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_XF);
    const math::Angle16 forward = {static_cast<u16>(angle)};
    ssys::ma::RotateY(&offset, forward);
    const math::Angle16 zero = {0};
    if (!CanPlaceAt(&offset, &zero, false)) {
        return false;
    }
    m_MoveTarget.x = m_Position.x + offset.x;
    m_MoveTarget.y = m_Position.y + offset.y;
    m_MoveTarget.z = m_Position.z + offset.z;
    m_TargetAngle.value = angle;
    return SetState(STATE_PUSH);
}

// 0x00573508
void AcFtr::PlayAnim(u32 index, u32 playMode, s32 frame, f32 speed, u32 mask)
{
    const u32 i = index & 1;
    const nw::gfx::res::ResGraphicsFile file = m_ResLoader.m_GraphicsFile;
    if ((mask & 1) && i < static_cast<u32>(file.GetSkeletalAnimsCount())) {
        const f32 start = frame != -1 ? static_cast<f32>(static_cast<u32>(frame)) : m_SkeletalAnim.GetFrame();
        m_SkeletalAnim.ChangeAnim(nw::anim::res::ResAnim(file.GetSkeletalAnims(i)));
        m_SkeletalAnim.SetPlayMode(playMode);
        m_SkeletalAnim.SetFrame(start);
        m_SkeletalAnim.SetSpeed(speed);
    }
    if ((mask & 14) && i < static_cast<u32>(file.GetTextureAnimsCount())) {
        const f32 start = frame != -1 ? static_cast<f32>(static_cast<u32>(frame)) : m_MaterialAnim.GetFrame();
        m_MaterialAnim.ChangeAnim(nw::anim::res::ResAnim(file.GetTextureAnims(i)));
        m_MaterialAnim.SetPlayMode(playMode);
        m_MaterialAnim.SetFrame(start);
        m_MaterialAnim.SetSpeed(speed);
    }
    if ((mask & 16) && i < static_cast<u32>(file.GetVisibilityAnimsCount())) {
        const f32 start = frame != -1 ? static_cast<f32>(static_cast<u32>(frame)) : m_VisibilityAnim.GetFrame();
        m_VisibilityAnim.ChangeAnim(nw::anim::res::ResAnim(file.GetVisibilityAnims(i)));
        m_VisibilityAnim.SetPlayMode(playMode);
        m_VisibilityAnim.SetFrame(start);
        m_VisibilityAnim.SetSpeed(speed);
    }
    m_IsAnimDirty = true;
}

// 0x0057371C
void AcFtr::ClampAnimFrames(u32 mask, f32 frame)
{
    if ((mask & 1) && m_SkeletalAnim.GetAnimObject() != NULL && frame <= m_SkeletalAnim.GetEndFrame()) {
        m_SkeletalAnim.SetFrame(frame);
    }
    if ((mask & 14) && m_MaterialAnim.GetAnimObject() != NULL && frame <= m_MaterialAnim.GetEndFrame()) {
        m_MaterialAnim.SetFrame(frame);
    }
    if ((mask & 16) && m_VisibilityAnim.GetAnimObject() != NULL && frame <= m_VisibilityAnim.GetEndFrame()) {
        m_VisibilityAnim.SetFrame(frame);
    }
    m_IsAnimDirty = true;
}

// 0x005737E0
void AcFtr::ChangeSkeletalAnim(nw::anim::res::ResAnim anim, u32 playMode, f32 speed, f32 frame)
{
    if (playMode < 2) {
        m_SkeletalAnim.ChangeAnim(anim);
        m_SkeletalAnim.SetPlayMode(playMode);
        m_SkeletalAnim.SetSpeed(speed);
        const f32 end = m_SkeletalAnim.GetEndFrame();
        m_SkeletalAnim.SetFrame(frame < end ? frame : end);
    }
    m_IsAnimDirty = true;
}

// 0x0057384C
bool AcFtr::IsFreeOfActors(const ssys::ma::Vec3* position, bool checkNpcs)
{
    AcPlayer* self = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (self == NULL) {
        return false;
    }
    for (u8 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        AcPlayer* player = PlayerGetActorEntry(static_cast<netgame::PlayerNo>(i), false);
        if (player != NULL && player != self) {
            const f32 radius = s_ActorRadius + s_ActorRadius;
            const f32 dx = player->m_Position.x - position->x;
            const f32 dz = player->m_Position.z - position->z;
            if (radius * radius > dx * dx + dz * dz) {
                return false;
            }
        }
    }
    if (checkNpcs && BsNpcMgr::s_pInstance != NULL) {
        BsNpcMgr::NpcPosGetCB callback(NULL);
        BsNpcMgr::Vector<AcNpc*>& npcs = BsNpcMgr::s_pInstance->m_Npcs;
        for (AcNpc** p = npcs.first; p != npcs.last; p++) {
            if (*p != NULL) {
                callback.Invoke(*p);
            }
        }
        for (s32 i = 0; i < callback.GetNum(); i++) {
            f32 radius = s_ActorRadius;
            const ssys::ma::Vec3 npc = callback.GetPosition(i);
            radius += s_ActorRadius;
            const f32 dx = npc.x - position->x;
            const f32 dz = npc.z - position->z;
            if (!(dx * dx + dz * dz >= radius * radius)) {
                return false;
            }
        }
    }
    return true;
}

// 0x00573A30 slot 0xB8
bool AcFtr::OnCalc()
{
    return true;
}

// 0x00573A38
void AcFtr::DrawSlots()
{
    ssys::ma::Vec3 position;
    GetDrawPosition(&position);
    m_Slots.Draw(this, IsVisible() && !IsCulled(&position));
}

// 0x00573A94
bool AcFtr::BeginUnknown10()
{
    return true;
}

// 0x00573A9C
void AcFtr::UpdateBgRegistration()
{
    if (BsCamera::s_pInstance == NULL) {
        return;
    }
    // the box is only in the world while the furniture is in the block around the camera
    const ssys::ma::Vec3& target = BsCamera::s_pInstance->m_pCamera->m_Target;
    if (m_CenterPosition.x >= target.x - FdInfo::BLOCK_WORLD_SIZE_HALF_XF &&
        m_CenterPosition.x <= target.x + FdInfo::BLOCK_WORLD_SIZE_HALF_XF &&
        m_CenterPosition.z >= target.z - FdInfo::BLOCK_WORLD_SIZE_HALF_ZF &&
        m_CenterPosition.z <= target.z + FdInfo::BLOCK_WORLD_SIZE_HALF_ZF) {
        if (!m_IsActive) {
            RegisterBg();
        }
        return;
    }
    if (!m_IsActive) {
        return;
    }
    if ((m_pEntry != NULL && Func7491EC(m_pEntry)) || (m_pRoomParam != NULL && (m_pRoomParam[4] & 4)) ||
        m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        return;
    }
    Remove();
}

// 0x00573BB4
void AcFtr::UpdateVanish()
{
    ssys::ma::Chase(&m_Scale.x, 0.0f, 1.0f / 7.0f);
    m_Scale.z = m_Scale.y = m_Scale.x;
    if (std::fabs(m_Scale.x * m_Scale.x + m_Scale.y * m_Scale.y + m_Scale.z * m_Scale.z) <= FLT_EPSILON) {
        SetState(STATE_VANISHED);
    }
    if (m_Flags & FLAG_PUFF) {
        return;
    }
    ssys::ma::Vec3 position;
    GetWorldPosition(&position, 0);
    math::Angle16Vec3 rotation = m_Rotation;
    if (m_pEntry != NULL && Func7491EC(m_pEntry)) {
        rotation.x.value = 0x4000;
    }
    SeadParticle::Start(PARTICLE_CG_FNI_OPEN, &position, &rotation, &VEC3_ONE, true, 0);
    m_Flags |= FLAG_PUFF;
}

// 0x00573C98
bool AcFtr::IsAudioOn(AcFtr* ftr)
{
    if (ftr != NULL && ftr->GetIndex() == PROC_AC_FTR_AUDIO) {
        return ftr->m_IsOn;
    }
    return false;
}

// 0x00573CD0
bool AcFtr::IsFtrTheremin(AcFtr* ftr)
{
    return ftr != NULL && ftr->GetIndex() == PROC_AC_FTR_THEREMIN;
}

// 0x00573CFC slot 0x98
bool AcFtr::SetMusicState(u32, u64 startTime)
{
    m_IsLocked = false;
    m_MusicStartTime = startTime;
    return false;
}

// 0x00573D14
void AcFtr::InitHangupPosition()
{
    m_HangupPosition.x = 0.0f;
    m_HangupPosition.y = 0.0f;
    m_HangupPosition.z = 0.0f;
    const stage::Name stage = stage::GetCurrent();
    if (m_pEntry == NULL || !Func7491EC(m_pEntry) || !ftr::IsFtrSaleStage(stage)) {
        return;
    }
    m_HangupPosition = m_Position;
    const BsFtrMgr::CreateFtrArg arg(m_CreateArg);
    m_HangupPosition.y = FdInfo::GetUnitHeight(arg.x, arg.y, FIELD_NAME_CURRENT);
    if (stage == stage::NAME_RECYCLE_SHOP || stage::IsKind(stage::KIND_AUTO_CAMP, stage)) {
        m_HangupPosition.z -= FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
    }
    const u8 shape = GetShape();
    if (shape == SHAPE_2X1) {
        m_HangupPosition.x += FdInfo::UNIT_WORLD_SIZE_HALF_XF;
    }
    if ((stage == stage::NAME_RECYCLE_SHOP || stage::IsKind(stage::KIND_AUTO_CAMP, stage)) && shape == SHAPE_1X1) {
        m_HangupPosition.x += FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
    }
}

// 0x00573E9C
void AcFtr::SetupResLoader()
{
    if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2 || m_ResLoader.m_pBuffer == NULL ||
        BsFtrMgr::s_pInstance == NULL) {
        return;
    }
    FtrModelBank* bank = GetModelBank();
    nw::os::IAllocator* allocator = &bank->m_Allocators[0];
    m_ResLoader.Read(0x10000, 0x20000, 0x30000);
    m_ResLoader.SetHeaps(bank->GetVramAHeap(0), bank->GetVramBHeap(0), NULL);
    m_ResLoader.InitializeCgfx(allocator, BsFtrMgr::GetCommonResLoader(), true);
    m_ResLoader.InitializeCgfx(allocator, NULL, true);
    m_ResLoader.InitializeCgfx(allocator, Func536700(), true);
}

// 0x00573FA4 slot 0xDC
void AcFtr::UpdateAudio()
{
    if (m_pAudio != NULL) {
        m_pAudio->Update(&m_CenterPosition, GetAnimFrame());
    }
}

// 0x00574024
void AcFtr::SetAudioNextIsOn()
{
    if (m_pAudio != NULL) {
        m_pAudio->SetNextIsOn();
    }
}

// 0x00574040
void AcFtr::BuildAnims(u32 index, u32 playMode, u32 frame, f32 speed, u32 mask)
{
    const u32 i = index & 1;
    ssys::ma::HeapAllocator* allocator = GetModelAllocator();
    const nw::gfx::res::ResGraphicsFile file = m_ResLoader.m_GraphicsFile;
    if ((mask & 1) && i < static_cast<u32>(file.GetSkeletalAnimsCount())) {
        m_SkeletalAnim.Build(&m_Model, nw::anim::res::ResAnim(file.GetSkeletalAnims(i)), allocator, 0);
        m_SkeletalAnim.SetPlayMode(playMode);
        m_SkeletalAnim.SetSpeed(speed);
        m_SkeletalAnim.SetFrame(static_cast<f32>(frame));
        m_Model.SetSkeletalAnim(&m_SkeletalAnim);
    }
    if ((mask & 14) && i < static_cast<u32>(file.GetTextureAnimsCount())) {
        m_MaterialAnim.Build(&m_Model, nw::anim::res::ResAnim(file.GetTextureAnims(i)), allocator, false);
        m_MaterialAnim.SetPlayMode(playMode);
        m_MaterialAnim.SetSpeed(speed);
        m_MaterialAnim.SetFrame(static_cast<f32>(frame));
        m_Model.SetMaterialAnim(&m_MaterialAnim, 0);
    }
    if ((mask & 16) && i < static_cast<u32>(file.GetVisibilityAnimsCount())) {
        m_VisibilityAnim.Build(&m_Model, nw::anim::res::ResAnim(file.GetVisibilityAnims(i)), allocator);
        m_VisibilityAnim.SetPlayMode(playMode);
        m_VisibilityAnim.SetSpeed(speed);
        m_VisibilityAnim.SetFrame(static_cast<f32>(frame));
        m_Model.SetVisibilityAnim(&m_VisibilityAnim);
    }
}

// 0x00574260
bool AcFtr::BuildSkeletalAnim(nw::anim::res::ResAnim anim, u32 playMode, f32 speed)
{
    if (playMode < 2) {
        m_SkeletalAnim.Build(&m_Model, anim, GetModelAllocator(), 0);
        m_SkeletalAnim.SetPlayMode(playMode);
        m_SkeletalAnim.SetSpeed(speed);
        m_Model.SetSkeletalAnim(&m_SkeletalAnim);
        return true;
    }
    return false;
}

// 0x005742DC slot 0xC4
bool AcFtr::OnEndFinalize()
{
    return true;
}

// 0x005742E4
void AcFtr::PlaceReddSoldOutSign()
{
    if (stage::GetCurrent() != stage::NAME_GALLERY) {
        return;
    }
    if (!(m_Flags & FLAG_REDD_SIGN) && !Func76D39C(&m_CreateArg.item)) {
        return;
    }
    // 0x0094E6FC (guard 0x0094E6F8)
    static SvFgName s_Item(SvFgName::NAME_REDD_SOLD_OUT_SIGN);
    ssys::ma::Vec3 position(m_CenterPosition);
    ssys::ma::Vec3 offset(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_HALF_XF);
    if (m_pEntry != NULL && GetShape() == SHAPE_2X2) {
        offset.z = FdInfo::UNIT_WORLD_SIZE_XF;
    }
    ssys::ma::RotateY(&offset, m_Rotation.y);
    position.x += offset.x;
    position.y += offset.y;
    position.z += offset.z;
    // 0x009853D8 (guard 0x0094E6F4)
    static ssys::ma::Vec3 s_SoldOutSignScale(1.0f, 1.0f, 1.0f);
    fgobj::PlaceOther(s_Item, &position, &s_SoldOutSignScale, reinterpret_cast<s32>(this), 8.0f, false, false,
                      m_Rotation.y.value, false);
}

// 0x005744B8
void AcFtr::UpdateTalk()
{
    if (ObjTalkRecept::IsTalking()) {
        SetState(STATE_TALK_END);
    }
}

// 0x005744E4
void AcFtr::UpdateAudioIgnoreMaster()
{
    if (m_pAudio != NULL) {
        m_pAudio->SetIsIgnoreMaster(m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY ||
                                    m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN);
    }
}

// 0x00574518
bool AcFtr::BeginVanish()
{
    OnDisappear();
    if (m_pAudio != NULL) {
        if (m_pEntry != NULL && Func7491EC(m_pEntry)) {
            m_pAudio->StartSound(SE_OBJ_FUR_WALL_DISAPPEAR);
        } else {
            m_pAudio->StartSound(SE_OBJ_FUR_CMN_DISAPPEAR);
        }
    }
    return true;
}

// 0x0057458C slot 0xEC
bool AcFtr::LoadExtraAsync(const SvFgName* /*item*/, sead::Heap* /*heap*/)
{
    return true;
}

// 0x00574594
bool AcFtr::Switch()
{
    if (m_IsLocked) {
        return false;
    }
    if (m_CanSwitch) {
        m_IsOn = !m_IsOn;
    }
    return true;
}

// 0x005745CC slot 0xF8
bool AcFtr::PlayMoveSound(bool /*isPush*/)
{
    return false;
}

// 0x005745D4
void AcFtr::GetDrawPosition(ssys::ma::Vec3* out)
{
    GetWorldPosition(out, 0);
    const stage::Name stage = stage::GetCurrent();
    if (stage::IsKind(stage::KIND_OUTDOOR_OTHER, stage)) {
        out->y = FdInfo::GetUnitHeight(*out, FIELD_NAME_CURRENT);
    }
    if (stage == stage::NAME_RECYCLE_SHOP || stage::IsKind(stage::KIND_AUTO_CAMP, stage)) {
        if (GetShape() == SHAPE_1X1) {
            out->x += FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
        }
        if (stage == stage::NAME_RECYCLE_SHOP) {
            if (GetShape() == SHAPE_3X2) {
                out->x += FdInfo::UNIT_WORLD_SIZE_HALF_XF;
                out->z -= FdInfo::UNIT_WORLD_SIZE_ZF;
            } else if (GetShape() == SHAPE_3X3) {
                out->x += FdInfo::UNIT_WORLD_SIZE_HALF_XF;
                out->z -= FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
            }
        }
    }
}

// 0x00574714
void AcFtr::UpdateStop()
{
    // empty (in the original too)
}

// 0x00574718
bool AcFtr::BeginTalking()
{
    script::IFlowRecept::SetStart("OBJ_Modelhouse_Furniture", "OBJ_Modelhouse_Furniture");
    ObjTalkRecept::StartTalk();
    return true;
}

// 0x0057475C
void AcFtr::ResetUnitCache()
{
    m_UnitZ = -1;
    m_UnitX = -1;
}

// 0x0057476C
f32 AcFtr::GetMaxAnimFrames(u32 index, u32 mask)
{
    const u32 i = index & 1;
    const nw::gfx::res::ResGraphicsFile file = m_ResLoader.m_GraphicsFile;
    f32 frames = 0.0f;
    if ((mask & 1) && i < static_cast<u32>(file.GetSkeletalAnimsCount())) {
        const f32 size = nw::anim::res::ResAnim(file.GetSkeletalAnims(index)).GetFrameSize();
        if (frames < size) {
            frames = size;
        }
    }
    if ((mask & 14) && i < static_cast<u32>(file.GetTextureAnimsCount())) {
        const f32 size = nw::anim::res::ResAnim(file.GetTextureAnims(index)).GetFrameSize();
        if (frames < size) {
            frames = size;
        }
    }
    if ((mask & 16) && i < static_cast<u32>(file.GetVisibilityAnimsCount())) {
        const f32 size = nw::anim::res::ResAnim(file.GetVisibilityAnims(index)).GetFrameSize();
        if (frames < size) {
            frames = size;
        }
    }
    return frames;
}

// 0x00574884
void AcFtr::AlignToTarget(const ssys::ma::Vec3* target, bool force)
{
    const u8 shape = GetShape();
    if (shape == SHAPE_2X1) {
        AlignToTarget2X1(target, force);
    } else if (shape == SHAPE_3X2) {
        AlignToTarget3X2(target, force);
    }
}

// 0x005748C0
bool AcFtr::BeginStop()
{
    StopSelf();
    return true;
}

// 0x005748D0
void AcFtr::PlayFossilRight()
{
    if (m_pAudio != NULL) {
        m_pAudio->SetIsIgnoreMaster(true);
        m_pAudio->StartSound(SE_SYS_TOUR_GAME_FOSSIL_RIGHT);
    }
    SeadParticleHandle handle;
    u32 id = PARTICLE_CG_ITM_FOSSILRIGHT_S;
    const u8 shape = GetShape();
    if (shape == SHAPE_2X1) {
        id = PARTICLE_CG_ITM_FOSSILRIGHT_M;
    } else if (shape == SHAPE_2X2) {
        id = PARTICLE_CG_ITM_FOSSILRIGHT_L;
    }
    SeadParticle::Start(&handle, id, static_cast<const ssys::ma::Vec3*>(&m_Position), &m_Rotation, &VEC3_ONE, true, 0);
}

// 0x0057498C slot 0x108
// 0x00574984 (thunk 176)
void AcFtr::GetWord2C0(script::IWord* word, u32 index)
{
    if (index != 0) {
        // the music of the room
        SvFgName item(SvFgName::NAME_KK_CHORALE);
        SvRoom* room = Func6FA758(stage::GetCurrent());
        if (room != NULL) {
            item = room->playingSong;
        }
        script::WordFix<33> name = item.GetName(NULL);
        word->Copy(name);
        return;
    }
    SvFgName item(SvFgName::s_Empty);
    SvFgName otherItem(SvFgName::s_Empty);
    BsFtrMgr::GetTalkItems(&item, &otherItem);
    SvFgName talkItem(otherItem);
    if (talkItem.IsEmpty()) {
        talkItem = item;
    }
    script::WordFix<33> name = talkItem.GetName(NULL);
    word->Copy(name);
}

// 0x00574AF4
void AcFtr::PlayHammockIn()
{
    if (m_pAudio != NULL) {
        m_pAudio->StartSound(SE_FUR_HAMMOCK_CMN_IN);
    }
}

// 0x00574B18
void AcFtr::UpdateAppeared()
{
    if (m_pAudio != NULL) {
        if (m_pEntry != NULL && Func7491EC(m_pEntry)) {
            if (m_pAudio->IsPlaying(SE_OBJ_FUR_WALL_APPEAR)) {
                return;
            }
        } else if (m_pAudio->IsPlaying(SE_OBJ_FUR_CMN_APPEAR)) {
            return;
        }
    }
    if (m_pAudio != NULL) {
        m_pAudio->SetIsIgnoreMaster(false);
    }
    if (IsHutOfFossilTour(stage::GetCurrent()) && (m_Flags & FLAG_UNKNOWN_1) && IsSameInPreviousStage()) {
        PlayFossilRight();
        m_Flags &= ~FLAG_UNKNOWN_1;
    }
    if (BsFtrMgr::s_pInstance != NULL) {
        g_IsFtrAppearing = false;
    }
    SetState(STATE_IDLE);
}

// 0x00574C50
void AcFtr::PlayHammockOut()
{
    if (m_pAudio != NULL) {
        m_pAudio->StartSound(SE_FUR_HAMMOCK_CMN_OUT);
    }
}

// 0x00574C74 slot 0xC0
bool AcFtr::OnStartFinalize()
{
    if (m_pAudio != NULL) {
        m_pAudio->Stop();
        AudioObjFurnitureBase::Destroy(m_pAudio);
    }
    return true;
}

// 0x00574CA4 slot 0xBC
bool AcFtr::OnCalcHidden()
{
    return true;
}

// 0x00574CAC
bool AcFtr::BeginAppeared()
{
    m_Scale.z = 1.0f;
    m_Scale.y = 1.0f;
    m_Scale.x = 1.0f;
    return true;
}

// 0x00574CC8
void AcFtr::CalcPosition(ssys::ma::Vec3* out)
{
    const BsFtrMgr::CreateFtrArg& arg = m_CreateArg;
    if (arg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        // the preview of the catalog
        out->x = 0.0f;
        out->z = 0.0f;
        out->y = -18.0f;
        f32 height = 0.0f;
        if (m_pRoomParam != NULL) {
            height = static_cast<s8>(m_pRoomParam[2]);
        }
        out->y = -18.0f + static_cast<s32>(height);
        return;
    }
    FdInfo::ToCenterWorld(out, arg.x, arg.y);
    if (m_Layer < 2 && m_Layer != 0) {
        out->y = ftr::GetTopHeightAt(arg.x, arg.y);
    } else {
        if ((m_pEntry != NULL && Func7491EC(m_pEntry)) ||
            arg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
            out->y = 0.0f;
        } else {
            out->y = FdInfo::GetUnitHeight(arg.x, arg.y, FIELD_NAME_CURRENT);
        }
        if (stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage::GetCurrent())) {
            // the invisible seats and the radio of the camping cars
            const f32 scale = 0.95f;
            if (arg.item.IsName(SvFgName::NAME_RV_RIGHT_CHAIR_INVISIBLE)) {
                out->z += FdInfo::UNIT_WORLD_SIZE_HALF_XF * scale;
            } else if (arg.item.IsName(SvFgName::NAME_RV_LEFT_CHAIR_INVISIBLE)) {
                out->z -= FdInfo::UNIT_WORLD_SIZE_HALF_XF * scale;
            } else if (arg.item.IsName(SvFgName::NAME_RV_RADIO_INVISIBLE)) {
                out->y = FdInfo::GetUnitHeight(arg.x + 1, arg.y, FIELD_NAME_CURRENT);
                out->z += FdInfo::UNIT_WORLD_SIZE_HALF_XF * scale;
            }
        }
        if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent()) &&
            arg.item.IsName(SvFgName::NAME_RV_UNK_CHAIR_INVISIBLE)) {
            const stage::Name stage = stage::GetCurrent();
            if (stage == stage::NAME_AUTO_CAMP_L) {
                out->x = s_AutoCampLChairPosition.x;
                out->z = s_AutoCampLChairPosition.z;
            } else if (stage == stage::NAME_AUTO_CAMP_R) {
                out->x = s_AutoCampRChairPosition.x;
                out->z = s_AutoCampRChairPosition.z;
            }
        }
    }
    const u8 shape = GetShape();
    if (shape == SHAPE_2X1) {
        if (m_Layer == 1) {
            ssys::ma::Vec3 offset(FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, 0.0f);
            ssys::ma::RotateY(&offset, m_Rotation.y);
            out->x += offset.x;
            out->z += offset.z;
        }
    } else if (shape == SHAPE_2X2) {
        out->x += FdInfo::UNIT_WORLD_SIZE_HALF_XF;
        out->z += FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
    } else if (shape == SHAPE_3X2) {
        ssys::ma::Vec3 offset(-FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, FdInfo::UNIT_WORLD_SIZE_HALF_ZF);
        ssys::ma::RotateY(&offset, m_Rotation.y);
        out->x += offset.x;
        out->z += offset.z;
    }
}

// 0x0057504C slot 0xA4
bool AcFtr::OnStartInitialize()
{
    return true;
}

// 0x00575054
void AcFtr::SetAudioIgnoreMaster(bool isIgnoreMaster)
{
    if (m_pAudio != NULL) {
        m_pAudio->SetIsIgnoreMaster(isIgnoreMaster);
    }
}

// 0x00575070
void AcFtr::PlayAnimsFromEnd(u32 index, u32 playMode, u32 mask, f32 speed)
{
    const u32 i = index & 1;
    const nw::gfx::res::ResGraphicsFile file = m_ResLoader.m_GraphicsFile;
    if ((mask & 1) && i < static_cast<u32>(file.GetSkeletalAnimsCount())) {
        const nw::anim::res::ResAnim anim(file.GetSkeletalAnims(i));
        m_SkeletalAnim.ChangeAnim(anim);
        m_SkeletalAnim.SetPlayMode(playMode);
        m_SkeletalAnim.SetFrame(anim.GetFrameSize());
        m_SkeletalAnim.SetSpeed(speed);
    }
    if ((mask & 14) && i < static_cast<u32>(file.GetTextureAnimsCount())) {
        const nw::anim::res::ResAnim anim(file.GetTextureAnims(i));
        m_MaterialAnim.ChangeAnim(anim);
        m_MaterialAnim.SetPlayMode(playMode);
        m_MaterialAnim.SetFrame(anim.GetFrameSize());
        m_MaterialAnim.SetSpeed(speed);
    }
    if ((mask & 16) && i < static_cast<u32>(file.GetVisibilityAnimsCount())) {
        const nw::anim::res::ResAnim anim(file.GetVisibilityAnims(i));
        m_VisibilityAnim.ChangeAnim(anim);
        m_VisibilityAnim.SetPlayMode(playMode);
        m_VisibilityAnim.SetFrame(anim.GetFrameSize());
        m_VisibilityAnim.SetSpeed(speed);
    }
    m_IsAnimDirty = true;
}

// 0x00575218
bool AcFtr::ChangeSkeletalAnimToEnd(nw::anim::res::ResAnim anim, u32 playMode, f32 speed)
{
    if (playMode < 2) {
        m_SkeletalAnim.ChangeAnim(anim);
        m_SkeletalAnim.SetPlayMode(playMode);
        m_SkeletalAnim.SetSpeed(speed);
        m_SkeletalAnim.SetFrame(anim.GetFrameSize());
    }
    m_IsAnimDirty = true;
    return true;
}

// 0x00575274
void AcFtr::AlignToTarget2X1(const ssys::ma::Vec3* target, bool force)
{
    if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2 || GetShape() != SHAPE_2X1) {
        return;
    }
    if (!force && m_ParentLink.index != -1) {
        return;
    }
    // the half of the furniture nearer to the target stays (its center moves to the place of the module)
    // 0x00985364 (guard 0x0094E6DC)
    static ssys::ma::Vec3 s_AlignOffsets2X1[2] = {
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, 0.0f),
        ssys::ma::Vec3(-FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, 0.0f),
    };
    // 0x0098537C (guard 0x0094E6D8)
    static ssys::ma::Vec3 s_AlignOffset2X1(FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, 0.0f);
    ssys::ma::Vec3 point;
    sead::Vector3CalcCtr<f32>::mul(point, m_Mtx, s_AlignOffset2X1);
    f32 dx = point.x - target->x;
    f32 dz = point.z - target->z;
    const f32 a = dx * dx + dz * dz;
    const ssys::ma::Vec3 negated(-s_AlignOffset2X1.x, -s_AlignOffset2X1.y, -s_AlignOffset2X1.z);
    sead::Vector3CalcCtr<f32>::mul(point, m_Mtx, negated);
    dx = point.x - target->x;
    dz = point.z - target->z;
    const f32 b = dx * dx + dz * dz;
    const ssys::ma::Vec3 base = Func1501D0(this, 0);
    ssys::ma::Vec3 rotated(0.0f, 0.0f, 0.0f);
    nn::math::MTX34 rotation;
    ssys::ma::SetRotateY(&rotation, m_Rotation.y);
    const ssys::ma::Vec3* offset = (b < a) ? &s_AlignOffsets2X1[0] : &s_AlignOffsets2X1[1];
    m_AlignOffset2X1 = *offset;
    sead::Vector3CalcCtr<f32>::mul(rotated, rotation, *offset);
    m_Position.x = base.x - rotated.x;
    m_Position.z = base.z - rotated.z;
}

// 0x00575528
void AcFtr::AlignToTarget3X2(const ssys::ma::Vec3* target, bool force)
{
    if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2 || GetShape() != SHAPE_3X2) {
        return;
    }
    if (!force && m_ParentLink.index != -1) {
        return;
    }
    // 0x00985388 (guard 0x0094E6E4)
    static ssys::ma::Vec3 s_AlignOffsets3X2[2] = {
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, 0.0f),
        ssys::ma::Vec3(-FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, 0.0f),
    };
    // 0x009853A0 (guard 0x0094E6E0)
    static ssys::ma::Vec3 s_AlignOffset3X2(FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, 0.0f);
    ssys::ma::Vec3 point;
    sead::Vector3CalcCtr<f32>::mul(point, m_Mtx, s_AlignOffset3X2);
    f32 dx = point.x - target->x;
    f32 dz = point.z - target->z;
    const f32 a = dx * dx + dz * dz;
    const ssys::ma::Vec3 negated(-s_AlignOffset3X2.x, -s_AlignOffset3X2.y, -s_AlignOffset3X2.z);
    sead::Vector3CalcCtr<f32>::mul(point, m_Mtx, negated);
    dx = point.x - target->x;
    dz = point.z - target->z;
    const f32 b = dx * dx + dz * dz;
    const ssys::ma::Vec3 base = Func1501D0(this, 0);
    ssys::ma::Vec3 rotated(0.0f, 0.0f, 0.0f);
    nn::math::MTX34 rotation;
    ssys::ma::SetRotateY(&rotation, m_Rotation.y);
    const ssys::ma::Vec3* offset = (b < a) ? &s_AlignOffsets3X2[0] : &s_AlignOffsets3X2[1];
    m_AlignOffset3X2 = *offset;
    sead::Vector3CalcCtr<f32>::mul(rotated, rotation, *offset);
    m_Position.x = base.x - rotated.x;
    m_Position.z = base.z - rotated.z;
}

// 0x005757DC slot 0xA8
bool AcFtr::PrepareResources()
{
    return true;
}

// 0x005757E4 slot 0xB4
bool AcFtr::SetupAudio()
{
    ScStage* scene = stage::GetScene();
    if (scene == NULL) {
        return false;
    }
    ScStage::FtrSoundBank* bank = scene->m_FtrSoundBanks.GetBank(&m_SoundHandle);
    if (bank == NULL) {
        return false;
    }
    // (the allocator of the bank is the argument of the sound object, as in BsBgSeMgr)
    m_pAudio = AudioObjFurnitureBase::Create(reinterpret_cast<const SoundCreateArg*>(bank->GetAllocator(0)), 0);
    if (m_pAudio != NULL) {
        const u16 kind =
            (m_pEntry != NULL && m_pEntry->ftrSoundKind < SoundObjFurniture::KIND_NUM) ? m_pEntry->ftrSoundKind : 0;
        m_pAudio->Start(&m_CenterPosition, kind, m_IsOn);
        if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE ||
            stage::IsKind(stage::KIND_OUTDOOR_OTHER, stage::GetCurrent())) {
            m_pAudio->SetIsCueDisabled(true);
        }
    }
    if (m_pAudio != NULL) {
        m_pAudio->SetIsIgnoreMaster(m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY ||
                                    m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN);
    }
    return true;
}

// 0x0057590C slot 0xB0
bool AcFtr::OnModelBuilt()
{
    return true;
}

// 0x00575914 slot 0xAC
bool AcFtr::OnPrepared()
{
    return true;
}

// 0x0057591C slot 0xA0
// 0x007727C8 (thunk 104)
void AcFtr::OnTouch(const ssys::ma::Vec3* direction, void* object, u32 /*flags*/, f32 radius)
{
    // the own player pushes against a side of the furniture: the furniture is moved by the player
    AcPlayer* player = static_cast<AcPlayer*>(object);
    AcPlayer* self = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (self == NULL || player != self || m_State != STATE_IDLE) {
        return;
    }
    const s16 angle = math::Angle16::Atan2(direction->x, direction->z).value;
    const s16 back = angle + 0x8000;
    if (ssys::ma::GetAngleDistance(back, player->m_Rotation.y.value) >= 0x2AAB) {
        return;
    }
    // (the position of the player in the last frame)
    const ssys::ma::Vec3 playerPosition(player->m_BackupPosition);
    const ssys::ma::Vec3 center(m_Mtx.m[0][3], m_Mtx.m[1][3], m_Mtx.m[2][3]);
    ssys::ma::Vec3 size;
    GetRotatedSize(&size);
    const ssys::ma::Vec3 half(size.x * 0.5f, 0.0f, size.z * 0.5f);
    ssys::ma::Vec3 start;
    ssys::ma::Vec3 end;
    ssys::ma::Vec3 projection;
    ssys::ma::Vec3 edge;
    f32 along;
    f32 length;
    if (angle == 0 || angle == -0x8000) {
        const f32 minX = center.x - half.x;
        const f32 maxX = center.x + half.x;
        const f32 z = center.z + (angle == 0 ? half.z : -half.z);
        start = ssys::ma::Vec3(minX, 0.0f, z);
        end = ssys::ma::Vec3(maxX, 0.0f, z);
        projection = ssys::ma::Vec3(playerPosition.x, 0.0f, z);
        edge = ssys::ma::Vec3(center.x, 0.0f, z);
        along = playerPosition.x - minX;
        length = maxX - minX;
        if (minX + 2.0f > playerPosition.x || playerPosition.x > maxX - 2.0f) {
            return;
        }
    } else if (angle == 0x4000 || angle == -0x4000) {
        const f32 minZ = center.z - half.z;
        const f32 maxZ = center.z + half.z;
        const f32 x = center.x + (angle == 0x4000 ? half.x : -half.x);
        start = ssys::ma::Vec3(x, 0.0f, minZ);
        end = ssys::ma::Vec3(x, 0.0f, maxZ);
        projection = ssys::ma::Vec3(x, 0.0f, playerPosition.z);
        edge = ssys::ma::Vec3(x, 0.0f, center.z);
        along = playerPosition.z - minZ;
        length = maxZ - minZ;
        if (minZ + 2.0f > playerPosition.z || playerPosition.z > maxZ - 2.0f) {
            return;
        }
    } else {
        return;
    }
    const ssys::ma::Vec3 moved(edge.x + direction->x * radius, 0.0f, edge.z + direction->z * radius);
    ssys::ma::Vec3 movedTarget(moved);
    const f32 limit = FdInfo::UNIT_WORLD_SIZE_HALF_XF + FdInfo::UNIT_WORLD_SIZE_XF * 2.0f;
    if (length > limit) {
        // (the places on long furniture: half a unit in from the ends)
        // 0x0094E69C (guard 0x0094E698)
        static f32 s_Unit = FdInfo::UNIT_WORLD_SIZE_XF;
        // 0x0094E6A0 (guard 0x0094E694)
        static f32 s_Unit2 = FdInfo::UNIT_WORLD_SIZE_XF * 2.0f;
        // 0x0094E6A4 (guard 0x0094E690)
        static f32 s_Unit3 = FdInfo::UNIT_WORLD_SIZE_XF * 3.0f;
        // 0x0094E6A8 (guard 0x0094E68C)
        static f32 s_Half = FdInfo::UNIT_WORLD_SIZE_HALF_XF;
        // 0x0094E6AC (guard 0x0094E688)
        static f32 s_UnitHalf = FdInfo::UNIT_WORLD_SIZE_HALF_XF + FdInfo::UNIT_WORLD_SIZE_XF;
        // 0x0094E6B0 (guard 0x0094E684)
        static f32 s_Unit2Half = limit;
        (void)s_Unit;
        (void)s_Unit2;
        (void)s_Unit3;
        (void)s_UnitHalf;
        if (along < s_Half) {
            ssys::ma::Vec3 dir(end.x - start.x, 0.0f, end.z - start.z);
            ssys::ma::Normalize(&dir);
            projection = ssys::ma::Vec3(start.x + dir.x * s_Half, start.y + dir.y * s_Half, start.z + dir.z * s_Half);
        } else if (along > s_Unit2Half) {
            ssys::ma::Vec3 dir(end.x - start.x, 0.0f, end.z - start.z);
            ssys::ma::Normalize(&dir);
            projection = ssys::ma::Vec3(start.x + dir.x * s_Unit2Half, start.y + dir.y * s_Unit2Half,
                                        start.z + dir.z * s_Unit2Half);
        }
        movedTarget = ssys::ma::Vec3(projection.x + direction->x * radius, 0.0f, projection.z + direction->z * radius);
    } else {
        const f32 limit2 = FdInfo::UNIT_WORLD_SIZE_XF + FdInfo::UNIT_WORLD_SIZE_HALF_XF;
        if (limit2 < length) {
            if (along < FdInfo::UNIT_WORLD_SIZE_HALF_XF) {
                ssys::ma::Vec3 dir(end.x - start.x, 0.0f, end.z - start.z);
                ssys::ma::Normalize(&dir);
                const f32 d = FdInfo::UNIT_WORLD_SIZE_HALF_XF;
                projection = ssys::ma::Vec3(start.x + dir.x * d, start.y + dir.y * d, start.z + dir.z * d);
            } else if (along > limit2) {
                ssys::ma::Vec3 dir(end.x - start.x, 0.0f, end.z - start.z);
                ssys::ma::Normalize(&dir);
                projection = ssys::ma::Vec3(start.x + dir.x * limit2, start.y + dir.y * limit2,
                                            start.z + dir.z * limit2);
            }
            movedTarget =
                ssys::ma::Vec3(projection.x + direction->x * radius, 0.0f, projection.z + direction->z * radius);
        }
    }
    const u8 shape = GetShape();
    if (shape == SHAPE_2X1 && (m_Flags & FLAG_UNKNOWN_12) && player != NULL) {
        AlignToTarget2X1(static_cast<const ssys::ma::Vec3*>(&player->m_Position), false);
    } else if (shape == SHAPE_3X2 && (m_Flags & FLAG_UNKNOWN_12) && player != NULL) {
        AlignToTarget3X2(static_cast<const ssys::ma::Vec3*>(&player->m_Position), false);
    }
    u16 relative = angle - m_Rotation.y.value;
    if (m_Layer < 2 && m_Layer == 1) {
        const AcFtr* below = static_cast<const AcFtr*>(ftr::GetUnitMap()->GetActorAt(&center, 0));
        if (below != NULL) {
            relative = angle - below->m_Rotation.y.value - m_ParentLink.angle;
        }
    }
    const u32 quarter = GetQuarterOfAngle(&relative);
    ftr::g_Touch.Set(ftr::GetFtrActors()->GetIndex(this), quarter, &playerPosition,
                     static_cast<const ssys::ma::Vec3*>(&player->m_Position),
               &movedTarget, &moved, back, radius);
}

// 0x00575F70
AcFtr::Slot::Slot() : item()
{
    item = SvFgName::s_Empty;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    index = 0;
    objectIndex = -1;
}

// 0x00575FB4
AcFtr::Slot::~Slot()
{
    // (only the members are destroyed)
}

// 0x00575FB8
bool AcFtr::MaterialDayNight::Setup(const nw::gfx::res::ResModelData* model, const char* name, bool isNight)
{
    if (model == NULL) {
        return false;
    }
    nw::gfx::res::ResMaterialData* material = NULL;
    if (name != NULL) {
        material = static_cast<nw::gfx::res::ResMaterialData*>(
            const_cast<void*>(nw::gfx::res::ResModel(model).ptr()->materials.GetData(name)));
    }
    if (material == NULL) {
        return false;
    }
    m_DayNight.Reset(isNight);
    m_pMaterial = material;
    Update();
    return true;
}

// 0x005760A0
AcFtr::MaterialDayNight::MaterialDayNight() : m_pMaterial(NULL)
{
}

// 0x005760B4 slot 0x30
oml::framework::Result AcFtr::Draw()
{
    ssys::ma::Vec3 position;
    GetDrawPosition(&position);
    if (IsVisible() && !IsCulled(&position)) {
        AddToScene();
        UpdateShadow(&position);
        PlaceReddSoldOutSign();
    }
    if (m_pEntry != NULL && Func7491EC(m_pEntry) &&
        m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        // the wall items fade with the wall
        const nw::gfx::res::ResModelData* model = GetResModel(0);
        if (model != NULL && BsCamera::s_pInstance != NULL) {
            g3d::SetAmbientAndDiffuse(model,
                                      m_HeightMode == HEIGHT_MODE_ON_FTR ? 1.0f : camera::GetWallAlpha(&position, m_Rotation.y.value));
        }
        ShowHangup();
    }
    if (m_pEntry != NULL && m_pEntry->kind < item::KIND_END &&
        (m_pEntry->kind == item::KIND_FISH || m_pEntry->kind == item::KIND_DIVE_FISH)) {
        // the water of the fish tanks flows
        const nw::gfx::res::ResModel model(GetResModel(0));
        nw::gfx::res::ResMaterialData* material = NULL;
        if (model.IsValid()) {
            material = model.FindMaterial("wt_m").ptr();
        }
        if (material != NULL) {
            nw::gfx::res::ResTextureCoordinatorData& coordinator = material->textureCoordinators[0];
            nn::math::VEC2 translate(coordinator.translate.x + 0.0033333334f, coordinator.translate.y);
            if (translate.x > 1.0f) {
                translate.x = 0.0f;
            }
            if (translate.x != coordinator.translate.x || translate.y != coordinator.translate.y) {
                coordinator.translate = translate;
                coordinator.isDirty = true;
            }
            material->textureCoordinatorsHash = 0;
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00576284
bool AcFtr::Timer::Tick()
{
    if (m_Count == 0) {
        return true;
    }
    m_Count--;
    return false;
}

// 0x005762A0
void AcFtr::Timer::Set(u32 count)
{
    m_Max = count;
    m_Count = count;
}

// 0x005762AC (folded)
AcFtr::Timer::Timer() : m_Max(0), m_Count(0)
{
}

// 0x005762AC
void AcFtr::Timer::Clear()
{
    m_Max = 0;
    m_Count = 0;
}

// 0x005762BC
AcFtr::FtrUnitList::FtrUnitList() : num(0), center(VEC3_ZERO), extraNum(0)
{
}

// 0x00576308 slot 0x100
void AcFtr::OnRotate(bool /*isLeft*/)
{
    // empty (in the original too)
}

// 0x0057630C
void AcFtr::UpdateUnits(bool flag, const ssys::ma::Vec3* offset, math::Angle16 angle, bool updateIndex)
{
    if ((m_Flags & FLAG_NO_UNITS) ||
        m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        return;
    }
    FtrUnitList list;
    nn::math::MTX34 mtx;
    GetUnits(&list, offset, &angle, &mtx);
    m_UnitList = list;
    const u8 layer = m_Layer < 2 ? m_Layer : 0;
    SvFgName item(SvFgName::s_Empty);
    if (layer != 0) {
        // 0x009853AC (guard 0x0094E6E8)
        static ssys::ma::Vec3 s_Forward(0.0f, 0.0f, 1.0f);
        ssys::ma::Vec3 forward;
        sead::Vector3CalcCtr<f32>::rotate(forward, mtx, s_Forward);
        const u16 direction = math::Angle16::Atan2(forward.x, forward.z).value;
        SvFgName oriented;
        oriented.Func311860(m_CreateArg.item, GetQuarterOfAngle(&direction));
        item = oriented;
    } else {
        const u16 direction = m_Rotation.y.value + angle.value;
        SvFgName oriented;
        oriented.Func311860(m_CreateArg.item, GetQuarterOfAngle(&direction));
        item = oriented;
    }
    for (u32 i = 0; i < list.num; i++) {
        const FtrUnitList::Unit& unit = list.units[i];
        if (i == 0 && m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2) {
            ftr::PlaceFtrItem(stage::GetCurrent(), unit.x, unit.z, layer, m_IsOn, &item, flag);
        }
        ftr::GetUnitMap()->Take(this, unit.x, unit.z, layer);
    }
    if (updateIndex) {
        const u32 info = GetUnitInfo(offset, &angle);
        if (m_Index != info) {
            SetIndexOnly(info);
        }
    }
}

// 0x0057662C
bool AcFtr::MaterialDayNightList::Set(bool isNight, bool fade, bool flag)
{
    bool result = false;
    if (m_Num != 0) {
        for (MaterialDayNight* p = m_Items; p < m_Items + ITEM_NUM; p++) {
            result |= p->m_DayNight.Set(isNight, fade, flag);
        }
    }
    return result;
}

// 0x00576688
bool AcFtr::MaterialDayNightList::Setup(const nw::gfx::res::ResModelData* model, bool isNight)
{
    m_Num = 0;
    for (u32 i = 0; i < ITEM_NUM; i++) {
        const bool isFound = m_Items[i].Setup(model, s_MaterialNames[i], isNight);
        m_Num = (m_Num | isFound) != 0;
    }
    return m_Num;
}

// 0x005767B4
void AcFtr::MaterialDayNightList::Update()
{
    if (m_Num == 0) {
        return;
    }
    for (MaterialDayNight* p = m_Items; p < m_Items + ITEM_NUM; p++) {
        p->Update();
    }
}

// 0x00576834 slot 0x24
oml::framework::Result AcFtr::Calc()
{
    m_Flags &= ~FLAG_SHADOW_DIRTY;
    if (m_State < STATE_NUM) {
        (this->*s_UpdateFuncs[m_State])();
    }
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        Func1501F0(this);
    }
    UpdateModelMatrix();
    if (m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2) {
        vf_0xD4();
        UpdateBg();
    } else {
        UpdateBgRegistration();
    }
    if (m_State != STATE_APPEAR && m_State != STATE_SOLD) {
        UpdateAudio();
        OnCalc();
    } else {
        OnCalcHidden();
        if (m_WasOn != m_IsOn && m_CanSwitch) {
            m_WasOn = m_IsOn = !m_IsOn;
        }
    }
    if (m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2) {
        ssys::ma::Vec3 position;
        GetDrawPosition(&position);
        m_Slots.Draw(this, IsVisible() && !IsCulled(&position));
    }
    if (m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        UpdateLight();
        if (m_Children.num != 0 && (m_Layer >= 2 || m_Layer == 0)) {
            // the furniture on top is calculated after this one
            const s32 self = ftr::GetFtrActors()->GetIndex(this);
            for (u32 i = 0; i < Children::CHILD_NUM; i++) {
                AcFtr* child = static_cast<AcFtr*>(ftr::GetFtrActors()->Get(m_Children.indices[i & 3]));
                if (child != NULL && child->m_Layer < 2 && child->m_Layer == 1 && child->m_ParentLink.index == self &&
                    !(child->m_Flags & FLAG_NOTIFIED) && (child->m_Flags & FLAG_INITIALIZED)) {
                    child->Calc();
                }
            }
        }
        m_WasOn = m_IsOn;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00576AAC
void AcFtr::MoveBy(const ssys::ma::Vec3* offset, math::Angle16 angle, bool updateCache, bool detach)
{
    if (CanCarry()) {
        for (u32 i = 0; i < Children::CHILD_NUM; i++) {
            void* child = ftr::GetFtrActors()->Get(m_Children.indices[i & 3]);
            if (child != NULL) {
                Func1501E8(child, true);
            }
        }
    }
    const s16 savedIndex = m_ParentLink.index;
    if (detach) {
        m_ParentLink.index = -1;
    }
    FtrUnitList list;
    const math::Angle16 zero = {0};
    GetUnits(&list, NULL, &zero, NULL);
    RemoveUnits(true, true);
    UpdateUnits(true, offset, angle, true);
    if (CanCarry()) {
        for (u32 i = 0; i < Children::CHILD_NUM; i++) {
            AcFtr* child = static_cast<AcFtr*>(ftr::GetFtrActors()->Get(m_Children.indices[i & 3]));
            if (child != NULL) {
                child->UpdateUnits(true, offset, angle, true);
                if (updateCache && child->m_UnitX == -1 && child->m_UnitZ == -1 && child->m_State == STATE_IDLE) {
                    s32 x;
                    s32 z;
                    if (child->GetPlacedUnit(&x, &z, offset, &angle)) {
                        child->m_UnitX = x;
                        child->m_UnitZ = z;
                    }
                }
            }
        }
    }
    if (updateCache && m_UnitX == -1 && m_UnitZ == -1 && m_State == STATE_IDLE) {
        s32 x;
        s32 z;
        if (GetPlacedUnit(&x, &z, offset, &angle)) {
            m_UnitX = x;
            m_UnitZ = z;
        }
    }
    if (detach) {
        m_ParentLink.index = savedIndex;
    }
}

// 0x00576CB0
void AcFtr::RegisterBg()
{
    if (m_pEntry != NULL && Func7491EC(m_pEntry)) {
        return;
    }
    if (m_pRoomParam != NULL && (m_pRoomParam[4] & 4)) {
        return;
    }
    if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        return;
    }
    const ssys::ma::Vec3 center(m_Mtx.m[0][3], m_Mtx.m[1][3], m_Mtx.m[2][3]);
    ssys::ma::Vec3 size;
    GetSize(&size);
    size.y = ftr::GetFtrBoxHeight();
    bgcheck::MoveBg::Set(center, size, m_Rotation.y, 8, 0x7FFFFFFF, reinterpret_cast<u32>(this), m_BgScale);
}

// 0x00576D68
bool AcFtr::CanPlaceAt(const ssys::ma::Vec3* offset, const math::Angle16* angle, bool flag)
{
    Field* field = FdInfo::GetCurrentField();
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (field == NULL || player == NULL || m_State != STATE_IDLE || m_IsLocked) {
        return false;
    }
    if (!ftr::CanArrange()) {
        return false;
    }
    if (GetLayer() == LAYER_ON_FTR && GetShape() == SHAPE_1X1) {
        if (flag && angle->value != 0) {
            return true;
        }
    } else if (flag && static_cast<s16>(angle->value) == -0x8000) {
        return true;
    }
    if (GetLayer() == LAYER_FLOOR) {
        FtrUnitList current;
        const math::Angle16 zero = {0};
        GetUnits(&current, NULL, &zero, NULL);
        for (u32 i = 0; i < current.num; i++) {
            AcFtr* ftr =
                static_cast<AcFtr*>(ftr::GetUnitMap()->GetActor(current.units[i].x, current.units[i].z, 1));
            if (ftr != NULL && ftr->m_State != STATE_IDLE) {
                return false;
            }
        }
    }
    // the player and four points around the player
    // 0x00985328 (guard 0x0094E6D4)
    static ssys::ma::Vec3 s_PlayerOffsets[5] = {
        ssys::ma::Vec3(0.0f, 0.0f, 0.0f), ssys::ma::Vec3(0.5f, 0.0f, 0.0f), ssys::ma::Vec3(-0.5f, 0.0f, 0.0f),
        ssys::ma::Vec3(0.0f, 0.0f, 0.5f), ssys::ma::Vec3(0.0f, 0.0f, -0.5f),
    };
    const f32 far = FdInfo::UNIT_WORLD_SIZE_XF * 2.0f;
    const u8 shape = GetShape();
    for (u32 k = 0; k < 5; k++) {
        const ssys::ma::Vec3 point(player->m_Position.x + s_PlayerOffsets[k].x,
                                   player->m_Position.y + s_PlayerOffsets[k].y,
                                   player->m_Position.z + s_PlayerOffsets[k].z);
        s32 playerX;
        s32 playerZ;
        FdInfo::ToUnit(playerX, playerZ, point);
        RemoveUnits(false, false);
        FtrUnitList moved;
        GetUnits(&moved, offset, angle, NULL);
        FtrUnitList half;
        const math::Angle16 halfAngle = {static_cast<u16>(static_cast<s16>(angle->value) >> 1)};
        GetUnits(&half, offset, &halfAngle, NULL);
        for (u32 i = 0; i < moved.num; i++) {
            const s32 x = moved.units[i].x;
            const s32 z = moved.units[i].z;
            if (offset == NULL) {
                if ((m_Flags & FLAG_UNKNOWN_12) && !flag) {
                    if (playerX == x && playerZ == z) {
                        goto fail;
                    }
                    if (shape == SHAPE_2X1) {
                        s32 unitX = 0;
                        s32 unitZ = 0;
                        FdInfo::ToUnit(unitX, unitZ, m_Position);
                        if (std::abs(unitX - playerX) + std::abs(unitZ - playerZ) != 1) {
                            goto fail;
                        }
                    }
                    if (shape == SHAPE_3X2) {
                        s32 unitX = 0;
                        s32 unitZ = 0;
                        const ssys::ma::Vec3 q(m_Position.x + m_AlignOffset3X2.x, m_Position.y,
                                               m_Position.z + m_AlignOffset3X2.x);
                        FdInfo::ToUnit(unitX, unitZ, q);
                        if (static_cast<f32>(static_cast<u32>(std::abs(unitX - playerX) + std::abs(unitZ - playerZ))) >
                            far) {
                            goto fail;
                        }
                    }
                }
                const s32 halfX = half.units[i].x;
                const s32 halfZ = half.units[i].z;
                const SvFgName* fg = field->GetFg(halfX, halfZ, 0);
                if (GetLayer() == LAYER_ON_FTR) {
                    fg = field->GetFg(halfX, halfZ, 1);
                }
                if (fg != NULL && !fg->IsEmpty()) {
                    goto fail;
                }
                if (shape == SHAPE_3X2) {
                    const SvFgName* fg0 = field->GetFg(half.extraUnits[0].x, half.extraUnits[0].z, 0);
                    const SvFgName* fg1 = field->GetFg(half.extraUnits[1].x, half.extraUnits[1].z, 0);
                    if (fg0 != NULL && !fg0->IsEmpty()) {
                        goto fail;
                    }
                    if (fg1 != NULL && !fg1->IsEmpty()) {
                        goto fail;
                    }
                }
                if (m_pEntry == NULL || (m_pEntry->unk_0x1B[1] & 4)) {
                    if (ftr::IsNextToWallItem(halfX, halfZ)) {
                        goto fail;
                    }
                }
            }
            {
                const SvFgName* fg = field->GetFg(x, z, 0);
                if (fg != NULL && !fg->IsEmpty()) {
                    goto fail;
                }
                if (!Func3000E8(x, z)) {
                    goto fail;
                }
                if (m_pEntry == NULL || (m_pEntry->unk_0x1B[1] & 4)) {
                    if (ftr::IsNextToWallItem(x, z)) {
                        goto fail;
                    }
                }
                if (angle->value == 0) {
                    ssys::ma::Vec3 q(point);
                    if (offset != NULL) {
                        q.x += offset->x;
                        q.y += offset->y;
                        q.z += offset->z;
                    }
                    s32 unitX;
                    s32 unitZ;
                    FdInfo::ToUnit(unitX, unitZ, q);
                    AcFtr* at = static_cast<AcFtr*>(ftr::GetUnitMap()->GetActor(unitX, unitZ, 0));
                    const f32 dh = FdInfo::GetUnitHeight(q, FIELD_NAME_CURRENT) -
                                   FdInfo::GetUnitHeight(point, FIELD_NAME_CURRENT);
                    if ((m_Flags & FLAG_UNKNOWN_12) &&
                        (at == NULL || (at->m_pRoomParam != NULL && (at->m_pRoomParam[4] & 4)) || at == this) &&
                        GetAttribute95E740At(q, FIELD_NAME_CURRENT) == -1 && std::fabs(dh) <= FLT_EPSILON) {
                        continue;
                    }
                    const FieldName fieldName = GetFieldName(stage::GetCurrent());
                    if (at == NULL || at->m_pEntry == NULL || !Func7491EC(at->m_pEntry)) {
                        goto fail;
                    }
                    if (!FdInfo::IsAttributeIn891666(unitX, unitZ, fieldName)) {
                        goto fail;
                    }
                }
            }
        }
    }
    {
        const math::Angle16 zero = {0};
        UpdateUnits(false, NULL, zero, false);
    }
    return true;
fail:
    const math::Angle16 zero = {0};
    UpdateUnits(false, NULL, zero, false);
    return false;
}

// 0x005775E0
bool AcFtr::CanPlaceAt(const ssys::ma::Vec3* offset)
{
    const math::Angle16 zero = {0};
    return CanPlaceAt(offset, &zero, false);
}

// 0x005775F8
void AcFtr::RemoveUnits(bool flag, bool alsoLayer1)
{
    if ((m_Flags & FLAG_NO_UNITS) ||
        m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        return;
    }
    const u8 layer = GetLayer();
    FtrUnitList list;
    nn::math::MTX34 mtx;
    const math::Angle16 zero = {0};
    GetUnits(&list, NULL, &zero, &mtx);
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return;
    }
    for (u32 i = 0; i < list.num; i++) {
        const s32 x = list.units[i].x;
        const s32 z = list.units[i].z;
        if (m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2) {
            const SvFgName* fg = field->GetFg(x, z, layer);
            if (fg != NULL && Func76B044(fg)) {
                ftr::RemoveFtrItem(stage::GetCurrent(), x, z, layer, m_IsOn, fg, alsoLayer1, flag);
            }
        }
        ftr::UnitMap* map = ftr::GetUnitMap();
        map->Leave(this, x, z, layer);
        if (alsoLayer1 && layer == 0 && map->GetIndex(x, z, 1) != -1) {
            map->Leave(this, x, z, 1);
        }
    }
}

// 0x00577790
bool AcFtr::Slots::Setup(AcFtr* ftr)
{
    if (m_IsSetup) {
        return true;
    }
    FtrUnitList list;
    const math::Angle16 zero = {0};
    ftr->GetUnits(&list, NULL, &zero, NULL);
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    bool isOk = true;
    Clear();
    nn::math::MTX34 mtx;
    const math::Angle16 zero2 = {0};
    ftr->GetMatrix(&mtx, NULL, &zero2, false);
    sead::Matrix34CalcCtr<f32>::inverse(mtx, mtx);
    for (u32 i = 0; i < list.num; i++) {
        const s32 x = list.units[i].x;
        const s32 z = list.units[i].z;
        const SvFgName* fg = field->GetFg(x, z, 1);
        if (fg == NULL || (!Func76910C(fg) && !fg->Func769190())) {
            continue;
        }
        ssys::ma::Vec3 world;
        FdInfo::ToCenterWorld(&world, x, z);
        world.y = ftr->m_pRoomParam != NULL ? static_cast<s8>(ftr->m_pRoomParam[3]) + ftr->m_Position.y : 0.0f;
        ssys::ma::Vec3 local;
        sead::Vector3CalcCtr<f32>::mul(local, mtx, world);
        const s16 objectIndex = fgobj::Func59C590(x, z);
        bool isFound = false;
        for (u32 j = 0; j < SLOT_NUM; j++) {
            if (m_Items[j & 3].item.IsEmpty()) {
                Slot& slot = m_Items[j & 3];
                if (slot.item.IsEmpty()) {
                    slot.item = *fg;
                    slot.position = local;
                    slot.index = j;
                    slot.objectIndex = objectIndex;
                }
                isFound = true;
                break;
            }
        }
        isOk &= isFound;
    }
    if (isOk) {
        m_IsSetup = true;
    } else {
        Clear();
    }
    return isOk;
}

// 0x00577A40
void AcFtr::Slots::Release(AcFtr* ftr)
{
    if (!m_IsSetup) {
        return;
    }
    for (u32 i = 0; i < SLOT_NUM; i++) {
        Slot& slot = m_Items[i & 3];
        if (slot.item.IsEmpty()) {
            continue;
        }
        nn::math::MTX34 mtx;
        const math::Angle16 zero = {0};
        ftr->GetMatrix(&mtx, NULL, &zero, false);
        nn::math::MTX34 translation;
        MakeTranslation(&translation, slot.position);
        sead::Matrix34CalcCtr<f32>::multiply(mtx, mtx, translation);
        const ssys::ma::Vec3 world(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
        s32 x;
        s32 z;
        FdInfo::ToUnit(x, z, world);
        if (slot.objectIndex >= 0) {
            fgobj::Func59D290(x, z, slot.objectIndex);
        }
        ftr::PlaceItemOnFtr(stage::GetCurrent(), &slot.item, x, z, true);
    }
    Clear();
}

// 0x00577BC4
void AcFtr::Slots::Draw(AcFtr* ftr, bool isVisible)
{
    for (u32 i = 0; i < SLOT_NUM; i++) {
        Slot& slot = m_Items[i & 3];
        if (slot.item.IsEmpty()) {
            continue;
        }
        nn::math::MTX34 mtx;
        const math::Angle16 zero = {0};
        ftr->GetMatrix(&mtx, NULL, &zero, true);
        nn::math::MTX34 translation;
        MakeTranslation(&translation, slot.position);
        sead::Matrix34CalcCtr<f32>::multiply(mtx, mtx, translation);
        const ssys::ma::Vec3 world(mtx.m[0][3], mtx.m[1][3], mtx.m[2][3]);
        if (slot.objectIndex >= 0) {
            FtrTopItemObject* object = Func1501F8(slot.objectIndex);
            object->isOnFtr = 1;
            object->position = world;
        }
        if (isVisible) {
            // 0x009853E4 (guard 0x0094E700)
            static ssys::ma::Vec3 s_SlotItemScale(1.0f, 1.0f, 1.0f);
            fgobj::PlaceOther(slot.item, &world, &s_SlotItemScale, reinterpret_cast<s32>(ftr) + slot.index, 8.0f, false,
                              ftr->GetIndex() != PROC_AC_FTR_CHAIR, 0, false);
        }
    }
}

// 0x00577D9C slot 0x50
void AcFtr::vf_0x50(u8 message, netgame::PlayerNo player)
{
    OnMessage(message, player);
}

// 0x00577DA8
void AcFtr::UpdateBg()
{
    ssys::ma::Chase(&m_BgScale, 1.0f, 1.0f / 30.0f);
    if (m_pEntry != NULL && Func7491EC(m_pEntry)) {
        return;
    }
    if (m_pRoomParam != NULL && (m_pRoomParam[4] & 4)) {
        return;
    }
    if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        return;
    }
    ssys::ma::Vec3 center(m_Mtx.m[0][3], m_Mtx.m[1][3], m_Mtx.m[2][3]);
    m_CenterPosition = center;
    if (GetLayer() == LAYER_ON_FTR && center.y < 16.0f) {
        center.y = FdInfo::GetHeightOrBgHeight(center, FIELD_NAME_CURRENT) + 16.0f;
    }
    if (m_CreateArg.item.GetFgNameId() == SvFgName::NAME_RV_RADIO_INVISIBLE &&
        stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage::GetCurrent())) {
        center.y = FdInfo::GetUnitHeight(m_CreateArg.x + 1, m_CreateArg.y, FIELD_NAME_CURRENT);
    }
    UpdateBox(center, m_Rotation.y, m_BgScale);
}

// 0x00577EF8
void AcFtr::SetLightOn(bool isOn, bool keepPrevious)
{
    if (keepPrevious) {
        m_IsOn = isOn;
        return;
    }
    m_WasOn = m_IsOn = isOn;
}

// 0x00577F10 slot 0xFC
void AcFtr::OnRotateEnd()
{
    // empty (in the original too)
}

// --- the model loads of the item (the bodies fall into ftr::ResLoader)

// 0x004EAA30 slot 0xE0
bool AcFtr::LoadModel(const SvFgName* item, sead::Heap* heap)
{
    return m_ResLoader.Load(item, heap,
                            m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE);
}

// 0x004EA874 slot 0xE4
bool AcFtr::LoadModelAsync(const SvFgName* item, sead::Heap* heap)
{
    return m_ResLoader.LoadAsync(item, heap,
                                 m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE);
}

// --- the inline copies of the original (0x007510AC..0x00752D94)

// 0x007510AC
bool AcFtr::IsOn()
{
    return m_IsOn;
}

// 0x007510B8
bool AcFtr::IsTheremin()
{
    return GetFtrKind() == FTR_KIND_THEREMIN;
}

// 0x007510D0
bool AcFtr::IsWallItem()
{
    if (m_pEntry == NULL) {
        return false;
    }
    return Func7491EC(m_pEntry);
}

// 0x007510E4
void AcFtr::GetUnits(FtrUnitList* out, const ssys::ma::Vec3* offset, const math::Angle16* angle, nn::math::MTX34* mtx)
{
    if (out == NULL) {
        return;
    }
    out->num = 0;
    out->extraNum = 0;
    out->center.x = 0.0f;
    out->center.y = 0.0f;
    out->center.z = 0.0f;
    ssys::ma::Vec3 position = m_Position;
    if (offset != NULL) {
        position.x += offset->x;
        position.y += offset->y;
        position.z += offset->z;
    }
    nn::math::MTX34 localMtx;
    if (mtx == NULL) {
        mtx = &localMtx;
    }
    GetMatrix(mtx, offset, angle, false);
    s32 x;
    s32 z;
    switch (GetShapeOf(m_pEntry)) {
    case SHAPE_3X3:
        FdInfo::ToUnit(x, z, position);
        out->Add(x, z);
        out->Add(x - 1, z - 1);
        out->Add(x, z - 1);
        out->Add(x + 1, z - 1);
        out->Add(x - 1, z);
        out->Add(x + 1, z);
        out->Add(x - 1, z + 1);
        out->Add(x, z + 1);
        out->Add(x + 1, z + 1);
        out->center = position;
        break;
    case SHAPE_3X2: {
        // the centers of the six units in the space of the furniture
        // 0x00985268 (guard 0x0094E6C4)
        static const ssys::ma::Vec3 s_Units3X2[6] = {
            ssys::ma::Vec3(0.0f, 0.0f, -FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
            ssys::ma::Vec3(-FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, -FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
            ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, -FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
            ssys::ma::Vec3(-FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
            ssys::ma::Vec3(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
            ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF, 0.0f, FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
        };
        for (u32 i = 0; i < 6; i++) {
            ssys::ma::Vec3 point;
            sead::Vector3CalcCtr<f32>::mul(point, *mtx, s_Units3X2[i]);
            FdInfo::ToUnit(x, z, point);
            if (i == 0) {
                out->center = point;
            }
            out->Add(x, z);
        }
        // the units at the ends of the long side (only while the furniture is turned)
        // 0x009852B0 (guard 0x0094E6C0)
        static const ssys::ma::Vec3 s_ExtraUnits3X2[FtrUnitList::EXTRA_UNIT_NUM] = {
            ssys::ma::Vec3(-(FdInfo::UNIT_WORLD_SIZE_XF + FdInfo::UNIT_WORLD_SIZE_HALF_XF), 0.0f, 0.0f),
            ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF + FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, 0.0f),
        };
        if (angle->value != 0) {
            for (u32 i = 0; i < FtrUnitList::EXTRA_UNIT_NUM; i++) {
                ssys::ma::Vec3 point;
                sead::Vector3CalcCtr<f32>::mul(point, *mtx, s_ExtraUnits3X2[i]);
                FdInfo::ToUnit(x, z, point);
                out->AddExtra(x, z);
            }
        }
        break;
    }
    case SHAPE_2X2:
        position.x -= FdInfo::UNIT_WORLD_SIZE_HALF_XF;
        position.z -= FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
        FdInfo::ToUnit(x, z, position);
        out->Add(x, z);
        out->Add(x + 1, z);
        out->Add(x, z + 1);
        out->Add(x + 1, z + 1);
        out->center = position;
        break;
    case SHAPE_2X1: {
        // 0x009852C8 (guard 0x0094E6BC)
        static const ssys::ma::Vec3 s_Units2X1[2] = {
            ssys::ma::Vec3(-FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, 0.0f),
            ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, 0.0f),
        };
        for (u32 i = 0; i < 2; i++) {
            ssys::ma::Vec3 point;
            sead::Vector3CalcCtr<f32>::mul(point, *mtx, s_Units2X1[i]);
            FdInfo::ToUnit(x, z, point);
            if (i == 0) {
                out->center = point;
            }
            out->Add(x, z);
        }
        break;
    }
    case SHAPE_1X1: {
        // 0x009852E0 (guard 0x0094E6B8)
        static const ssys::ma::Vec3 s_Unit1X1(0.0f, 0.0f, 0.0f);
        ssys::ma::Vec3 point;
        sead::Vector3CalcCtr<f32>::mul(point, *mtx, s_Unit1X1);
        FdInfo::ToUnit(x, z, point);
        out->center = point;
        out->Add(x, z);
        break;
    }
    }
}

// 0x007518B0
bool AcFtr::IsRoomParamFlag2()
{
    if (m_pRoomParam == NULL) {
        return false;
    }
    return (m_pRoomParam[4] >> 2) & 1;
}

// 0x007518CC
const SvFgName* AcFtr::GetOrientedItem()
{
    // 0x0094E6CC (guard 0x0094E6C8)
    static SvFgName s_OrientedItem;
    u16 angle = GetAngleOf(this);
    s_OrientedItem.Func311860(m_CreateArg.item, GetQuarterOfAngle(&angle));
    return &s_OrientedItem;
}

// 0x0075198C slot 0x58
const nn::math::VEC3_* AcFtr::vf_0x58()
{
    // the reach of the furniture is measured from its talk position
    return &m_TalkPosition;
}

// 0x00751998
bool AcFtr::IsChair21()
{
    return GetFtrKind() == FTR_KIND_CHAIR_21;
}

// 0x007519B0
u8 AcFtr::GetRoomParam0()
{
    if (m_pRoomParam == NULL) {
        return 0xFF;
    }
    s8 value = m_pRoomParam[0];
    if (static_cast<u32>(value) >= 0xFF) {
        value = 0;
    }
    return value;
}

// 0x007519D4
const ssys::ma::Vec3* AcFtr::GetCenterPosition()
{
    if (m_Flags & FLAG_INITIALIZED) {
        return &m_CenterPosition;
    }
    // 0x0098525C (guard 0x0094E6B4)
    static const ssys::ma::Vec3 s_Zero(0.0f, 0.0f, 0.0f);
    return &s_Zero;
}

// 0x00751A48
bool AcFtr::IsChair16Or17()
{
    const u8 kind = GetFtrKind();
    return kind == FTR_KIND_CHAIR_16 || kind == FTR_KIND_CHAIR_17;
}

// 0x00751A64
void AcFtr::GetDrawMatrix(nn::math::MTX34* out, const ssys::ma::Vec3* offset, const math::Angle16* angle)
{
    const stage::Name stage = stage::GetCurrent();
    if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        // on the curve of the world
        ssys::ma::Vec3 position(m_Mtx.m[0][3], m_Mtx.m[1][3], m_Mtx.m[2][3]);
        MakeWorldCurveMatrix(out, &position, m_Rotation.y);
        if (GetShapeOf(m_pEntry) == SHAPE_1X1) {
            nn::math::MTX34 translation;
            MakeTranslation(&translation, ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_HALF_ZF, 0.0f, 0.0f));
            sead::Matrix34CalcCtr<f32>::multiply(*out, *out, translation);
        }
        if (m_pEntry != NULL && Func7491EC(m_pEntry) && ftr::IsFtrSaleStage(stage)) {
            nn::math::MTX34 translation;
            MakeTranslation(&translation, ssys::ma::Vec3(0.0f, m_HangupPosition.y + HANGUP_HEIGHT, 0.0f));
            sead::Matrix34CalcCtr<f32>::multiply(*out, *out, translation);
            nn::math::MTX34 back;
            MakeTranslation(&back, ssys::ma::Vec3(0.0f, 0.0f, -FdInfo::UNIT_WORLD_SIZE_HALF_XF));
            sead::Matrix34CalcCtr<f32>::multiply(*out, *out, back);
        }
        return;
    }
    GetMatrix(out, offset, angle, true);
    if (stage == stage::NAME_RECYCLE_SHOP && GetShapeOf(m_pEntry) == SHAPE_1X1) {
        nn::math::MTX34 translation;
        MakeTranslation(&translation, ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_HALF_ZF, 0.0f, 0.0f));
        sead::Matrix34CalcCtr<f32>::multiply(*out, *out, translation);
    }
    if (m_pEntry == NULL || !Func7491EC(m_pEntry)) {
        return;
    }
    if (ftr::IsFtrSaleStage(stage)) {
        // hung on the wall of a shop
        nn::math::MTX34 translation;
        MakeTranslation(&translation, ssys::ma::Vec3(0.0f, m_HangupPosition.y + HANGUP_HEIGHT, 0.0f));
        sead::Matrix34CalcCtr<f32>::multiply(*out, *out, translation);
        if (stage == stage::NAME_RECYCLE_SHOP) {
            nn::math::MTX34 back;
            MakeTranslation(&back, ssys::ma::Vec3(0.0f, 0.0f, -FdInfo::UNIT_WORLD_SIZE_HALF_XF));
            sead::Matrix34CalcCtr<f32>::multiply(*out, *out, back);
        }
        return;
    }
    switch (Func7493C4(m_pEntry)) {
    case FTR_TYPE_UNKNOWN_4: {
        nn::math::MTX34 translation;
        MakeTranslation(&translation, ssys::ma::Vec3(0.0f, 80.0f, FdInfo::UNIT_WORLD_SIZE_HALF_XF));
        sead::Matrix34CalcCtr<f32>::multiply(*out, *out, translation);
        break;
    }
    case FTR_TYPE_UNKNOWN_5: {
        nn::math::MTX34 translation;
        MakeTranslation(&translation, ssys::ma::Vec3(0.0f, 48.0f, FdInfo::UNIT_WORLD_SIZE_HALF_XF));
        sead::Matrix34CalcCtr<f32>::multiply(*out, *out, translation);
        break;
    }
    }
}

// 0x00751D5C
void AcFtr::GetDrawTranslation(ssys::ma::Vec3* out)
{
    if (out == NULL) {
        return;
    }
    out->x = m_Mtx.m[0][3];
    out->y = m_Mtx.m[1][3];
    out->z = m_Mtx.m[2][3];
}

// 0x00751D80
u8 AcFtr::GetPlaceType()
{
    return m_CreateArg.placeType;
}

// 0x00751D88
bool AcFtr::IsChair15()
{
    return GetFtrKind() == FTR_KIND_CHAIR_15;
}

// 0x00751DA0
bool AcFtr::IsChair17Or18()
{
    const u8 kind = GetFtrKind();
    return kind == FTR_KIND_CHAIR_17 || kind == FTR_KIND_CHAIR_18;
}

// 0x00751DBC slot 0x94
bool AcFtr::IsBusy()
{
    return false;
}

// 0x00751DC4
void AcFtr::MulMatrix(ssys::ma::Vec3* out, const ssys::ma::Vec3* v)
{
    sead::Vector3CalcCtr<f32>::mul(*out, m_Mtx, *v);
}

// 0x00751DD8
u8 AcFtr::GetParamKind()
{
    if (m_pEntry == NULL) {
        return 0;
    }
    const u8 kind = m_pEntry->paramKind;
    if (kind >= item::PARAM_KIND_NUM) {
        return 0;
    }
    return kind;
}

// 0x00751DF4 slot 0x3C
u32 AcFtr::GetTypeMask()
{
    return TYPE_MASK_ACTOR | TYPE_MASK_FURNITURE;
}

// 0x00751DFC
u16 AcFtr::GetAngle()
{
    return GetAngleOf(this);
}

// 0x00751E38
void AcFtr::GetRotatedSize(ssys::ma::Vec3* out)
{
    ssys::ma::Vec3 size;
    GetSize(&size);
    u16 angle = GetAngleOf(this);
    const math::Angle16 quarter = {static_cast<u16>(GetQuarterOfAngle(&angle) << 14)};
    ssys::ma::RotateY(&size, quarter);
    out->x = std::fabs(size.x);
    out->y = std::fabs(size.y);
    out->z = std::fabs(size.z);
}

// 0x00751ED0
bool AcFtr::IsRoomParamFlag3()
{
    if (m_pRoomParam == NULL) {
        return false;
    }
    return (m_pRoomParam[4] >> 3) & 1;
}

// 0x00751EEC
bool AcFtr::HasItemOnTop()
{
    const Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    if (m_pEntry == NULL || !CanCarry()) {
        return false;
    }
    FtrUnitList list;
    const math::Angle16 zero = {0};
    GetUnits(&list, NULL, &zero, NULL);
    for (u32 i = 0; i < list.num; i++) {
        const SvFgName* fg = field->GetFg(list.units[i].x, list.units[i].z, 1);
        if (fg != NULL && !fg->IsEmpty()) {
            return true;
        }
    }
    return false;
}

// 0x00751FB8
u32 AcFtr::GetQuarter()
{
    u16 angle = GetAngleOf(this);
    return GetQuarterOfAngle(&angle);
}

// 0x0075200C
u32 AcFtr::GetShadowKind()
{
    if (m_pEntry == NULL) {
        return SHADOW_KIND_UNKNOWN_0;
    }
    switch (GetShadowShapeOf(m_pEntry)) {
    case SHADOW_SHAPE_NONE:
        return SHADOW_KIND_NONE;
    case SHADOW_SHAPE_UNKNOWN_1:
        return SHADOW_KIND_UNKNOWN_0;
    case SHADOW_SHAPE_UNKNOWN_2:
        return SHADOW_KIND_UNKNOWN_1;
    }
    return SHADOW_KIND_UNKNOWN_0;
}

// 0x00752058
bool AcFtr::IsBirthdayTable()
{
    return m_CreateArg.item.IsName(SvFgName::NAME_BIRTHDAY_TABLE);
}

// 0x0075206C slot 0x9C
bool AcFtr::IsMusicOnState(u32)
{
    return false;
}

// 0x00752074
SvFgName* AcFtr::GetItem()
{
    return &m_CreateArg.item;
}

// 0x00752080
bool AcFtr::StartDust()
{
    math::Angle16Vec3 rotation = m_Rotation;
    ssys::ma::Vec3 scale(1.0f, 1.0f, 1.0f);
    switch (GetShapeOf(m_pEntry)) {
    case SHAPE_2X1:
        scale.x = 1.25f;
        scale.y = 1.25f;
        scale.z = 1.0f;
        break;
    case SHAPE_2X2:
        scale.x = 1.5f;
        scale.y = 1.5f;
        scale.z = 1.5f;
        break;
    case SHAPE_3X2:
        scale.x = 1.75f;
        scale.y = 1.5f;
        scale.z = 1.5f;
        break;
    case SHAPE_3X3:
        scale.x = 1.75f;
        scale.y = 1.75f;
        scale.z = 1.75f;
        break;
    }
    if (m_pEntry != NULL && Func7491EC(m_pEntry)) {
        // the dust of a wall item stands up against the wall
        rotation.x.value = 0x4000;
    }
    SeadParticleHandle handle;
    const bool isStarted = SeadParticle::Start(&handle, PARTICLE_CG_FNI_OPEN, &m_AppearPosition, &rotation, &scale,
                                               true, SeadParticle::GROUP_DEFAULT);
    if (isStarted) {
        handle.SetPtclScale(scale.x, scale.y);
    }
    return isStarted;
}

// 0x007521D8
ssys::ma::HeapAllocator* AcFtr::GetModelAllocator()
{
    return BsFtrMgr::s_pInstance->m_ModelBanks.GetBank(&m_ModelHandle)->GetAllocator(0);
}

// 0x00752240
bool AcFtr::IsOnChanged()
{
    return m_WasOn != m_IsOn;
}

// 0x0075225C
bool AcFtr::CanCarry()
{
    if (GetLayerOf(this) != 0) {
        return false;
    }
    return m_pEntry != NULL && Func7493C4(m_pEntry) == FTR_TYPE_UNKNOWN_1;
}

// 0x00752298
bool AcFtr::GetPlacedUnit(s32* x, s32* z, const ssys::ma::Vec3* offset, const math::Angle16* angle)
{
    *z = -1;
    *x = -1;
    const u8 placeType = m_CreateArg.placeType;
    if (placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2 ||
        placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE) {
        return true;
    }
    if (m_UnitX != -1 && m_UnitZ != -1) {
        *x = m_UnitX;
        *z = m_UnitZ;
        return true;
    }
    FtrUnitList list;
    GetUnits(&list, offset, angle, NULL);
    const Field* field = FdInfo::GetCurrentField();
    const u8 layer = GetLayerOf(this);
    if (field == NULL) {
        return false;
    }
    for (u32 i = 0; i < list.num; i++) {
        const s32 unitX = list.units[i].x;
        const s32 unitZ = list.units[i].z;
        const SvFgName* fg = field->GetFg(unitX, unitZ, layer);
        if (fg == NULL) {
            continue;
        }
        const item::ParamItemEntry* entry = item::GetParamItemEntry(*fg);
        if (entry != NULL && Func749394(entry)) {
            *x = unitX;
            *z = unitZ;
            return true;
        }
    }
    // (the items are read once more; the results are not used)
    for (u32 i = 0; i < list.num; i++) {
        field->GetFg(list.units[i].x, list.units[i].z, layer);
    }
    return false;
}

// 0x00752400
bool AcFtr::IsChair20()
{
    return GetFtrKind() == FTR_KIND_CHAIR_20;
}

// 0x00752418 slot 0x90
bool AcFtr::IsIdle()
{
    return m_State == STATE_IDLE;
}

// 0x0075242C
void AcFtr::GetWorldPosition(ssys::ma::Vec3* out, u32 mode)
{
    if (m_pEntry != NULL && Func7491EC(m_pEntry) && mode != WORLD_POSITION_MODE_MATRIX) {
        nn::math::MTX34 mtx;
        const math::Angle16 zero = {0};
        GetDrawMatrix(&mtx, NULL, &zero);
        if (mode == WORLD_POSITION_MODE_WALL_FRONT) {
            ssys::ma::Vec3 point(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_HALF_XF * -0.5f);
            sead::Vector3CalcCtr<f32>::mul(point, mtx, point);
            *out = point;
            return;
        }
        out->x = mtx.m[0][3];
        out->y = mtx.m[1][3];
        out->z = mtx.m[2][3];
        return;
    }
    if (out == NULL) {
        return;
    }
    out->x = m_Mtx.m[0][3];
    out->y = m_Mtx.m[1][3];
    out->z = m_Mtx.m[2][3];
}

// 0x0075251C
bool AcFtr::IsPreviewPlace()
{
    return m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE;
}

// 0x00752530
ssys::ma::HeapAllocator* AcFtr::GetSoundAllocator()
{
    return stage::GetScene()->m_FtrSoundBanks.GetBank(&m_SoundHandle)->GetAllocator(0);
}

// 0x00752594
void AcFtr::GetSize(ssys::ma::Vec3* out)
{
    // the size of the shapes
    // 0x009852EC (guard 0x0094E6D0)
    static const ssys::ma::Vec3 s_Sizes[SHAPE_NUM] = {
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF, FdInfo::UNIT_WORLD_SIZE_ZF, FdInfo::UNIT_WORLD_SIZE_ZF),
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF * 2.0f, FdInfo::UNIT_WORLD_SIZE_ZF, FdInfo::UNIT_WORLD_SIZE_ZF),
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF * 2.0f, FdInfo::UNIT_WORLD_SIZE_ZF,
                       FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f),
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF * 3.0f, FdInfo::UNIT_WORLD_SIZE_ZF,
                       FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f),
        ssys::ma::Vec3(FdInfo::UNIT_WORLD_SIZE_XF * 3.0f, FdInfo::UNIT_WORLD_SIZE_ZF,
                       FdInfo::UNIT_WORLD_SIZE_ZF * 3.0f),
    };
    *out = s_Sizes[GetShapeOf(m_pEntry)];
}

// 0x007526C0
bool AcFtr::IsSmallStage()
{
    const stage::Name stage = stage::GetCurrent();
    if (stage::IsKind(stage::KIND_VILLAGE, stage)) {
        return false;
    }
    return !stage::IsKind(stage::KIND_DOWNTOWN, stage) && !stage::IsKind(stage::KIND_UNKNOWN_30, stage);
}

// 0x00752714
bool AcFtr::IsSameInPreviousStage()
{
    const stage::Name stage = stage::GetCurrent();
    const Field* field = stage::GetField(GetFieldName(stage));
    const Field* previous = stage::GetField(GetFieldName(static_cast<stage::Name>(static_cast<u8>(stage - 1))));
    const u32 quarter = GetQuarterOfAngle(&m_Rotation.y.value);
    SvFgName item(m_CreateArg.item);
    SvFgName::SetOrientation(&item, quarter);
    s32 x;
    s32 z;
    const math::Angle16 zero = {0};
    GetPlacedUnit(&x, &z, NULL, &zero);
    if (field == NULL || previous == NULL) {
        return false;
    }
    const SvFgName* fg = field->GetFg(x, z, 0);
    const SvFgName* previousFg = previous->GetFg(x, z, 0);
    if (fg == NULL || previousFg == NULL) {
        return false;
    }
    if (!Func2FE704(fg, previousFg)) {
        return false;
    }
    return Func76A388(previousFg) == quarter;
}

// 0x00752824
bool AcFtr::IsTv()
{
    const u8 kind = GetFtrKind();
    return kind == FTR_KIND_TV || kind == FTR_KIND_TV_FLIP;
}

// 0x00752840
u16 AcFtr::GetFtrSoundKind()
{
    if (m_pEntry == NULL) {
        return 0;
    }
    const u16 kind = m_pEntry->ftrSoundKind;
    if (kind >= SoundObjFurniture::KIND_NUM) {
        return 0;
    }
    return kind;
}

// 0x0075285C
bool AcFtr::IsBed()
{
    return GetIndex() == PROC_AC_FTR_BED;
}

// 0x00752880
AcFtr::FtrUnitList::Unit* AcFtr::FtrUnitList::GetUnit(u32 index)
{
    return &units[index];
}

// 0x0075288C
u8 AcFtr::GetFtrKind()
{
    if (m_pEntry == NULL) {
        return FTR_KIND_DEFAULT;
    }
    const u8 kind = m_pEntry->ftr < FTR_KIND_NUM ? m_pEntry->ftr : FTR_KIND_DEFAULT;
    if (m_CreateArg.placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_UNKNOWN_INVISIBLE && kind == FTR_KIND_DEFAULT) {
        // the preview of a catalog moves
        return FTR_KIND_LOOP_1;
    }
    return kind;
}

// 0x007528C0
f32 AcFtr::MaterialDayNightList::GetValue()
{
    if (static_cast<u8>(m_Num) != 0) {
        for (MaterialDayNight* item = m_Items; item < m_Items + ITEM_NUM; item++) {
            if (item->m_pMaterial != NULL) {
                return item->m_DayNight.m_Value;
            }
        }
    }
    return 1.0f;
}

// 0x00752900 slot 0xC8
bool AcFtr::IsVisible()
{
    AcFtr* parent = static_cast<AcFtr*>(ftr::GetFtrActors()->Get(m_ParentLink.index));
    if (parent != NULL && !parent->IsVisible()) {
        return false;
    }
    return (m_Flags & FLAG_VISIBLE_2) && (m_Flags & FLAG_VISIBLE_3);
}

// 0x0075296C
u8 AcFtr::GetItemKind()
{
    if (m_pEntry == NULL) {
        return item::KIND_END;
    }
    const u8 kind = m_pEntry->kind;
    if (kind >= item::KIND_END) {
        return 0;
    }
    return kind;
}

// 0x0075298C
u8 AcFtr::GetShape()
{
    return GetShapeOf(m_pEntry);
}

// 0x007529AC
bool AcFtr::IsAudio()
{
    return GetIndex() == PROC_AC_FTR_AUDIO;
}

// 0x007529D0
bool AcFtr::IsChair()
{
    return GetIndex() == PROC_AC_FTR_CHAIR;
}

// 0x007529F4
bool AcFtr::IsChest()
{
    return GetIndex() == PROC_AC_FTR_CHEST;
}

// 0x00752A18
bool AcFtr::IsRemakeOrgel()
{
    return GetIndex() == PROC_AC_FTR_REMAKE_ORGEL;
}

// 0x00752A3C
u8 AcFtr::GetLayer()
{
    return GetLayerOf(this);
}

// 0x00752A4C
bool AcFtr::IsChair11Or18()
{
    const u8 kind = GetFtrKind();
    return kind == FTR_KIND_CHAIR_11 || kind == FTR_KIND_CHAIR_18;
}

// 0x00752A68
bool AcFtr::IsChair12()
{
    return GetFtrKind() == FTR_KIND_CHAIR_12;
}

// 0x00752A80
void AcFtr::GetMatrix(nn::math::MTX34* out, const ssys::ma::Vec3* offset, const math::Angle16* angle, bool isFull)
{
    if (m_ParentLink.index != -1) {
        // on top of other furniture: in the space of the parent
        AcFtr* parent = static_cast<AcFtr*>(ftr::GetFtrActors()->Get(m_ParentLink.index));
        if (parent == NULL) {
            return;
        }
        nn::math::MTX34 mtx;
        parent->GetMatrix(&mtx, offset, angle, isFull);
        nn::math::MTX34 translation;
        SetTranslationMatrix(&translation, m_ParentLink.offset.x, m_ParentLink.offset.y, m_ParentLink.offset.z);
        sead::Matrix34CalcCtr<f32>::multiply(mtx, mtx, translation);
        const math::Angle16 rotation = {static_cast<u16>(m_ParentLink.angle)};
        ssys::ma::RotateY(&mtx, rotation);
        sead::Matrix34CalcCtr<f32>::copy(*out, mtx);
        return;
    }
    f32 x = m_Position.x;
    f32 y = m_Position.y;
    f32 z = m_Position.z;
    if (offset != NULL) {
        x += offset->x;
        y += offset->y;
        z += offset->z;
    }
    const math::Angle16 rotation = {static_cast<u16>(static_cast<s16>(angle->value + m_Rotation.y.value))};
    if (isFull) {
        f32 height;
        switch (m_HeightMode) {
        case HEIGHT_MODE_ON_FTR:
            if (m_pEntry != NULL && Func7491EC(m_pEntry)) {
                height = 0.0f;
            } else {
                height = Func150448();
            }
            break;
        case HEIGHT_MODE_FIXED:
            height = m_Height;
            break;
        default:
            height = 0.0f;
            break;
        }
        if (height != 0.0f) {
            y = m_BaseHeight + height;
        }
    }
    SetTranslationMatrix(out, x, y, z);
    ssys::ma::RotateY(out, rotation);
    if (isFull && stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        sead::Matrix34CalcCtr<f32>::scaleBases(*out, m_IndoorScale, m_IndoorScale, m_IndoorScale);
    }
    switch (GetShapeOf(m_pEntry)) {
    case SHAPE_2X1: {
        nn::math::MTX34 translation;
        MakeTranslation(&translation, m_AlignOffset2X1);
        sead::Matrix34CalcCtr<f32>::multiply(*out, *out, translation);
        break;
    }
    case SHAPE_3X2: {
        nn::math::MTX34 translation;
        MakeTranslation(&translation, m_AlignOffset3X2);
        sead::Matrix34CalcCtr<f32>::multiply(*out, *out, translation);
        break;
    }
    }
}

// 0x00752D1C
f32 AcFtr::GetTopHeight()
{
    if (m_pRoomParam == NULL) {
        return 0.0f;
    }
    return static_cast<s8>(m_pRoomParam[3]) + m_Position.y;
}

// 0x00752D50
u8 AcFtr::GetFtrType()
{
    if (m_pEntry == NULL) {
        return 0;
    }
    return Func7493C4(m_pEntry);
}

// 0x00752D64
bool AcFtr::IsChair22()
{
    return GetFtrKind() == FTR_KIND_CHAIR_22;
}

// 0x00752D7C
bool AcFtr::IsChair13()
{
    return GetFtrKind() == FTR_KIND_CHAIR_13;
}

// 0x00752D94
bool AcFtr::IsChair14()
{
    return GetFtrKind() == FTR_KIND_CHAIR_14;
}

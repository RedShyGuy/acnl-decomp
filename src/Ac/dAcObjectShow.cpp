#include "Ac/dAcObjectShow.h"
#include "ssys/ma/dVec3.h"
#include "math/dAngle16.h"
#include "Particle/dParticleId.h"
#include "sead/seadHeapMgr.h"
#include "Other/dSeadParticle.h"
#include "Ac/dAcFishCommon.h"
#include "Ac/dAcFishFieldBase.h"
#include "Ac/dAcPlayer.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Bs/dBsInsectFieldMgrExtern.h"
#include "fgobj/fgobj_Api.h"
#include "field/dFdInfo.h"
#include "g3d/g3d_System.h"
#include "Human/dHumanModel.h"
#include "Item/item_Api.h"
#include "Item/item_FishId.h"
#include "Item/item_InsectId.h"
#include "math/dChase.h"
#include "netgame/netgame_Api.h"
#include "nw/gfx/gfx_Camera.h"
#include "nw/math/math_Frustum.h"
#include "oml/framework/dProcess.h"
#include "Other/dBookParameterAccess.h"
#include "Other/dHeapInit.h"
#include "Other/dToolBank.h"
#include "Other/dWorldCurve.h"
#include "Player/dPlayerApi.h"
#include "sead/seadMathCalcCommon.h"
#include "Sound/dSoundMgr.h"
#include "stage/stage_Extern.h"
#include "nn/math/math_Api.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/ma_Math.h"
#include <math.h>

namespace {
// the frames that a fish lies still in the hand before it struggles
const u16 STRUGGLE_DELAY = 20;
// the radius of the view sphere of a fish (an insect: InsectParam::viewRadius)
const f32 FISH_VIEW_RADIUS = 20.0f;
// the heap of the model file
const u32 HEAP_SIZE = 50176;
// the shadow size of an ObjectOther (PlaceItem)
const f32 OTHER_SHADOW_SIZE = 8.0f;
// the light set of the model in the encyclopedia (the sub scene)
const s32 BOOK_LIGHT_SET = 2;
// the puffer fish and the blowfish in the encyclopedia: their animation at half speed, looped from frame 20 to 30.5
const f32 PUFFER_ANIM_SPEED = 0.5f;
const f32 PUFFER_LOOP_FRAME = 20.0f;
const f32 PUFFER_LOOP_END = 30.5f;
// the loops of the spider crab and the tadpole in the encyclopedia (back to frame 0)
const f32 SPIDER_CRAB_LOOP_END = 60.0f;
const f32 TADPOLE_LOOP_END = 14.0f;
// turns (Angle16)
const s32 QUARTER_TURN = 0x4000;
const s32 HALF_TURN_S16 = 0x8000;
const f32 HALF_TURN = 32768.0f;
// STATE_REEL_IN: the height of the arc
const f32 REEL_IN_HEIGHT = 11.0f;
// Show: m_HandOffsetZ at the start of STATE_REEL_IN; STATE_REEL_IN_END: m_HandOffsetZ per frame
const f32 REEL_IN_OFFSET_Z = 10.0f;
const f32 REEL_IN_END_STEP = 2.0f;
// STATE_RELEASE: the lowest speed downwards, the turn towards the target
const f32 MIN_VELOCITY_Y = -30.0f;
const s32 RELEASE_TURN_DIVISOR = 5;
const s16 RELEASE_TURN_MAX_STEP = 5000;
// STATE_SHADOW: the speed of the shadow, the alpha per frame
const f32 SHADOW_SPEED = 1.5f;
const s32 SHADOW_FADE_STEP = 12;
// ShowShadow
const f32 SHADOW_ANIM_SPEED = 1.8f;
const s32 SHADOW_ALPHA = 255;
const f32 SHADOW_LENGTH_SCALE = 15.0f;
// ReleaseFish: the target in front of a swimming player, the steps towards a far target, the throw
const f32 SWIM_RELEASE_DISTANCE = 24.0f;
const s32 RELEASE_STEP_NUM = 10;
const f32 RELEASE_MAX_FRAMES = 20.0f;
const f32 RELEASE_HEIGHT = 30.0f;
const f32 RELEASE_HIGH_HEIGHT = 45.0f;

// StartSplash: the scale of the splash by FishParam::shadowSize (FishShadowSize)
// 0x008438FC
const f32 s_SplashScales[] = {0.45f, 0.6f, 1.0f, 1.2f, 1.0f, 1.1f, 1.2f, 1.2f};

// (inline) the file of the loader has a skeletal animation "book"
inline bool HasBookAnim(const g3d::ResourceLoader* loader)
{
    return loader != NULL && loader->m_GraphicsFile.ptr()->skeletalAnims.GetData("book") != NULL;
}
} // namespace

// (set by the static initializer below)
// 0x0098662C
nn::math::VEC3 AcObjectShow::s_BookPosition(0.0f, 0.0f, -150.0f);

// (builds s_BookPosition)
// 0x00796E88 (static initializer)

// 0x001F7958
// (a mov r1, #0 and a nop entry into the body with the VTT argument)
AcObjectShow::AcObjectShow()
    : m_IsInsect(0), m_Id(0), m_NextItem(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY)),
      m_Item(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY)),
      m_ShowItem(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY)), m_HandOffsetZ(0.0f), m_VelocityY(0.0f),
      m_SpeedXZ(0.0f), m_Gravity(0.0f), m_State(STATE_NONE), m_DrawKind(DRAW_NONE), m_PrevDrawKind(DRAW_NONE),
      m_Alpha(0), m_IsDrawn(0), m_IsInsectPending(0), m_IsModelLoaded(0), m_IsLanded(0), m_IsHighThrow(0), m_Player(0),
      m_StruggleTimer(0), m_Unknown352(0)
{
}

// (both entries call the body with the VTT argument)
// 0x001F7A9C (vtt body)
// 0x001F7A8C slot 0x00
// 0x001F7A78 slot 0x04 (deleting dtor)
// 0x00778B0C (thunk)
// 0x00778AF4 (deleting thunk)
AcObjectShow::~AcObjectShow()
{
    // (only the bases and the members are destroyed; ~Link leaves the insect)
}

// 0x001F5BDC
bool AcObjectShow::ShowAt(const SvFgName* item, const ssys::ma::Vec3* position, const ssys::ma::Vec3* scale,
                          s32 rotation, s32 rotationY, bool hasRotation)
{
    if (m_DrawKind != DRAW_NONE) {
        return false;
    }
    m_State = 0;
    if (hasRotation) {
        m_Rotation.y.value = rotationY;
    }
    const bool isPlaced = PlaceItem(item, position, scale, rotation);
    m_Rotation.x.value = 0;
    m_Rotation.y.value = 0;
    if (!isPlaced) {
        m_Rotation.z.value = 0;
        return false;
    }
    m_Rotation.z.value = 0;
    if (hasRotation && !m_Item.IsEmpty()) {
        if (m_StruggleTimer <= STRUGGLE_DELAY) {
            m_StruggleTimer++;
        } else if (m_Item.GetKind() == item::KIND_FISH) {
            const u32 id = m_Id;
            if (id != item::FISH_ID_CRAWFISH && id != item::FISH_ID_SOFT_SHELLED_TURTLE &&
                id != item::FISH_ID_FROG && id != item::FISH_ID_SQUID) {
                SeID sound = SE_OBJ_FISH_STRUGGLE_HAND_S;
                switch (AcFishCommon::GetShadowSize(id)) {
                case FISH_SHADOW_MEDIUM:
                case FISH_SHADOW_NARROW:
                    sound = SE_OBJ_FISH_STRUGGLE_HAND_M;
                    break;
                case FISH_SHADOW_LARGE:
                case FISH_SHADOW_VERY_LARGE:
                    sound = SE_OBJ_FISH_STRUGGLE_HAND_L;
                    break;
                case FISH_SHADOW_HUGE:
                case FISH_SHADOW_FIN:
                    sound = SE_OBJ_FISH_STRUGGLE_HAND_XL;
                    break;
                }
                m_Audio.HoldSound(sound);
            }
        }
    }
    return true;
}

// 0x001F5D08
bool AcObjectShow::PlaceItem(const SvFgName* item, const ssys::ma::Vec3* position, const ssys::ma::Vec3* scale,
                             s32 rotation)
{
    const item::Kind kind = item->GetKind();
    if (kind == item::KIND_DIVE_FISH || kind == item::KIND_FISH || kind == item::KIND_INSECT ||
        kind == item::KIND_SNOW_CRYSTAL || kind == item::KIND_FEATHER || kind == item::KIND_AMULET ||
        kind == item::KIND_SMP) {
        return PlaceModel(item, position, scale, rotation);
    }
    if (m_DrawKind != DRAW_NONE) {
        return false;
    }
    m_DrawKind = DRAW_OTHER;
    fgobj::PlaceOther(*item, position, scale, reinterpret_cast<s32>(this), OTHER_SHADOW_SIZE, true, false, 0, false);
    return true;
}

// 0x001F5DD8
void AcObjectShow::StartItemSound()
{
    u16 size;
    f32 sizeScale;
    if (m_IsInsect) {
        size = MakeRandomInsectSize(m_Id);
        sizeScale = GetInsectSizeScale(size, m_Id);
    } else {
        size = MakeFishSize(m_Id);
        sizeScale = GetFishSizeScale(size, m_Id);
    }
    // (the fish share the kind after the insects)
    m_Audio.Start(static_cast<const ssys::ma::Vec3*>(&m_Position), m_IsInsect ? m_Id : item::INSECT_ID_NUM, sizeScale);
    m_Audio.SetIsIgnoreMaster(netgame::GetMyPlayerNo() == m_Player);
    m_Item = m_NextItem;
    m_StruggleTimer = 0;
    if (m_State == 4) {
        const item::Kind kind = m_Item.GetKind();
        if (kind == item::KIND_FISH || kind == item::KIND_DIVE_FISH) {
            m_Audio.StartSound(SE_OBJ_CMN_FALL_S);
        }
    }
}

// 0x001F6418
const ssys::ma::Vec3* AcObjectShow::GetShownPosition(u8* value)
{
    if (value != NULL) {
        *value = 0;
    }
    if (m_State != 0) {
        if (value != NULL && (m_State == 4 || m_State == 5)) {
            *value = m_IsLanded;
        }
        return static_cast<const ssys::ma::Vec3*>(&m_ShownPosition);
    }
    if (m_Link.pInsect != NULL) {
        return static_cast<const ssys::ma::Vec3*>(&m_Link.pInsect->m_Position);
    }
    if (m_IsInsectPending && netgame::GetMyPlayerNo() == m_Player) {
        return static_cast<const ssys::ma::Vec3*>(&m_Position);
    }
    return NULL;
}

// 0x001F5668 (name is ours)
bool AcObjectShow::ShowInBook(const SvFgName* item)
{
    m_Rotation.x.value = 0;
    m_Rotation.y.value = 0;
    m_Rotation.z.value = 0;
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera == NULL) {
        return false;
    }
    const item::Kind kind = item->GetKind();
    if (kind != item::KIND_INSECT && kind != item::KIND_DIVE_FISH && kind != item::KIND_FISH) {
        return false;
    }
    bool isFirstFrame = false;
    if (!SetupModel(item, false)) {
        return false;
    }
    if (m_PrevDrawKind != DRAW_SUB_SCENE) {
        g3d::SetLightSetIndex(m_Model.GetModel()->GetResModel().ptr(), BOOK_LIGHT_SET);
        isFirstFrame = true;
    }
    m_Matrix = nw::gfx::DynamicCast<nw::gfx::Camera>(camera->m_SubG3dCamera.m_pNode)->m_InverseViewMatrix;
    const BookParameterAccess::Entry* entry;
    if (m_IsInsect) {
        SoundMgr::SPlayInsectSound(static_cast<u16>(m_Id));
        u32 anim = ANIM_GET;
        if (HasBookAnim(m_pResourceLoader)) {
            anim = ANIM_BOOK;
        }
        if (m_Id == item::INSECT_ID_WALKING_STICK) {
            ResourceGetSkeletal::SetAnim(ANIM_WAIT);
        } else if (m_Id == item::INSECT_ID_CENTIPEDE || m_Id == item::INSECT_ID_HOUSE_CENTIPEDE ||
                   m_Id == item::INSECT_ID_FIREFLY) {
            ResourceGetSklMat::SetAnim(anim);
        } else {
            ResourceGetSkeletal::SetAnim(anim);
        }
        entry = BookParameterAccess::GetFirstEntry(m_Id);
        const nn::math::MTX34 translation(1.0f, 0.0f, 0.0f, s_BookPosition.x + entry->offset.x, 0.0f, 1.0f, 0.0f,
                                          s_BookPosition.y + entry->offset.y, 0.0f, 0.0f, 1.0f,
                                          s_BookPosition.z + entry->offset.z);
        sead::Matrix34CalcCtr<f32>::multiply(m_Matrix, m_Matrix, translation);
        ssys::ma::RotateY(&m_Matrix, entry->rotationY);
        ssys::ma::RotateZ(&m_Matrix, entry->rotationZ);
        ssys::ma::RotateX(&m_Matrix, entry->rotationX);
    } else {
        if (m_Id == item::FISH_ID_FROG) {
            SoundMgr::SSetHeldSoundPan(SE_SYS_BOOK_INSECT_FROG, 0.0f);
        }
        u32 anim = ANIM_SWIM;
        if (HasBookAnim(m_pResourceLoader)) {
            anim = ANIM_BOOK_6;
        }
        if (isFirstFrame && (m_Id == item::FISH_ID_PUFFER_FISH || m_Id == item::FISH_ID_BLOWFISH)) {
            ResourceGetSkeletal::SetAnim(anim, PUFFER_ANIM_SPEED);
            SetAnimFrame(PUFFER_LOOP_FRAME);
        } else {
            ResourceGetSkeletal::SetAnim(anim);
        }
        entry = BookParameterAccess::GetSecondEntry(m_Id);
        const nn::math::MTX34 translation(1.0f, 0.0f, 0.0f, s_BookPosition.x + entry->offset.x, 0.0f, 1.0f, 0.0f,
                                          s_BookPosition.y + entry->offset.y, 0.0f, 0.0f, 1.0f,
                                          s_BookPosition.z + entry->offset.z);
        sead::Matrix34CalcCtr<f32>::multiply(m_Matrix, m_Matrix, translation);
        // (the fish models look along x)
        const math::Angle16 rotationY = {static_cast<u16>(entry->rotationY.value - QUARTER_TURN)};
        ssys::ma::RotateY(&m_Matrix, rotationY);
        ssys::ma::RotateZ(&m_Matrix, entry->rotationZ);
        ssys::ma::RotateX(&m_Matrix, entry->rotationX);
    }
    sead::Matrix34CalcCtr<f32>::scaleBases(m_Matrix, entry->scale, entry->scale, entry->scale);
    m_ViewCenter.x = m_Matrix.m[0][3];
    m_ViewCenter.y = m_Matrix.m[1][3];
    m_ViewCenter.z = m_Matrix.m[2][3];
    m_DrawKind = DRAW_SUB_SCENE;
    if (!m_IsInsect) {
        // (some animations loop over a part)
        if (m_Id == item::FISH_ID_SPIDER_CRAB) {
            if (m_SkeletalAnim.IsFramePassed(SPIDER_CRAB_LOOP_END)) {
                SetAnimFrame(0.0f);
            }
        } else if (m_Id == item::FISH_ID_TADPOLE) {
            if (m_SkeletalAnim.IsFramePassed(TADPOLE_LOOP_END)) {
                SetAnimFrame(0.0f);
            }
        } else if (m_Id == item::FISH_ID_PUFFER_FISH || m_Id == item::FISH_ID_BLOWFISH) {
            if (m_SkeletalAnim.IsFramePassed(PUFFER_LOOP_END)) {
                SetAnimFrame(PUFFER_LOOP_FRAME);
            }
        }
    }
    return true;
}

// 0x001F5EAC (name is ours)
void AcObjectShow::UpdateState()
{
    switch (m_State) {
    case STATE_REEL_IN: {
        const netgame::PlayerNo player = static_cast<netgame::PlayerNo>(m_Player);
        ssys::ma::Vec3 floatPosition;
        if (ToolBank::GetFloatPositionOfPlayer(player, &floatPosition)) {
            const HumanModel* model = PlayerGetHumanModel(m_Player);
            ssys::ma::Vec3 leftHand;
            ssys::ma::Vec3 rightHand;
            if (model != NULL && model->GetBonePosition(&leftHand, model->m_BoneIndices[HumanModel::BONE_L_HAND], true) &&
                model->GetBonePosition(&rightHand, model->m_BoneIndices[HumanModel::BONE_R_HAND], true)) {
                const f32 floatX = floatPosition.x - m_StartPosition.x;
                const f32 floatZ = floatPosition.z - m_StartPosition.z;
                const f32 handX = rightHand.x - m_StartPosition.x;
                const f32 handZ = rightHand.z - m_StartPosition.z;
                f32 ratio = sqrtf(floatX * floatX + floatZ * floatZ) / sqrtf(handX * handX + handZ * handZ);
                if (ratio >= 1.0f) {
                    ratio = 1.0f;
                    m_State = STATE_REEL_IN_END;
                }
                const f32 height =
                    fabsf(nn::math::SinIdx(static_cast<u16>(static_cast<s32>(ratio * -HALF_TURN)))) * REEL_IN_HEIGHT;
                const f32 ratio2 = ratio * ratio;
                const f32 rest = 1.0f - ratio2;
                m_ShownPosition.x = leftHand.x * ratio2 + floatPosition.x * rest;
                m_ShownPosition.y = leftHand.y * ratio2 + floatPosition.y * rest;
                const f32 z = leftHand.z * ratio2 + floatPosition.z * rest;
                m_ShownPosition.z = z;
                m_ShownPosition.y += height;
                m_ShownPosition.z = z + ratio2 * m_HandOffsetZ;
                m_ShownPosition.x += m_HandOffset.x;
                m_ShownPosition.y += m_HandOffset.y;
                m_ShownPosition.z += m_HandOffset.z;
            }
        }
        PlaceItem(&m_ShowItem, static_cast<const ssys::ma::Vec3*>(&m_ShownPosition),
                  static_cast<const ssys::ma::Vec3*>(&m_ShowScale), m_Unknown352);
        break;
    }
    case STATE_REEL_IN_END:
        m_HandOffsetZ -= REEL_IN_END_STEP;
        if (m_HandOffsetZ <= 0.0f) {
            m_HandOffsetZ = 0.0f;
            m_State = STATE_IN_HAND;
        }
        // fall through
    case STATE_IN_HAND:
        ShowInHand();
        break;
    case STATE_RELEASE: {
        const f32 velocity = m_VelocityY + m_Gravity;
        m_IsLanded = 0;
        m_ShownPosition.y += m_VelocityY;
        m_VelocityY = velocity;
        if (velocity <= MIN_VELOCITY_Y) {
            m_VelocityY = MIN_VELOCITY_Y;
        }
        const bool isAtTarget = math::ChaseXZ(static_cast<ssys::ma::Vec3*>(&m_ShownPosition),
                                              static_cast<const ssys::ma::Vec3*>(&m_TargetPosition), m_SpeedXZ);
        if (isAtTarget) {
            const f32 surface =
                FdInfo::GetSurfaceHeightEx(static_cast<const ssys::ma::Vec3&>(m_ShownPosition), FIELD_NAME_CURRENT);
            if (surface > m_ShownPosition.y) {
                // landed
                m_ShownPosition.y = surface;
                if (m_Id == item::FISH_ID_FROG) {
                    m_Rotation.y.value -= HALF_TURN_S16;
                }
                m_IsLanded = isAtTarget;
                if (!m_Item.IsEmpty()) {
                    SeID sound = SE_OBJ_CMN_SPLASH_DOWN_S;
                    switch (AcFishCommon::GetShadowSize(m_Id)) {
                    case FISH_SHADOW_MEDIUM:
                    case FISH_SHADOW_NARROW:
                        sound = SE_OBJ_CMN_SPLASH_DOWN_M;
                        break;
                    case FISH_SHADOW_LARGE:
                    case FISH_SHADOW_VERY_LARGE:
                        sound = SE_OBJ_CMN_SPLASH_DOWN_L;
                        break;
                    case FISH_SHADOW_HUGE:
                    case FISH_SHADOW_FIN:
                        sound = SE_OBJ_CMN_SPLASH_DOWN_XL;
                        break;
                    }
                    m_Audio.StartSound(sound);
                    StartSplash(static_cast<const ssys::ma::Vec3*>(&m_ShownPosition));
                } else {
                    // (eggs make no fish sound: the second sound object)
                    const item::Kind kind = m_ShowItem.GetKind();
                    if (kind == item::KIND_FISH_EGG || kind == item::KIND_DIVE_FISH_EGG) {
                        m_Audio2.SetPosition(static_cast<const ssys::ma::Vec3*>(&m_ShownPosition));
                        m_Audio2.StartSound(SE_OBJ_CMN_SPLASH_DOWN_S);
                        StartSplash(static_cast<const ssys::ma::Vec3*>(&m_ShownPosition));
                    }
                }
                if (m_ShowItem.GetKind() == item::KIND_FISH) {
                    m_State = STATE_SHADOW;
                    ShowShadow();
                    return;
                }
                m_State = STATE_NONE;
                return;
            }
        }
        // still in the air: turns towards the target
        s32 rotation = 0;
        s16 angle = math::GetAngleY(&m_ShownPosition, &m_TargetPosition).value;
        if (m_Id == item::FISH_ID_FROG) {
            angle = static_cast<s16>(angle - HALF_TURN_S16);
            rotation = -QUARTER_TURN;
        }
        ssys::ma::ChaseDivide(reinterpret_cast<s16*>(&m_Rotation.y.value), angle, RELEASE_TURN_DIVISOR, RELEASE_TURN_MAX_STEP);
        const f32 scale = g_FishParams[m_Id].releaseScale;
        const ssys::ma::Vec3 scales(scale, scale, scale);
        PlaceItem(&m_ShowItem, static_cast<const ssys::ma::Vec3*>(&m_ShownPosition), &scales, rotation);
        break;
    }
    case STATE_SHADOW: {
        m_IsLanded = 0;
        if (!ShowShadow()) {
            return;
        }
        const math::Angle16 angle = m_Rotation.y;
        m_ShownPosition.x += SHADOW_SPEED * nn::math::SinIdx(angle.value);
        m_ShownPosition.z += SHADOW_SPEED * nn::math::CosIdx(angle.value);
        m_Position = m_ShownPosition;
        if (ssys::ma::Chase(&m_Alpha, 0, SHADOW_FADE_STEP)) {
            m_State = STATE_NONE;
            return;
        }
        MakeWorldCurveMatrix(&m_Matrix, static_cast<const ssys::ma::Vec3*>(&m_ShownPosition), m_Rotation.y);
        m_ViewCenter.x = m_Matrix.m[0][3];
        m_ViewCenter.y = m_Matrix.m[1][3];
        m_ViewCenter.z = m_Matrix.m[2][3];
        SetMainAlpha(m_Alpha, false, true);
        m_DrawKind = DRAW_SCENE;
        break;
    }
    default:
        break;
    }
}

// 0x001F6514 (name is ours)
bool AcObjectShow::SetupModel(const SvFgName* item, bool)
{
    if (m_DrawKind != DRAW_NONE) {
        return false;
    }
    if (Func2FE704(item, &m_NextItem) && !m_IsModelLoaded) {
        return true;
    }
    if (!m_NextItem.IsName(SvFgName::NAME_EMPTY)) {
        if (m_IsDrawn) {
            if (m_Link.pInsect != NULL) {
                m_Link.pInsect->Stop();
            }
            m_IsInsectPending = 0;
            return false;
        }
        Destroy();
        m_IsModelLoaded = 0;
    }
    m_NextItem = *item;
    const item::Kind kind = m_NextItem.GetKind();
    m_IsInsect = kind == item::KIND_INSECT || kind == item::KIND_SNOW_CRYSTAL || kind == item::KIND_FEATHER ||
                 kind == item::KIND_AMULET || kind == item::KIND_SMP;
    m_Id = item::ToInsectFishID(m_NextItem);
    const char* path;
    if (m_IsInsect) {
        path = m_IsInsectPending ? g_InsectParams[m_Id].path : g_InsectParams[m_Id].path2;
    } else {
        path = g_FishParams[m_Id].modelPath;
    }
    static_cast<ResourceGetSklMat*>(this)->Create(path);
    if (kind == item::KIND_FEATHER) {
        // (the color of the feather: a frame of the texture animation)
        const f32 frame = static_cast<f32>(item::GetIndex(m_NextItem));
        if (m_MaterialAnim.m_pAnimObject != NULL) {
            m_MaterialAnim.SetFrame(frame);
        }
    } else if (kind == item::KIND_INSECT) {
        if (m_Id == item::INSECT_ID_CENTIPEDE || m_Id == item::INSECT_ID_HOUSE_CENTIPEDE ||
            m_Id == item::INSECT_ID_FIREFLY) {
            if (m_MaterialAnim.m_pAnimObject != NULL) {
                m_MaterialAnim.SetPlayMode(1);
            }
            if (m_MaterialAnim.m_pAnimObject != NULL) {
                m_MaterialAnim.SetSpeed(1.0f);
            }
        }
    }
    return true;
}

// 0x001F66F4 (name is ours)
bool AcObjectShow::ShowShadow()
{
    if (m_DrawKind != DRAW_NONE) {
        m_State = STATE_NONE;
        return false;
    }
    if (m_ShowItem.IsName(SvFgName::NAME_EMPTY)) {
        return true;
    }
    if (!m_NextItem.IsName(SvFgName::NAME_EMPTY)) {
        if (m_IsDrawn) {
            if (m_Link.pInsect != NULL) {
                m_Link.pInsect->Stop();
            }
            m_IsInsectPending = 0;
            return false;
        }
        Destroy();
        m_IsModelLoaded = 0;
    }
    static_cast<ResourceGetSklMat*>(this)->Create("Fish/sdw_fish.bcres");
    const s32 id = item::GetIndex(m_NextItem);
    const u8 size = AcFishCommon::GetShadowSize(static_cast<u8>(id));
    m_Model.SetScale(*AcFishFieldBase::GetShadowScale(size));
    SetAnimSpeed(SHADOW_ANIM_SPEED);
    m_Alpha = SHADOW_ALPHA;
    m_ShownPosition.y =
        AcFishFieldBase::GetSwimHeight(static_cast<const ssys::ma::Vec3&>(m_ShownPosition), static_cast<u8>(id));
    const math::Angle16 angle = m_Rotation.y;
    const f32 length = AcFishFieldBase::GetShadowLength(size) * SHADOW_LENGTH_SCALE;
    m_ShownPosition.x += length * nn::math::SinIdx(angle.value);
    m_ShownPosition.z += length * nn::math::CosIdx(angle.value);
    m_NextItem = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY_CAN));
    m_ShowItem = SvFgName(SvFgName::s_Empty);
    return true;
}

// 0x001F68B0
void AcObjectShow::ReleaseFish(const SvFgName* item, const ssys::ma::Vec3* position, const ssys::ma::Vec3* target,
                               bool isFishShown)
{
    m_Rotation.x.value = 0;
    m_Rotation.y.value = 0;
    m_Rotation.z.value = 0;
    m_ShowItem = *item;
    m_ShownPosition = *position;
    if (target != NULL) {
        m_TargetPosition = *target;
    } else {
        m_TargetPosition = m_StartPosition;
    }
    const bool isSwimming = PlayerIsSwimming(static_cast<netgame::PlayerNo>(m_Player));
    if (isSwimming) {
        // (in front of the swimming player)
        ssys::ma::Vec3 point = m_TargetPosition;
        const AcPlayer* player = PlayerGetActorEntry(static_cast<netgame::PlayerNo>(m_Player), false);
        if (player != NULL) {
            const math::Angle16 angle = player->m_Rotation.y;
            point.x += SWIM_RELEASE_DISTANCE * nn::math::SinIdx(angle.value);
            point.z += SWIM_RELEASE_DISTANCE * nn::math::CosIdx(angle.value);
            if (FdInfo::IsPart95E93ENonZero(point, FIELD_NAME_CURRENT)) {
                m_TargetPosition = point;
            }
        }
    } else {
        // 0x0094EE8C (guard 0x0094EE88)
        static const f32 s_ReleaseFarDistance = FdInfo::UNIT_WORLD_SIZE_XF * 3.0f;
        // 0x0094EE90 (guard 0x0094EE84)
        static const f32 s_ReleaseFarDistanceSq = s_ReleaseFarDistance * s_ReleaseFarDistance;
        // 0x0094EE94 (guard 0x0094EE80)
        static const f32 s_ReleaseNearDistance = FdInfo::UNIT_WORLD_SIZE_XF * 2.0f;
        // 0x0094EE98 (guard 0x0094EE7C)
        static const f32 s_ReleaseNearDistanceSq = s_ReleaseNearDistance * s_ReleaseNearDistance;
        const f32 dx = position->x - m_TargetPosition.x;
        const f32 dz = position->z - m_TargetPosition.z;
        if (dx * dx + dz * dz > s_ReleaseFarDistanceSq) {
            // (a target far from the player is moved towards it in steps while the field allows it, but not nearer
            // than two units)
            // 0x0094EEA0 (guard 0x0094EE9C)
            static const f32 s_ReleaseStep = FdInfo::UNIT_WORLD_SIZE_XF * 0.5f;
            const math::Angle16 angle = math::GetAngleY(&m_TargetPosition, position);
            for (s32 i = 0; i < RELEASE_STEP_NUM; i++) {
                ssys::ma::Vec3 point = m_TargetPosition;
                point.x += s_ReleaseStep * nn::math::SinIdx(angle.value);
                point.z += s_ReleaseStep * nn::math::CosIdx(angle.value);
                const f32 px = position->x - point.x;
                const f32 pz = position->z - point.z;
                if (px * px + pz * pz <= s_ReleaseNearDistanceSq) {
                    const f32 back = -FdInfo::UNIT_WORLD_SIZE_XF;
                    m_TargetPosition.x += back * nn::math::SinIdx(angle.value);
                    m_TargetPosition.z += back * nn::math::CosIdx(angle.value);
                    break;
                }
                if (FdInfo::IsPart95E93ENonZero(point, FIELD_NAME_CURRENT)) {
                    m_TargetPosition = point;
                }
            }
        }
    }
    m_Id = item::ToInsectFishID(*item);
    if (!isFishShown) {
        m_Rotation.y = math::GetAngleY(&m_ShownPosition, &m_TargetPosition);
        if (m_Id == item::FISH_ID_FROG) {
            m_Rotation.y.value -= HALF_TURN_S16;
        }
    }
    m_IsHighThrow = isSwimming &&
                   (m_Item.GetKind() == item::KIND_FISH || m_Item.GetKind() == item::KIND_DIVE_FISH) &&
                   m_ShowItem.GetKind() == item::KIND_DIVE_FISH;
    m_State = STATE_RELEASE;
    const f32 scale = g_FishParams[m_Id].releaseScale;
    const ssys::ma::Vec3 scales(scale, scale, scale);
    PlaceItem(&m_ShowItem, position, &scales, 0);
    // the throw: at most 20 frames (a frame per three units of distance); the speed towards the target, the start speed
    // up and the gravity so that it comes down at the target
    const f32 x = m_TargetPosition.x - m_ShownPosition.x;
    const f32 z = m_TargetPosition.z - m_ShownPosition.z;
    f32 frames = sqrtf(x * x + z * z) * (1.0f / 3.0f);
    f32 ratio = frames * (1.0f / RELEASE_MAX_FRAMES);
    if (ratio < 1.0f) {
        ratio = 1.0f;
    } else {
        frames = RELEASE_MAX_FRAMES;
    }
    m_SpeedXZ = ratio * 3.0f;
    const f32 height = m_IsHighThrow ? RELEASE_HIGH_HEIGHT : RELEASE_HEIGHT;
    m_VelocityY = (height * 2.5f - height) / frames;
    m_Gravity = (1.5f + ratio * 0.5f) * (m_TargetPosition.y - position->y - m_VelocityY * frames) / (frames * frames);
    if (m_Gravity > 0.0f) {
        m_Gravity = -1.0f;
    }
}

// 0x001F6E00
void AcObjectShow::Show(const SvFgName* item, const ssys::ma::Vec3* position, s16 rotation, f32 scale,
                        const ssys::ma::Vec3* offset)
{
    m_Rotation.x.value = 0;
    m_Rotation.y.value = 0;
    m_Rotation.z.value = 0;
    m_ShowItem = *item;
    m_ShowScale.x = scale;
    m_ShowScale.y = scale;
    m_ShowScale.z = scale;
    if (PlaceItem(item, position, static_cast<const ssys::ma::Vec3*>(&m_ShowScale), rotation)) {
        m_StartPosition = *position;
        m_ShownPosition = *position;
        m_ShownPosition.x += offset->x;
        m_ShownPosition.y += offset->y;
        m_ShownPosition.z += offset->z;
        m_HandOffset = *offset;
        m_State = STATE_REEL_IN;
        m_Unknown352 = rotation;
        m_HandOffsetZ = REEL_IN_OFFSET_Z;
    }
    StartSplash(static_cast<const ssys::ma::Vec3*>(&m_ShownPosition));
}

// 0x001F6F1C (name is ours)
void AcObjectShow::ShowInHand()
{
    const HumanModel* model = PlayerGetHumanModel(m_Player);
    ssys::ma::Vec3 hand;
    if (model != NULL && model->GetBonePosition(&hand, model->m_BoneIndices[HumanModel::BONE_L_HAND], true)) {
        m_ShownPosition.x = hand.x;
        m_ShownPosition.y = hand.y;
        m_ShownPosition.z = hand.z;
        m_ShownPosition.z += m_HandOffsetZ;
        m_ShownPosition.x += m_HandOffset.x;
        m_ShownPosition.y += m_HandOffset.y;
        m_ShownPosition.z += m_HandOffset.z;
    }
    PlaceItem(&m_ShowItem, static_cast<const ssys::ma::Vec3*>(&m_ShownPosition),
              static_cast<const ssys::ma::Vec3*>(&m_ShowScale), m_Unknown352);
}

// 0x001F6FD0 (name is ours)
void AcObjectShow::CreateInsect()
{
    if (!m_IsInsect) {
        return;
    }
    const u32 arg = AcObjectBase::MakeCreateArg(m_Id, 0, 0, 1, netgame::GetMyPlayerNo() == m_Player);
    ssys::ma::Vec3 position;
    math::Angle16 angle;
    angle.value = 0;
    PlayerGetPositionAndAngle(&position, &angle, m_Player, true);
    const math::Angle16Vec3 rotation = {{0}, angle, {0}};
    {
        sead::ScopedCurrentHeapSetter setter(m_Allocator.m_pHeap);
        AcInsectFieldBase* insect = static_cast<AcInsectFieldBase*>(
            Actor::Create(g_InsectProcNames[m_Id], this, arg, &m_CreatePosition, &rotation));
        if (m_Link.pInsect != NULL) {
            m_Link.pInsect->LeaveLink(&m_Link);
        }
        if (insect != NULL) {
            insect->EnterLink(&m_Link);
        }
    }
    m_Link.pInsect->m_ItemUnique = Func76981C(m_NextItem);
    m_Link.pInsect->vf_0xA4(&m_ResourceLoader);
}

// 0x001F7114 (name is ours)
bool AcObjectShow::PlaceModel(const SvFgName* item, const ssys::ma::Vec3* position, const ssys::ma::Vec3* scale,
                              s32 rotation)
{
    if (!SetupModel(item, true)) {
        return false;
    }
    if (m_PrevDrawKind != DRAW_SCENE) {
        g3d::SetLightSetIndex(m_Model.GetModel()->GetResModel().ptr(), 0);
    }
    if ((m_State == STATE_RELEASE && !m_IsHighThrow) || m_State == STATE_SHADOW) {
        ResourceGetSkeletal::SetAnim(ANIM_SWIM, 1.0f);
    } else if (m_IsInsect) {
        // (the insects with a material animation)
        if (m_Id == item::INSECT_ID_CENTIPEDE || m_Id == item::INSECT_ID_HOUSE_CENTIPEDE ||
            m_Id == item::INSECT_ID_FIREFLY) {
            ResourceGetSklMat::SetAnim(ANIM_GET);
        } else {
            ResourceGetSkeletal::SetAnim(ANIM_GET);
        }
    } else if (m_Id == item::FISH_ID_FROG) {
        ResourceGetSkeletal::SetAnim(ANIM_SWIM);
    } else {
        ResourceGetSkeletal::SetAnim(ANIM_GET_7, 1.0f);
    }
    m_Position = *position;
    const math::Angle16Vec3 rotate = {{static_cast<u16>(rotation)}, m_Rotation.y, {0}};
    MakeWorldCurveMatrixNoCamera(&m_Matrix, position, &rotate);
    m_ViewCenter.x = m_Matrix.m[0][3];
    m_ViewCenter.y = m_Matrix.m[1][3];
    m_ViewCenter.z = m_Matrix.m[2][3];
    sead::Matrix34CalcCtr<f32>::scaleBases(m_Matrix, scale->x, scale->y, scale->z);
    m_DrawKind = DRAW_SCENE;
    return true;
}

// 0x001F7284
void AcObjectShow::UpdateItemSound(bool isRestart)
{
    if (m_Item.IsEmpty()) {
        return;
    }
    if (m_DrawKind == DRAW_SCENE || m_DrawKind == DRAW_SUB_SCENE) {
        // (the same item: the sound goes on)
        if (Func2FE704(&m_Item, &m_NextItem)) {
            return;
        }
        m_IsHighThrow = 0;
        m_Audio.Stop();
        m_Item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
        if (isRestart) {
            StartItemSound();
        }
    } else if (m_PrevDrawKind == DRAW_SCENE || m_PrevDrawKind == DRAW_SUB_SCENE) {
        m_IsHighThrow = 0;
        m_Audio.Stop();
        m_Item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY));
    }
}

// 0x001F736C (name is ours)
void AcObjectShow::StartSplash(const ssys::ma::Vec3* position)
{
    const u8 size = AcFishCommon::GetShadowSize(static_cast<u8>(m_Id));
    u32 effect = PARTICLE_CGU_WATER_S;
    switch (size) {
    case FISH_SHADOW_MEDIUM:
    case FISH_SHADOW_LARGE:
    case FISH_SHADOW_NARROW:
        effect = PARTICLE_CGU_FSH_HIT_M;
        break;
    case FISH_SHADOW_VERY_LARGE:
    case FISH_SHADOW_HUGE:
    case FISH_SHADOW_FIN:
        effect = PARTICLE_CGU_FSH_HIT_L;
        break;
    }
    // 0x0094EEA8 (guard 0x0094EEA4)
    static const math::Angle16Vec3 s_SplashRotate = ANGLE16_VEC3_ZERO;
    const f32 splashScale = s_SplashScales[size];
    const ssys::ma::Vec3 scale(splashScale, splashScale, splashScale);
    if (SeadParticle::Start(&m_Particle, effect, position, &s_SplashRotate, &scale, true, 0)) {
        m_Particle.SetPtclCallback(SplashLandCallback, -1);
    }
}

// 0x001F7490
bool AcObjectShow::ReleaseInsect(const SvFgName* item, const ssys::ma::Vec3* position)
{
    m_Rotation.x.value = 0;
    m_Rotation.y.value = 0;
    m_Rotation.z.value = 0;
    m_CreatePosition = *position;
    // (a nop that falls into SetupInsect)
    return SetupInsect(item);
}

// 0x001F74BC (name is ours)
bool AcObjectShow::SetupInsect(const SvFgName* item)
{
    if (m_IsInsectPending && Func2FE704(item, &m_NextItem)) {
        return false;
    }
    m_IsInsectPending = 1;
    m_DrawKind = DRAW_NONE;
    if (m_IsDrawn) {
        // (the old model is still drawn: Calc loads the new one)
        if (m_Link.pInsect != NULL) {
            m_Link.pInsect->Stop();
        }
        m_IsModelLoaded = 0;
    } else {
        if (!m_NextItem.IsName(SvFgName::NAME_EMPTY)) {
            Destroy();
        }
        m_IsModelLoaded = 1;
    }
    m_NextItem = *item;
    const item::Kind kind = m_NextItem.GetKind();
    m_IsInsect = kind == item::KIND_INSECT || kind == item::KIND_SNOW_CRYSTAL || kind == item::KIND_FEATHER ||
                 kind == item::KIND_AMULET || kind == item::KIND_SMP;
    m_Id = item::ToInsectFishID(m_NextItem);
    if (m_IsModelLoaded) {
        // (the fireflies have no model)
        if (m_Id != item::INSECT_ID_FIREFLY) {
            const char* path;
            if (m_IsInsect) {
                path = m_IsInsectPending ? g_InsectParams[m_Id].path : g_InsectParams[m_Id].path2;
            } else {
                path = g_FishParams[m_Id].modelPath;
            }
            LoadFile(path);
        }
        CreateInsect();
        m_IsInsectPending = 0;
    }
    return true;
}

// 0x001F7628 (name is ours)
void AcObjectShow::SplashLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl)
{
    SeadParticle::LandCallback(emitter, ptcl, SeadParticle::LAND_EFFECT_NONE, PARTICLE_CG_WATER);
}

// 0x001F6494 slot 0x44
bool AcObjectShow::LoadFile(const char* path)
{
    m_ResourceLoader.Load(sead::SafeStringBase<char>(path), m_Allocator.m_pHeap, 128);
    m_ResourceLoader.InitializeCgfx(&m_Allocator, NULL, true);
    m_pResourceLoader = &m_ResourceLoader;
    return true;
}

// 0x002F71F4 slot 0x48
// 0x00778ADC (thunk)
void AcObjectShow::Destroy()
{
    ResourceGetSklMat::Destroy();
    m_ResourceLoader.Unload();
}

// 0x001F7638 slot 0x30
oml::framework::Result AcObjectShow::Draw()
{
    if (m_PrevDrawKind == DRAW_SCENE || m_PrevDrawKind == DRAW_SUB_SCENE ||
        (m_DrawKind != DRAW_SCENE && m_DrawKind != DRAW_SUB_SCENE)) {
        UpdateItemSound(true);
    } else {
        StartItemSound();
    }
    bool isDrawn = false;
    if (m_DrawKind == DRAW_SCENE || m_DrawKind == DRAW_SUB_SCENE) {
        nw::math::SPHERE sphere;
        sphere.center = m_ViewCenter;
        if (m_IsInsect) {
            sphere.radius = g_InsectParams[m_Id].viewRadius;
        } else {
            sphere.radius = FISH_VIEW_RADIUS;
        }
        BsCamera* camera = BsCamera::s_pInstance;
        if (camera == NULL || camera->m_Frustum.IntersectSphere(sphere)) {
            Update(m_Matrix);
            if (m_DrawKind == DRAW_SUB_SCENE) {
                AddToSubScene();
            } else {
                AddToScene();
            }
            isDrawn = true;
        }
    }
    if (isDrawn) {
        m_IsDrawn = 1;
    } else {
        m_IsDrawn = 0;
        if (m_Link.pInsect != NULL && !m_Link.pInsect->IsStopped()) {
            m_IsDrawn = 1;
        }
    }
    m_PrevDrawKind = m_DrawKind;
    m_DrawKind = DRAW_NONE;
    return oml::framework::RESULT_SUCCESS;
}

// 0x001F778C slot 0x0C
oml::framework::Result AcObjectShow::Initialize()
{
    m_Player = GetArg();
    m_Allocator.CreateExpHeap(HEAP_SIZE, HeapInit::s_pStageHeap, "AcObjectShow", sead::Heap::HEAP_DIRECTION_FORWARD,
                              false);
    m_IsModelLoaded = 0;
    m_Audio2.Start(static_cast<const ssys::ma::Vec3*>(&m_Position), item::INSECT_ID_NUM, 1.0f);
    return oml::framework::RESULT_SUCCESS;
}

// 0x001F7820 slot 0x24
oml::framework::Result AcObjectShow::Calc()
{
    if (m_IsInsectPending) {
        if (!m_IsModelLoaded && !m_IsDrawn) {
            Destroy();
            // (the fireflies have no model)
            if (m_Id != item::INSECT_ID_FIREFLY) {
                const char* path;
                if (m_IsInsect) {
                    path = m_IsInsectPending ? g_InsectParams[m_Id].path : g_InsectParams[m_Id].path2;
                } else {
                    path = g_FishParams[m_Id].modelPath;
                }
                LoadFile(path);
            }
            CreateInsect();
            m_IsModelLoaded = 1;
            m_IsInsectPending = 0;
        }
    } else {
        UpdateState();
    }
    if (!m_Item.IsEmpty()) {
        m_Audio.SetPosition(static_cast<const ssys::ma::Vec3*>(&m_Position));
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x001F790C slot 0x18
oml::framework::Result AcObjectShow::Finalize()
{
    m_Audio2.Stop();
    UpdateItemSound(true);
    Destroy();
    DestroyHeap();
    return oml::framework::RESULT_SUCCESS;
}

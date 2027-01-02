#include "Bs/dBsFireworkMgr.h"
#include "ssys/ma/dVec3.h"
#include "Player/dPlayerApi.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsFireworkMgrHioNode.h"
#include "Bs/dBsLightExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "fgobj/fgobj_Extern.h"
#include "fgobj/fgobj_Globals.h"
#include "Npc/dNpcAccessoryModel.h"
#include "field/field_Extern.h"
#include "Camera/dCameraBase.h"
#include "Camera/dCameraGame.h"
#include "event/event_Api.h"
#include "g3d/dResourceLoader.h"
#include "g3d/g3d_System.h"
#include "g3d/modelEffect/dModelEffectHandle.h"
#include "math/dAngle16.h"
#include "math/dRandom.h"
#include "nn/math/math_Api.h"
#include "nw/gfx/gfx_Camera.h"
#include "nw/gfx/res/gfx_ResGraphicsFile.h"
#include "nw/gfx/res/gfx_ResMaterial.h"
#include "nw/gfx/res/gfx_ResModel.h"
#include "Other/dSeadParticle.h"
#include "Other/dWorldCurve.h"
#include "Particle/dParticleId.h"
#include "Sc/dScStageExtern.h"
#include "script/dScriptExtern.h"
#include "sead/seadMathCalcCommon.h"
#include "sead/seadRandom.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInitiative.h"
#include "time/time_Api.h"
#include "weather/weather_MinuteSeed.h"
#include "Other/dHelpers30.h"
#include <math.h>
#include <string.h>

namespace bsfireworkmgr {
extern const u8 s_ShowShots[4];
extern const u32 s_DigitParticles[10];
} // namespace bsfireworkmgr

using namespace bsfireworkmgr;

// 0x00950244 (name is ours)
BsFireworkMgr* BsFireworkMgr::s_pInstance = NULL;
// 0x00950248 (name is ours)
BsFireworkMgr::Param BsFireworkMgr::s_Param = {15, 60, 200, 15, 30, 60, 30, {410.0f, 250.0f, 1000.0f}, 90.0f};

namespace {
// 0x00950274
BsFireworkMgrHioNode s_FireworkMgrHioNode;
} // namespace

// 0x0098BD64 (name is ours)
ssys::ma::Vec3 BsFireworkMgr::s_Positions[BsFireworkMgr::FIREWORK_NUM] = {
    ssys::ma::Vec3(180.0f, 310.0f, -500.0f), ssys::ma::Vec3(-200.0f, 310.0f, -500.0f),
        ssys::ma::Vec3(-90.0f, 300.0f, -500.0f),
    ssys::ma::Vec3(0.0f, 240.0f, -500.0f),   ssys::ma::Vec3(0.0f, 310.0f, -500.0f),
};
// 0x0098BDA0 (name is ours)
sead::Color4f BsFireworkMgr::s_Colors[2][4] = {
    {sead::Color4f(1.0f, 0.46f, 0.3f, 1.0f), sead::Color4f(1.0f, 0.95f, 0.2f, 1.0f), sead::Color4f(0.41f, 0.97f, 1.0f, 1.0f),
     sead::Color4f(0.35f, 1.0f, 0.29f, 1.0f)},
    {sead::Color4f(1.0f, 0.58f, 0.8f, 1.0f), sead::Color4f(1.0f, 0.82f, 0.29f, 1.0f), sead::Color4f(0.74f, 0.66f, 1.0f, 1.0f),
     sead::Color4f(0.79f, 1.0f, 0.11f, 1.0f)},
};

// the positions, the colors and the node
// 0x00798410 (static initializer)

namespace {
// the frames a firework blocks its slot
const s32 FIREWORK_FRAMES = 120;
// the frames between two designs of the show / two digits of the year, and the most designs of a show
const s32 DESIGN_FRAMES = 120;
const s32 DIGIT_FRAMES = 10;
const s32 DESIGN_SHOW_MAX = 10;
const s32 YEAR_DIGIT_NUM = 4;
// a design is shot in the middle of the minute only (slots 40..559) and a design blocks 20 slots
const u32 DESIGN_SLOT_FIRST = 40;
const u32 DESIGN_SLOT_NUM = 520;
const s32 DESIGN_SLOT_WAIT = 20;
// the slots a design of the show takes
const s32 DESIGN_SHOW_SLOTS = 40;
// the countdowns of New Year: the wait after a countdown and the last slots without shots before one
const s32 COUNTDOWN_WAIT = 70;
// the slots before a countdown without new shots
const s32 COUNTDOWN_QUIET_SLOT = 570;
// the flash of the light for a shot (env::StartFlash: kind, then the frames; big shots for longer)
const s32 FLASH_FRAMES = 30;
} // namespace

// 0x00218640 (name is ours)
void BsFireworkMgr::FireYearDigit(s32 digitIndex)
{
    s32 index;
    for (index = 0; index < FIREWORK_NUM; index++) {
        if (m_Timers[index] <= 0 && !m_Effects[index].IsAlive()) {
            break;
        }
    }
    if (index >= FIREWORK_NUM || index < 0) {
        return;
    }
    m_Positions[index] = s_Positions[4];
    m_Positions[index].x += s_Param.digitSpacing * (static_cast<f32>(digitIndex) - 1.5f);
    m_Timers[index] = FIREWORK_FRAMES;
    s32 year = time::GetCurrentDate()->year;
    for (s32 i = 3 - digitIndex; i > 0; i--) {
        year /= 10;
    }
    const u32 particleId = s_DigitParticles[year % 10];
    StartEffect(&m_Effects[index], particleId, &m_Positions[index]);
    const bool isBig = particleId == PARTICLE_CG_ENV_FIREWORKS_B || particleId == PARTICLE_CG_ENV_FIREWORKS_F;
    env::StartFlash(0, FLASH_FRAMES, isBig ? 80 : 40, isBig ? 130 : 90);
    StartSound(SE_ENV_FIREWORKS_BURST_S, index);
}

// 0x002187DC (name is ours)
bool BsFireworkMgr::StartEffect(SeadParticleHandle* handle, u32 particleId, const ssys::ma::Vec3* position)
{
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera == NULL) {
        return false;
    }
    if (!stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        return false;
    }
    ssys::ma::Vec3 world = *position;
    const ssys::ma::Vec3& target = camera->m_pCamera->m_Target;
    world.x += target.x;
    world.y += target.y;
    world.z += target.z;
    ssys::ma::Vec3 curved;
    const s16 tilt = GetWorldCurvePosition(&curved, world).value;
    nn::math::MTX34 matrix(1.0f, 0.0f, 0.0f, curved.x, 0.0f, 1.0f, 0.0f, curved.y, 0.0f, 0.0f, 1.0f, curved.z);
    ssys::ma::RotateX(&matrix, math::Angle16(static_cast<u16>(tilt)));
    return SeadParticle::StartMatrix(handle, particleId, &matrix, SeadParticle::GROUP_FIREWORKS);
}

// 0x002188E0 (name is ours)
void BsFireworkMgr::ChooseShots()
{
    std::memset(m_ShotKinds, 0, sizeof(m_ShotKinds));
    std::memset(m_ShotParams, 0, sizeof(m_ShotParams));
    nn::fnd::DateTimeParameters day = *time::GetCurrentDate();
    Func312848(&day, 0, -6, 0, 0);
    const u16 townId = GetGardenPlus()->data.townData.townData1.tid;
    sead::Random random;
    random.init(((((day.year << 9) + (day.month << 5) + day.day) << 8) + (day.hour << 16) + (day.minute << 8)) + townId);
    SvTownDataUnk1C7A8* designs = &GetGardenPlus()->data.townData.unk_0x1C7A8;
    if (Func309C6C(event::EVENT_ID_FIREWORKS_SHOW, time::GetCurrentDate())) {
        const bool hasDesigns = designs->GetDesignNum() > 0;
        s32 wait = 0;
        u8 lastParam = 0;
        s32 i = 0;
        while (i < SLOT_NUM) {
            m_ShotKinds[i] = SHOT_NONE;
            m_ShotParams[i] = 0;
            if (wait > 0) {
                wait--;
                i++;
                continue;
            }
            if (i == 0) {
                if (hasDesigns && day.minute % 10 == 0) {
                    // the show of all designs at the start of every tenth minute
                    m_ShotKinds[0] = SHOT_DESIGN_SHOW;
                    lastParam = 4;
                    m_ShotParams[0] = 4;
                    wait = designs->GetDesignNum() * DESIGN_SHOW_SLOTS;
                    i = 1;
                    continue;
                }
            } else if (static_cast<u32>(i - DESIGN_SLOT_FIRST) < DESIGN_SLOT_NUM && designs->GetDesignNum() != 0 &&
                       random.getU32(1000) < static_cast<u32>(s_Param.designPerMille)) {
                m_ShotKinds[i] = SHOT_DESIGN;
                lastParam = 4;
                m_ShotParams[i] = 4;
                wait = DESIGN_SLOT_WAIT;
                i++;
                continue;
            }
            m_ShotKinds[i] = s_ShowShots[random.getU32(4)];
            u8 param = random.getU32(3) + 1;
            if (lastParam == param) {
                param = random.getU32(2) + 1;
                if (lastParam == param) {
                    param++;
                }
            }
            m_ShotParams[i] = param;
            lastParam = param;
            wait = random.getU32(s_Param.waitRange) + s_Param.waitMin;
            i++;
        }
    } else if (event::IsActive(event::EVENT_ID_COUNTDOWN) && time::GetCurrentDate()->month == 1 &&
               time::GetCurrentDate()->day == 1 &&
               (time::GetCurrentDate()->hour < 2 ||
                (time::GetCurrentDate()->hour == 2 && time::GetCurrentDate()->minute == 0))) {
        // the shots of the two fireworks items of the shop (E and F in their colors)
        u8 shots[2][2];
        const SvNewYearHats* items = &GetGardenPlus()->data.townData.shops.newYearHats;
        if (items == NULL) {
            std::memset(shots, SHOT_E_COLOR_2, sizeof(shots));
        } else {
            for (s32 j = 0; j < 2; j++) {
                const SvFgName item = items->GetHat(j);
                switch (Func769828(&item)) {
                case 1:
                    shots[j][0] = SHOT_E_COLOR_1;
                    shots[j][1] = SHOT_F_COLOR_1;
                    break;
                case 2:
                    shots[j][0] = SHOT_E_COLOR_2;
                    shots[j][1] = SHOT_F_COLOR_2;
                    break;
                case 4:
                    shots[j][0] = SHOT_E_COLOR_4;
                    shots[j][1] = SHOT_F_COLOR_4;
                    break;
                case 5:
                    shots[j][0] = SHOT_E_COLOR_5;
                    shots[j][1] = SHOT_F_COLOR_5;
                    break;
                default:
                    shots[j][0] = SHOT_NONE;
                    shots[j][1] = SHOT_NONE;
                    break;
                }
            }
        }
        s32 wait = 0;
        bool isCountdown = false;
        bool isBeforeCountdown = false;
        const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
        if (now->hour == 0) {
            if (time::GetCurrentDate()->minute == 0) {
                wait = COUNTDOWN_WAIT;
                isCountdown = true;
            } else if (time::GetCurrentDate()->minute < 30) {
                if (time::GetCurrentDate()->minute % 5 == 0) {
                    isCountdown = true;
                } else if (time::GetCurrentDate()->minute % 5 == 4) {
                    isBeforeCountdown = true;
                }
            } else if (time::GetCurrentDate()->minute % 10 == 0) {
                isCountdown = true;
            } else if (time::GetCurrentDate()->minute % 10 == 9) {
                isBeforeCountdown = true;
            }
        } else if (time::GetCurrentDate()->hour == 1) {
            if (time::GetCurrentDate()->minute % 20 == 0) {
                isCountdown = true;
            } else if (time::GetCurrentDate()->minute % 20 == 19) {
                isBeforeCountdown = true;
            }
        } else if (time::GetCurrentDate()->hour == 2) {
            if (time::GetCurrentDate()->minute == 0) {
                isCountdown = true;
            }
        }
        u8 lastParam = 0;
        for (s32 i = 0; i < SLOT_NUM; i++) {
            m_ShotKinds[i] = SHOT_NONE;
            m_ShotParams[i] = 0;
            if (wait > 0) {
                wait--;
                continue;
            }
            if (isCountdown) {
                m_ShotKinds[i] = SHOT_COUNTDOWN;
                isCountdown = false;
                lastParam = 5;
                m_ShotParams[i] = 5;
                wait = (time::GetCurrentDate()->hour == 2) ? SLOT_NUM : COUNTDOWN_WAIT;
                continue;
            }
            if (isBeforeCountdown && i >= COUNTDOWN_QUIET_SLOT) {
                continue;
            }
            m_ShotKinds[i] = (&shots[0][0])[random.getU32(4)];
            u8 param = random.getU32(3) + 1;
            if (lastParam == param) {
                param = random.getU32(2) + 1;
                if (lastParam == param) {
                    param++;
                }
            }
            lastParam = param;
            m_ShotParams[i] = param;
            if (time::GetCurrentDate()->hour == 0 && time::GetCurrentDate()->minute < 30) {
                wait = random.getU32(s_Param.countdownWaitRange) + s_Param.countdownWaitMinEarly;
            } else {
                wait = random.getU32(s_Param.countdownWaitRange) + s_Param.countdownWaitMinLate;
            }
        }
    }
    m_Date = *time::GetCurrentDate();
}

namespace {
// (inline) a free firework (no timer, no effect; -1: none)
inline s32 FindFree(const s32* timers, const SeadParticleHandle* effects)
{
    for (s32 i = 0; i < BsFireworkMgr::FIREWORK_NUM; i++) {
        if (timers[i] <= 0 && !effects[i].IsAlive()) {
            return i;
        }
    }
    return -1;
}
// the flash of the light of a shot
inline void FlashLight(s32 kind, u32 particleId)
{
    const bool isBig = particleId == PARTICLE_CG_ENV_FIREWORKS_B || particleId == PARTICLE_CG_ENV_FIREWORKS_F;
    env::StartFlash(kind, FLASH_FRAMES, isBig ? 80 : 40, isBig ? 130 : 90);
}
} // namespace

// 0x00218F8C (name is ours)
void BsFireworkMgr::FireDesign(s32 index)
{
    SvTownDataUnk1C7A8* designs = &GetGardenPlus()->data.townData.unk_0x1C7A8;
    if (!designs->IsDesignUsed(index)) {
        return;
    }
    const s32 slot = FindFree(m_Timers, m_Effects);
    if (slot < 0) {
        return;
    }
    m_Positions[slot] = s_Positions[3];
    m_Timers[slot] = FIREWORK_FRAMES;
    StartEffect(&m_Effects[slot], PARTICLE_CG_ENV_FIREWORKS_MD, &m_Positions[slot]);
    const u32 player = GetGardenPlus()->data.townData.unk_0x1C7A8.GetDesignPlayer(index);
    const u32 design = GetGardenPlus()->data.townData.unk_0x1C7A8.GetDesign(index);
    SvPlayer* svPlayer = GetGardenPlus()->data.players.Get(player & 0xFF);
    if (svPlayer != NULL && svPlayer->playerInfo.IsValid()) {
        const SvMyDesign* myDesign = svPlayer->designs.GetDesign(design);
        env::StartFlash(SvFgName::Func6BBA4C(myDesign->mainColors & 0xF) & 0xFF, FLASH_FRAMES, 40, 90);
    }
    if (PlayerIsOwnSaveValid() && !GetGardenData()->townData.townFlags.unk_0xE_1) {
        for (s32 i = 0; i < GetGardenPlus()->data.townData.unk_0x1C7A8.GetDesignNum(); i++) {
            if (GetGardenPlus()->data.townData.unk_0x1C7A8.IsDesignUsed(i)) {
                GetCensus()->AddFireworkDesignsGivenToIsabelleForSlot(GetGardenPlus()->data.townData.unk_0x1C7A8.GetDesignPlayer(i), 1);
            }
        }
        GetGardenData()->townData.townFlags.unk_0xE_1 = true;
    }
    if (PlayerIsOwnSaveValid()) {
        SvPlayer* owner = GetGardenData()->players.Get(player & 0xFF);
        if (owner != NULL && owner->playerInfo.IsValid()) {
            owner->AddInitiativeProgress(SvInitiative::PyrotechnicPro, 1);
        }
    }
    StartSound(SE_ENV_FIREWORKS_BURST_S, slot);
    if (!stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        return;
    }
    g3d::modelEffect::ModelEffectHandle* handle = &m_ModelEffects[slot];
    if (handle->GetContainer() != NULL) {
        return;
    }
    // the design is the texture of the model effect
    const nw::gfx::res::ResGraphicsFileData* file =
        g3d::modelEffect::GetResourceLoader(g3d::modelEffect::RESOURCE_MYDESIGN_FIREWORKS)->GetGraphicsFile().ptr();
    const nw::gfx::res::ResModelData* model =
        static_cast<const nw::gfx::res::ResModelData*>(file->models.dic.GetData(0));
    nw::gfx::res::ResMaterialData* material =
        static_cast<nw::gfx::res::ResMaterialData*>(model->materials.dic.GetData("m_fireworks"));
    const void* texture = fgobj::GetMyDesignTexture(player & 0xFF, design);
    if (texture != NULL && material != NULL) {
        g3d::SetTexture(nw::gfx::res::ResMaterial(material), "dummy_mydesign",
                        nw::gfx::res::ResTexture(const_cast<void*>(texture)));
    }
    nn::math::MTX34 matrix(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);
    g3d::modelEffect::Create(handle, g3d::modelEffect::RESOURCE_MYDESIGN_FIREWORKS, matrix, NULL, NULL);
    UpdateModelEffect(slot);
}

// 0x0021939C (name is ours)
void BsFireworkMgr::FireColored(u32 particleId, s32 color, s32 positionIndex)
{
    const s32 slot = FindFree(m_Timers, m_Effects);
    if (slot < 0) {
        return;
    }
    if (positionIndex == 1) {
        m_Positions[slot] = s_Positions[0];
    } else if (positionIndex == 2) {
        m_Positions[slot] = s_Positions[1];
    } else if (positionIndex == 3) {
        m_Positions[slot] = s_Positions[2];
    }
    m_Timers[slot] = FIREWORK_FRAMES;
    const bool isStarted = StartEffect(&m_Effects[slot], particleId, &m_Positions[slot]);
    // (the original tests the address of a member of the save data)
    const void* shopData = &GetGardenPlus()->data.townData.shops.newYearHats;
    if (shopData != NULL) {
        const s32 set = (particleId == PARTICLE_CG_ENV_FIREWORKS_E) ? 0 : 1;
        s32 flash = -1;
        s32 colorIndex = -1;
        if (color == 1) {
            colorIndex = 1;
            flash = 1;
        } else if (color == 2) {
            colorIndex = 0;
            flash = 8;
        } else if (color == 4) {
            colorIndex = 3;
            flash = 4;
        } else if (color == 5) {
            colorIndex = 2;
            flash = 5;
        }
        if (colorIndex >= 0) {
            if (isStarted) {
                m_Effects[slot].SetColor(&s_Colors[set][colorIndex]);
            }
            FlashLight(flash, particleId);
        }
    }
    if (particleId == PARTICLE_CG_ENV_FIREWORKS_E) {
        StartSound(SE_ENV_FIREWORKS_BURST_L, slot);
    } else if (particleId == PARTICLE_CG_ENV_FIREWORKS_F) {
        StartSound(SE_ENV_FIREWORKS_BURST_C, slot);
    }
}

// 0x00219850 (name is ours)
void BsFireworkMgr::UpdateModelEffect(s32 index)
{
    g3d::modelEffect::ModelEffectHandle* handle = &m_ModelEffects[index];
    if (handle->GetContainer() == NULL) {
        return;
    }
    BsCamera* camera = BsCamera::s_pInstance;
    if (camera == NULL) {
        return;
    }
    // the height of the design between the default camera and the camera tilted up (by the tangents of the angles)
    const s16 rotationX = static_cast<s16>(camera->m_pCamera->m_Rotation[0]);
    const s32 defaultX = CameraGame::GetDefaultRotationX();
    const s32 upwardX = CameraGame::GetUpwardTiltRotationX();
    const f32 toIndex = 256.0f / 360.0f;
    f32 sin;
    f32 cos;
    nn::math::SinCosFIdx(&sin, &cos, rotationX * math::ANGLE16_TO_DEG * toIndex);
    const f32 tanCurrent = sin / cos;
    nn::math::SinCosFIdx(&sin, &cos, defaultX * math::ANGLE16_TO_DEG * toIndex);
    const f32 rise = tanCurrent - sin / cos;
    nn::math::SinCosFIdx(&sin, &cos, upwardX * math::ANGLE16_TO_DEG * toIndex);
    const f32 tanUpward = sin / cos;
    nn::math::SinCosFIdx(&sin, &cos, defaultX * math::ANGLE16_TO_DEG * toIndex);
    const f32 range = tanUpward - sin / cos;
    const f32 t = (std::fabs(range) < 1.1920929e-07f) ? 0.0f : rise / range;
    const f32 y = s_Param.designPlane.x * (1.0f - t) + s_Param.designPlane.y * t - camera->m_pCamera->m_Target.y;
    const f32 z = -s_Param.designPlane.z;
    const nw::gfx::Camera* g3dCamera = nw::gfx::DynamicCast<nw::gfx::Camera>(camera->m_MainG3dCamera.m_pNode);
    nn::math::MTX34 matrix;
    std::memcpy(static_cast<void*>(&matrix), &g3dCamera->m_InverseViewMatrix, sizeof(matrix));
    const nn::math::MTX34 offset(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, y, 0.0f, 0.0f, 1.0f, z);
    sead::Matrix34CalcCtr<f32>::multiply(matrix, matrix, offset);
    handle->SetModelMatrix(matrix);
}

// 0x00219A94 (name is ours)
void BsFireworkMgr::FireShot(u32 particleId, s32 positionIndex)
{
    const s32 slot = FindFree(m_Timers, m_Effects);
    if (slot < 0) {
        return;
    }
    if (positionIndex == 1) {
        m_Positions[slot] = s_Positions[0];
    } else if (positionIndex == 2) {
        m_Positions[slot] = s_Positions[1];
    } else if (positionIndex == 3) {
        m_Positions[slot] = s_Positions[2];
    }
    m_Timers[slot] = FIREWORK_FRAMES;
    StartEffect(&m_Effects[slot], particleId, &m_Positions[slot]);
    switch (particleId) {
    case PARTICLE_CG_ENV_FIREWORKS_A:
        env::StartFlash(4, FLASH_FRAMES, 40, 90);
        StartSound(SE_ENV_FIREWORKS_BURST_S, slot);
        break;
    case PARTICLE_CG_ENV_FIREWORKS_B:
        env::StartFlash(8, FLASH_FRAMES, 80, 130);
        StartSound(SE_ENV_FIREWORKS_BURST_C, slot);
        break;
    case PARTICLE_CG_ENV_FIREWORKS_C:
        env::StartFlash(1, FLASH_FRAMES, 40, 90);
        StartSound(SE_ENV_FIREWORKS_BURST_L, slot);
        break;
    case PARTICLE_CG_ENV_FIREWORKS_D:
        env::StartFlash(8, FLASH_FRAMES, 40, 90);
        StartSound(SE_ENV_FIREWORKS_BURST_S, slot);
        break;
    default:
        FlashLight(0, particleId);
        break;
    }
}

// 0x00219CAC (name is ours)
oml::framework::Result BsFireworkMgr::Draw()
{
    return Base::Draw();
}

// 0x00219CB0 (name is ours)
oml::framework::Result BsFireworkMgr::Initialize()
{
    if (stage::IsKind(stage::KIND_ISLAND_DEMO, stage::GetCurrent()) || stage::IsKind(stage::KIND_KOTOBUKI, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_INCLUDE_SAVE, stage::GetCurrent()) || stage::IsKind(stage::KIND_EXHIBITION, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_MODEL_HOUSE, stage::GetCurrent()) ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_AUTO_CAMP ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_CAMPING_CAR ||
        stage::GetLightKind(stage::GetCurrent()) == stage::LIGHT_KIND_CHIP_TUTORIAL || stage::GetCurrent() == stage::NAME_GARDEN_MANUAL_IMPORT ||
        stage::GetCurrent() == stage::NAME_TAKUMI_IMPORT ||
        stage::GetCurrent() == stage::NAME_GARDEN_PLUS_UPDATE || stage::GetCurrent() == stage::NAME_UPDATE_SELECT) {
        return oml::framework::RESULT_FAIL;
    }
    if (!event::IsActive(event::EVENT_ID_FIREWORKS_SHOW) && !event::IsActive(event::EVENT_ID_COUNTDOWN)) {
        return oml::framework::RESULT_FAIL;
    }
    const oml::framework::Result result = Base::Initialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (s_pInstance != NULL) {
        return oml::framework::RESULT_FAIL;
    }
    s_pInstance = this;
    for (s32 i = 0; i < FIREWORK_NUM; i++) {
        ssys::ma::Vec3 zero(0.0f, 0.0f, 0.0f);
        m_Sounds[i].Start(&zero);
        m_Sounds[i].m_Obj.SetIsNoDistanceEntry(true);
        m_SoundTimers[i] = 0;
        m_SoundIds[i] = 0;
        m_IsSoundHeld[i] = false;
    }
    ChooseShots();
    return result;
}

// 0x00219E70 (name is ours)
void BsFireworkMgr::StartSound(u32 soundId, s32 index)
{
    const bool isOutdoor = stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent());
    AudioObj1* sound = &m_Sounds[index];
    if (isOutdoor) {
        if (BsCamera::s_pInstance != NULL) {
            ssys::ma::Vec3 position = m_Positions[index];
            const ssys::ma::Vec3& target = BsCamera::s_pInstance->m_pCamera->m_Target;
            position.x += target.x;
            position.y += target.y;
            position.z += target.z;
            sound->SetPosition(&position);
            if (SoundMgr::SIsRainAudible()) {
                sound->StartSound(SE_ENV_FIREWORKS_UP);
            }
        }
        m_SoundTimers[index] = s_Param.soundDelay;
        m_SoundIds[index] = soundId;
        return;
    }
    // indoors only the burst, more muffled
    sound->SetPosition(&m_Positions[index]);
    m_SoundTimers[index] = s_Param.soundDelay;
    switch (soundId) {
    case SE_ENV_FIREWORKS_BURST_L:
        m_SoundIds[index] = SE_ENV_FIREWORKS_IND_BURST_L;
        break;
    case SE_ENV_FIREWORKS_BURST_S:
        m_SoundIds[index] = SE_ENV_FIREWORKS_IND_BURST_S;
        break;
    case SE_ENV_FIREWORKS_BURST_C:
        m_SoundIds[index] = SE_ENV_FIREWORKS_IND_BURST_C;
        break;
    }
}

// 0x00219FAC (name is ours)
oml::framework::Result BsFireworkMgr::Calc()
{
    if (!time::IsFrozen()) {
        if (m_Date.hour != time::GetCurrentDate()->hour || m_Date.minute != time::GetCurrentDate()->minute) {
            ChooseShots();
        }
        if (!m_IsDesignShow && !m_IsCountdown) {
            const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
            const s32 slot = time::GetCurrentDate()->milliSecond / 100 + now->second * 10;
            if (m_IsDesignRequested) {
                m_ShotKinds[slot] = SHOT_DESIGN;
                m_ShotParams[slot] = 4;
                m_IsDesignRequested = false;
            }
            switch (m_ShotKinds[slot]) {
            case SHOT_DESIGN: {
                // a random design (random numbers of the slot and the time)
                const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
                math::Random random((slot + 256) * (slot + 4096) + date->hour + (date->year * 1000 + date->minute * 3125 * 64));
                const s32 count = GetGardenPlus()->data.townData.unk_0x1C7A8.GetDesignNum();
                FireDesign(static_cast<s32>(random.GetF32() * static_cast<f32>(count)));
                break;
            }
            case SHOT_DESIGN_SHOW:
                m_IsDesignShowRequested = true;
                break;
            case SHOT_COUNTDOWN:
                m_IsCountdownRequested = true;
                break;
            case SHOT_A:
                FireShot(PARTICLE_CG_ENV_FIREWORKS_A, m_ShotParams[slot]);
                break;
            case SHOT_B:
                FireShot(PARTICLE_CG_ENV_FIREWORKS_B, m_ShotParams[slot]);
                break;
            case SHOT_C:
                FireShot(PARTICLE_CG_ENV_FIREWORKS_C, m_ShotParams[slot]);
                break;
            case SHOT_D:
                FireShot(PARTICLE_CG_ENV_FIREWORKS_D, m_ShotParams[slot]);
                break;
            case SHOT_E_COLOR_2:
                FireColored(PARTICLE_CG_ENV_FIREWORKS_E, 2, m_ShotParams[slot]);
                break;
            case SHOT_E_COLOR_1:
                FireColored(PARTICLE_CG_ENV_FIREWORKS_E, 1, m_ShotParams[slot]);
                break;
            case SHOT_E_COLOR_5:
                FireColored(PARTICLE_CG_ENV_FIREWORKS_E, 5, m_ShotParams[slot]);
                break;
            case SHOT_E_COLOR_4:
                FireColored(PARTICLE_CG_ENV_FIREWORKS_E, 4, m_ShotParams[slot]);
                break;
            case SHOT_F_COLOR_2:
                FireColored(PARTICLE_CG_ENV_FIREWORKS_F, 2, m_ShotParams[slot]);
                break;
            case SHOT_F_COLOR_1:
                FireColored(PARTICLE_CG_ENV_FIREWORKS_F, 1, m_ShotParams[slot]);
                break;
            case SHOT_F_COLOR_5:
                FireColored(PARTICLE_CG_ENV_FIREWORKS_F, 5, m_ShotParams[slot]);
                break;
            case SHOT_F_COLOR_4:
                FireColored(PARTICLE_CG_ENV_FIREWORKS_F, 4, m_ShotParams[slot]);
                break;
            }
            m_ShotKinds[slot] = SHOT_NONE;
            m_ShotParams[slot] = 0;
        }
    }
    for (s32 i = 0; i < FIREWORK_NUM; i++) {
        if (m_ModelEffects[i].GetContainer() != NULL) {
            UpdateModelEffect(i);
        }
    }
    for (s32 i = 0; i < FIREWORK_NUM; i++) {
        if (m_Effects[i].IsAlive() && m_Effects[i].IsAlive() && BsCamera::s_pInstance != NULL) {
            ssys::ma::Vec3 position = m_Positions[i];
            const ssys::ma::Vec3& target = BsCamera::s_pInstance->m_pCamera->m_Target;
            position.x += target.x;
            position.y += target.y;
            position.z += target.z;
            ssys::ma::Vec3 curved;
            const s16 tilt = GetWorldCurvePosition(&curved, position).value;
            nn::math::MTX34 matrix(1.0f, 0.0f, 0.0f, curved.x, 0.0f, 1.0f, 0.0f, curved.y, 0.0f, 0.0f, 1.0f, curved.z);
            ssys::ma::RotateX(&matrix, math::Angle16(static_cast<u16>(tilt)));
            m_Effects[i].SetMatrixRT(&matrix);
        }
        if (m_Timers[i] > 0) {
            m_Timers[i]--;
        }
    }
    for (s32 i = 0; i < FIREWORK_NUM; i++) {
        if (m_SoundTimers[i] > 0) {
            m_SoundTimers[i]--;
            switch (m_SoundIds[i]) {
            case SE_ENV_FIREWORKS_BURST_L:
            case SE_ENV_FIREWORKS_BURST_S:
            case SE_ENV_FIREWORKS_IND_BURST_L:
            case SE_ENV_FIREWORKS_IND_BURST_S:
                if (m_SoundTimers[i] <= 0 && SoundMgr::SIsRainAudible()) {
                    m_Sounds[i].StartSound(m_SoundIds[i]);
                }
                break;
            case SE_ENV_FIREWORKS_BURST_C:
                m_IsSoundHeld[i] = true;
                break;
            }
        } else if (m_IsSoundHeld[i]) {
            if (m_SoundIds[i] == SE_ENV_FIREWORKS_BURST_C || m_SoundIds[i] == SE_ENV_FIREWORKS_IND_BURST_C) {
                if (!m_Effects[i].IsAlive()) {
                    m_IsSoundHeld[i] = false;
                } else if (SoundMgr::SIsRainAudible()) {
                    m_Sounds[i].HoldSound(m_SoundIds[i]);
                }
            }
        }
    }
    if (m_IsDesignShowRequested) {
        m_IsDesignShowRequested = false;
        m_IsDesignShow = true;
        m_DesignIndex = 0;
    }
    if (m_IsCountdownRequested) {
        m_IsCountdownRequested = false;
        m_IsCountdown = true;
        m_DesignIndex = 0;
    }
    if (m_DesignTimer > 0) {
        m_DesignTimer--;
    } else if (m_IsCountdown) {
        FireYearDigit(m_DesignIndex);
        m_DesignIndex++;
        m_DesignTimer = DIGIT_FRAMES;
        if (m_DesignIndex >= YEAR_DIGIT_NUM) {
            m_IsCountdown = false;
            m_DesignIndex = 0;
        }
    } else if (m_IsDesignShow) {
        if (GetGardenPlus()->data.townData.unk_0x1C7A8.IsDesignUsed(m_DesignIndex)) {
            FireDesign(m_DesignIndex);
        }
        m_DesignTimer = DESIGN_FRAMES;
        m_DesignIndex++;
        if (m_DesignIndex >= DESIGN_SHOW_MAX ||
            m_DesignIndex >= GetGardenPlus()->data.townData.unk_0x1C7A8.GetDesignNum()) {
            m_IsDesignShow = false;
            m_DesignIndex = 0;
        }
    }
    return Base::Calc();
}

// 0x0021A69C (name is ours)
oml::framework::Result BsFireworkMgr::Finalize()
{
    if (s_pInstance == NULL) {
        return oml::framework::RESULT_SUCCESS;
    }
    s_pInstance = NULL;
    return Base::Finalize();
}

// 0x0021A6C4 (name is ours)
BsFireworkMgr::BsFireworkMgr()
    : m_DesignIndex(0), m_DesignTimer(0), m_IsDesignShowRequested(false), m_IsDesignRequested(false), m_IsDesignShow(false),
      m_IsCountdownRequested(false), m_IsCountdown(false)
{
    for (s32 i = 0; i < FIREWORK_NUM; i++) {
        m_Timers[i] = 0;
    }
}

// 0x0021A7E4 slot 0x00
// 0x0021A770 (deleting dtor)
BsFireworkMgr::~BsFireworkMgr()
{
    // (only the members are destroyed)
}

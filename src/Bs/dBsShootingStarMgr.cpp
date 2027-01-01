#include "Bs/dBsShootingStarMgr.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsShootingStarMgrHioNode.h"
#include "Camera/dCameraBase.h"
#include "Other/dSeadParticle.h"
#include "Other/dWorldCurve.h"
#include "Particle/dParticleId.h"
#include "sead/seadRandom.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "time/time_Api.h"
#include "weather/weather_Api.h"
#include "weather/weather_MinuteSeed.h"
#include <string.h>

// 0x00951628 (name is ours)
BsShootingStarMgr* BsShootingStarMgr::s_pInstance = NULL;
// 0x0095162C (name is ours)
BsShootingStarMgr::Param BsShootingStarMgr::s_Param = {500.0f, 0.0f, 250.0f, 300.0f, 450.0f, 80, 20};

namespace {
// 0x00951648
BsShootingStarMgrHioNode s_ShootingStarMgrHioNode;
} // namespace

// 0x00998C10 (name is ours)
nn::math::VEC3 BsShootingStarMgr::s_Velocity(-4.4f, -3.3f, 0.0f);

// the node and the velocity
// 0x0079C700 (static initializer)

namespace {
// the stars of a minute with stars (in half of the minutes)
const u32 PERCENT = 100;
const u32 STAR_MINUTE_PERCENT = 50;
const s32 STAR_COUNT_MANY = 8;
const s32 STAR_COUNT_FEW = 5;
} // namespace

// 0x002C9918 (name is ours)
void BsShootingStarMgr::ChooseStarSeconds()
{
    std::memset(m_IsStarSecond, 0, sizeof(m_IsStarSecond));
    if (weather::GetMeteorShowerState() == weather::SKY_EVENT_ACTIVE) {
        sead::Random random;
        random.init(weather::GetMinuteSeed());
        if (random.getU32(PERCENT) < STAR_MINUTE_PERCENT) {
            s32 count = (random.getU32(PERCENT) < STAR_MINUTE_PERCENT) ? STAR_COUNT_MANY : STAR_COUNT_FEW;
            do {
                const u32 second = random.getU32(SECONDS_PER_MINUTE);
                if (!m_IsStarSecond[second]) {
                    count--;
                    m_IsStarSecond[second] = true;
                }
            } while (count > 0);
        }
    }
    m_Date = *time::GetCurrentDate();
}

// 0x002C9A6C (name is ours)
void BsShootingStarMgr::StartStar()
{
    if (BsCamera::s_pInstance == NULL || !stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return;
    }
    s32 index;
    for (index = 0; index < STAR_NUM; index++) {
        if (!m_NormalEffectsA[index].IsAlive() && !m_NormalEffectsB[index].IsAlive() && !m_BigEffectsA[index].IsAlive() &&
            !m_BigEffectsB[index].IsAlive()) {
            break;
        }
    }
    if (index >= STAR_NUM || index < 0) {
        return;
    }
    m_Timers[index] = s_Param.duration;
    m_IsSoundRequested[index] = true;
    const u16 townId = GetGardenPlus()->data.townData.townData1.tid;
    const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
    sead::Random random;
    random.init(((((date->year << 9) + (date->month << 5) + date->day) << 8) + date->second) +
                ((date->hour << 16) + (date->minute << 8)) + townId);
    const f32 width = s_Param.maxX - s_Param.minX;
    const f32 x = s_Param.minX + (random.getF32() * width) + 0.0f;
    const f32 height = s_Param.maxY - s_Param.minY;
    const f32 y = s_Param.minY + (random.getF32() * height) + 0.0f;
    m_Positions[index].x = x;
    m_Positions[index].y = y;
    m_Positions[index].z = 0.0f - s_Param.depth;
}

// 0x002C9C40 (name is ours)
void BsShootingStarMgr::UpdateStar(s32 index)
{
    if (!m_NormalEffectsA[index].IsAlive() && !m_NormalEffectsB[index].IsAlive() && !m_BigEffectsA[index].IsAlive() &&
        !m_BigEffectsB[index].IsAlive()) {
        return;
    }
    if (BsCamera::s_pInstance == NULL) {
        return;
    }
    ssys::ma::Vec3 position = m_Positions[index];
    const ssys::ma::Vec3& target = BsCamera::s_pInstance->m_pCamera->m_Target;
    position.x += target.x;
    position.y += target.y;
    position.z += target.z;
    ssys::ma::Vec3 curved;
    const s16 tilt = GetWorldCurvePosition(&curved, position).value;
    nn::math::MTX34 matrix(1.0f, 0.0f, 0.0f, curved.x, 0.0f, 1.0f, 0.0f, curved.y, 0.0f, 0.0f, 1.0f, curved.z);
    ssys::ma::RotateX(&matrix, math::Angle16::Make(static_cast<u16>(tilt)));
    const ssys::ma::Vec3 direction(-s_Velocity.x, -s_Velocity.y, -s_Velocity.z);
    if (m_NormalEffectsA[index].IsAlive()) {
        m_NormalEffectsA[index].SetMatrixRT(&matrix);
        m_NormalEffectsA[index].SetDirectional(&direction);
    }
    if (m_NormalEffectsB[index].IsAlive()) {
        m_NormalEffectsB[index].SetMatrixRT(&matrix);
        m_NormalEffectsB[index].SetDirectional(&direction);
    }
    if (m_BigEffectsA[index].IsAlive()) {
        m_BigEffectsA[index].SetMatrixRT(&matrix);
        m_BigEffectsA[index].SetDirectional(&direction);
    }
    if (m_BigEffectsB[index].IsAlive()) {
        m_BigEffectsB[index].SetMatrixRT(&matrix);
        m_BigEffectsB[index].SetDirectional(&direction);
    }
}

// 0x002C9E30 (name is ours)
oml::framework::Result BsShootingStarMgr::Draw()
{
    return Base::Draw();
}

// 0x0071F928 (name is ours)
bool BsShootingStarMgr::IsStarFlying()
{
    for (s32 i = 0; i < STAR_NUM; i++) {
        if (m_Timers[i] > 0 || m_NormalEffectsA[i].IsAlive()) {
            return true;
        }
    }
    return false;
}

// 0x002C9E34 (name is ours)
bool BsShootingStarMgr::StartBigStar()
{
    s32 index;
    for (index = 0; index < STAR_NUM; index++) {
        if (m_Timers[index] > 0 || m_NormalEffectsA[index].IsAlive()) {
            break;
        }
    }
    if (index >= STAR_NUM) {
        return false;
    }
    for (index = 0; index < STAR_NUM; index++) {
        if (m_Timers[index] > 0 && m_NormalEffectsA[index].IsAlive() && !m_BigEffectsA[index].IsAlive()) {
            // (the matrix is set by UpdateStar)
            nn::math::MTX34 matrix;
            if (SeadParticle::StartMatrix(&m_BigEffectsA[index], PARTICLE_CGU_ENV_SHOOTINGSTAR_BIG_A, &matrix,
                                          SeadParticle::GROUP_FIREWORKS)) {
                SeadParticle::StartMatrix(&m_BigEffectsB[index], PARTICLE_CGU_ENV_SHOOTINGSTAR_BIG_B, &matrix,
                                          SeadParticle::GROUP_FIREWORKS);
                m_Sounds[index].StartSound(SE_OBJ_FALLING_STAR_BURN);
            }
            UpdateStar(index);
            return true;
        }
    }
    return false;
}

// 0x002C9F48 (name is ours)
oml::framework::Result BsShootingStarMgr::Initialize()
{
    for (s32 i = 0; i < STAR_NUM; i++) {
        m_Timers[i] = 0;
        ssys::ma::Vec3 zero(0.0f, 0.0f, 0.0f);
        m_Sounds[i].Start(&zero);
        m_Sounds[i].m_Obj.SetIsNoDistanceEntry(true);
        m_IsSoundRequested[i] = false;
    }
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return oml::framework::RESULT_FAIL;
    }
    if (!stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) && !stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent()) &&
        !stage::IsKind(stage::KIND_EXHIBITION, stage::GetCurrent()) && !stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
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
    ChooseStarSeconds();
    return result;
}

// 0x002CA090 (name is ours)
oml::framework::Result BsShootingStarMgr::Calc()
{
    if (weather::GetMeteorShowerState() == weather::SKY_EVENT_ACTIVE) {
        if (m_Date.hour != time::GetCurrentDate()->hour || m_Date.minute != time::GetCurrentDate()->minute) {
            ChooseStarSeconds();
        }
        const s8 second = time::GetCurrentDate()->second;
        if (m_IsStarSecond[second]) {
            m_IsStarSecond[second] = false;
            StartStar();
        }
    }
    for (s32 i = 0; i < STAR_NUM; i++) {
        if (m_Timers[i] > 0) {
            m_Timers[i]--;
            if (m_Timers[i] == s_Param.duration - s_Param.delay) {
                if (BsCamera::s_pInstance != NULL) {
                    ssys::ma::Vec3 position = m_Positions[i];
                    const ssys::ma::Vec3& target = BsCamera::s_pInstance->m_pCamera->m_Target;
                    position.x += target.x;
                    position.y += target.y;
                    position.z += target.z;
                    ssys::ma::Vec3 curved;
                    const s16 tilt = GetWorldCurvePosition(&curved, position).value;
                    nn::math::MTX34 matrix(1.0f, 0.0f, 0.0f, curved.x, 0.0f, 1.0f, 0.0f, curved.y, 0.0f, 0.0f, 1.0f, curved.z);
                    ssys::ma::RotateX(&matrix, math::Angle16::Make(static_cast<u16>(tilt)));
                    if (SeadParticle::StartMatrix(&m_NormalEffectsA[i], PARTICLE_CGU_ENV_SHOOTINGSTAR_NML_A, &matrix,
                                                  SeadParticle::GROUP_FIREWORKS)) {
                        SeadParticle::StartMatrix(&m_NormalEffectsB[i], PARTICLE_CGU_ENV_SHOOTINGSTAR_NML_B, &matrix,
                                                  SeadParticle::GROUP_FIREWORKS);
                    }
                }
            } else if (m_Timers[i] == 0) {
                if (m_NormalEffectsA[i].IsAlive()) {
                    m_NormalEffectsA[i].Fade();
                }
                if (m_NormalEffectsB[i].IsAlive()) {
                    m_NormalEffectsB[i].Fade();
                }
                if (m_BigEffectsA[i].IsAlive()) {
                    m_BigEffectsA[i].Fade();
                }
                if (m_BigEffectsB[i].IsAlive()) {
                    m_BigEffectsB[i].Fade();
                }
            }
        }
        if (m_NormalEffectsA[i].IsAlive() || m_NormalEffectsB[i].IsAlive() || m_BigEffectsA[i].IsAlive() ||
            m_BigEffectsB[i].IsAlive()) {
            m_Positions[i].x += s_Velocity.x;
            m_Positions[i].y += s_Velocity.y;
            m_Positions[i].z += s_Velocity.z;
            UpdateStar(i);
        }
        if (BsCamera::s_pInstance != NULL) {
            ssys::ma::Vec3 position = m_Positions[i];
            const ssys::ma::Vec3& target = BsCamera::s_pInstance->m_pCamera->m_Target;
            position.x += target.x;
            position.y += target.y;
            position.z += target.z;
            m_Sounds[i].SetPosition(&position);
            if (m_IsSoundRequested[i]) {
                m_Sounds[i].StartSound(SE_OBJ_FALLING_STAR);
                m_IsSoundRequested[i] = false;
            }
        }
    }
    return Base::Calc();
}

// 0x002CA400 (name is ours)
oml::framework::Result BsShootingStarMgr::Finalize()
{
    for (s32 i = 0; i < STAR_NUM; i++) {
        m_Sounds[i].Stop();
    }
    if (s_pInstance == NULL) {
        return oml::framework::RESULT_SUCCESS;
    }
    s_pInstance = NULL;
    return Base::Finalize();
}

// 0x002CA458 (name is ours)
BsShootingStarMgr::BsShootingStarMgr()
{
    // (only the members are constructed)
}

// 0x002CA584 slot 0x00
// 0x002CA4F4 (deleting dtor)
BsShootingStarMgr::~BsShootingStarMgr()
{
    // (only the members are destroyed)
}

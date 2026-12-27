#include "Bs/dBsLightSpot.h"
#include "Player/dPlayerApi.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Other/dWorldCurve.h"
#include "field/dFdInfo.h"
#include "netgame/netgame_Api.h"
#include "nw/ut/ut_FloatColor.h"
#include "ssys/ma/ma_Math.h"
#include "time/time_Api.h"

// 0x009506CC
const char* BsLightSpot::s_Name = "スポットライト";

// 0x001C2D54 (name is ours)
oml::framework::Result BsLightSpot::Draw()
{
    BsLightBase::Draw();
    if (!IsEnabled()) {
        return oml::framework::RESULT_SUCCESS;
    }
    m_Light.AddToScene(m_SceneIndex);
    return oml::framework::RESULT_SUCCESS;
}

// 0x001C2D90 (name is ours)
oml::framework::Result BsLightSpot::Initialize()
{
    BsLightBase::Initialize();
    m_Direction = nn::math::VEC3(0.0f, -1.0f, 0.0f);
    ssys::ma::NormalizeIfPossible(&m_Direction);
    m_Position = nn::math::VEC3(0.0f, 0.0f, 0.0f);
    m_Color = sead::Color4f::black;
    m_Light.Initialize(NULL);
    m_Light.SetPosition(m_Position);
    m_Light.SetDiffuse(reinterpret_cast<const nw::ut::FloatColor&>(m_Color));
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001C2E1C (name is ours)
oml::framework::Result BsLightSpot::Calc()
{
    BsLightBase::Calc();
    // a turn a day
    const nn::fnd::DateTimeParameters* now = time::GetCurrentDate();
    s32 seconds = (now->hour * 60 + now->minute) * 60 + now->second;
    s16 angle = static_cast<s16>(static_cast<s32>(static_cast<f32>(seconds) * (1.0f / 86400.0f) * 65536.0f));
    m_Position.x = 0.0f;
    m_Position.y = FdInfo::UNIT_WORLD_SIZE_XF;
    m_Position.z = FdInfo::UNIT_WORLD_SIZE_XF;
    ssys::ma::RotateY(&m_Position, math::Angle16::Make(static_cast<u16>(angle)));
    const nn::math::VEC3* player = PlayerGetMapPosition(netgame::PLAYER_NO_MY_NO, true);
    if (player != NULL) {
        m_Position.x += player->x;
        m_Position.y += player->y;
        m_Position.z += player->z;
    }
    GetWorldCurvePositionFromCamera(&m_Position, m_Position);
    m_Direction = nn::math::VEC3(0.0f, -1.0f, 0.0f);
    ssys::ma::NormalizeIfPossible(&m_Direction);
    m_Color = sead::Color4f::red;
    m_Light.SetPosition(m_Position);
    m_Light.SetDiffuse(reinterpret_cast<const nw::ut::FloatColor&>(m_Color));
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001C2F5C (name is ours)
const char* BsLightSpot::GetName()
{
    return s_Name;
}

// 0x001C2F6C (name is ours)
oml::framework::Result BsLightSpot::Finalize()
{
    m_Light.Finalize();
    BsLightBase::Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001C2F8C (name is ours)
void BsLightSpot::SetEnabled(bool isEnabled)
{
    m_Light.GetResLight().ptr()->isLightEnabled = isEnabled;
}

// 0x0070E3C4 (name is ours)
bool BsLightSpot::IsEnabled()
{
    return m_Light.GetResLight().ptr()->isLightEnabled;
}

// 0x001C2FCC
// 0x001C2FA8 (deleting dtor)
BsLightSpot::~BsLightSpot()
{
    // (only the members are destroyed)
}

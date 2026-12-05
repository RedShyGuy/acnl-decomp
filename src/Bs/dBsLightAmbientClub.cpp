#include "Bs/dBsLightAmbientClub.h"
#include "Bs/dBsLightMgr.h"
#include "nw/ut/ut_FloatColor.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"
#include "stage/stage_Api.h"

// 0x00950560
const char* BsLightAmbientClub::s_Name = "アンビエントライト（Club444用）";
// 0x00950564
BsLightAmbientClub* BsLightAmbientClub::s_pInstance;

namespace {

// a preset from its light file (path is the buffer of all files)
DECOMP_ALWAYS_INLINE void LoadPreset(BsLightAmbientParam* param, sead::BufferedSafeStringBase<char>* path, const char* name)
{
    sead::StringFormatter formatter(path);
    formatter.append(name).flush();
    LoadLightParam(param, *path);
}

} // namespace

// 0x002D6C20 (name is ours)
BsLightAmbientClub* BsLightAmbientClub::GetInstance()
{
    return s_pInstance;
}

// 0x002D6C30 (name is ours)
void BsLightAmbientClub::SetMode(s32 mode, s32 frames)
{
    if (frames <= 0) {
        m_FadeSpeed = 1.0f;
    } else {
        m_FadeSpeed = 1.0f / static_cast<f32>(frames);
    }
    m_FadeRate = 0.0f;
    m_From = m_To;
    switch (mode) {
    case MODE_UNKNOWN_0:
    case MODE_UNKNOWN_2:
        m_To = m_Presets[0];
        break;
    case MODE_UNKNOWN_1:
    case MODE_UNKNOWN_3:
        m_To = m_Presets[1];
        break;
    case MODE_UNKNOWN_4:
        m_To = m_Presets[2];
        break;
    case MODE_UNKNOWN_5:
        m_To = m_Presets[3];
        break;
    case MODE_UNKNOWN_6:
        m_To = m_Presets[4];
        break;
    }
}

// 0x002D6CFC (name is ours)
void BsLightAmbientClub::ApplyParam()
{
    // empty (in the original too)
}

// 0x002D6D00 (name is ours)
oml::framework::Result BsLightAmbientClub::Draw()
{
    BsLightBase::Draw();
    if (IsEnabled() && BsLightMgr::GetInstance()->RegisterAmbientLight(&m_Light)) {
        m_Light.AddToScene(m_SceneIndex);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002D6D54 (name is ours)
oml::framework::Result BsLightAmbientClub::Initialize()
{
    s_pInstance = this;
    sead::FixedSafeString<256> path;
    if (stage::GetCurrent() != stage::NAME_CLUB444_DJKK) {
        LoadPreset(&m_Presets[0], &path, "Light/CLUB444_off.bltpa");
        LoadPreset(&m_Presets[1], &path, "Light/CLUB444_on.bltpa");
    } else {
        LoadPreset(&m_Presets[0], &path, "Light/CLUB444_DJKK_muramero.bltpa");
        LoadPreset(&m_Presets[1], &path, "Light/CLUB444_DJKK_song.bltpa");
        LoadPreset(&m_Presets[2], &path, "Light/CLUB444_DJKK_intro.bltpa");
        LoadPreset(&m_Presets[3], &path, "Light/CLUB444_DJKK_outro.bltpa");
        LoadPreset(&m_Presets[4], &path, "Light/CLUB444_DJKK_haniwa.bltpa");
    }
    m_To = m_Presets[0];
    m_From = m_Presets[0];
    m_FadeRate = 0.0f;
    m_FadeSpeed = 0.0f;
    SetMode(MODE_UNKNOWN_0, 0);
    BsLightBase::Initialize();
    m_Light.Initialize(NULL);
    nw::ut::FloatColor color(m_Current.color.r, m_Current.color.g, m_Current.color.b, m_Current.color.a);
    m_Light.SetColor(color);
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002D7064 (name is ours)
oml::framework::Result BsLightAmbientClub::Calc()
{
    f32 previous = m_FadeRate;
    f32 rate = previous + m_FadeSpeed;
    m_FadeRate = rate;
    if (rate > 1.0f) {
        rate = 1.0f;
    }
    m_FadeRate = rate;
    if (rate != previous) {
        LerpLightParam(&m_Current, &m_From, &m_To, rate);
        nw::ut::FloatColor color(m_Current.color.r, m_Current.color.g, m_Current.color.b, m_Current.color.a);
        m_Light.SetColor(color);
    }
    BsLightBase::Calc();
    ApplyParam();
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002D70F4 (name is ours)
const char* BsLightAmbientClub::GetName()
{
    return s_Name;
}

// 0x002D7104 (name is ours)
oml::framework::Result BsLightAmbientClub::Finalize()
{
    s_pInstance = NULL;
    m_Light.Finalize();
    BsLightBase::Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002D7134 (name is ours)
void BsLightAmbientClub::SetEnabled(bool isEnabled)
{
    m_Light.m_ResLight.ptr()->isLightEnabled = isEnabled;
}

// 0x007210B4 (name is ours)
bool BsLightAmbientClub::IsEnabled()
{
    return m_Light.m_ResLight.ptr()->isLightEnabled;
}

// 0x002D7174
// 0x002D7150 (deleting dtor)
BsLightAmbientClub::~BsLightAmbientClub()
{
    // (only the members are destroyed)
}

// 0x007F0F84
template oml::framework::Process* oml::framework::Process::Create<BsLightAmbientClub>();

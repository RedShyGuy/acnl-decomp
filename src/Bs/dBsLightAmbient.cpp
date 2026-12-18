#include "Bs/dBsLightAmbient.h"
#include "Bs/dBsLightExtern.h"
#include "Bs/dBsLightMgr.h"

// 0x00950558
const char* BsLightAmbient::s_Name = "アンビエント";

// 0x00256698 (name is ours)
void BsLightAmbient::ApplyParam()
{
    // empty (in the original too)
}

// 0x0025669C (name is ours)
oml::framework::Result BsLightAmbient::Draw()
{
    BsLightBase::Draw();
    if (IsEnabled() && BsLightMgr::GetInstance()->RegisterAmbientLight(&m_Light)) {
        m_Light.AddToScene(m_SceneIndex);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002566F0 (name is ours)
oml::framework::Result BsLightAmbient::Initialize()
{
    BsLightBase::Initialize();
    m_Color = env::GetColor(env::COLOR_AMBIENT);
    m_Light.Initialize(NULL);
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00256750 (name is ours)
oml::framework::Result BsLightAmbient::Calc()
{
    BsLightBase::Calc();
    m_Color = env::GetColor(env::COLOR_AMBIENT);
    m_Light.SetColor(reinterpret_cast<const nw::ut::FloatColor&>(m_Color));
    ApplyParam();
    m_Light.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002567C0 (name is ours)
const char* BsLightAmbient::GetName()
{
    return s_Name;
}

// 0x002567D0 (name is ours)
oml::framework::Result BsLightAmbient::Finalize()
{
    m_Light.Finalize();
    BsLightBase::Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002567F0 (name is ours)
void BsLightAmbient::SetEnabled(bool isEnabled)
{
    m_Light.m_ResLight.ptr()->isLightEnabled = isEnabled;
}

// 0x00719244 (name is ours)
bool BsLightAmbient::IsEnabled()
{
    return m_Light.m_ResLight.ptr()->isLightEnabled;
}

// 0x00256830
// 0x0025680C (deleting dtor)
BsLightAmbient::~BsLightAmbient()
{
    // (only the members are destroyed)
}

// 0x007EE98C
template oml::framework::Process* oml::framework::Process::Create<BsLightAmbient>();

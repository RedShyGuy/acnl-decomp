#include "Audio/bgm/dBgmTrackMixer.h"
#include "Camera/dCameraShutter.h"
#include "Other/dBase.h"
#include "photo/dBsInvoke.h"
#include "photo/dMgr.h"

namespace photo {
// 0x00954F0C
extern u8 s_Unknown954F0C[];

// 0x005B47C4
photo::BsInvoke::BsInvoke()
{
}

// 0x005B4894 slot 0x00 | slot vf_0x00 of oml::framework::Process
photo::BsInvoke::~BsInvoke()
{
}

// 0x005B46BC slot 0x0C | slot vf_0x0C of oml::framework::Process
oml::framework::Result photo::BsInvoke::Initialize()
{
    Mgr* mgr = *reinterpret_cast<Mgr**>(s_Unknown954F0C + 4);
    mgr->m_Unknown150 = 0;
    m_Shutter.Initialize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x005B477C slot 0x18 | slot vf_0x18 of oml::framework::Process
oml::framework::Result photo::BsInvoke::Finalize()
{
    Mgr* mgr = *reinterpret_cast<Mgr**>(s_Unknown954F0C + 4);
    mgr->m_Unknown150 = 0;
    m_Shutter.UnbindAllAnimation();
    m_Timer = 0;
    audio::bgm::GetTrackMixer()->RemoveMix(10);
    return oml::framework::RESULT_SUCCESS;
}

// 0x005B46EC slot 0x24 | slot vf_0x24 of oml::framework::Process
oml::framework::Result photo::BsInvoke::Calc()
{
    if (m_Timer > 0 && --m_Timer == 0) {
        audio::bgm::GetTrackMixer()->RemoveMix(10);
    }
    Func5B3DE4();
    Func5B42C8();
    if (m_Callback) {
        (this->*m_Callback)();
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x005B46A8 slot 0x30 | slot vf_0x30 of oml::framework::Process
oml::framework::Result photo::BsInvoke::Draw()
{
    m_Shutter.Register();
    return oml::framework::RESULT_SUCCESS;
}

} // namespace photo

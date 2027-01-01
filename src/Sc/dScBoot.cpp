#include "Bs/dBsScene.h"
#include "Other/dBlackWait.h"
#include "Other/dUlcdFramework.h"
#include "Sc/dScBoot.h"

// (inline in its factory Process::Create<ScBoot> 0x007F2F7C; the class is not written yet)
ScBoot::ScBoot()
{
}

// The Thumb part of ScBoot.
#pragma thumb

// 0x0011448F slot 0x00
// 0x00114483 slot 0x04 (deleting dtor)
ScBoot::~ScBoot()
{
    // (only the bases are destroyed)
}

// 0x00114435 slot 0x0C | slot vf_0x0C of oml::framework::Process
oml::framework::Result ScBoot::Initialize()
{
    UlcdFramework* framework = UlcdFramework::GetInstance();
    if (framework != NULL) {
        framework->m_IsRendering3D = true;
    }
    if (BlackWait::s_pInstance != NULL) {
        BlackWait::s_pInstance->m_Unknown0xA10 = 1;
    }
    if (BootSequence::GetInstance()->Initialize()) {
        return oml::framework::RESULT_SUCCESS;
    }
    return oml::framework::RESULT_RETRY;
}

// 0x0011447F slot 0x18
oml::framework::Result ScBoot::Finalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00114411 slot 0x20 | slot vf_0x20 of oml::framework::Process
bool ScBoot::CanCalc() const
{
    bool canCalc = BsScene::CanCalc();
    if (!canCalc) {
        BootSequence::GetInstance()->Wait();
    }
    return canCalc;
}

// 0x00114471 slot 0x24 | slot vf_0x24 of oml::framework::Process
oml::framework::Result ScBoot::Calc()
{
    BootSequence::GetInstance()->Calc();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00114427 slot 0x30 | slot vf_0x30 of oml::framework::Process
oml::framework::Result ScBoot::Draw()
{
    BootSequence::GetInstance()->Draw();
    return oml::framework::RESULT_SUCCESS;
}

// The empty functions of BootSequence (no address: armlink removed their bodies). Out of line even so: ARMCC drops
// the call of an empty function whose body it has seen, and the original calls them (nops).
__declspec(noinline) void BootSequence::Draw()
{
}

__declspec(noinline) void BootSequence::Wait()
{
}

#pragma arm

// 0x00758BD8 slot 0x40
oml::framework::Result ScBoot::vf_0x40()
{
    return oml::framework::RESULT_INVALID;
}

#include "Bs/dBsMenuPassportForPhoto.h"

#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsMenuMgr.h"
#include "fgobj/fgobj_Extern.h"
#include "Other/dComDialogA.h"
#include "Other/dPassportProfile.h"
#include "script/dSys2DUiLabel.h"
#include "Sound/dSoundLabel.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvPlayer.h"

namespace {
// the frame of the passport position for the photo
const f32 PASSPORT_POSITION = 1.0f;
} // namespace

// 0x00853A18
const BsMenuPassportForPhoto::Info BsMenuPassportForPhoto::s_StateInfos[4] = {
    {"In", &BsMenuPassportForPhoto::Trans_In, &BsMenuPassportForPhoto::State_In},
    {"Neutral", &BsMenuPassportForPhoto::Trans_Neutral, &BsMenuPassportForPhoto::State_Neutral},
    {"Out", &BsMenuPassportForPhoto::Trans_Out, &BsMenuPassportForPhoto::State_Out},
    {"Idle", &BsMenuPassportForPhoto::Trans_Idle, &BsMenuPassportForPhoto::State_Idle},
};

// 0x007F2454
template oml::framework::Process* oml::framework::Process::Create<BsMenuPassportForPhoto>();

// 0x0032EC8C Idle
void BsMenuPassportForPhoto::State_Idle()
{
    // empty (in the original too)
}

// 0x0032EC90 Idle
void BsMenuPassportForPhoto::Trans_Idle()
{
    // empty (in the original too)
}

// 0x0032EC94 Neutral
void BsMenuPassportForPhoto::State_Neutral()
{
    // the dialog has closed
    if (BsCommonDialog::GetInstance() == NULL) {
        ChangeInline(&BsMenuPassportForPhoto::State_Out);
    }
}

// 0x0032EDC0 Neutral
void BsMenuPassportForPhoto::Trans_Neutral()
{
    m_Passport.m_IsSideLocked = true;
}

// 0x0032EDD0 In
void BsMenuPassportForPhoto::State_In()
{
    if (m_Passport.IsInDone() && BsCommonDialog::GetInstance() != NULL) {
        ChangeInline(&BsMenuPassportForPhoto::State_Neutral);
    }
}

// 0x0032EF6C In
void BsMenuPassportForPhoto::Trans_In()
{
    // (Passport::StartIn, which ARMCC embedded)
    m_Passport.ChangeInline(&Passport::State_In);
    g_CommonDialogArg.kind = ComDialogA::KIND_TWO_BUTTONS;
    g_CommonDialogArg.pFile = "SYS_2D_UI";
    g_CommonDialogArg.labels[3] = SYS_2D_UI_PHOTO_OK;
    g_CommonDialogArg.labels[0] = SYS_2D_UI_PHOTO_CONFIRM;
    g_CommonDialogArg.labels[1] = SYS_2D_UI_PHOTO_RETAKE;
    g_CommonDialogArg.isCentered = true;
    g_CommonDialogArg.isLast = true;
    g_CommonDialogArg.isIconShown = false;
    g_CommonDialogArg.okSe = SE_SYS_DECIDE_L;
    BsMenuMgr::s_Unknown950D2B = 0;
    BsMenuMgr::Func6D406C(true);
}

// 0x0032F0E8 Out
void BsMenuPassportForPhoto::State_Out()
{
    if (!m_Passport.IsOutDone()) {
        return;
    }
    BsMenuMgr::s_Unknown950D2B = 1;
    ChangeInline(&BsMenuPassportForPhoto::State_Idle);
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        Func24BA04(&player->initiative, SvInitiative::TPCRefresh, 1);
    }
    StopSelf();
}

// 0x0032F2B4 Out
void BsMenuPassportForPhoto::Trans_Out()
{
    // (Passport::StartOut, which ARMCC embedded)
    m_Passport.ChangeInline(&Passport::State_Out);
}

// 0x0032F3CC slot 0x30
oml::framework::Result BsMenuPassportForPhoto::Draw()
{
    m_Passport.DrawProfile();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0032F3E0 slot 0x0C
oml::framework::Result BsMenuPassportForPhoto::Initialize()
{
    if (!m_Passport.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    static_cast<SoPaCaWindowBase&>(m_Passport).Setup();
    SetPassportProfile(m_Passport, SvGetCurrentPlayer(), PASSPORT_POSITION);
    m_Passport.SetPhotoMode();
    Start("BsMenuPassportForPhoto", s_StateInfos, 4);
    return oml::framework::RESULT_SUCCESS;
}

// 0x0032F5A0 slot 0x24
oml::framework::Result BsMenuPassportForPhoto::Calc()
{
    Call();
    static_cast<SoPaCaWindowBase&>(m_Passport).Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0032F640 slot 0x18
oml::framework::Result BsMenuPassportForPhoto::Finalize()
{
    static_cast<SoPaCaWindowBase&>(m_Passport).Finalize();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0032F658 (name after the RTTI)
BsMenuPassportForPhoto::BsMenuPassportForPhoto()
{
    // (only the members and the bases are constructed)
}

// 0x0032F6DC slot 0x00
// 0x0032F6B0 (deleting dtor)
// 0x00777CEC (thunk)
// 0x00777CC0 (deleting thunk)
BsMenuPassportForPhoto::~BsMenuPassportForPhoto()
{
    // (only the members are destroyed)
}

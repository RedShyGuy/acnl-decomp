#include "Bs/dBsMenuLetter.h"

#include "Audio/bgm/dBgmTrackMixer.h"
#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuLetterMgr.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "font/dMgr.h"
#include "nn/gx/gx_Api.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "nw/lyt/lyt_Material.h"
#include "nw/lyt/lyt_Picture.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dPaneVisible.h"
#include "script/dSys2DUiLabel.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sound/sound_Extern.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvMail.h"

#include <string.h>

namespace {
// the input that chooses the button (BsMenuMgr::Input)
const u32 BUTTON_INPUT = BsMenuMgr::INPUT_B;
// the layer of both layouts
const u8 LAYOUT_LAYER = 150;
// the command caches of the layouts
const u32 BASE_CMD_CACHE_SIZE = 0x7000;
const u32 PLAYER_CMD_CACHE_SIZE = 0x2000;
// the cursor timer of the melody button
const s32 PLAYER_CURSOR_TIMER = 7;
// the paper: a texture of 256 x 256 (RGBA4 or RGB8 after the format of the item texture)
const s32 PAPER_SIZE = 256;
const u32 PAPER_IMAGE_SIZE = 0x20000;

// (inline) the image of the texture
inline nw::gfx::res::ResImageData* GetImage(nw::gfx::res::ResImageTexture& texture)
{
    return texture.ptr()->image.To<nw::gfx::res::ResImageData>();
}

// (inline) the picture shows the texture of the letter paper
inline void SetPaperTexture(nw::lyt::Picture* picture, nw::gfx::res::ResImageTexture& texture, u32 format)
{
    nw::lyt::Material* material = picture->GetMaterial(0);
    nw::lyt::TexMap texMap = *material->GetTexMapAry();
    texMap.m_Size = nw::lyt::TexSize(texture.ptr()->width, texture.ptr()->height);
    texMap.Update();
    texMap.m_RealSize = nw::lyt::TexSize(texture.ptr()->width, texture.ptr()->height);
    texMap.Update();
    texMap.m_Bits.format = format;
    texMap.Update();
    const nw::gfx::res::ResImageData* image = GetImage(texture);
    const void* address = image->pLocationAddress != NULL ? image->pLocationAddress : image->data.ToPtr();
    texMap.m_PhysicalAddress = nngxGetPhysicalAddr(reinterpret_cast<uptr>(address));
    *material->GetTexMapAry() = texMap;
    material->SetCacheDirty();
}
} // namespace

// 0x00950BB0
const char* BsMenuLetter::s_TextBoxNames[TEXT_BOX_NUM] = {
    "T_Hedder_00", "T_Hnbn_00", "T_Hnbn_01", "T_Hnbn_02", "T_Hnbn_03", "T_Hnbn_04", "T_Hnbn_05", "T_Footer_00",
};

// 0x0084BAF0
const BsMenuLetter::Info BsMenuLetter::s_StateInfos[9] = {
    {"window in", &BsMenuLetter::Trans_WindowIn, &BsMenuLetter::State_WindowIn},
    {"button in", &BsMenuLetter::Trans_ButtonIn, &BsMenuLetter::State_ButtonIn},
    {"window out", &BsMenuLetter::Trans_WindowOut, &BsMenuLetter::State_WindowOut},
    {"button out", &BsMenuLetter::Trans_ButtonOut, &BsMenuLetter::State_ButtonOut},
    {"処理待ち", &BsMenuLetter::Trans_Main, &BsMenuLetter::State_Main},
    {"待機", &BsMenuLetter::Trans_Wait, &BsMenuLetter::State_Wait},
    {"メロディ準備", &BsMenuLetter::Trans_MelodyPrepare, &BsMenuLetter::State_MelodyPrepare},
    {"メロディ", &BsMenuLetter::Trans_Melody, &BsMenuLetter::State_Melody},
    {"メロディ再生ボタンout", &BsMenuLetter::Trans_PlayerOut, &BsMenuLetter::State_PlayerOut},
};

// 0x007ED830
template oml::framework::Process* oml::framework::Process::Create<BsMenuLetter>();

// 0x001FB344 slot 0x44
void BsMenuLetter::OnClose()
{
    Change(&BsMenuLetter::State_ButtonOut);
}

// 0x001FB360 待機
void BsMenuLetter::State_Wait()
{
    if (m_PaperKind != item::KIND_MELODY_PAPER || m_IsPlayerBusy) {
        return;
    }
    ButtonActionControl* control = &m_PlayerControl;
    if (control->IsSelectOkDone() || control->IsSelectOkOngoing()) {
        if (m_PlayerControl.IsSelectingOk()) {
            m_IsMelodyRequested = true;
        }
    }
    if (m_PlayerControl.IsSelectOkDone()) {
        Change(&BsMenuLetter::State_Melody);
    }
}

// 0x001FB414 待機
void BsMenuLetter::Trans_Wait()
{
    // empty (in the original too)
}

// 0x001FB418 メロディ
void BsMenuLetter::State_Melody()
{
    const s32 note = SoundMgr::SGetMelodyNoteIndex();
    if (m_IsMelodyStarted && !SoundMgr::SIsMelodyBusy()) {
        // the melody has ended
        m_IsPlayerBusy = false;
        m_PlayerControl.m_Flags &= ~ButtonActionControl::DISABLED;
        audio::bgm::GetTrackMixer()->RemoveMix(audio::bgm::TrackMixer::MIX_MELODY);
        m_IsMelodyRequested = false;
        Change(&BsMenuLetter::State_Main);
    }
    if (!m_IsMelodyStarted && note != -1) {
        m_IsMelodyStarted = true;
    }
}

// 0x001FB4B0 メロディ
void BsMenuLetter::Trans_Melody()
{
    m_PlayerLayout.BindAnimation(&m_PlayerNgAnim, m_PlayerLayout.FindGroup("G_btn_00"), false);
    m_PlayerNgAnim.SetFrame(0.0f);
    m_PlayerLayout.Animate();
    m_PlayerLayout.UnbindAnimation(&m_PlayerNgAnim, m_PlayerLayout.FindGroup("G_btn_00"), false);
    m_IsPlayerBusy = true;
    m_PlayerControl.m_Flags |= ButtonActionControl::DISABLED;
    SoundMgr::SPlayMelody(SE_MELODY_LETTER, m_Melody.notes);
    audio::bgm::GetTrackMixer()->AddMix(audio::bgm::TrackMixer::MIX_MELODY);
    m_IsMelodyStarted = false;
}

// 0x001FB57C button in
void BsMenuLetter::State_ButtonIn()
{
    ControlButtonBase* buttons = &m_Buttons.m_Control;
    if (buttons->IsBusy()) {
        return;
    }
    if (m_PaperKind != item::KIND_MELODY_PAPER) {
        Change(&BsMenuLetter::State_Main);
        return;
    }
    buttons->SetDisabled(true);
    Change(&BsMenuLetter::State_MelodyPrepare);
}

// 0x001FB5EC window in
void BsMenuLetter::State_WindowIn()
{
    bool isPlayerDone = true;
    if (m_PaperKind == item::KIND_MELODY_PAPER) {
        isPlayerDone = m_PlayerInAnim.IsDone();
    }
    if (m_BaseInAnim.IsDone() & isPlayerDone) {
        BsMenuTab::s_Flags |= BsMenuTab::MENU_IN_DONE | BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        m_Layout.UnbindAnimation(&m_BaseInAnim, m_Layout.FindGroup("G_ltr_base"), false);
        m_Layout.Animate();
        if (m_PaperKind == item::KIND_MELODY_PAPER) {
            m_PlayerLayout.UnbindAnimation(&m_PlayerInAnim, m_PlayerLayout.FindGroup("G_inout"), false);
            m_PlayerLayout.Animate();
        }
        Change(&BsMenuLetter::State_ButtonIn);
        return;
    }
    m_BaseInAnim.IncreaseFrame();
    m_Layout.Animate();
    if (m_PaperKind == item::KIND_MELODY_PAPER) {
        m_PlayerInAnim.IncreaseFrame();
        m_PlayerLayout.Animate();
    }
}

// 0x001FB71C window in
void BsMenuLetter::Trans_WindowIn()
{
    m_Layout.BindAnimation(&m_BaseInAnim, m_Layout.FindGroup("G_ltr_base"), false);
    m_BaseInAnim.SetFrame(0.0f);
    m_Layout.Animate();
    if (m_PaperKind == item::KIND_MELODY_PAPER) {
        m_PlayerLayout.BindAnimation(&m_PlayerInAnim, m_PlayerLayout.FindGroup("G_inout"), false);
        m_PlayerInAnim.SetFrame(0.0f);
        m_PlayerLayout.Animate();
        m_IsPlayerBusy = true;
        m_PlayerControl.m_Flags |= ButtonActionControl::DISABLED;
    }
    SoundMgr::PlaySound(SE_SYS_LETTER_OPEN, 0.0f);
}

// 0x001FB80C button out
void BsMenuLetter::State_ButtonOut()
{
    if (!m_Buttons.m_Control.IsBusy()) {
        Change(&BsMenuLetter::State_WindowOut);
    }
}

// 0x001FB840 window out
void BsMenuLetter::State_WindowOut()
{
    bool isPlayerDone = true;
    if (m_PaperKind == item::KIND_MELODY_PAPER) {
        isPlayerDone = m_PlayerOutAnim.IsDone();
    }
    if (m_BaseOutAnim.IsDone() & isPlayerDone) {
        m_Layout.UnbindAnimation(&m_BaseOutAnim, m_Layout.FindGroup("G_ltr_base"), false);
        m_Layout.Animate();
        if (m_PaperKind == item::KIND_MELODY_PAPER) {
            m_PlayerLayout.UnbindAnimation(&m_PlayerOutAnim, m_PlayerLayout.FindGroup("G_inout"), false);
            m_PlayerLayout.Animate();
        }
        BsMenuMgr::s_pInstance->m_pMail = NULL;
        BsMenuTab::s_Flags &= ~(BsMenuTab::MENU_IN_DONE | BsMenuTab::DO_NOT_UPDATE_BUTTONS);
        if (BsMenuLetterMgr::s_pInstance != NULL) {
            BsMenuLetterMgr::s_pInstance->m_IsLetterClosed = true;
        }
        StopSelf();
        Change(&BsMenuLetter::State_Wait);
        return;
    }
    m_BaseOutAnim.IncreaseFrame();
    m_Layout.Animate();
    if (m_PaperKind == item::KIND_MELODY_PAPER) {
        m_PlayerOutAnim.IncreaseFrame();
        m_PlayerLayout.Animate();
    }
}

// 0x001FB9A4 window out
void BsMenuLetter::Trans_WindowOut()
{
    if (m_PaperKind == item::KIND_MELODY_PAPER) {
        m_PlayerLayout.BindAnimation(&m_PlayerOutAnim, m_PlayerLayout.FindGroup("G_inout"), false);
        m_PlayerOutAnim.SetFrame(0.0f);
        m_PlayerLayout.Animate();
        m_IsPlayerBusy = true;
        m_PlayerControl.m_Flags |= ButtonActionControl::DISABLED;
    }
    m_Layout.BindAnimation(&m_BaseOutAnim, m_Layout.FindGroup("G_ltr_base"), false);
    m_BaseOutAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x001FBA84 処理待ち
void BsMenuLetter::State_Main()
{
    ControlButtonBase* buttons = &m_Buttons.m_Control;
    if (buttons->IsSelectOkDone()) {
        // (no result for the letter stock and the letters to send)
        if (BsMenuMgr::GetOpenMenuKind() != BsMenuMgr::MENU_LETTER_STOCK &&
            BsMenuMgr::GetOpenMenuKind() != BsMenuMgr::MENU_SEND_MAIL_LAND) {
            BsMenuMgr::s_Result = buttons->GetDecidedIndex();
        }
        Change(&BsMenuLetter::State_ButtonOut);
        return;
    }
    if (m_PaperKind != item::KIND_MELODY_PAPER) {
        return;
    }
    ButtonActionControl* control = &m_PlayerControl;
    if (control->IsSelectOkDone() || control->IsSelectOkOngoing()) {
        if (m_PlayerControl.IsSelectingOk()) {
            buttons->SetDisabled(true);
        }
    }
    if (m_PlayerControl.IsSelectOkDone()) {
        Change(&BsMenuLetter::State_Melody);
    }
}

// 0x001FBB70 処理待ち
void BsMenuLetter::Trans_Main()
{
    ControlButtonBase* buttons = &m_Buttons.m_Control;
    if (m_PaperKind != item::KIND_MELODY_PAPER) {
        buttons->m_Flags &= ~ButtonActionControl::DISABLED;
        return;
    }
    m_PlayerControl.Reset();
    m_PlayerControl.UnselectActive();
    m_IsPlayerBusy = false;
    m_PlayerControl.m_Flags &= ~ButtonActionControl::DISABLED;
    // the melody button can be chosen again
    m_PlayerLayout.BindAnimation(&m_PlayerNgAnim, m_PlayerLayout.FindGroup("G_btn_00"), false);
    m_PlayerNgAnim.SetFrame(1.0f);
    m_PlayerLayout.Animate();
    m_PlayerLayout.UnbindAnimation(&m_PlayerNgAnim, m_PlayerLayout.FindGroup("G_btn_00"), false);
    buttons->SetDisabled(false);
}

// 0x001FBC5C メロディ再生ボタンout
void BsMenuLetter::State_PlayerOut()
{
    if (!m_PlayerOutAnim.IsDone()) {
        m_PlayerOutAnim.IncreaseFrame();
        m_PlayerLayout.Animate();
        return;
    }
    m_PlayerLayout.UnbindAnimation(&m_PlayerOutAnim, m_PlayerLayout.FindGroup("G_inout"), false);
    m_PlayerLayout.Animate();
    Change(&BsMenuLetter::State_Wait);
}

// 0x001FBCDC メロディ準備
void BsMenuLetter::State_MelodyPrepare()
{
    if (!SoundMgr::SIsMelodyBusy()) {
        Change(&BsMenuLetter::State_Melody);
    }
}

// 0x001FBD08 メロディ再生ボタンout
void BsMenuLetter::Trans_PlayerOut()
{
    m_PlayerLayout.BindAnimation(&m_PlayerOutAnim, m_PlayerLayout.FindGroup("G_inout"), false);
    m_PlayerOutAnim.SetFrame(0.0f);
    m_PlayerLayout.Animate();
    m_IsPlayerBusy = true;
    m_PlayerControl.m_Flags |= ButtonActionControl::DISABLED;
}

// 0x001FBD7C メロディ準備
void BsMenuLetter::Trans_MelodyPrepare()
{
    // empty (in the original too)
}

// 0x001FBD80 slot 0x30
oml::framework::Result BsMenuLetter::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    m_Buttons.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FBDAC slot 0x0C
oml::framework::Result BsMenuLetter::Initialize()
{
    if (!m_Reader.ReadArc("Layout/Letter/ltr.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    if (!m_Buttons.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    m_Layout.m_pArcReader = &m_Reader;
    m_PlayerLayout.m_pArcReader = &m_Reader;
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                    fonts->GetFont(font::GARDEN_MSG_16));
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_RUBY)->getCString(),
                                                    fonts->GetFont(font::GARDEN_RUBY));
    m_Layout.Build("ltr_base.bclyt", NULL, BASE_CMD_CACHE_SIZE);
    m_PlayerLayout.Build("mld_ply.bclyt", NULL, PLAYER_CMD_CACHE_SIZE);
    m_BaseInAnim.Initialize("ltr_base_in.bclan", &m_Reader);
    m_BaseOutAnim.Initialize("ltr_base_out.bclan", &m_Reader);
    m_ColorAnim.Initialize("ltr_base_color.bclan", &m_Reader);
    m_PlayerInAnim.Initialize("mld_ply_in.bclan", &m_Reader);
    m_PlayerOutAnim.Initialize("mld_ply_out.bclan", &m_Reader);
    m_PlayerNgAnim.Initialize("mld_ply_ng.bclan", &m_Reader);
    m_Layout.m_Layer = LAYOUT_LAYER;
    m_PlayerLayout.m_Layer = LAYOUT_LAYER;
    m_Layout.Animate();
    // the button of a letter with a melody sits on the left
    s32 position = 1;
    if (BsMenuMgr::s_pInstance->m_pMail->Func75910C()) {
        position = 0;
    }
    m_Buttons.Setup(position);
    Control1Button* buttons = &m_Buttons.m_Control;
    buttons->SetText(SYS_2D_UI_BUTTON_CLOSE, "SYS_2D_UI");
    buttons->SetDecide(true);
    buttons->m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_NODE_SHORTCUT;
    buttons->SetInput(BUTTON_INPUT);
    buttons->SetButtonOkSound(SE_SYS_CANCEL, 0);
    BsMenuMgr::Get()->m_pBsHandCursor->Disable();
    // the melody button
    ButtonActionControl::Description description = {
        &m_Reader,
        &m_PlayerLayout,
        NULL,
        "mld_ply_touch.bclan",
        "mld_ply_select.bclan",
        "mld_ply_touch_ok.bclan",
        "mld_ply_select_ok.bclan",
        PLAYER_CURSOR_TIMER,
        NULL,
    };
    m_PlayerControl.Initialize(description, NULL);
    ButtonActionNode::Info info;
    info.pane = m_PlayerLayout.FindPane("B_btn_00");
    info.group = m_PlayerLayout.FindGroup("G_btn_00");
    info.pos.x = 0.0f;
    info.pos.y = 0.0f;
    info.input = 0;
    info.index = 0;
    info.cursorCallback = NULL;
    m_PlayerButton.Initialize(info);
    m_PlayerButton.m_Se = SE_SYS_MELODY_BTN_ACTIVE;
    m_PlayerButton.m_SoundEnabled = true;
    m_PlayerButton.m_SoundMode = false;
    m_PlayerButton.m_SeOk = SE_SYS_MELODY_BTN_SELECTED;
    m_PlayerButton.m_OkSoundEnabled = true;
    m_PlayerControl.AddNode(&m_PlayerButton, true);
    m_PlayerControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH;
    SvMail* mail = BsMenuMgr::s_pInstance->m_pMail;
    if (mail->Func75910C()) {
        m_PaperKind = item::KIND_MELODY_PAPER;
        UnpackMelody(reinterpret_cast<const u8*>(&mail->melody), &m_Melody);
        SoundMgr::SUpdateTownMelody();
        m_PlayerButton.m_IsActive = true;
        m_IsPlayerBusy = true;
        m_Layout.FindPane("N_btn_pos_00")->AppendChild(m_PlayerLayout.GetRootPane());
    } else {
        m_PaperKind = item::KIND_PAPER;
        m_PlayerButton.m_IsActive = false;
    }
    // the black background only over the letter manager
    if (BsMenuMgr::s_Unknown950D64 == 0 || BsMenuLetterMgr::s_pInstance == NULL) {
        SetFlagVisible(m_Layout.FindPane("P_black"), false);
    }
    SetupTexts();
    Start("BsMenuLetter", s_StateInfos, 9);
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FC33C slot 0x24
oml::framework::Result BsMenuLetter::Calc()
{
    m_Buttons.Update();
    if (m_PaperKind == item::KIND_MELODY_PAPER) {
        m_PlayerControl.ButtonActionControl::Update();
    }
    Call();
    m_Layout.Animate();
    m_PlayerLayout.Animate();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FC400 slot 0x18
oml::framework::Result BsMenuLetter::Finalize()
{
    m_Layout.UnbindAllAnimation();
    m_PlayerLayout.UnbindAllAnimation();
    if (m_PaperKind == item::KIND_MELODY_PAPER) {
        m_Layout.FindPane("N_btn_pos_00")->RemoveChild(m_PlayerLayout.GetRootPane());
    }
    m_Reader.Clear();
    m_Buttons.Finalize();
    m_PaperLoader.Release();
    m_PaperTexture.DestroyDynamic();
    return oml::framework::RESULT_SUCCESS;
}

// 0x001FC484 (name is ours)
void BsMenuLetter::SetupTexts()
{
    for (s32 i = 0; i < TEXT_BOX_NUM; i++) {
        m_pTextBoxes[i] = m_Layout.FindTextBox(s_TextBoxNames[i]);
    }
    m_HeaderText.SetTextBoxes(m_pTextBoxes[0], NULL);
    m_LineText0.SetTextBoxes(m_pTextBoxes[1], NULL);
    m_LineText1.SetTextBoxes(m_pTextBoxes[2], NULL);
    m_LineText2.SetTextBoxes(m_pTextBoxes[3], NULL);
    m_LineText3.SetTextBoxes(m_pTextBoxes[4], NULL);
    m_LineText4.SetTextBoxes(m_pTextBoxes[5], NULL);
    m_LineText5.SetTextBoxes(m_pTextBoxes[6], NULL);
    m_FooterText.SetTextBoxes(m_pTextBoxes[7], NULL);
    m_HeaderText.m_Main.m_IsEndAtLineFeed = true;
    m_LineText0.m_Main.m_IsEndAtLineFeed = true;
    m_LineText1.m_Main.m_IsEndAtLineFeed = true;
    m_LineText2.m_Main.m_IsEndAtLineFeed = true;
    m_LineText3.m_Main.m_IsEndAtLineFeed = true;
    m_LineText4.m_Main.m_IsEndAtLineFeed = true;
    m_LineText5.m_Main.m_IsEndAtLineFeed = true;
    m_FooterText.m_Main.m_IsEndAtLineFeed = true;
    SetupPaper(BsMenuMgr::s_pInstance->m_pMail);
    BsMenuTab::s_Flags &= ~BsMenuTab::MENU_IN_DONE;
}

// 0x001FC600 (name is ours)
void BsMenuLetter::SetupPaper(SvMail* mail)
{
    if (mail == NULL) {
        return;
    }
    const u8 paperId = mail->paperId;
    ssys::ma::Allocator* allocator = ssys::ma::lyt::GetDeviceAllocator();
    sead::Heap* heap = ssys::ma::lyt::GetDeviceAllocator()->m_pHeap;
    SvFgName paper = SvFgName::MakeOfKind(m_PaperKind, paperId);
    m_PaperLoader.Load(&paper, heap, 0, 0, 0, true, 0);
    const void* image = m_PaperLoader.GetTextureImage(0);
    const u8 format = m_PaperLoader.GetTextureFormat(0);

    // the paper in a texture of its own
    nw::gfx::res::ResImageTexture::DynamicDescription description;
    description.height = PAPER_SIZE;
    description.width = PAPER_SIZE;
    description.mipmapLevels = 1;
    description.locationFlag = nw::gfx::res::ResTexture::LOCATION_VRAM_A;
    description.pLocationAddress = NULL;
    description.format = format;
    description.isCleared = false;
    description.isAllocated = true;
    const u32 texMapFormat = format == 2 ? 7 : 8;
    m_PaperTexture = nw::gfx::res::ResImageTexture::CreateDynamic(description, allocator);
    std::memmove(GetImage(m_PaperTexture)->data.ToPtr(), image, PAPER_IMAGE_SIZE);
    SetPaperTexture(m_Layout.FindPicture("P_ltrBase_00"), m_PaperTexture, texMapFormat);
    SetPaperTexture(m_Layout.FindPicture("P_ltrBaseSdw_00"), m_PaperTexture, texMapFormat);

    // the lines of the letter
    m_Text.Format(mail, m_pTextBoxes, 0, false);
    m_HeaderText.SetText(m_Text.GetLine(0));
    m_HeaderText.CommitText();
    m_LineText0.SetText(m_Text.GetLine(1));
    m_LineText0.CommitText();
    m_LineText1.SetText(m_Text.GetLine(2));
    m_LineText1.CommitText();
    m_LineText2.SetText(m_Text.GetLine(3));
    m_LineText2.CommitText();
    m_LineText3.SetText(m_Text.GetLine(4));
    m_LineText3.CommitText();
    m_LineText4.SetText(m_Text.GetLine(5));
    m_LineText4.CommitText();
    m_LineText5.SetText(m_Text.GetLine(6));
    m_LineText5.CommitText();
    m_FooterText.SetText(m_Text.GetLine(7));
    m_FooterText.CommitText();

    // the color of the lines after the paper
    const f32 frame = static_cast<f32>(lyt::Func76BF8C(&paper));
    m_Layout.BindAnimation(&m_ColorAnim, m_Layout.FindGroup("G_color"), false);
    m_ColorAnim.SetFrame(frame - 1.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_ColorAnim, m_Layout.FindGroup("G_color"), false);
}

// 0x001FCB64 slot 0x00
// 0x001FCB54 (deleting dtor)
// 0x00777144 (thunk)
// 0x00777130 (deleting thunk)
BsMenuLetter::~BsMenuLetter()
{
    // (only the members are destroyed)
}

// 0x002CD8F8 button in
void BsMenuLetter::Trans_ButtonIn()
{
    ControlButtonBase* buttons = &m_Buttons.m_Control;
    buttons->StartIn();
    if (m_PaperKind != item::KIND_MELODY_PAPER) {
        buttons->m_Flags |= ButtonActionControl::DISABLED;
        return;
    }
    buttons->SetDisabled(true);
}

// 0x002CD8CC button out
void BsMenuLetter::Trans_ButtonOut()
{
    m_Buttons.m_Control.StartOut();
}

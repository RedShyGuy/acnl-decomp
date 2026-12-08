#include "Other/dPassport.h"
#include "Bs/dBsTimeBelWindow.h"

#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "font/dMgr.h"
#include "nn/gxlow/CTR/CTR_Api.h"
#include "nn/math/math_ARMv6.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "nw/lyt/lyt_Material.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_Picture.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "Photo/dMgr.h"
#include "script/dChip.h"
#include "script/dPhrase.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadNew.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "time/time_Api.h"

// (names after the addresses, see dSoPaCaWindowBase.h) the saved sound state, the current window of BsMenuPassport and
// the switch between the windows; then the photo of a player
// 0x00951018
u8 g_SavedMoneyKind = BsTimeBelWindow::MONEY_KIND_NONE;
// 0x00951014
s32 g_Unknown951014;
// 0x00954378
u8 g_Unknown954378;
// the photo data has a photo (bit 0 of its first word)
bool Func75EBE0(const void* photo); // 0x0075EBE0
// the dream address of a player is set / the address (in r0:r1)
bool Func771358(const SvDreamAddress* address); // 0x00771358
u64 Func77131C(const SvDreamAddress* address); // 0x0077131C

namespace {
// the badge cursor without a badge
const s32 BADGE_NONE = Passport::BADGE_NUM + 1;
// the layer of the layouts
const u8 PASSPORT_LAYER = 134;
const u8 PHOTO_LAYER = 129;
// the size of the photo texture (an RGB8 image of 64 x 128 in VRAM A)
const s32 PHOTO_WIDTH = 64;
const s32 PHOTO_HEIGHT = 128;
const u32 PHOTO_SIZE = 0x6000;
// the offset of the hand cursor from the buttons
const f32 CURSOR_OFFSET_Y = -60.0f;
// the scale of the profile side for the photo
const f32 PHOTO_SCALE_X = 0.8f;
const f32 PHOTO_SCALE_Y = 1.0f;
} // namespace

// 0x00882890
const Passport::Info Passport::s_StateInfos[14] = {
    {"Idle", &Passport::Trans_Idle, &Passport::State_Idle},
    {"In", &Passport::Trans_In, &Passport::State_In},
    {"NeutralProfile", &Passport::Trans_NeutralProfile, &Passport::State_NeutralProfile},
    {"NeutralBadge", &Passport::Trans_NeutralBadge, &Passport::State_NeutralBadge},
    {"Out", &Passport::Trans_Out, &Passport::State_Out},
    {"CommentFadeIn", &Passport::Trans_CommentFadeIn, &Passport::State_CommentFadeIn},
    {"CommentFadeOut", &Passport::Trans_CommentFadeOut, &Passport::State_CommentFadeOut},
    {"ChangeBadge", &Passport::Trans_ChangeBadge, &Passport::State_ChangeBadge},
    {"ChangeProfile", &Passport::Trans_ChangeProfile, &Passport::State_ChangeProfile},
    {"PlayBadgeSelectAmime", &Passport::Trans_PlayBadgeSelectAmime, &Passport::State_PlayBadgeSelectAmime},
    {"ExplainIn", &Passport::Trans_ExplainIn, &Passport::State_ExplainIn},
    {"ExplainOut", &Passport::Trans_ExplainOut, &Passport::State_ExplainOut},
    {"ExplainFadeIn", &Passport::Trans_ExplainFadeIn, &Passport::State_ExplainFadeIn},
    {"ExplainFadeOut", &Passport::Trans_ExplainFadeOut, &Passport::State_ExplainFadeOut},
};

// 0x006AD598 (name is ours)
void Passport::SetComment(const script::IWord* comment, bool isOwn)
{
    m_HasComment = m_Comment.SetComment(comment, isOwn);
    SetFlagVisible(m_Panes[PANE_PROFILE], false);
}

// 0x006AD5C8 (name is ours)
void Passport::SetPosition(f32 frame)
{
    ::Layout* profile = &m_ProfileLayout;
    ssys::ma::lyt::Animation* profileAnim = &m_ProfileAnims[PROFILE_ANIM_POS];
    profile->BindAnimation(profileAnim, profile->FindGroup("G_pos_00"), false);
    ::Layout* badge = &m_BadgeLayout;
    ssys::ma::lyt::Animation* badgeAnim = &m_BadgeAnims[BADGE_ANIM_POS];
    badge->BindAnimation(badgeAnim, badge->FindGroup("G_pos_00"), false);
    profileAnim->SetFrame(frame);
    badgeAnim->SetFrame(frame);
    profile->Animate();
    badge->Animate();
    profile->UnbindAnimation(profileAnim, profile->FindGroup("G_pos_00"), false);
    badge->UnbindAnimation(badgeAnim, badge->FindGroup("G_pos_00"), false);
    nn::math::VEC3 position(0.0f, 0.0f, 0.0f);
    nn::math::ARMv6::VEC3TransformAsm(&position, &profile->FindPane("N_cmnt_00")->m_GlbMtx, &position);
    m_Comment.m_Layout.GetRootPane()->SetTranslate(position);
    m_Comment.m_Layout.Animate();
}

// 0x006AD730 (name is ours)
void Passport::SetBadges(const u8* levels)
{
    const SvPlayerBadges* badges = &SvGetCurrentPlayer()->badges;
    s32 count = 0;
    for (u32 i = 0; i < BADGE_NUM; i++) {
        const u8 index = i;
        u8 level = levels[index];
        BadgeIcon* icon = &m_Badges[i];
        icon->Setup(&index, &level);
        if (level != BadgeExplainWindow::LEVEL_NONE) {
            const u32 texture = Func716CDC(badges, index, level);
            count++;
            g_FormatBuffer.format("%s_%02d", "bdg", texture);
            nw::lyt::Material* material = icon->m_pPicture->GetMaterial(0);
            sead::FixedSafeString<32> name;
            name.format("%s.bclim", g_FormatBuffer.getCString());
            const nw::lyt::TextureInfo info =
                m_Reader.GetResourceAccessorVRAM()->nw::lyt::ArcResourceAccessor::GetTexture(name.getCString());
            if (info.physicalAddress != 0) {
                material->GetTexMapAry()[0].Set(info);
                material->SetCacheDirty();
            }
        }
        g_FormatBuffer.format("%s_%02d", "P_hole", Func716B94(badges, index));
        nw::lyt::Pane* hole = m_BadgeLayout.FindPane(g_FormatBuffer.getCString());
        nw::lyt::Pane* parent = icon->m_pRoot->m_pParent;
        if (parent != hole) {
            if (parent != NULL) {
                parent->RemoveChild(icon->m_pRoot);
            }
            hole->AppendChild(icon->m_pRoot);
        }
    }
    if (count != 0) {
        m_ProfileNodes[0].m_IsActive = true;
        SetFlagVisible(m_ProfileLayout.FindPane("N_btn_00"), true);
    } else {
        m_ProfileNodes[0].m_IsActive = false;
        SetFlagVisible(m_ProfileLayout.FindPane("N_btn_00"), false);
    }
}

// 0x006AD9F8 Idle
void Passport::State_Idle()
{
    // empty (in the original too)
}

// 0x006AD9FC Idle
void Passport::Trans_Idle()
{
    // empty (in the original too)
}

// 0x006ADA00 (name is ours)
void Passport::UpdateBadgeSide()
{
    SetFlagVisible(m_Panes[PANE_PROFILE], !m_IsBadgeSide);
    SetFlagVisible(m_Panes[PANE_BADGE], m_IsBadgeSide);
    if (!m_IsBadgeSide) {
        for (u32 i = 0; i < BADGE_NUM; i++) {
            SetFlagVisible(m_Badges[i].m_pRoot, false);
            m_Badges[i].m_Layout.Animate();
        }
    }
}

// 0x006ADA9C (name is ours)
void Passport::SetCountry(const u8* country)
{
    const u8 own = SvGetCurrentPlayer()->playerInfo.tpcCountry;
    const u8 value = country[0];
    const u8 county = country[1];
    script::WordFix<64> word;
    script::UiMgr::s_pInstance->Begin(NULL);
    if (value == own) {
        Func1B9F20(&word, value, county);
    } else {
        Func1B9E9C(&word, value);
    }
    script::UiMgr::s_pInstance->End();
    FitText(m_ProfileLayout.FindTextBox("T_cntry_00"), &word);
    m_CountryText.SetText(&word);
    m_CountryText.CommitText();
}

// 0x006ADBDC (name is ours)
void Passport::SetPhoto(const void* photo, bool isMale)
{
    ::Layout* layout = &m_ProfileLayout;
    if (Func75EBE0(photo)) {
        void* buffer = new (ssys::ma::lyt::GetDeviceAllocator()->m_pHeap, 128) u8[PHOTO_SIZE];
        if (photo::Mgr::s_pInstance->ReadPhoto(buffer, photo)) {
            nw::gfx::res::ResImageTextureData* texture = m_PhotoTexture.ptr();
            u8* pixels = static_cast<u8*>(texture->image.To<nw::gfx::res::ResImageData>()->data.ToPtr());
            const u8* src = static_cast<const u8*>(buffer);
            for (u32 i = 0; i < PHOTO_SIZE; i++) {
                pixels[i] = src[i];
            }
            nw::lyt::Material* material = layout->FindPicture("P_sample_00")->GetMaterial(0);
            nw::lyt::TexMap texMap = material->GetTexMapAry()[0];
            texMap.m_Size.width = texture->width;
            texMap.m_Size.height = texture->height;
            texMap.Update();
            texMap.m_RealSize.width = texture->width;
            texMap.m_RealSize.height = texture->height;
            texMap.Update();
            texMap.m_Bits.format = nw::lyt::TEXFORMAT_RGB8;
            texMap.Update();
            nw::gfx::res::ResImageData* image = texture->image.To<nw::gfx::res::ResImageData>();
            const void* address = image->pLocationAddress != NULL ? image->pLocationAddress : image->data.ToPtr();
            texMap.m_PhysicalAddress = nngxGetPhysicalAddr(reinterpret_cast<uptr>(address));
            material->GetTexMapAry()[0] = texMap;
            material->SetCacheDirty();
        }
        delete[] static_cast<u8*>(buffer);
        return;
    }
    nw::lyt::Material* material = layout->FindPicture("P_sample_00")->GetMaterial(0);
    const nw::lyt::TextureInfo info = m_Reader.GetResourceAccessorVRAM()->nw::lyt::ArcResourceAccessor::GetTexture(
        isMale ? "ny_mps_boy_00.bclim" : "ny_mps_girl_00.bclim");
    if (info.physicalAddress != 0) {
        material->GetTexMapAry()[0].Set(info);
        material->SetCacheDirty();
    }
}

// 0x006ADE78 (name is ours)
void Passport::FitText(nw::lyt::TextBox* textBox, const script::IWord* word)
{
    if (textBox == NULL) {
        return;
    }
    const f32 scale = script::Chip::CalcFitScale(textBox, word);
    const nw::lyt::Size& size = textBox->GetFontSize();
    textBox->SetFontSize(nw::lyt::Size(size.width * scale, size.height));
}

// 0x006ADEE4 (name is ours)
void Passport::UpdateBadges()
{
    if (m_BadgeControl.IsSelectOkDone() || m_BadgeControl.IsSelectOkOngoing()) {
        return;
    }
    ButtonActionControl* tab = &BsMenuMgr::s_pInstance->m_pBsMenuTab->m_ButtonControl1;
    if (tab->IsSelectOkDone() || tab->IsSelectOkOngoing() || m_IsSideLocked == true || m_IsLocked) {
        return;
    }
    if (m_BadgeCursor == BADGE_NONE) {
        for (s32 i = 0; i < BADGE_NUM; i++) {
            BadgeIcon* icon = &m_Badges[i];
            if (icon->m_pRoot->IsVisible()) {
                icon->m_Control.ButtonActionControl::Update();
                icon->m_Layout.Animate();
            }
            if (icon->m_Control.IsSelectOkDone() || icon->m_Control.IsSelectOkOngoing()) {
                m_BadgeCursor = i;
                BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
                m_IsDecided = true;
                return;
            }
        }
        return;
    }
    BadgeIcon* icon = &m_Badges[m_BadgeCursor];
    if (icon->m_pRoot->IsVisible()) {
        icon->m_Control.ButtonActionControl::Update();
        icon->m_Layout.Animate();
    }
    if (!m_Badges[m_BadgeCursor].m_Control.IsSelectOkDone()) {
        return;
    }
    m_Badges[m_BadgeCursor].m_Control.Reset();
    m_Badges[m_BadgeCursor].m_Control.UnselectActive();
    nw::lyt::Pane* parent = m_Panes[PANE_BADGE_CURSOR]->m_pParent;
    if (parent != NULL) {
        parent->RemoveChild(m_Panes[PANE_BADGE_CURSOR]);
    }
    if (m_ChosenBadge != BADGE_NONE) {
        m_Badges[m_ChosenBadge].m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
        m_Badges[m_ChosenBadge].m_Layout.Animate();
    }
    m_ChosenBadge = m_BadgeCursor;
    m_BadgeCursor = BADGE_NONE;
    m_Badges[m_ChosenBadge].m_Control.m_Flags |= ButtonActionControl::DISABLED;
    SetFlagVisible(m_Panes[PANE_BADGE_CURSOR], true);
    m_Badges[m_ChosenBadge].m_pRoot->InsertChild(m_Badges[m_ChosenBadge].m_pRing, m_Panes[PANE_BADGE_CURSOR]);
    Change(&Passport::State_PlayBadgeSelectAmime);
    m_BadgeLayout.Animate();
}

// 0x006AE1AC (name is ours)
void Passport::SetGender(bool isMale)
{
    m_IsMale = isMale;
    ::Layout* profile = &m_ProfileLayout;
    profile->BindAnimation(&m_ProfileAnims[PROFILE_ANIM_KIND], profile->FindGroup("G_kind_00"), false);
    ::Layout* badge = &m_BadgeLayout;
    ssys::ma::lyt::Animation* badgeAnim = &m_BadgeAnims[BADGE_ANIM_KIND];
    badge->BindAnimation(badgeAnim, badge->FindGroup("G_kind_00"), false);
    const f32 frame = isMale ? 1.0f : 0.0f;
    m_ProfileAnims[PROFILE_ANIM_KIND].SetFrame(frame);
    badgeAnim->SetFrame(frame);
    profile->Animate();
    badge->Animate();
    profile->UnbindAnimation(&m_ProfileAnims[PROFILE_ANIM_KIND], profile->FindGroup("G_kind_00"), false);
    badge->UnbindAnimation(badgeAnim, badge->FindGroup("G_kind_00"), false);
}

// 0x006AE2BC NeutralBadge
void Passport::State_NeutralBadge()
{
    UpdateBadges();
    UpdateSideButton();
}

// 0x006AE2D4 (name is ours)
void Passport::UpdateSideButton()
{
    if (m_BadgeCursor != BADGE_NONE) {
        return;
    }
    ButtonActionControl* tab = &BsMenuMgr::s_pInstance->m_pBsMenuTab->m_ButtonControl1;
    if (tab->IsSelectOkDone() || tab->IsSelectOkOngoing() || m_IsSideLocked == true || m_IsLocked) {
        return;
    }
    ButtonActionControl* control = &m_BadgeControl;
    control->ButtonActionControl::Update();
    if (control->IsSelectingOk()) {
        BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        m_IsDecided = true;
        return;
    }
    if (control->IsSelectOkDone()) {
        if (m_Panes[PANE_BADGE_EXPLAIN]->IsVisible()) {
            Change(&Passport::State_ExplainOut);
        } else {
            Change(&Passport::State_ChangeProfile);
        }
        control->Reset();
        control->UnselectCurrent();
        control->ResetSelectAll();
    }
    if (m_BadgeControl.m_pCurrent != NULL) {
        m_BadgeLayout.Animate();
    }
}

// 0x006AE438 In
void Passport::State_In()
{
    bool isDone;
    if (g_Unknown954378 != 0) {
        if (m_Panes[PANE_BADGE]->IsVisible()) {
            isDone = m_BadgeInOut.Update();
        } else {
            isDone = m_ProfileInOut.Update();
        }
        if (m_HasComment) {
            isDone &= m_Comment.UpdateAnimation();
        }
    } else {
        isDone = m_Comment.UpdateAnimation();
        isDone &= m_ProfileAnims[PROFILE_ANIM_IN].IsDone();
        isDone &= m_BadgeAnims[BADGE_ANIM_IN].IsDone();
        m_ProfileAnims[PROFILE_ANIM_IN].IncreaseFrame();
        m_ProfileLayout.Animate();
        m_BadgeAnims[BADGE_ANIM_IN].IncreaseFrame();
        m_BadgeLayout.Animate();
    }
    if (!isDone) {
        return;
    }
    if (m_ProfileAnims[PROFILE_ANIM_IN].m_IsBound) {
        m_ProfileLayout.UnbindAnimation(&m_ProfileAnims[PROFILE_ANIM_IN], m_pProfileGroup, false);
    }
    if (m_BadgeAnims[BADGE_ANIM_IN].m_IsBound) {
        m_BadgeLayout.UnbindAnimation(&m_BadgeAnims[BADGE_ANIM_IN], m_pBadgeGroup, false);
    }
    if (g_Unknown954378 == 0 && m_HasComment == true) {
        Change(&Passport::State_CommentFadeIn);
    } else {
        Change(&Passport::State_NeutralProfile);
    }
}

// 0x006AE5B0 In
void Passport::Trans_In()
{
    m_IsBadgeSide = false;
    UpdateBadgeSide();
    SetFlagVisible(m_Panes[PANE_COMMENT], false);
    SetFlagVisible(m_Panes[PANE_BADGE_EXPLAIN], false);
    if (g_Unknown954378 != 0) {
        if (m_HasComment) {
            m_Comment.SetInEnd();
            m_Comment.StartAnimation(ExplainWindow::ANIM_FADE_IN);
            SetFlagVisible(m_Panes[PANE_COMMENT], true);
        }
        if (m_Panes[PANE_BADGE]->IsVisible()) {
            m_BadgeInOut.m_State = InOutAnimation::STATE_IN;
            m_ProfileInOut.SetInEnd();
        } else {
            m_ProfileInOut.m_State = InOutAnimation::STATE_IN;
            m_BadgeInOut.SetInEnd();
        }
        return;
    }
    m_ProfileLayout.BindAnimation(&m_ProfileAnims[PROFILE_ANIM_IN], m_pProfileGroup, false);
    m_ProfileAnims[PROFILE_ANIM_IN].SetFrame(0.0f);
    m_BadgeLayout.BindAnimation(&m_BadgeAnims[BADGE_ANIM_IN], m_pBadgeGroup, false);
    m_BadgeAnims[BADGE_ANIM_IN].SetFrame(0.0f);
    m_Comment.StartAnimation(InOutWindow::ANIM_IN);
}

// 0x006AE708 (name is ours)
void Passport::ResetBadgeCursor()
{
    if (m_ChosenBadge != BADGE_NONE) {
        nw::lyt::Pane* parent = m_Panes[PANE_BADGE_CURSOR]->m_pParent;
        if (parent != NULL) {
            parent->RemoveChild(m_Panes[PANE_BADGE_CURSOR]);
        }
        m_Badges[m_ChosenBadge].m_Control.Reset();
        m_Badges[m_ChosenBadge].m_Control.UnselectActive();
        m_Badges[m_ChosenBadge].m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
        m_ChosenBadge = BADGE_NONE;
    }
    if (m_BadgeAnims[BADGE_ANIM_SELECT_OK].m_IsBound == true) {
        ssys::ma::lyt::Animation* anim = &m_BadgeAnims[BADGE_ANIM_SELECT_OK];
        anim->SetFrame(0.0f);
        m_BadgeLayout.Animate();
        m_BadgeLayout.UnbindAnimation(anim, m_BadgeLayout.FindGroup("G_slct_00"), false);
    }
}

// 0x006AE7F8 (name is ours)
void Passport::SetPlayerName(const void* player, bool isMayor)
{
    const SvPlayerId* id = static_cast<const SvPlayerId*>(player);
    script::WordFix<9> name;
    Func56DE5C(&name, 4);
    MakePlayerName(&name, id->playerName, id->gender & 1);
    const u32 label = isMayor ? SYS_2D_UI_PASSPORT_MAYOR : SYS_2D_UI_PASSPORT_PLAYER;
    script::WordFix<40> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(name, 0);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", label, 0);
    script::UiMgr::s_pInstance->End();
    FitText(m_ProfileLayout.FindTextBox("T_plyr_00"), &text);
    m_PlayerText.SetText(&text);
    m_PlayerText.CommitText();
}

// 0x006AE9DC ExplainIn
void Passport::State_ExplainIn()
{
    if (m_BadgeExplain.UpdateAnimation()) {
        Change(&Passport::State_NeutralBadge);
    }
}

// 0x006AEA10 Out
void Passport::State_Out()
{
    bool isDone;
    if (g_Unknown954378 != 0) {
        if (m_Panes[PANE_BADGE]->IsVisible()) {
            isDone = m_BadgeInOut.Update();
        } else {
            isDone = m_ProfileInOut.Update();
        }
        if (m_HasComment) {
            isDone &= m_Comment.UpdateAnimation();
        }
        if (m_Panes[PANE_BADGE_EXPLAIN]->IsVisible()) {
            isDone &= m_BadgeExplain.m_InOut.Update();
        }
    } else {
        isDone = m_Comment.UpdateAnimation();
        isDone &= m_BadgeExplain.UpdateAnimation();
        isDone &= m_ProfileAnims[PROFILE_ANIM_OUT].IsDone();
        isDone &= m_BadgeAnims[BADGE_ANIM_OUT].IsDone();
        m_ProfileAnims[PROFILE_ANIM_OUT].IncreaseFrame();
        m_ProfileLayout.Animate();
        m_BadgeAnims[BADGE_ANIM_OUT].IncreaseFrame();
        m_BadgeLayout.Animate();
    }
    if (!isDone) {
        return;
    }
    if (m_ProfileAnims[PROFILE_ANIM_OUT].m_IsBound) {
        m_ProfileLayout.UnbindAnimation(&m_ProfileAnims[PROFILE_ANIM_OUT], m_pProfileGroup, false);
    }
    if (m_BadgeAnims[BADGE_ANIM_OUT].m_IsBound) {
        m_BadgeLayout.UnbindAnimation(&m_BadgeAnims[BADGE_ANIM_OUT], m_pBadgeGroup, false);
    }
    ResetBadgeCursor();
    m_ProfileControl.UnselectActive();
    m_Comment.m_Control.UnselectActive();
    m_BadgeControl.UnselectActive();
    for (u32 i = 0; i < BADGE_NUM; i++) {
        m_Badges[i].m_Control.Reset();
        m_Badges[i].m_Control.UnselectActive();
    }
    if (g_SavedMoneyKind != BsTimeBelWindow::MONEY_KIND_NONE && g_Unknown951014 != 0) {
        BsTimeBelWindow::ShowMoney(g_SavedMoneyKind);
        g_SavedMoneyKind = BsTimeBelWindow::MONEY_KIND_NONE;
    }
    Change(&Passport::State_Idle);
}

// 0x006AEC28 ExplainIn
void Passport::Trans_ExplainIn()
{
    m_BadgeExplain.m_InOut.SetInEnd();
    m_BadgeExplain.StartAnimation(InOutWindow::ANIM_IN);
    SetFlagVisible(m_Panes[PANE_BADGE_EXPLAIN], true);
    const BadgeIcon* icon = &m_Badges[m_ChosenBadge];
    m_BadgeExplain.SetBadge(icon->m_Index, icon->m_Level, m_IsMale, &m_Reader);
}

// 0x006AECB4 Out
void Passport::Trans_Out()
{
    ButtonActionControl::DisableHandCursor();
    if (g_Unknown954378 != 0) {
        if (m_Panes[PANE_BADGE]->IsVisible()) {
            m_BadgeInOut.m_State = InOutAnimation::STATE_OUT;
            m_ProfileInOut.SetInEnd();
        } else {
            m_ProfileInOut.m_State = InOutAnimation::STATE_OUT;
            m_BadgeInOut.SetInEnd();
        }
        if (m_Panes[PANE_BADGE_EXPLAIN]->IsVisible()) {
            m_BadgeExplain.m_InOut.SetInEnd();
            m_BadgeExplain.m_InOut.m_State = InOutAnimation::STATE_OUT;
        }
        if (m_HasComment) {
            m_Comment.StartAnimation(ExplainWindow::ANIM_FADE_OUT);
        }
        return;
    }
    if (m_Panes[PANE_BADGE]->IsVisible()) {
        m_BadgeLayout.BindAnimation(&m_BadgeAnims[BADGE_ANIM_OUT], m_pBadgeGroup, false);
        m_BadgeAnims[BADGE_ANIM_OUT].SetFrame(0.0f);
        m_BadgeExplain.StartAnimation(InOutWindow::ANIM_OUT);
    } else {
        m_ProfileLayout.BindAnimation(&m_ProfileAnims[PROFILE_ANIM_OUT], m_pProfileGroup, false);
        m_ProfileAnims[PROFILE_ANIM_OUT].SetFrame(0.0f);
        m_Comment.StartAnimation(InOutWindow::ANIM_OUT);
    }
}

// 0x006AEE1C (name is ours)
void Passport::SetTownName(const void* town)
{
    const SvPersonalId* id = static_cast<const SvPersonalId*>(town);
    script::WordFix<9> name;
    MakeTownName(&name, &id->townData);
    script::WordFix<25> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetWord2BC(name, 0);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_FRIEND_LOG_TOWN, 0);
    script::UiMgr::s_pInstance->End();
    m_TownText.SetText(&text);
    m_TownText.CommitText();
}

// 0x006AEFAC (name is ours)
void Passport::UpdateProfileButtons()
{
    if (m_Comment.m_Control.IsSelectOkDone() || m_Comment.m_Control.IsSelectOkOngoing()) {
        return;
    }
    ButtonActionControl* tab = &BsMenuMgr::s_pInstance->m_pBsMenuTab->m_ButtonControl1;
    if (tab->IsSelectOkDone() || tab->IsSelectOkOngoing() || m_IsSideLocked == true || m_IsLocked) {
        return;
    }
    ButtonActionControl* control = &m_ProfileControl;
    control->ButtonActionControl::Update();
    if (control->IsSelectingOk()) {
        BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        m_IsDecided = true;
        return;
    }
    if (control->IsSelectOkDone()) {
        const s32 pressed = control->GetPressedIndex();
        control->Reset();
        control->UnselectCurrent();
        control->ResetSelectAll();
        if (pressed == 0) {
            if (m_HasComment == true) {
                Change(&Passport::State_CommentFadeOut);
            } else {
                Change(&Passport::State_ChangeBadge);
            }
        }
    }
    if (m_ProfileControl.m_pCurrent != NULL) {
        m_ProfileLayout.Animate();
    }
}

// 0x006AF12C ExplainOut
void Passport::State_ExplainOut()
{
    if (m_BadgeExplain.UpdateAnimation()) {
        SetFlagVisible(m_Panes[PANE_BADGE_EXPLAIN], false);
        Change(&Passport::State_ChangeProfile);
    }
}

// 0x006AF178 (name is ours)
void Passport::SetRegistration(u32 date)
{
    script::WordFix<40> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetTag4_13(static_cast<u16>(date), 0);
    script::UiMgr::s_pInstance->GetPhrase()->SetMonth((date >> 16) & 0xFF, 0);
    script::UiMgr::s_pInstance->GetPhrase()->SetDay(date >> 24, 0);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_PASSPORT_REGISTERED, 0);
    script::UiMgr::s_pInstance->End();
    FitText(m_ProfileLayout.FindTextBox("T_rgstrtion_00"), &text);
    m_RegistrationText.SetText(&text);
    m_RegistrationText.CommitText();
}

// 0x006AF2EC NeutralBadge
void Passport::Trans_NeutralBadge()
{
    m_ProfileControl.m_Flags |= ButtonActionControl::DISABLED;
    m_Comment.m_Control.m_Flags |= ButtonActionControl::DISABLED;
    m_BadgeControl.m_Flags &= ~ButtonActionControl::DISABLED;
    BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    m_IsDecided = false;
}

// 0x006AF348 (name is ours)
void Passport::SetBirthday(const u8* date)
{
    script::WordFix<40> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetMonth(date[0], 1);
    script::UiMgr::s_pInstance->GetPhrase()->SetDay(date[1], 1);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_PASSPORT_BIRTHDAY, 0);
    script::UiMgr::s_pInstance->End();
    FitText(m_ProfileLayout.FindTextBox("T_brth_00"), &text);
    m_BirthdayText.SetText(&text);
    m_BirthdayText.CommitText();
}

// 0x006AF49C (name is ours)
void Passport::SetupBadgeButton()
{
    ButtonActionControl::Description desc = {
        NULL, NULL, NULL, "bdg_base_touch.bclan", "bdg_base_select.bclan", "bdg_base_touch_ok.bclan",
        "bdg_base_select_ok.bclan", 11, NULL,
    };
    desc.resAcc = &m_Reader;
    desc.layout = &m_BadgeLayout;
    ButtonActionControl* control = &m_BadgeControl;
    control->Initialize(desc, NULL);
    control->m_Flags |= ButtonActionControl::ENABLE_BUTTON_SHORTCUT;
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, CURSOR_OFFSET_Y), 0, 0, NULL};
    info.pane = m_BadgeLayout.FindPane("B_btn_00");
    info.group = m_BadgeLayout.FindGroup("G_btn_00");
    ButtonActionNode* node = &m_BadgeNodes[0];
    info.index = 0;
    info.cursorCallback = NULL;
    node->Initialize(info);
    control->AddNode(node, true);
    control->SetCursor(false);
    control->m_Flags |= ButtonActionControl::DISABLED;
    m_BadgeNodes[0].m_Se = SE_SYS_BDG_TO_PRF_BTN_SELECTED;
    m_BadgeNodes[0].m_SoundEnabled = true;
    node->m_SeOk = SE_SYS_BTN_ACTIVE;
    node->m_OkSoundEnabled = true;
    node->m_SoundMode = true;
    m_BadgeControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
}

// 0x006AF5E8 ChangeBadge
void Passport::State_ChangeBadge()
{
    ssys::ma::lyt::Animation* profileAnim = &m_ProfileAnims[PROFILE_ANIM_CHANGE_00];
    ::Layout* profile = &m_ProfileLayout;
    if (!profileAnim->IsDone()) {
        profileAnim->IncreaseFrame();
        profile->Animate();
        return;
    }
    ssys::ma::lyt::Animation* badgeAnim = &m_BadgeAnims[BADGE_ANIM_CHANGE_01];
    ::Layout* badge = &m_BadgeLayout;
    if (badgeAnim->IsDone()) {
        profileAnim->SetFrame(0.0f);
        profile->Animate();
        profile->UnbindAnimation(profileAnim, profile->FindGroup("G_change_00"), false);
        badge->UnbindAnimation(badgeAnim, badge->FindGroup("G_change_00"), false);
        if (BsTimeBelWindow::IsMoneyShown()) {
            g_SavedMoneyKind = BsTimeBelWindow::GetMoneyKind();
            BsTimeBelWindow::HideMoney();
        }
        Change(&Passport::State_NeutralBadge);
        return;
    }
    if (!m_IsBadgeSide) {
        m_IsBadgeSide = true;
        UpdateBadgeSide();
        for (s32 i = 0; i < BADGE_NUM; i++) {
            if (m_Badges[i].m_Level != BadgeExplainWindow::LEVEL_NONE) {
                SetFlagVisible(m_Badges[i].m_pRoot, true);
            }
        }
    }
    badgeAnim->IncreaseFrame();
    badge->Animate();
}

// 0x006AF770 CommentFadeIn
void Passport::State_CommentFadeIn()
{
    if (m_Comment.UpdateAnimation()) {
        Change(&Passport::State_NeutralProfile);
    }
}

// 0x006AF7A0 ExplainFadeIn
void Passport::State_ExplainFadeIn()
{
    if (m_BadgeExplain.UpdateAnimation()) {
        Change(&Passport::State_NeutralBadge);
    }
}

// 0x006AF7D4 ChangeBadge
void Passport::Trans_ChangeBadge()
{
    ::Layout* profile = &m_ProfileLayout;
    ssys::ma::lyt::Animation* profileAnim = &m_ProfileAnims[PROFILE_ANIM_CHANGE_00];
    profile->BindAnimation(profileAnim, profile->FindGroup("G_change_00"), false);
    profileAnim->SetFrame(0.0f);
    ::Layout* badge = &m_BadgeLayout;
    ssys::ma::lyt::Animation* badgeAnim = &m_BadgeAnims[BADGE_ANIM_CHANGE_01];
    badge->BindAnimation(badgeAnim, badge->FindGroup("G_change_00"), false);
    badgeAnim->SetFrame(0.0f);
    BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    SoundMgr::PlaySound(SE_SYS_PRF_CHANGE_TO_BDG, 0.0f);
    SetFlagVisible(m_Panes[PANE_BADGE_CURSOR], false);
}

// 0x006AF8B8 CommentFadeIn
void Passport::Trans_CommentFadeIn()
{
    m_Comment.StartAnimation(ExplainWindow::ANIM_FADE_IN);
    SetFlagVisible(m_Panes[PANE_COMMENT], true);
    SoundMgr::PlaySound(SE_SYS_PRF_COMMENT_OPEN, 0.0f);
}

// 0x006AF900 ExplainFadeIn
void Passport::Trans_ExplainFadeIn()
{
    m_BadgeExplain.StartAnimation(ExplainWindow::ANIM_FADE_IN);
    const BadgeIcon* icon = &m_Badges[m_ChosenBadge];
    m_BadgeExplain.SetBadge(icon->m_Index, icon->m_Level, m_IsMale, &m_Reader);
}

// 0x006AF964 (name is ours)
void Passport::SetDreamTitle()
{
    script::WordFix<30> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_PASSPORT_DREAM_ADDRESS_TITLE, 0);
    script::UiMgr::s_pInstance->End();
    ::Layout* profile = &m_ProfileLayout;
    FitText(profile->FindTextBox("T_dream_00"), &text);
    FitText(profile->FindTextBox("S_dream_00"), &text);
    m_DreamText.SetText(&text);
    m_DreamText.CommitText();
    m_DreamShadowText.SetText(&text);
    m_DreamShadowText.CommitText();
}

// 0x006AFAE4 CommentFadeOut
void Passport::State_CommentFadeOut()
{
    if (m_Comment.UpdateAnimation()) {
        SetFlagVisible(m_Panes[PANE_COMMENT], false);
        Change(&Passport::State_ChangeBadge);
    }
}

// 0x006AFB2C ExplainFadeOut
void Passport::State_ExplainFadeOut()
{
    if (m_BadgeExplain.UpdateAnimation()) {
        Change(&Passport::State_ExplainFadeIn);
    }
}

// 0x006AFB60 NeutralProfile
void Passport::State_NeutralProfile()
{
    if (!m_ProfileControl.IsSelectOkDone() && !m_ProfileControl.IsSelectOkOngoing()) {
        ButtonActionControl* tab = &BsMenuMgr::s_pInstance->m_pBsMenuTab->m_ButtonControl1;
        if (!tab->IsSelectOkDone() && !tab->IsSelectOkOngoing() && m_IsSideLocked != true && !m_IsLocked) {
            SimpleCommentWindow* comment = &m_Comment;
            m_Comment.m_Control.ButtonActionControl::Update();
            if (comment->m_Control.m_pCurrent != NULL) {
                comment->m_Layout.Animate();
            }
            if (m_Comment.m_Control.IsSelectingOk()) {
                BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
                m_IsDecided = true;
            }
        }
    }
    UpdateProfileButtons();
}

// 0x006AFC54 CommentFadeOut
void Passport::Trans_CommentFadeOut()
{
    m_Comment.StartAnimation(ExplainWindow::ANIM_FADE_OUT);
}

// 0x006AFC60 ExplainFadeOut
void Passport::Trans_ExplainFadeOut()
{
    m_BadgeExplain.StartAnimation(ExplainWindow::ANIM_FADE_OUT);
}

// 0x0022CCCC ExplainOut
// (it lies in front of ExplainWindow::StartAnimation and falls into it)
void Passport::Trans_ExplainOut()
{
    m_BadgeExplain.StartAnimation(InOutWindow::ANIM_OUT);
}

// 0x006AFC70 NeutralProfile
void Passport::Trans_NeutralProfile()
{
    m_ProfileControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_Comment.m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
    m_BadgeControl.m_Flags |= ButtonActionControl::DISABLED;
    BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    m_IsDecided = false;
    if (g_SavedMoneyKind != BsTimeBelWindow::MONEY_KIND_NONE) {
        BsTimeBelWindow::ShowMoney(g_SavedMoneyKind);
        g_SavedMoneyKind = BsTimeBelWindow::MONEY_KIND_NONE;
    }
}

// 0x006AFCF0 (name is ours)
void Passport::SetupProfileButton()
{
    ButtonActionControl::Description desc = {
        NULL, NULL, NULL, "prf_touch.bclan", "prf_select.bclan", "prf_touch_ok.bclan", "prf_select_ok.bclan", 11, NULL,
    };
    desc.resAcc = &m_Reader;
    desc.layout = &m_ProfileLayout;
    ButtonActionControl* control = &m_ProfileControl;
    control->Initialize(desc, NULL);
    control->m_Flags |= ButtonActionControl::ENABLE_BUTTON_SHORTCUT;
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, CURSOR_OFFSET_Y), 0, 0, NULL};
    info.pane = m_ProfileLayout.FindPane("B_btn_00");
    info.group = m_ProfileLayout.FindGroup("G_btn_00");
    ButtonActionNode* node = &m_ProfileNodes[0];
    info.index = 0;
    info.cursorCallback = NULL;
    node->Initialize(info);
    control->AddNode(node, true);
    m_ProfileNodes[0].m_Se = SE_SYS_PRF_TO_BDG_BTN_SELECTED;
    m_ProfileNodes[0].m_SoundEnabled = true;
    node->m_SeOk = SE_SYS_BTN_ACTIVE;
    node->m_OkSoundEnabled = true;
    node->m_SoundMode = true;
    control->SetCursor(false);
    control->m_Flags |= ButtonActionControl::DISABLED;
    m_ProfileControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
}

// 0x006AFE3C ChangeProfile
void Passport::State_ChangeProfile()
{
    ssys::ma::lyt::Animation* badgeAnim = &m_BadgeAnims[BADGE_ANIM_CHANGE_00];
    ::Layout* badge = &m_BadgeLayout;
    if (!badgeAnim->IsDone()) {
        badgeAnim->IncreaseFrame();
        badge->Animate();
        return;
    }
    ::Layout* profile = &m_ProfileLayout;
    if (m_ProfileAnims[PROFILE_ANIM_CHANGE_01].IsDone()) {
        badgeAnim->SetFrame(0.0f);
        badge->Animate();
        profile->UnbindAnimation(&m_ProfileAnims[PROFILE_ANIM_CHANGE_01], profile->FindGroup("G_change_00"), false);
        badge->UnbindAnimation(badgeAnim, badge->FindGroup("G_change_00"), false);
        if (m_HasComment == true) {
            Change(&Passport::State_CommentFadeIn);
        } else {
            Change(&Passport::State_NeutralProfile);
        }
        return;
    }
    if (m_IsBadgeSide == true) {
        m_IsBadgeSide = false;
        UpdateBadgeSide();
    }
    m_ProfileAnims[PROFILE_ANIM_CHANGE_01].IncreaseFrame();
    profile->Animate();
}

// 0x006AFF74 ChangeProfile
void Passport::Trans_ChangeProfile()
{
    ::Layout* profile = &m_ProfileLayout;
    profile->BindAnimation(&m_ProfileAnims[PROFILE_ANIM_CHANGE_01], profile->FindGroup("G_change_00"), false);
    m_ProfileAnims[PROFILE_ANIM_CHANGE_01].SetFrame(0.0f);
    ::Layout* badge = &m_BadgeLayout;
    ssys::ma::lyt::Animation* badgeAnim = &m_BadgeAnims[BADGE_ANIM_CHANGE_00];
    badge->BindAnimation(badgeAnim, badge->FindGroup("G_change_00"), false);
    badgeAnim->SetFrame(0.0f);
    ResetBadgeCursor();
    BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    SoundMgr::PlaySound(SE_SYS_BDG_CHANGE_TO_PRF, 0.0f);
}

// 0x006B0040 (name is ours)
void Passport::SetDreamAddress(const SvDreamAddress* address, bool hasAddress)
{
    ::Layout* profile = &m_ProfileLayout;
    if (!Func771358(address)) {
        SetFlagVisible(profile->FindPane("N_dream_00"), false);
        return;
    }
    script::WordFix<20> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    if (hasAddress) {
        script::UiMgr::s_pInstance->GetPhrase()->SetTag0_4(Func77131C(address));
        script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_PASSPORT_DREAM_ADDRESS, 0);
        nw::lyt::Group* group = profile->FindGroup("G_nmb_00");
        profile->BindAnimation(&m_ProfileAnims[PROFILE_ANIM_SELECT_OK], group, false);
        m_ProfileAnims[PROFILE_ANIM_SELECT_OK].SetLastFrame();
        profile->Animate();
        profile->UnbindAnimation(&m_ProfileAnims[PROFILE_ANIM_SELECT_OK], group, false);
    } else {
        script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", SYS_2D_UI_PASSPORT_DREAM_ADDRESS_NONE, 0);
    }
    script::UiMgr::s_pInstance->End();
    m_NumberText.SetText(&text);
    m_NumberText.CommitText();
    m_NumberShadowText.SetText(&text);
    m_NumberShadowText.CommitText();
}

// 0x006B026C (name is ours)
void Passport::SetStarSign(const u8* date)
{
    const u8 sign = time::GetZodiacSign(date[0], date[1]);
    ::Layout* profile = &m_ProfileLayout;
    profile->BindAnimation(&m_ProfileAnims[PROFILE_ANIM_STAR], profile->FindGroup("G_star"), false);
    // (the frames of the signs start with Capricorn: the sign of the 3rd index is frame 0)
    switch (sign) {
    case 0:
        m_ProfileAnims[PROFILE_ANIM_STAR].SetFrame(9.0f);
        break;
    case 1:
        m_ProfileAnims[PROFILE_ANIM_STAR].SetFrame(10.0f);
        break;
    case 2:
        m_ProfileAnims[PROFILE_ANIM_STAR].SetFrame(11.0f);
        break;
    case 3:
        m_ProfileAnims[PROFILE_ANIM_STAR].SetFrame(0.0f);
        break;
    case 4:
        m_ProfileAnims[PROFILE_ANIM_STAR].SetFrame(1.0f);
        break;
    case 5:
        m_ProfileAnims[PROFILE_ANIM_STAR].SetFrame(2.0f);
        break;
    case 6:
        m_ProfileAnims[PROFILE_ANIM_STAR].SetFrame(3.0f);
        break;
    case 7:
        m_ProfileAnims[PROFILE_ANIM_STAR].SetFrame(4.0f);
        break;
    case 8:
        m_ProfileAnims[PROFILE_ANIM_STAR].SetFrame(5.0f);
        break;
    case 9:
        m_ProfileAnims[PROFILE_ANIM_STAR].SetFrame(6.0f);
        break;
    case 10:
        m_ProfileAnims[PROFILE_ANIM_STAR].SetFrame(7.0f);
        break;
    case 11:
        m_ProfileAnims[PROFILE_ANIM_STAR].SetFrame(8.0f);
        break;
    }
    profile->Animate();
    profile->UnbindAnimation(&m_ProfileAnims[PROFILE_ANIM_STAR], profile->FindGroup("G_star"), false);
}

// 0x006B0470 PlayBadgeSelectAmime
void Passport::State_PlayBadgeSelectAmime()
{
    ssys::ma::lyt::Animation* anim = &m_BadgeAnims[BADGE_ANIM_SELECT_OK];
    if (anim->IsDone()) {
        if (m_Panes[PANE_BADGE_EXPLAIN]->IsVisible()) {
            Change(&Passport::State_ExplainFadeOut);
        } else {
            Change(&Passport::State_ExplainIn);
        }
    } else {
        anim->IncreaseFrame();
        m_BadgeLayout.Animate();
    }
    if (m_ChosenBadge == BADGE_NONE) {
        return;
    }
    BadgeIcon* icon = &m_Badges[m_ChosenBadge];
    if (icon->m_pRoot->IsVisible()) {
        icon->m_Control.ButtonActionControl::Update();
        icon->m_Layout.Animate();
    }
    m_Badges[m_ChosenBadge].m_Layout.Animate();
}

// 0x006B0564 PlayBadgeSelectAmime
void Passport::Trans_PlayBadgeSelectAmime()
{
    ssys::ma::lyt::Animation* anim = &m_BadgeAnims[BADGE_ANIM_SELECT_OK];
    if (!anim->m_IsBound) {
        ::Layout* badge = &m_BadgeLayout;
        badge->BindAnimation(anim, badge->FindGroup("G_slct_00"), false);
    }
    anim->SetFrame(0.0f);
    m_Badges[m_ChosenBadge].m_Layout.Animate();
}

// 0x006B05F0 slot 0x24
// 0x00776938 (thunk)
void Passport::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_BadgeLayout, true);
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_ProfileLayout, true);
    if (m_HasComment == true) {
        m_Comment.InOutWindow::Draw();
    }
    m_BadgeExplain.InOutWindow::Draw();
    for (u32 i = 0; i < BADGE_NUM; i++) {
        BadgeIcon* icon = &m_Badges[i];
        if (icon->m_pRoot->IsVisible()) {
            ssys::ma::lyt::LayoutMgr::Get()->Register(&icon->m_Layout, true);
        }
    }
}

// 0x006B068C slot 0x0C
// 0x007769D4 (thunk)
void Passport::StartIn()
{
    Change(&Passport::State_In);
}

// 0x006B06A4 (name is ours)
void Passport::DrawProfile()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_ProfileLayout, false);
}

// 0x006B06C4 slot 0x14
// 0x007769F0 (thunk)
void Passport::StartOut()
{
    Change(&Passport::State_Out);
}

// 0x006B06E4 slot 0x1C
// 0x006B06DC (thunk)
bool Passport::Setup()
{
    m_Reader.GetResourceAccessorVRAM()->RegistFont(font::Mgr::s_pInstance->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                   font::Mgr::s_pInstance->GetFont(font::GARDEN_MSG_16));
    m_Reader.GetResourceAccessorVRAM()->RegistFont(font::Mgr::s_pInstance->GetFontName(font::GARDEN_RUBY)->getCString(),
                                                   font::Mgr::s_pInstance->GetFont(font::GARDEN_RUBY));
    m_KeyReader.GetResourceAccessorVRAM()->RegistFont(font::Mgr::s_pInstance->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                      font::Mgr::s_pInstance->GetFont(font::GARDEN_MSG_16));
    ::Layout* profile = &m_ProfileLayout;
    profile->SetArcResAccReader(&m_Reader);
    profile->Build("prf.bclyt", NULL, 0x9000);
    profile->SetLayer(PASSPORT_LAYER);
    m_ProfileAnims[PROFILE_ANIM_IN].Initialize("prf_in.bclan", &m_Reader);
    m_ProfileAnims[PROFILE_ANIM_KIND].Initialize("prf_kind.bclan", &m_Reader);
    m_ProfileAnims[PROFILE_ANIM_POS].Initialize("prf_pos.bclan", &m_Reader);
    m_ProfileAnims[PROFILE_ANIM_STAR].Initialize("prf_star.bclan", &m_Reader);
    m_ProfileAnims[PROFILE_ANIM_CHANGE_00].Initialize("prf_change_00.bclan", &m_Reader);
    m_ProfileAnims[PROFILE_ANIM_CHANGE_01].Initialize("prf_change_01.bclan", &m_Reader);
    m_ProfileAnims[PROFILE_ANIM_OUT].Initialize("prf_out.bclan", &m_Reader);
    m_ProfileAnims[PROFILE_ANIM_SELECT_OK].Initialize("prf_select_ok.bclan", &m_Reader);
    m_ProfileAnims[PROFILE_ANIM_IN_S].Initialize("prf_in_s.bclan", &m_Reader);
    m_ProfileAnims[PROFILE_ANIM_OUT_S].Initialize("prf_out_s.bclan", &m_Reader);
    InOutWindow::InitArg arg;
    arg.reader = &m_Reader;
    arg.name = "bdg_T";
    arg.cmdCacheSize = 0x4500;
    arg.isUpper = true;
    m_BadgeExplain.Initialize(arg);
    m_BadgeExplain.m_InOut.Initialize(reinterpret_cast<const InOutAnimation::Description&>(arg),
                                      &m_BadgeExplain.m_Layout);
    ::Layout* badge = &m_BadgeLayout;
    badge->SetArcResAccReader(&m_Reader);
    badge->Build("bdg_base.bclyt", NULL, 0x11000);
    badge->SetLayer(PASSPORT_LAYER);
    m_BadgeAnims[BADGE_ANIM_IN].Initialize("bdg_base_in.bclan", &m_Reader);
    m_BadgeAnims[BADGE_ANIM_KIND].Initialize("bdg_base_kind.bclan", &m_Reader);
    m_BadgeAnims[BADGE_ANIM_POS].Initialize("bdg_base_pos.bclan", &m_Reader);
    m_BadgeAnims[BADGE_ANIM_CHANGE_00].Initialize("bdg_base_change_00.bclan", &m_Reader);
    m_BadgeAnims[BADGE_ANIM_CHANGE_01].Initialize("bdg_base_change_01.bclan", &m_Reader);
    m_BadgeAnims[BADGE_ANIM_SELECT_OK].Initialize("bdg_base_select_ok.bclan", &m_Reader);
    m_BadgeAnims[BADGE_ANIM_OUT].Initialize("bdg_base_out.bclan", &m_Reader);
    arg.reader = &m_KeyReader;
    arg.name = SimpleCommentWindow::s_pLayoutName;
    arg.cmdCacheSize = 0x1500;
    arg.isUpper = false;
    m_Comment.Initialize(arg);
    for (u32 i = 0; i < BADGE_NUM; i++) {
        BadgeIcon* icon = &m_Badges[i];
        icon->m_Layout.SetArcResAccReader(&m_Reader);
        icon->m_Layout.Build("bdg.bclyt", NULL, 0x500);
        icon->m_Layout.SetLayer(PASSPORT_LAYER);
        icon->m_pRoot = icon->m_Layout.FindPane("N_All");
        icon->m_pRing = icon->m_Layout.FindPane("P_ringG_00");
        icon->m_pBronzeRing = icon->m_Layout.FindPane("P_ringB_00");
        icon->m_pSilverRing = icon->m_Layout.FindPane("P_ringS_00");
        icon->m_pGoldRing = icon->m_Layout.FindPane("P_ringG_00");
        icon->m_pButton = icon->m_Layout.FindPane("B_bdg_00");
        icon->m_pPicture = icon->m_Layout.FindPicture("P_bdg_00");
        ButtonActionControl::Description desc = {
            NULL, NULL, NULL, "bdg_touch.bclan", "bdg_select.bclan", "bdg_touch_ok.bclan", "bdg_select_ok.bclan", 7, NULL,
        };
        desc.resAcc = &m_Reader;
        desc.layout = &icon->m_Layout;
        icon->m_Control.Initialize(desc, NULL);
        icon->m_Control.m_Flags |= ButtonActionControl::ENABLE_BUTTON_SHORTCUT;
        icon->m_Control.AddNode(&icon->m_Node, true);
        icon->m_Control.SetCursor(false);
        icon->m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
        icon->m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
    }
    InOutAnimation::Description inOut;
    inOut.resAcc = &m_Reader;
    inOut.name = "prf";
    m_ProfileInOut.Initialize(inOut, profile);
    inOut.name = "bdg_base";
    m_BadgeInOut.Initialize(inOut, badge);
    nw::gfx::res::ResImageTexture::DynamicDescription description;
    description.height = PHOTO_HEIGHT;
    description.width = PHOTO_WIDTH;
    description.mipmapLevels = 1;
    description.locationFlag = nw::gfx::res::ResTexture::LOCATION_VRAM_A;
    description.pLocationAddress = NULL;
    description.format = nw::gfx::res::ResTexture::FORMAT_RGB8;
    description.isCleared = false;
    description.isAllocated = true;
    m_PhotoTexture = nw::gfx::res::ResImageTexture::CreateDynamic(description, ssys::ma::lyt::GetDeviceAllocator());
    m_Panes[PANE_BADGE_CURSOR] = badge->FindPane("P_slct_00");
    m_Panes[PANE_PROFILE] = profile->FindPane("N_All");
    m_Panes[PANE_BADGE] = badge->FindPane("N_All");
    m_Panes[PANE_COMMENT] = m_Comment.m_Layout.FindPane("N_All");
    m_Panes[PANE_BADGE_EXPLAIN] = m_BadgeExplain.m_Layout.FindPane("N_All");
    m_pProfileGroup = profile->FindGroup("G_inout_00");
    m_pBadgeGroup = badge->FindGroup("G_inout_00");
    m_CountryText.SetTextBoxes(profile->FindTextBox("T_cntry_00"), NULL);
    m_TownText.SetTextBoxes(profile->FindTextBox("T_vill_00"), NULL);
    m_PlayerText.SetTextBoxes(profile->FindTextBox("T_plyr_00"), NULL);
    m_BirthdayText.SetTextBoxes(profile->FindTextBox("T_brth_00"), NULL);
    m_NumberText.SetTextBoxes(profile->FindTextBox("T_nmb_00"), NULL);
    m_NumberShadowText.SetTextBoxes(profile->FindTextBox("S_nmb_00"), NULL);
    m_RegistrationText.SetTextBoxes(profile->FindTextBox("T_rgstrtion_00"), NULL);
    m_DreamText.SetTextBoxes(profile->FindTextBox("T_dream_00"), NULL);
    m_DreamShadowText.SetTextBoxes(profile->FindTextBox("S_dream_00"), NULL);
    SetupProfileButton();
    SetupBadgeButton();
    SetDreamTitle();
    SetFlagVisible(m_Panes[PANE_COMMENT], false);
    SetFlagVisible(m_Panes[PANE_BADGE_EXPLAIN], false);
    m_IsBadgeSide = false;
    UpdateBadgeSide();
    Start("Passport", s_StateInfos, 14);
    return true;
}

// 0x006B0FC8 (name is ours)
bool Passport::ReadArchive()
{
    return m_Reader.ReadArc("Layout/passWin/m_psprt.arc") && m_KeyReader.ReadArc("Layout/Key/key16.arc");
}

// 0x006B1030 slot 0x20
// 0x00776A0C (thunk)
void Passport::Update()
{
    SimpleCommentWindow* comment = &m_Comment;
    if (!m_Comment.m_IsTextChecked && comment->m_TextCheck.IsDone()) {
        comment->m_Render.SetText(&comment->m_Comment);
        comment->m_Render.CommitText();
        comment->m_IsTextChecked = true;
    }
    Call();
    m_BadgeExplain.ExplainWindow::Update();
}

// 0x006B1124 slot 0x28
// 0x006B111C (thunk)
bool Passport::Finalize()
{
    if (m_Panes[PANE_BADGE_CURSOR]->m_pParent == NULL) {
        m_Panes[PANE_BADGE]->AppendChild(m_Panes[PANE_BADGE_CURSOR]);
    }
    m_ProfileLayout.UnbindAllAnimation();
    m_BadgeLayout.UnbindAllAnimation();
    const bool isCommentDone = m_Comment.InOutWindow::Finalize();
    m_Comment.m_Control.ssys::st::List::Clear();
    m_Comment.m_Render.Clear();
    bool isDone = m_BadgeExplain.InOutWindow::Finalize();
    m_BadgeExplain.m_Text.Clear();
    m_BadgeExplain.m_Title.Clear();
    isDone &= isCommentDone;
    for (u32 i = 0; i < BADGE_NUM; i++) {
        BadgeIcon* icon = &m_Badges[i];
        icon->m_Layout.UnbindAllAnimation();
        icon->m_Control.ssys::st::List::Clear();
        nw::lyt::Pane* parent = icon->m_pRoot->m_pParent;
        if (parent != NULL) {
            parent->RemoveChild(icon->m_pRoot);
        }
        icon->m_Layout.GetRootPane()->AppendChild(icon->m_pRoot);
    }
    m_PhotoTexture.DestroyDynamic();
    m_ProfileControl.ssys::st::List::Clear();
    m_BadgeControl.ssys::st::List::Clear();
    m_CountryText.Clear();
    m_PlayerText.Clear();
    m_TownText.Clear();
    m_BirthdayText.Clear();
    m_NumberText.Clear();
    m_NumberShadowText.Clear();
    m_RegistrationText.Clear();
    m_DreamText.Clear();
    m_DreamShadowText.Clear();
    if (!isDone) {
        return false;
    }
    m_Reader.Clear();
    m_KeyReader.Clear();
    return true;
}

// 0x006B12B0 (name is ours)
void Passport::SetPhotoMode()
{
    nw::lyt::DrawInfo* info = &m_ProfileLayout.m_DrawInfo;
    info->m_LocationAdjustScale = nn::math::VEC2(PHOTO_SCALE_X, PHOTO_SCALE_Y);
    info->m_Flag.isLocationAdjust = true;
    m_ProfileLayout.Animate();
    m_ProfileLayout.SetLayer(PHOTO_LAYER);
}

// 0x006B12FC (name after the RTTI)
Passport::Passport() : m_BadgeCursor(BADGE_NONE), m_ChosenBadge(BADGE_NONE), m_CountryText(60), m_PlayerText(40),
    m_TownText(25), m_BirthdayText(40), m_NumberText(20), m_NumberShadowText(20), m_RegistrationText(40),
    m_DreamText(30), m_DreamShadowText(30)
{
    for (u32 i = 0; i < PANE_NUM; i++) {
        m_Panes[i] = NULL;
    }
    m_pProfileGroup = NULL;
    m_pBadgeGroup = NULL;
    m_IsBadgeSide = false;
    m_HasComment = false;
    m_IsMale = 0;
    m_IsSideLocked = false;
}

// 0x006B164C slot 0x00
// 0x00776AFC (deleting thunk)
// 0x006B1634 (deleting dtor)
// 0x006B1644 (thunk)
Passport::~Passport()
{
    // (only the members are destroyed)
}

// 0x002F7304 (name is ours)
// (its code lies in front of ButtonActionControl::ResetSelectAll and falls into it)
void Passport::ResetCommentControl()
{
    m_Comment.m_Control.UnselectCurrent();
    m_Comment.m_Control.ButtonActionControl::Reset();
    m_Comment.m_Control.ResetSelectAll();
}

// 0x00767CB0 (copy in the area of the inline functions; the original calls it)
// 0x00776CA0 (thunk)
DECOMP_NOINLINE bool Passport::IsInDone() const
{
    return GetState() != &Passport::State_In && GetState() != &Passport::State_CommentFadeIn;
}

// 0x00767D34 (copy in the area of the inline functions; the original calls it)
// 0x00776D28 (thunk)
DECOMP_NOINLINE bool Passport::IsOutDone() const
{
    return GetState() != &Passport::State_Out && GetState() != &Passport::State_CommentFadeOut;
}

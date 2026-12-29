#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Other/dBadgeExplainWindow.h"
#include "Other/dBadgeIcon.h"
#include "Other/dInOutAnimation.h"
#include "Other/dLayout.h"
#include "Other/dSimpleCommentWindow.h"
#include "Other/dSoPaCaWindowBase.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "script/dRenderGarden.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class Group;
class Pane;
class TextBox;
} // namespace lyt
} // namespace nw
namespace script {
class IWord;
} // namespace script
struct SvPlayer;
struct SvDreamAddress;

// The passport of a player (Layout/passWin/m_psprt.arc): the profile side (prf.bclyt: country, town, name, birthday,
// registration, dream address, star sign, photo, comment) and the badge side (bdg_base.bclyt with 24 BadgeIcon and the
// BadgeExplainWindow). The menu that owns it fills it with the Set* functions. Class name from the RTTI, the state names
// from the table, all other names are ours.
// RTTI 8Passport @ 0x008CD534
// vtable 0x008F9D2C (vptr 0x008F9D34), offset_to_top 0, 11 entries
// vtable 0x008F9D60 (vptr 0x008F9D68), offset_to_top -36, 10 entries
class Passport : public ::state::Mode<Passport>, public ::SoPaCaWindowBase
{
public:
    // the animations of the profile side (m_ProfileAnims) and of the badge side (m_BadgeAnims)
    enum ProfileAnim
    {
        PROFILE_ANIM_IN,
        PROFILE_ANIM_KIND,
        PROFILE_ANIM_POS,
        PROFILE_ANIM_STAR,
        PROFILE_ANIM_CHANGE_00,
        PROFILE_ANIM_CHANGE_01,
        PROFILE_ANIM_OUT,
        PROFILE_ANIM_SELECT_OK,
        PROFILE_ANIM_IN_S,
        PROFILE_ANIM_OUT_S,
        PROFILE_ANIM_NUM,
    };
    enum BadgeAnim
    {
        BADGE_ANIM_IN,
        BADGE_ANIM_KIND,
        BADGE_ANIM_POS,
        BADGE_ANIM_CHANGE_00,
        BADGE_ANIM_CHANGE_01,
        BADGE_ANIM_SELECT_OK,
        BADGE_ANIM_OUT,
        BADGE_ANIM_NUM,
    };
    // the panes of m_Panes
    enum PaneIndex
    {
        PANE_BADGE_CURSOR,     // P_slct_00 of the badge side
        PANE_PROFILE,          // N_All of the profile side
        PANE_COMMENT,          // N_All of the comment window
        PANE_BADGE,            // N_All of the badge side
        PANE_BADGE_EXPLAIN,    // N_All of the badge explanation
        PANE_NUM,
    };
    static const s32 BADGE_NUM = 24;

    Passport(); // 0x006B12FC (name after the RTTI)
    // 0x006B1634 (deleting dtor)
    // 0x006B1644 (thunk)
    ~Passport(); // 0x006B164C slot 0x00

    void StartIn(); // 0x006B068C slot 0x0C
    // 0x00776CA0 (thunk)
    bool IsInDone() const // 0x00767CB0 slot 0x10
    {
        return !IsState(&Passport::State_In) && !IsState(&Passport::State_CommentFadeIn);
    }
    void StartOut(); // 0x006B06C4 slot 0x14
    // 0x00776D28 (thunk)
    bool IsOutDone() const // 0x00767D34 slot 0x18
    {
        return !IsState(&Passport::State_Out) && !IsState(&Passport::State_CommentFadeOut);
    }
    // 0x006B06DC (thunk)
    bool Setup(); // 0x006B06E4 slot 0x1C
    // 0x00776A0C (thunk)
    void Update() // 0x006B1030 slot 0x20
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
    void Draw(); // 0x006B05F0 slot 0x24
    // 0x006B111C (thunk)
    bool Finalize(); // 0x006B1124 slot 0x28

    // the archives are read (true: both)
    bool ReadArchive(); // 0x006B0FC8
    // only the profile side is drawn (without the cache)
    void DrawProfile(); // 0x006B06A4
    // the button of the comment is released (BsMenuPassport; its code lies in front of
    // ButtonActionControl::ResetSelectAll and falls into it)
    void ResetCommentControl(); // 0x002F7304
    // (copy for the variants of the menu) a badge is under the cursor
    bool IsBadgeSelected() const; // 0x00767C94
    // the profile side for the photo of the passport (smaller, other layer)
    void SetPhotoMode(); // 0x006B12B0

    // the contents (called by the menus)
    void SetComment(const script::IWord* comment, bool isOwn); // 0x006AD598
    void SetPosition(f32 frame); // 0x006AD5C8
    void SetBadges(const u8* levels); // 0x006AD730
    void SetCountry(const u8* country); // 0x006ADA9C
    void SetPhoto(const void* photo, bool isMale); // 0x006ADBDC
    void SetGender(bool isMale); // 0x006AE1AC
    void SetPlayerName(const void* player, bool isMayor); // 0x006AE7F8
    void SetTownName(const void* town); // 0x006AEE1C
    void SetRegistration(u32 date); // 0x006AF178
    void SetBirthday(const u8* date); // 0x006AF348
    void SetDreamAddress(const SvDreamAddress* address, bool hasAddress); // 0x006B0040
    void SetStarSign(const u8* date); // 0x006B026C

    // the states (names from the table)
    void State_Idle(); // 0x006AD9F8 Idle
    void Trans_Idle(); // 0x006AD9FC Idle
    void State_In(); // 0x006AE438 In
    void Trans_In(); // 0x006AE5B0 In
    void State_NeutralProfile(); // 0x006AFB60 NeutralProfile
    void Trans_NeutralProfile(); // 0x006AFC70 NeutralProfile
    void State_NeutralBadge(); // 0x006AE2BC NeutralBadge
    void Trans_NeutralBadge(); // 0x006AF2EC NeutralBadge
    void State_Out(); // 0x006AEA10 Out
    void Trans_Out(); // 0x006AECB4 Out
    void State_CommentFadeIn(); // 0x006AF770 CommentFadeIn
    void Trans_CommentFadeIn(); // 0x006AF8B8 CommentFadeIn
    void State_CommentFadeOut(); // 0x006AFAE4 CommentFadeOut
    void Trans_CommentFadeOut(); // 0x006AFC54 CommentFadeOut
    void State_ChangeBadge(); // 0x006AF5E8 ChangeBadge
    void Trans_ChangeBadge(); // 0x006AF7D4 ChangeBadge
    void State_ChangeProfile(); // 0x006AFE3C ChangeProfile
    void Trans_ChangeProfile(); // 0x006AFF74 ChangeProfile
    void State_PlayBadgeSelectAmime(); // 0x006B0470 PlayBadgeSelectAmime
    void Trans_PlayBadgeSelectAmime(); // 0x006B0564 PlayBadgeSelectAmime
    void State_ExplainIn(); // 0x006AE9DC ExplainIn
    void Trans_ExplainIn(); // 0x006AEC28 ExplainIn
    void State_ExplainOut(); // 0x006AF12C ExplainOut
    void Trans_ExplainOut(); // 0x0022CCCC ExplainOut
    void State_ExplainFadeIn(); // 0x006AF7A0 ExplainFadeIn
    void Trans_ExplainFadeIn(); // 0x006AF900 ExplainFadeIn
    void State_ExplainFadeOut(); // 0x006AFB2C ExplainFadeOut
    void Trans_ExplainFadeOut(); // 0x006AFC60 ExplainFadeOut

    static const Info s_StateInfos[14]; // 0x00882890

private:
    // the width of a text box is scaled so that the word fits
    void FitText(nw::lyt::TextBox* textBox, const script::IWord* word); // 0x006ADE78
    // the badge cursor and the buttons of the badges
    void UpdateBadges(); // 0x006ADEE4
    // the badge side shows its badges (m_IsBadgeSide)
    void UpdateBadgeSide(); // 0x006ADA00
    // the button to the other side (the badge side)
    void UpdateSideButton(); // 0x006AE2D4
    // the button of the comment / to the other side (the profile side)
    void UpdateProfileButtons(); // 0x006AEFAC
    // the chosen badge is put back
    void ResetBadgeCursor(); // 0x006AE708
    // the title of the dream address
    void SetDreamTitle(); // 0x006AF964
    // the buttons to the other side
    void SetupBadgeButton(); // 0x006AF49C
    void SetupProfileButton(); // 0x006AFCF0

public:
    ssys::ma::lyt::ArcResAccReader m_Reader;                // 0x002C m_psprt.arc
    ssys::ma::lyt::ArcResAccReader m_KeyReader;             // 0x0274 key16.arc
    ::Layout m_ProfileLayout;                               // 0x04BC prf
    ssys::ma::lyt::Animation m_ProfileAnims[PROFILE_ANIM_NUM];  // 0x0608
    ::Layout m_BadgeLayout;                                 // 0x0798 bdg_base
    ssys::ma::lyt::Animation m_BadgeAnims[BADGE_ANIM_NUM];  // 0x08E4
    BadgeExplainWindow m_BadgeExplain;                      // 0x09FC bdg_T
    SimpleCommentWindow m_Comment;                          // 0x0E30 key16_cmnt
    ButtonActionNode m_ProfileNodes[1];                     // 0x132C B_btn_00 of the profile side
    ButtonActionControl m_ProfileControl;                   // 0x140C
    ButtonActionNode m_BadgeNodes[1];                       // 0x14F0 B_btn_00 of the badge side
    ButtonActionControl m_BadgeControl;                     // 0x15D0
    s32 m_BadgeCursor;                                      // 0x16B4 the badge under the cursor (BADGE_NUM + 1: none)
    s32 m_ChosenBadge;                                      // 0x16B8 the badge whose explanation is open
    BadgeIcon m_Badges[BADGE_NUM];                          // 0x16BC
    nw::lyt::Pane* m_Panes[PANE_NUM];                       // 0x633C PaneIndex
    nw::lyt::Group* m_pProfileGroup;                        // 0x6350 G_inout_00
    nw::lyt::Group* m_pBadgeGroup;                          // 0x6354 G_inout_00
    bool m_IsBadgeSide;                                     // 0x6358
    bool m_HasComment;                                      // 0x6359
    s8 m_IsMale;                                            // 0x635A
    bool m_IsSideLocked;                                    // 0x635B the button to the other side takes no input
    nw::gfx::res::ResImageTexture m_PhotoTexture;           // 0x635C
    InOutAnimation m_ProfileInOut;                          // 0x6360 (the switch of the windows)
    InOutAnimation m_BadgeInOut;                            // 0x63BC
    script::RenderGarden m_CountryText;                     // 0x6418 T_cntry_00
    script::RenderGarden m_PlayerText;                      // 0x64DC T_plyr_00
    script::RenderGarden m_TownText;                        // 0x65A0 T_vill_00
    script::RenderGarden m_BirthdayText;                    // 0x6664 T_brth_00
    script::RenderGarden m_NumberText;                      // 0x6728 T_nmb_00
    script::RenderGarden m_NumberShadowText;                // 0x67EC S_nmb_00
    script::RenderGarden m_RegistrationText;                // 0x68B0 T_rgstrtion_00
    script::RenderGarden m_DreamText;                       // 0x6974 T_dream_00
    script::RenderGarden m_DreamShadowText;                 // 0x6A38 S_dream_00
};
ASSERT_OFFSET(Passport, m_Reader, 0x2C);
ASSERT_OFFSET(Passport, m_ProfileLayout, 0x4BC);
ASSERT_OFFSET(Passport, m_ProfileAnims, 0x608);
ASSERT_OFFSET(Passport, m_BadgeLayout, 0x798);
ASSERT_OFFSET(Passport, m_BadgeAnims, 0x8E4);
ASSERT_OFFSET(Passport, m_BadgeExplain, 0x9FC);
ASSERT_OFFSET(Passport, m_Comment, 0xE30);
ASSERT_OFFSET(Passport, m_ProfileNodes, 0x132C);
ASSERT_OFFSET(Passport, m_ProfileControl, 0x140C);
ASSERT_OFFSET(Passport, m_BadgeControl, 0x15D0);
ASSERT_OFFSET(Passport, m_BadgeCursor, 0x16B4);
ASSERT_OFFSET(Passport, m_Badges, 0x16BC);
ASSERT_OFFSET(Passport, m_Panes, 0x633C);
ASSERT_OFFSET(Passport, m_IsBadgeSide, 0x6358);
ASSERT_OFFSET(Passport, m_PhotoTexture, 0x635C);
ASSERT_OFFSET(Passport, m_ProfileInOut, 0x6360);
ASSERT_OFFSET(Passport, m_CountryText, 0x6418);
ASSERT_OFFSET(Passport, m_DreamShadowText, 0x6A38);
ASSERT_SIZE(Passport, 0x6AFC);

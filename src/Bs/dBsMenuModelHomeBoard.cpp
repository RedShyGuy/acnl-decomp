#include "Bs/dBsMenuModelHomeBoard.h"

#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsMenuRoomMgr.h"
#include "Bs/dBsMenuTab.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "demo/demo_Api.h"
#include "font/dMgr.h"
#include "netgame/dGameFunctions.h"
#include "nn/gxlow/CTR/CTR_Api.h"
#include "nw/gfx/res/gfx_ResTexture.h"
#include "nw/lyt/lyt_Material.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_Picture.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dPaneVisible.h"
#include "Photo/dMgr.h"
#include "script/dPhrase.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "script/dWordNumDigit.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"

// (game code that is not decompiled yet; names after the addresses) the model homes of the showcase
const u8* Func71E300(const u8* section, u32 index); // 0x0071E300
// the home is marked as favorite by this player
bool Func720970(const u8* house); // 0x00720970
// the home is marked as favorite by a player (the trash button then only erases after a confirmation)
bool Func720930(const u8* house); // 0x00720930
// the favorite mark is removed / set; another one can be set; the number of marks still possible
void Func537A04(const u8* house); // 0x00537A04
void Func537F28(const u8* house); // 0x00537F28
bool Func5379D4(); // 0x005379D4
s32 Func537D84(); // 0x00537D84
// the HHA evaluation has a theme
bool Func70FA0C(const SvHhaEvaluation* evaluation); // 0x0070FA0C
// the photo of the player is set
bool Func75EBE0(const void* photo); // 0x0075EBE0

namespace {
// the command cache size of the layout
const u32 CMD_CACHE_SIZE = 0x5800;
// the layer of the board
const u8 LAYER = 145;
// the hand cursor of the control
const s32 CONTROL_CURSOR_TIMER = 7;
// the frames of exb_doc_kind_icon (gender, favorite) and of exb_doc_ng / exb_doc_pos_btn
const f32 ICON_MALE = 0.0f;
const f32 ICON_FEMALE = 1.0f;
const f32 ICON_NOT_FAVORITE = 3.0f;
const f32 ICON_FAVORITE = 4.0f;
const f32 FRAME_DISABLED = 0.0f;
const f32 FRAME_ENABLED = 1.0f;
// the catalog of the furniture order (BsMenuMgr::OpenCatalog)
const u32 CATALOG_ORDER = 4;
// the demo order checked before a button counts
const demo::OrderID ORDER_ISLAND_FORCE_LEAVE = static_cast<demo::OrderID>(8);
// the tries of demo::MakeOrderIslandForceLeaveThink
const u32 LEAVE_COUNT = 5;
// the player slot of the favorite mark (4: none)
const u32 HOUSE_FAVORITE_PLAYER = 0x7DD7;
const u8 FAVORITE_PLAYER_NONE = 4;
// the date of the last update of the home (year, month, day)
const u32 HOUSE_UPDATE_DATE = 0x7DCC;
// the player of the home in its data
const u32 HOUSE_PLAYER = 0x1238;
// the photo (RGB8): its size and dimensions
const u32 PHOTO_SIZE = 0x6000;
const s32 PHOTO_HEIGHT = 128;
const s32 PHOTO_WIDTH = 64;
// the button shows the passport of the player (WordFix<9> number of Func56DE5C)
const s32 NAME_WORD_KIND = 4;
// the HHA points (WordNumDigit)
const u32 POINTS_DIGITS = 10;
const u32 POINTS_ARG_3 = 4;
// the themes of the HHA in STR_Select_SPnpc
const u32 HHA_THEME_FIRST = 33;
const u32 HHA_THEME_INDEX = 17;

// (inline) a message of SYS_2D_UI
template <u32 N>
DECOMP_ALWAYS_INLINE void ReadUiWord(script::WordFix<N>* word, u32 label)
{
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(word, "SYS_2D_UI", label, 0);
    script::UiMgr::s_pInstance->End();
}

// (inline) the control is busy with a chosen button (the original asks IsSelectOkDone twice)
DECOMP_ALWAYS_INLINE bool IsControlBusy(ButtonActionControl& control)
{
    return control.IsSelectOkDone() || control.IsSelectOkDone() || control.IsSelectOkOngoing();
}

// (inline) the button is shown as not pressed
DECOMP_ALWAYS_INLINE void ShowReleased(ButtonActionNode& node)
{
    node.m_IsPressed = false;
    node.Animate(node.m_TouchOk, false);
    node.Animate(node.m_SelectOk, node.m_IsPressed);
}
} // namespace

// 0x00950EA4
u8 BsMenuModelHomeBoard::s_IsCloseRequested;
// 0x00950EAC
const char* BsMenuModelHomeBoard::s_ButtonPanes[BUTTON_NUM] = {"B_btn_00", "B_btn_01", "B_trush_00"};
// 0x00950EB8
const char* BsMenuModelHomeBoard::s_ButtonGroups[BUTTON_NUM] = {"G_btn_00", "G_btn_01", "G_trush_00"};
// 0x00950EC4
const char* BsMenuModelHomeBoard::s_IconGroups[BUTTON_NUM] = {"G_icon_00", "G_icon_01", "G_trush_00"};
// 0x00950ED0
const char* BsMenuModelHomeBoard::s_ButtonTextBoxes[BUTTON_NUM] = {"T_btn_00", "T_btn_01", "T_lock_other"};
// 0x00950EDC
const char* BsMenuModelHomeBoard::s_InfoTextBoxes[INFO_TEXT_NUM] = {"T_owner_00", "T_vill_00", "T_plyr_00",
                                                                     "T_hrpt_00", "T_update_00"};
// 0x0098D600
u8 BsMenuModelHomeBoard::s_PhotoBuffer[0x6000];

// 0x00852B78
const BsMenuModelHomeBoard::Info BsMenuModelHomeBoard::s_StateInfos[17] = {
    {"Board in", &BsMenuModelHomeBoard::Trans_BoardIn, &BsMenuModelHomeBoard::State_BoardIn},
    {"Board out", &BsMenuModelHomeBoard::Trans_BoardOut, &BsMenuModelHomeBoard::State_BoardOut},
    {"Button in", &BsMenuModelHomeBoard::Trans_ButtonIn, &BsMenuModelHomeBoard::State_ButtonIn},
    {"Button Out", &BsMenuModelHomeBoard::Trans_ButtonOut, &BsMenuModelHomeBoard::State_ButtonOut},
    {"処理待ち", &BsMenuModelHomeBoard::Trans_Wait, &BsMenuModelHomeBoard::State_Wait},
    {"DIALOG in", &BsMenuModelHomeBoard::Trans_FavoriteIn, &BsMenuModelHomeBoard::State_FavoriteIn},
    {"DIALOG待ち", &BsMenuModelHomeBoard::Trans_FavoriteWait, &BsMenuModelHomeBoard::State_FavoriteWait},
    {"DIALOG out", &BsMenuModelHomeBoard::Trans_FavoriteOut, &BsMenuModelHomeBoard::State_FavoriteOut},
    {"DIALOG in", &BsMenuModelHomeBoard::Trans_EraseIn, &BsMenuModelHomeBoard::State_EraseIn},
    {"DIALOG待ち", &BsMenuModelHomeBoard::Trans_EraseWait, &BsMenuModelHomeBoard::State_EraseWait},
    {"DIALOG out", &BsMenuModelHomeBoard::Trans_EraseOut, &BsMenuModelHomeBoard::State_EraseOut},
    {"DIALOG in", &BsMenuModelHomeBoard::Trans_CannotEraseIn, &BsMenuModelHomeBoard::State_CannotEraseIn},
    {"DIALOG待ち", &BsMenuModelHomeBoard::Trans_CannotEraseWait, &BsMenuModelHomeBoard::State_CannotEraseWait},
    {"注文生成", &BsMenuModelHomeBoard::Trans_CreateOrder, &BsMenuModelHomeBoard::State_CreateOrder},
    {"注文待ち", &BsMenuModelHomeBoard::Trans_WaitOrder, &BsMenuModelHomeBoard::State_WaitOrder},
    {"パス生成", &BsMenuModelHomeBoard::Trans_CreatePass, &BsMenuModelHomeBoard::State_CreatePass},
    {"パス待ち", &BsMenuModelHomeBoard::Trans_WaitPass, &BsMenuModelHomeBoard::State_WaitPass},
};

// 0x007F1C8C
template oml::framework::Process* oml::framework::Process::Create<BsMenuModelHomeBoard>();

// 0x00313B58 (name is ours)
void BsMenuModelHomeBoard::SetupHouse()
{
    m_HouseIndex = BsMenuMgr::s_Unknown950D80;
    m_Section = BsMenuMgr::s_Unknown950D40;
    void* showcase = Func537D80();
    Func71E484(showcase, m_Section);
    const u32 index = m_HouseIndex;
    m_pHouse = Func71E300(Func71E484(showcase, m_Section), index);
    m_pPlayer = reinterpret_cast<const SvPlayer*>(m_pHouse + HOUSE_PLAYER);
    SetupInfoTexts();
    for (s32 i = 0; i < BUTTON_NUM; i++) {
        script::RenderGardenFit& text = m_ButtonTexts[i];
        nw::lyt::TextBox* textBox = m_Layout.FindTextBox(s_ButtonTextBoxes[i]);
        text.SetTextBoxes(textBox, NULL);
        text.m_FontSize = textBox->GetFontSize();
    }
    SetupPhoto();
    script::WordFix<41> word;
    // the gender of the player
    const f32 genderFrame = (m_pPlayer->playerInfo.playerData.gender & 1) ? ICON_FEMALE : ICON_MALE;
    nw::lyt::Group* group = m_Layout.FindGroup(s_IconGroups[0]);
    m_Layout.BindAnimation(&m_IconAnims[0], group, false);
    m_IconAnims[0].SetFrame(genderFrame);
    m_Layout.ssys::ma::lyt::Layout::Animate();
    m_Layout.UnbindAnimation(&m_IconAnims[0], group, false);
    ReadUiWord(&word, SYS_2D_UI_SHOWCASE_LOOK_AT_PROFILE);
    m_ButtonTexts[BUTTON_PROFILE].SetTextFit(&word);
    bool isOrderShown;
    if (m_HasCloseButton) {
        f32 frame;
        u32 label;
        if (m_pHouse[HOUSE_FAVORITE_PLAYER] == FAVORITE_PLAYER_NONE || Func720970(m_pHouse)) {
            if (Func720970(m_pHouse)) {
                m_IsFavorite = 1;
                frame = ICON_FAVORITE;
                label = SYS_2D_UI_SHOWCASE_UNFAVORITE;
            } else {
                frame = ICON_NOT_FAVORITE;
                label = SYS_2D_UI_SHOWCASE_MARK_FAVORITE;
                m_IsFavorite = 0;
            }
            m_IsFavoriteOfOther = 0;
            group = m_Layout.FindGroup(s_IconGroups[1]);
            m_Layout.BindAnimation(&m_IconAnims[1], group, false);
            m_IconAnims[1].SetFrame(frame);
            m_Layout.ssys::ma::lyt::Layout::Animate();
            m_Layout.UnbindAnimation(&m_IconAnims[1], group, false);
            isOrderShown = true;
            ReadUiWord(&word, label);
            m_ButtonTexts[BUTTON_ORDER].SetTextFit(&word);
        } else {
            // another player of the town marked it
            m_IsFavorite = 0;
            m_IsFavoriteOfOther = 1;
            const SvPlayer* other = netgame::Func3038EC(m_pHouse[HOUSE_FAVORITE_PLAYER]);
            isOrderShown = false;
            script::WordFix<9> name;
            Func56DE5C(&name, NAME_WORD_KIND);
            MakePlayerName(&name, other->playerInfo.playerData.playerName, other->playerInfo.playerData.gender & 1);
            script::UiMgr::s_pInstance->Begin(NULL);
            script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(name, 0);
            script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_SHOWCASE_FAVORITE_OF, 0);
            script::UiMgr::s_pInstance->End();
            m_ButtonTexts[BUTTON_TRASH].SetTextFit(&word);
        }
    } else {
        group = m_Layout.FindGroup(s_IconGroups[1]);
        m_Layout.BindAnimation(&m_IconAnims[1], group, false);
        m_IconAnims[1].SetFrame(0.0f);
        m_Layout.ssys::ma::lyt::Layout::Animate();
        m_Layout.UnbindAnimation(&m_IconAnims[1], group, false);
        ReadUiWord(&word, SYS_2D_UI_SHOWCASE_ORDER_FURNITURE);
        m_ButtonTexts[BUTTON_ORDER].SetTextFit(&word);
        isOrderShown = true;
    }
    SetFlagVisible(m_Layout.FindPane("N_btn_01"), isOrderShown);
    m_Nodes[BUTTON_ORDER].m_IsActive = isOrderShown;
}

// 0x00314BCC (name is ours)
void BsMenuModelHomeBoard::SetupInfoTexts()
{
    for (s32 i = 0; i < INFO_TEXT_NUM; i++) {
        script::RenderGardenFit& text = m_InfoTexts[i];
        nw::lyt::TextBox* textBox = m_Layout.FindTextBox(s_InfoTextBoxes[i]);
        text.SetTextBoxes(textBox, NULL);
        text.m_FontSize = textBox->GetFontSize();
    }
    script::WordFix<16> owner;
    ReadUiWord(&owner, SYS_2D_UI_SHOWCASE_OWNER);
    m_InfoTexts[0].SetTextFit(&owner);
    // the town
    script::WordFix<9> town;
    MakeTownName(&town, &m_pPlayer->playerInfo.townData);
    script::WordFix<19> townText;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetWord2BC(town, 0);
    script::UiMgr::s_pInstance->ReadWord(&townText, "SYS_2D_UI", SYS_2D_UI_SHOWCASE_TOWN, 0);
    script::UiMgr::s_pInstance->End();
    m_InfoTexts[1].SetTextFit(&townText);
    // the player
    script::WordFix<9> name;
    Func56DE5C(&name, NAME_WORD_KIND);
    MakePlayerName(&name, m_pPlayer->playerInfo.playerData.playerName, m_pPlayer->playerInfo.playerData.gender & 1);
    script::WordFix<19> nameText;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(name, 0);
    script::UiMgr::s_pInstance->ReadWord(&nameText, "SYS_2D_UI", SYS_2D_UI_SHOWCASE_PLAYER, 0);
    script::UiMgr::s_pInstance->End();
    m_InfoTexts[2].SetTextFit(&nameText);
    // the HHA points (with the theme)
    script::WordNumDigit points;
    points.Func312CD4(m_pPlayer->hhaHouse.hhaHousePoints, POINTS_DIGITS, POINTS_DIGITS, POINTS_ARG_3);
    script::WordFix<50> pointsText;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetTag4_6(points, 0);
    if (Func70FA0C(&m_pPlayer->hhaHouse)) {
        script::WordFix<30> theme;
        script::UiMgr::s_pInstance->ReadWord(&theme, "STR_Select_SPnpc",
                                             m_pPlayer->hhaHouse.currentHouseTheme + HHA_THEME_FIRST, 0);
        script::UiMgr::s_pInstance->GetPhrase()->SetTag5_32(theme, HHA_THEME_INDEX);
        script::UiMgr::s_pInstance->ReadWord(&pointsText, "SYS_2D_UI", SYS_2D_UI_SHOWCASE_HHA_THEME_POINTS, 0);
    } else {
        script::UiMgr::s_pInstance->ReadWord(&pointsText, "SYS_2D_UI", SYS_2D_UI_SHOWCASE_HHA_POINTS, 0);
    }
    script::UiMgr::s_pInstance->End();
    m_InfoTexts[3].SetTextFit(&pointsText);
    // the date of the last update (year in the low half, then month and day)
    const u32 date = *reinterpret_cast<const u32*>(m_pHouse + HOUSE_UPDATE_DATE);
    script::WordFix<40> dateText;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->GetPhrase()->SetTag4_13(static_cast<u16>(date), 0);
    script::UiMgr::s_pInstance->GetPhrase()->SetMonth(static_cast<u8>(date >> 16), 0);
    script::UiMgr::s_pInstance->GetPhrase()->SetDay(date >> 24, 0);
    script::UiMgr::s_pInstance->ReadWord(&dateText, "SYS_2D_UI", SYS_2D_UI_SHOWCASE_UPDATED, 0);
    script::UiMgr::s_pInstance->End();
    m_InfoTexts[4].SetTextFit(&dateText);
}

// 0x0031552C (name is ours)
void BsMenuModelHomeBoard::Close()
{
    s_IsCloseRequested = 1;
    if (state::Mode<BsMenuModelHomeBoard>::GetState() == &BsMenuModelHomeBoard::State_BoardIn) {
        Change(&BsMenuModelHomeBoard::State_BoardOut);
        return;
    }
    if (state::Mode<BsMenuModelHomeBoard>::GetState() != &BsMenuModelHomeBoard::State_Wait) {
        return;
    }
    BsHandCursor* cursor = BsMenuMgr::Get()->m_pBsHandCursor;
    cursor->m_Unknown0x4D7 = true;
    cursor->Disable();
    if (m_HasCloseButton == 1) {
        Change(&BsMenuModelHomeBoard::State_ButtonOut);
    } else {
        Change(&BsMenuModelHomeBoard::State_BoardOut);
    }
    m_Control.ResetSelectAll();
    m_Control.UnselectActive();
    m_Control.ButtonActionControl::Reset();
    m_Control.m_Flags |= ButtonActionControl::DISABLED;
    m_Control.ButtonActionControl::Update();
}

// 0x003156B0 (name from the table)
void BsMenuModelHomeBoard::State_BoardIn()
{
    if (!m_InAnim.IsDone()) {
        m_InAnim.IncreaseFrame();
        return;
    }
    m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    Change(m_HasCloseButton == 1 ? &BsMenuModelHomeBoard::State_ButtonIn : &BsMenuModelHomeBoard::State_Wait);
}

// 0x0031572C (name from the table)
void BsMenuModelHomeBoard::Trans_BoardIn()
{
    if (m_IsIn != 0) {
        // the board was going out: it comes back from where it is
        const f32 frame = m_OutAnim.m_Frame;
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
        m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
        m_InAnim.ssys::ma::lyt::FrameCtrl::SetFrame(m_InAnim.m_FrameCount - frame);
    } else {
        m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
        m_InAnim.ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
    }
    if (!m_HasCloseButton) {
        BsMenuMgr::Get()->m_pBsHandCursor->Disable();
    }
    m_IsIn = 0;
    m_IsShown = 1;
}

// 0x00315840 (name from the table)
void BsMenuModelHomeBoard::State_BoardOut()
{
    if (!m_OutAnim.IsDone()) {
        m_OutAnim.IncreaseFrame();
        return;
    }
    m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
    m_IsShown = 0;
    m_IsIn = 0;
    if (m_HasCloseButton == 1) {
        if (m_IsProfileRequested == 0) {
            BsMenuMgr::s_Unknown950D37 = 1;
        }
    } else if (s_IsCloseRequested == 0) {
        // the catalog or the passport
        if (m_IsProfileRequested == 1) {
            Change(&BsMenuModelHomeBoard::State_CreatePass);
        } else {
            Change(&BsMenuModelHomeBoard::State_CreateOrder);
        }
        return;
    }
    BsMenuMgr::Get()->m_pBsHandCursor->m_Unknown0x4D7 = false;
    StopSelf();
}

// 0x0031594C (name from the table)
void BsMenuModelHomeBoard::State_ButtonIn()
{
    if (m_Button.m_Control.IsBusy()) {
        return;
    }
    if (s_IsCloseRequested != 0) {
        // (a transition, not a state: nothing changes; as in the original)
        Change(&BsMenuModelHomeBoard::Trans_ButtonOut);
    } else {
        Change(&BsMenuModelHomeBoard::State_Wait);
    }
}

// 0x00315B48 (name from the table)
void BsMenuModelHomeBoard::Trans_BoardOut()
{
    if (m_IsIn == 1) {
        m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
        m_OutAnim.ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
    } else {
        // the board was coming in: it goes back from where it is
        const f32 frame = m_InAnim.m_Frame;
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
        m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
        m_OutAnim.ssys::ma::lyt::FrameCtrl::SetFrame(m_OutAnim.m_FrameCount - frame);
    }
    m_Control.m_Flags |= ButtonActionControl::DISABLED;
    m_IsIn = 1;
}

// 0x00315D0C (name from the table)
void BsMenuModelHomeBoard::Trans_ButtonIn()
{
    m_Button.m_Control.StartIn();
}

// 0x00315D18 (name from the table)
void BsMenuModelHomeBoard::State_Wait()
{
    if (s_IsCloseRequested != 0) {
        BsHandCursor* cursor = BsMenuMgr::Get()->m_pBsHandCursor;
        cursor->m_Unknown0x4D7 = true;
        cursor->Disable();
        if (m_HasCloseButton == 1) {
            Change(&BsMenuModelHomeBoard::State_ButtonOut);
        } else {
            Change(&BsMenuModelHomeBoard::State_BoardOut);
        }
        return;
    }
    ButtonActionControl& control = m_Control;
    if ((control.IsSelectOkDone() || control.IsSelectOkOngoing()) && m_DecideState == 0) {
        u8 state;
        if (m_HasCloseButton == 1) {
            state = 0;
        } else if (demo::CheckOrder(ORDER_ISLAND_FORCE_LEAVE, false)) {
            state = 2;
        } else if (Func5C382C() && m_LeaveCount != 0) {
            m_LeaveCount--;
            demo::MakeOrderIslandForceLeaveThink();
            state = 0;
        } else {
            state = 1;
        }
        m_DecideState = state;
        if (state == 1) {
            Change(&BsMenuModelHomeBoard::State_Wait);
            return;
        }
    }
    if (m_HasCloseButton == 1 && m_Button.m_Control.IsSelectOkDone()) {
        if (m_Button.m_Control.GetDecidedIndex() != 0) {
            return;
        }
        // the close button
        control.UnselectActive();
        control.ButtonActionControl::Reset();
        control.m_Flags |= ButtonActionControl::DISABLED;
        BsMenuMgr::s_Unknown950D38 = 1;
        BsHandCursor* cursor = BsMenuMgr::Get()->m_pBsHandCursor;
        cursor->m_Unknown0x4D7 = true;
        cursor->Disable();
        if (m_HasCloseButton == 1) {
            Change(&BsMenuModelHomeBoard::State_ButtonOut);
        } else {
            Change(&BsMenuModelHomeBoard::State_BoardOut);
        }
        return;
    }
    if (!control.IsSelectOkDone()) {
        return;
    }
    if (!(m_HasCloseButton == 1 || (m_HasCloseButton == 0 && m_DecideState != 0))) {
        return;
    }
    const s32 index = control.GetPressedIndex();
    ButtonActionControl& button = m_Button.m_Control;
    button.UnselectActive();
    static_cast<ButtonActionControl&>(button).Reset();
    button.m_Flags |= ButtonActionControl::DISABLED;
    if (index == BUTTON_PROFILE) {
        m_IsProfileRequested = 1;
        if (m_HasCloseButton == 1) {
            Change(&BsMenuModelHomeBoard::State_ButtonOut);
        } else {
            Change(&BsMenuModelHomeBoard::State_BoardOut);
        }
    } else if (index == BUTTON_ORDER) {
        if (m_HasCloseButton == 1) {
            m_IsMarking = m_IsFavorite == 1 ? 0 : 1;
            m_DialogStep = 0;
            Change(&BsMenuModelHomeBoard::State_FavoriteIn);
        } else {
            Change(&BsMenuModelHomeBoard::State_BoardOut);
        }
        m_IsProfileRequested = 0;
    } else if (index == BUTTON_TRASH) {
        m_DialogStep = 0;
        if (m_IsFavorite == 1 || m_IsFavoriteOfOther == 1) {
            Change(&BsMenuModelHomeBoard::State_CannotEraseIn);
        } else {
            Change(&BsMenuModelHomeBoard::State_EraseIn);
        }
    }
}

// 0x00316130 (name from the table)
void BsMenuModelHomeBoard::State_ButtonOut()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuModelHomeBoard::State_BoardOut);
    }
}

// 0x00316164 (name from the table)
void BsMenuModelHomeBoard::State_CreateOrder()
{
    if (BsMenuMgr::OpenCatalog(CATALOG_ORDER)) {
        Change(&BsMenuModelHomeBoard::State_WaitOrder);
    }
}

// 0x00316194 (name from the table)
void BsMenuModelHomeBoard::State_WaitOrder()
{
    if (BsMenuMgr::s_Unknown950D23 != 0) {
        Change(&BsMenuModelHomeBoard::State_BoardIn);
    }
}

// 0x003161C4 (name from the table)
void BsMenuModelHomeBoard::Trans_Wait()
{
    if (m_IsMenuBlocked == 0) {
        m_Control.ButtonActionControl::Reset();
        m_Control.ResetSelectAll();
    }
    if (m_IsMenuBlocked != 0) {
        m_Control.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    if (m_HasCloseButton == 1) {
        m_Button.m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
    } else if (demo::CheckOrder(ORDER_ISLAND_FORCE_LEAVE, false)) {
        demo::EndIslandForceLeaveThink(0);
    }
    m_IsIn = 1;
    m_DecideState = 0;
    m_LeaveCount = LEAVE_COUNT;
}

// 0x0031627C (name from the table)
void BsMenuModelHomeBoard::Trans_ButtonOut()
{
    m_Button.m_Control.StartOut();
    m_Button.m_Control.SetButtonDisabled(0, true);
    m_Control.m_Flags |= ButtonActionControl::DISABLED;
    m_Control.UnselectActive();
    m_Control.ButtonActionControl::Reset();
}

// 0x003162CC (name from the table)
void BsMenuModelHomeBoard::Trans_CreateOrder()
{
    // empty (in the original too)
}

// 0x003162D0 (name from the table)
void BsMenuModelHomeBoard::Trans_WaitOrder()
{
    // empty (in the original too)
}

// 0x003162D4 (name from the table)
void BsMenuModelHomeBoard::State_CreatePass()
{
    if (BsMenuMgr::OpenNextPassportForGhost(m_pPlayer)) {
        Change(&BsMenuModelHomeBoard::State_WaitPass);
    }
}

// 0x0031630C (name from the table)
void BsMenuModelHomeBoard::State_WaitPass()
{
    if (BsMenuMgr::s_Unknown950D2B == 0) {
        return;
    }
    BsMenuMgr::s_Unknown950D2B = 0;
    Change(&BsMenuModelHomeBoard::State_BoardIn);
}

// 0x00316344 (name from the table)
void BsMenuModelHomeBoard::Trans_CreatePass()
{
    // empty (in the original too)
}

// 0x00316348 (name from the table)
void BsMenuModelHomeBoard::Trans_WaitPass()
{
    // empty (in the original too)
}

// 0x0031634C (name from the table)
void BsMenuModelHomeBoard::State_EraseIn()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        Change(&BsMenuModelHomeBoard::State_EraseWait);
    }
}

// 0x00316378 (name from the table)
void BsMenuModelHomeBoard::Trans_EraseIn()
{
    // the steps: erase (ask, confirm), block (ask, confirm); the original copies the tables to the stack
    const s32 messages[6] = {SYS_2D_UI_SHOWCASE_ERASE_ASK,   SYS_2D_UI_SHOWCASE_ERASE_CONFIRM,
                             SYS_2D_UI_SHOWCASE_BLOCK_ASK,   SYS_2D_UI_SHOWCASE_BLOCK_CONFIRM,
                             SYS_2D_UI_SHOWCASE_ERASE_ASK,   SYS_2D_UI_SHOWCASE_ERASE_CONFIRM};
    const s32 leftLabels[6] = {SYS_2D_UI_SHOWCASE_ERASE_NO,  SYS_2D_UI_SHOWCASE_ERASE_NO, SYS_2D_UI_SHOWCASE_BLOCK_NO,
                               SYS_2D_UI_SHOWCASE_BLOCK_NO,  SYS_2D_UI_SHOWCASE_ERASE_NO, SYS_2D_UI_SHOWCASE_ERASE_NO};
    const s32 rightLabels[6] = {SYS_2D_UI_SHOWCASE_ERASE_YES, SYS_2D_UI_SHOWCASE_ERASE_YES, SYS_2D_UI_SHOWCASE_BLOCK_YES,
                                SYS_2D_UI_SHOWCASE_BLOCK_YES, SYS_2D_UI_SHOWCASE_ERASE_YES, SYS_2D_UI_SHOWCASE_ERASE_YES};
    const SeID okSes[6] = {SE_SYS_EXH_FAVORITE_ON_OK, SE_SYS_TOUR_MEDAL_ROLL, SE_SYS_EXH_FAVORITE_ON_OK,
                           SE_SYS_TOUR_MEDAL_ROLL_F,  SE_SYS_EXH_FAVORITE_ON_OK, SE_SYS_TOUR_MEDAL_ROLL};
    const u8 step = m_DialogStep;
    u32 index;
    if (m_IsFavorite == 1 && step < 2) {
        index = step + 4;
    } else {
        index = step;
    }
    CommonDialogArg& arg = g_CommonDialogArg;
    arg.labels[0] = messages[index];
    arg.labels[1] = leftLabels[index];
    arg.labels[3] = rightLabels[index];
    arg.kind = 1;
    arg.pFile = "SYS_2D_UI";
    arg.isCentered = true;
    arg.isLast = false;
    arg.isIconShown = false;
    arg.pPerson = &m_pPlayer->playerInfo;
    arg.okSe = okSes[index];
    s32 wordKind;
    if (step != 0) {
        wordKind = CommonDialogArg::WORD_KIND_NONE;
    } else {
        m_Control.m_Flags |= ButtonActionControl::DISABLED;
        if (m_HasCloseButton == 1) {
            m_Button.m_Control.m_Flags |= ButtonActionControl::DISABLED;
        }
        wordKind = CommonDialogArg::WORD_KIND_PERSON;
    }
    arg.wordKind = wordKind;
    BsMenuMgr::Func6D406C(true);
    m_DialogResult = 2;
    BsMenuMgr::s_Result = BsMenuMgr::RESULT_NONE;
}

// 0x003164DC (name from the table)
void BsMenuModelHomeBoard::State_EraseOut()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        return;
    }
    const u8 step = m_DialogStep;
    if (m_DialogResult != 0) {
        if (step == 4) {
            BsMenuMgr::s_Unknown950D38 = 1;
            Change(&BsMenuModelHomeBoard::State_ButtonOut);
            return;
        }
        if (step == 2 && Func720930(m_pHouse)) {
            BsMenuMgr::s_Unknown950D38 = 1;
            Change(&BsMenuModelHomeBoard::State_ButtonOut);
            return;
        }
        Change(&BsMenuModelHomeBoard::State_EraseIn);
        return;
    }
    if (step >= 2) {
        BsMenuMgr::s_Unknown950D38 = 1;
        Change(&BsMenuModelHomeBoard::State_ButtonOut);
        return;
    }
    Change(&BsMenuModelHomeBoard::State_Wait);
}

// 0x00316594 (name from the table)
void BsMenuModelHomeBoard::Trans_EraseOut()
{
    // empty (in the original too)
}

// 0x00316598 (name from the table)
void BsMenuModelHomeBoard::State_EraseWait()
{
    const u8 result = BsMenuMgr::s_Result;
    m_DialogResult = result;
    if (result == 2) {
        return;
    }
    g_CommonDialogArg.isLast = true;
    if (result == 0) {
        BsCommonDialog::GetInstance()->CloseLater();
        Change(&BsMenuModelHomeBoard::State_EraseOut);
        return;
    }
    if (m_DialogStep == 1) {
        BsMenuTab::s_Flags |= BsMenuTab::FLAG_ERASE_HOUSE;
    } else if (m_DialogStep == 3) {
        BsMenuTab::s_Flags |= BsMenuTab::FLAG_BLOCK_PLAYER;
    }
    BsCommonDialog::GetInstance()->CloseLater();
    Change(&BsMenuModelHomeBoard::State_EraseOut);
    m_DialogStep++;
}

// 0x003166B8 (name from the table)
void BsMenuModelHomeBoard::State_FavoriteIn()
{
    if (BsCommonDialog::GetInstance() == NULL) {
        return;
    }
    if (m_DialogStep == 0) {
        Change(&BsMenuModelHomeBoard::State_FavoriteWait);
        return;
    }
    if (m_DialogStep != 1) {
        return;
    }
    // the result is shown: the mark and the button change
    script::WordFix<41> word;
    f32 frame;
    u32 label;
    if (m_IsMarking == 1) {
        if (!Func5379D4()) {
            g_CommonDialogArg.isLast = true;
            m_Control.UnselectActive();
            m_Control.ButtonActionControl::Reset();
            Change(&BsMenuModelHomeBoard::State_FavoriteWait);
            return;
        }
        m_IsFavorite = 1;
        Func537F28(m_pHouse);
        frame = ICON_FAVORITE;
        label = SYS_2D_UI_SHOWCASE_UNFAVORITE;
    } else {
        m_IsFavorite = 0;
        Func537A04(m_pHouse);
        frame = ICON_NOT_FAVORITE;
        label = SYS_2D_UI_SHOWCASE_MARK_FAVORITE;
    }
    nw::lyt::Group* group = m_Layout.FindGroup(s_IconGroups[1]);
    m_Layout.BindAnimation(&m_IconAnims[1], group, false);
    m_IconAnims[1].SetFrame(frame);
    m_Layout.ssys::ma::lyt::Layout::Animate();
    m_Layout.UnbindAnimation(&m_IconAnims[1], group, false);
    ReadUiWord(&word, label);
    m_ButtonTexts[BUTTON_ORDER].SetTextFit(&word);
    g_CommonDialogArg.isLast = true;
    Change(&BsMenuModelHomeBoard::State_FavoriteWait);
}

// 0x00316AA4 (name from the table)
void BsMenuModelHomeBoard::State_CannotEraseIn()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        Change(&BsMenuModelHomeBoard::State_CannotEraseWait);
    }
}

// 0x00316AD0 (name from the table)
void BsMenuModelHomeBoard::Trans_EraseWait()
{
    // empty (in the original too)
}

// 0x00316AD4 (name from the table)
void BsMenuModelHomeBoard::Trans_FavoriteIn()
{
    if (m_DialogStep != 0) {
        return;
    }
    CommonDialogArg& arg = g_CommonDialogArg;
    arg.kind = 1;
    arg.pFile = "SYS_2D_UI";
    if (m_IsFavorite != 0) {
        arg.okSe = SE_SYS_EXH_FAVORITE_OFF;
        arg.wordKind = CommonDialogArg::WORD_KIND_PERSON;
        arg.labels[3] = SYS_2D_UI_SHOWCASE_UNFAVORITE_YES;
        arg.labels[1] = SYS_2D_UI_SHOWCASE_UNFAVORITE_NO;
        arg.labels[0] = SYS_2D_UI_SHOWCASE_UNFAVORITE_ASK;
    } else {
        arg.labels[3] = SYS_2D_UI_SHOWCASE_FAVORITE_YES;
        arg.labels[0] = SYS_2D_UI_SHOWCASE_FAVORITE_ASK;
        arg.labels[1] = SYS_2D_UI_SHOWCASE_FAVORITE_NO;
        arg.number = Func537D84();
        arg.okSe = SE_SYS_EXH_FAVORITE_ON;
        arg.wordKind = CommonDialogArg::WORD_KIND_PERSON_NUMBER;
    }
    arg.isCentered = true;
    arg.isLast = false;
    arg.isIconShown = false;
    arg.pPerson = &m_pPlayer->playerInfo;
    BsMenuMgr::Func6D406C(true);
    m_Control.m_Flags |= ButtonActionControl::DISABLED;
    if (m_HasCloseButton == 1) {
        m_Button.m_Control.m_Flags |= ButtonActionControl::DISABLED;
    }
}

// 0x00316C78 (name from the table)
void BsMenuModelHomeBoard::Trans_CannotEraseIn()
{
    CommonDialogArg& arg = g_CommonDialogArg;
    arg.labels[0] = m_IsFavorite == 1 ? SYS_2D_UI_SHOWCASE_ERASE_FAVORITE : SYS_2D_UI_SHOWCASE_ERASE_FAVORED_BY_OTHER;
    arg.labels[3] = SYS_2D_UI_BUTTON_OK;
    arg.kind = 0;
    arg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
    arg.pFile = "SYS_2D_UI";
    arg.isCentered = true;
    arg.isLast = true;
    arg.isIconShown = false;
    arg.wordKind = CommonDialogArg::WORD_KIND_NONE;
    BsMenuMgr::Func6D406C(true);
    m_Control.m_Flags |= ButtonActionControl::DISABLED;
    if (m_HasCloseButton == 1) {
        m_Button.m_Control.m_Flags |= ButtonActionControl::DISABLED;
    }
    m_DialogResult = 2;
    BsMenuMgr::s_Result = BsMenuMgr::RESULT_NONE;
}

// 0x00316DF4 (name from the table)
void BsMenuModelHomeBoard::State_FavoriteOut()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        return;
    }
    if (m_DialogResult != 1) {
        Change(&BsMenuModelHomeBoard::State_Wait);
        return;
    }
    // the result of the favorite mark
    BsMenuMgr::Func6D32D0();
    CommonDialogArg& arg = g_CommonDialogArg;
    arg.kind = 0;
    arg.pFile = "SYS_2D_UI";
    arg.isCentered = true;
    arg.isLast = false;
    arg.isIconShown = false;
    arg.pPerson = &m_pPlayer->playerInfo;
    if (m_IsMarking == 1) {
        if (Func5379D4()) {
            arg.labels[0] = SYS_2D_UI_SHOWCASE_FAVORITE_ADDED;
            arg.labels[3] = SYS_2D_UI_BUTTON_OK;
            arg.number = Func537D84() - 1;
            arg.openSound = CommonDialogArg::OPEN_SOUND_FAVORITE_ON;
            arg.wordKind = CommonDialogArg::WORD_KIND_PERSON_NUMBER;
        } else {
            arg.labels[0] = SYS_2D_UI_SHOWCASE_FAVORITES_FULL;
            arg.pPerson = NULL;
            arg.labels[3] = SYS_2D_UI_BUTTON_OK;
            arg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
            arg.wordKind = CommonDialogArg::WORD_KIND_NONE;
        }
    } else {
        arg.labels[0] = SYS_2D_UI_SHOWCASE_UNFAVORITED;
        arg.labels[3] = SYS_2D_UI_BUTTON_OK;
        arg.number = Func537D84() + 1;
        arg.openSound = CommonDialogArg::OPEN_SOUND_FAVORITE_OFF;
        arg.wordKind = CommonDialogArg::WORD_KIND_PERSON_NUMBER;
    }
    BsMenuMgr::Func6D406C(true);
    Change(&BsMenuModelHomeBoard::State_FavoriteIn);
}

// 0x00317098 (name from the table)
void BsMenuModelHomeBoard::Trans_FavoriteOut()
{
    // empty (in the original too)
}

// 0x0031709C (name from the table)
void BsMenuModelHomeBoard::State_FavoriteWait()
{
    m_DialogResult = BsMenuMgr::s_Result;
    if (m_DialogStep != 0) {
        if (m_DialogStep == 1 && BsCommonDialog::GetInstance() == NULL) {
            m_Control.UnselectActive();
            m_Control.ButtonActionControl::Reset();
            Change(&BsMenuModelHomeBoard::State_Wait);
        }
        return;
    }
    if (BsMenuMgr::s_Result == BsMenuMgr::RESULT_NONE) {
        return;
    }
    g_CommonDialogArg.isLast = true;
    BsCommonDialog::GetInstance()->CloseLater();
    Change(&BsMenuModelHomeBoard::State_FavoriteOut);
    m_DialogStep = 1;
}

// 0x00317424 (name from the table)
void BsMenuModelHomeBoard::State_CannotEraseWait()
{
    if (BsCommonDialog::GetInstance() == NULL) {
        Change(&BsMenuModelHomeBoard::State_Wait);
    }
}

// 0x00317450 (name from the table)
void BsMenuModelHomeBoard::Trans_FavoriteWait()
{
    // empty (in the original too)
}

// 0x00317454 (name from the table)
void BsMenuModelHomeBoard::Trans_CannotEraseWait()
{
    // empty (in the original too)
}

// 0x00317458 (name after the RTTI)
oml::framework::Result BsMenuModelHomeBoard::Draw()
{
    if (m_IsShown == 1) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
        if (m_HasCloseButton == 1) {
            m_Button.Draw();
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0031749C (name after the RTTI)
oml::framework::Result BsMenuModelHomeBoard::Initialize()
{
    if ((BsMenuTab::s_Flags & BsMenuTab::FLAG_MAP_4) == 0) {
        return oml::framework::RESULT_RETRY;
    }
    if (!m_Reader.ReadArc("Layout/Menu/exb_doc.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    m_HasCloseButton = BsMenuMgr::s_Unknown950D3F;
    if (m_HasCloseButton == 1 && !m_Button.ReadArchive()) {
        return oml::framework::RESULT_RETRY;
    }
    m_Layout.m_pArcReader = &m_Reader;
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                   fonts->GetFont(font::GARDEN_MSG_16));
    m_Layout.Build("exb_doc.bclyt", NULL, CMD_CACHE_SIZE);
    m_InAnim.Initialize("exb_doc_in.bclan", &m_Reader);
    m_OutAnim.Initialize("exb_doc_out.bclan", &m_Reader);
    m_IconAnims[0].Initialize("exb_doc_kind_icon.bclan", &m_Reader);
    m_IconAnims[1].Initialize("exb_doc_kind_icon.bclan", &m_Reader);
    m_PositionAnim.Initialize("exb_doc_pos_btn.bclan", &m_Reader);
    m_NgAnim.Initialize("exb_doc_ng.bclan", &m_Reader);
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    m_InAnim.ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
    m_Layout.ssys::ma::lyt::Layout::Animate();
    m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    m_Layout.m_Layer = LAYER;
    ButtonActionControl::Description desc = {&m_Reader,
                                             &m_Layout,
                                             NULL,
                                             "exb_doc_touch.bclan",
                                             "exb_doc_select.bclan",
                                             "exb_doc_touch_ok.bclan",
                                             "exb_doc_select_ok.bclan",
                                             CONTROL_CURSOR_TIMER,
                                             NULL};
    m_Control.Initialize(desc, NULL);
    for (s32 i = 0; i < BUTTON_NUM; i++) {
        ButtonActionNode::Info info = {m_Layout.FindPane(s_ButtonPanes[i]), m_Layout.FindGroup(s_ButtonGroups[i]),
                                       nn::math::VEC2(0.0f, 0.0f), 0, i, NULL};
        ButtonActionNode& node = m_Nodes[i];
        node.Initialize(info);
        if (i != BUTTON_TRASH) {
            node.m_Se = SE_SYS_BTN_ACTIVE_S;
            node.m_SoundEnabled = true;
            node.m_SoundMode = true;
        } else {
            m_Nodes[BUTTON_TRASH].m_Se = SE_SYS_BTN_ACTIVE;
            m_Nodes[BUTTON_TRASH].m_SoundEnabled = true;
            m_Nodes[BUTTON_TRASH].m_SoundMode = true;
        }
        node.m_SeOk = SE_SYS_DECIDE_S;
        node.m_OkSoundEnabled = true;
        m_Control.AddNode(&node, true);
    }
    if (m_HasCloseButton) {
        m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
        m_Button.Setup(1);
        m_Button.m_Control.SetText(SYS_2D_UI_BUTTON_CLOSE, "SYS_2D_UI");
        m_Button.m_Control.SetDecide(false);
        m_Button.m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR |
                                      ButtonActionControl::ENABLE_NODE_SHORTCUT;
    } else {
        // no trash button
        SetFlagVisible(m_Layout.FindPane("N_trush_00"), false);
        nw::lyt::Group* group = m_Layout.FindGroup("G_btn_pos");
        m_Layout.BindAnimation(&m_PositionAnim, group, false);
        m_PositionAnim.SetFrame(FRAME_ENABLED);
        m_Layout.ssys::ma::lyt::Layout::Animate();
        m_Layout.UnbindAnimation(&m_PositionAnim, group, false);
        m_Nodes[BUTTON_TRASH].m_IsActive = false;
        m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH;
    }
    SetupHouse();
    BsMenuTab::s_Flags &= ~(BsMenuTab::FLAG_ERASE_HOUSE | BsMenuTab::FLAG_BLOCK_PLAYER);
    s_IsCloseRequested = 0;
    if (BsMenuMgr::CanOpenMenuThink()) {
        m_IsMenuBlocked = 0;
    } else {
        m_IsMenuBlocked = 1;
        m_Control.m_Flags |= ButtonActionControl::DISABLED;
        m_Layout.BindAnimation(&m_NgAnim, m_Layout.FindGroup(s_ButtonGroups[0]), false);
        m_Layout.BindAnimation(&m_NgAnim, m_Layout.FindGroup(s_ButtonGroups[1]), false);
        m_NgAnim.ssys::ma::lyt::FrameCtrl::SetFrame(FRAME_DISABLED);
        m_Layout.ssys::ma::lyt::Layout::Animate();
        m_Layout.UnbindAnimation(&m_NgAnim, m_Layout.FindGroup(s_ButtonGroups[0]), false);
        m_Layout.UnbindAnimation(&m_NgAnim, m_Layout.FindGroup(s_ButtonGroups[1]), false);
    }
    m_LeaveCount = 0;
    m_DecideState = 0;
    Start("BsMenuModelHomeBoard", s_StateInfos, 17);
    BsMenuMgr::s_Unknown950D34 = 1;
    return oml::framework::RESULT_SUCCESS;
}

// 0x003183BC (name after the RTTI)
oml::framework::Result BsMenuModelHomeBoard::Calc()
{
    bool isBlockedNow = false;
    if (!m_HasCloseButton) {
        // the buttons are disabled while no menu may be opened
        if (BsMenuMgr::CanOpenMenuThink()) {
            if (m_IsMenuBlocked == 1) {
                m_IsMenuBlocked = 0;
                m_Control.ButtonActionControl::Reset();
                m_Control.ResetSelectAll();
                if (m_IsMenuBlocked != 0) {
                    m_Control.m_Flags |= ButtonActionControl::DISABLED;
                } else {
                    m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
                }
                m_Layout.BindAnimation(&m_NgAnim, m_Layout.FindGroup(s_ButtonGroups[0]), false);
                m_Layout.BindAnimation(&m_NgAnim, m_Layout.FindGroup(s_ButtonGroups[1]), false);
                m_NgAnim.ssys::ma::lyt::FrameCtrl::SetFrame(FRAME_ENABLED);
                m_Layout.ssys::ma::lyt::Layout::Animate();
                m_Layout.UnbindAnimation(&m_NgAnim, m_Layout.FindGroup(s_ButtonGroups[0]), false);
                m_Layout.UnbindAnimation(&m_NgAnim, m_Layout.FindGroup(s_ButtonGroups[1]), false);
            }
        } else if (m_IsMenuBlocked == 0) {
            m_IsMenuBlocked = 1;
            ShowReleased(m_Nodes[0]);
            ShowReleased(m_Nodes[1]);
            m_Control.ButtonActionControl::Reset();
            m_Control.ResetSelectAll();
            if (m_IsMenuBlocked != 0) {
                m_Control.m_Flags |= ButtonActionControl::DISABLED;
            } else {
                m_Control.m_Flags &= ~ButtonActionControl::DISABLED;
            }
            m_Layout.BindAnimation(&m_NgAnim, m_Layout.FindGroup(s_ButtonGroups[0]), false);
            m_Layout.BindAnimation(&m_NgAnim, m_Layout.FindGroup(s_ButtonGroups[1]), false);
            m_NgAnim.ssys::ma::lyt::FrameCtrl::SetFrame(FRAME_DISABLED);
            m_Layout.ssys::ma::lyt::Layout::Animate();
            m_Layout.UnbindAnimation(&m_NgAnim, m_Layout.FindGroup(s_ButtonGroups[0]), false);
            m_Layout.UnbindAnimation(&m_NgAnim, m_Layout.FindGroup(s_ButtonGroups[1]), false);
            isBlockedNow = true;
        }
    }
    if (m_IsShown == 1) {
        bool isUpdated = true;
        if (m_HasCloseButton == 1 && !IsControlBusy(m_Control)) {
            m_Button.Update();
            isUpdated = !IsControlBusy(m_Button.m_Control);
        }
        if (isUpdated && !isBlockedNow) {
            m_Control.ButtonActionControl::Update();
        }
    }
    Call();
    m_Layout.ssys::ma::lyt::Layout::Animate();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00318AA8 (name after the RTTI)
oml::framework::Result BsMenuModelHomeBoard::Finalize()
{
    if (m_HasCloseButton == 1) {
        m_Button.Finalize();
    }
    if (m_HasPhotoTexture == 1) {
        m_PhotoTexture.DestroyDynamic();
    }
    m_Layout.UnbindAllAnimation();
    m_Reader.Clear();
    for (s32 i = 0; i < INFO_TEXT_NUM; i++) {
        m_InfoTexts[i].Clear();
    }
    for (s32 i = 0; i < BUTTON_NUM; i++) {
        m_ButtonTexts[i].Clear();
    }
    if (!m_HasCloseButton) {
        BsMenuRoomMgr::s_pInstance->m_IsDone = 1;
        BsMenuRoomMgr::s_pInstance->m_pModelHomeBoard = NULL;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00318BFC (name is ours)
void BsMenuModelHomeBoard::SetupPhoto()
{
    nw::lyt::Picture* picture = m_Layout.FindPicture("P_sample");
    nw::lyt::Material* material = picture != NULL ? picture->GetMaterial(0) : NULL;
    const void* photo = &m_pPlayer->hasTpcPic;
    m_HasPhotoTexture = Func75EBE0(photo);
    if (m_HasPhotoTexture) {
        photo::Mgr::s_pInstance->ReadPhoto(s_PhotoBuffer, photo);
        nw::gfx::res::ResImageTexture::DynamicDescription description;
        description.height = PHOTO_HEIGHT;
        description.width = PHOTO_WIDTH;
        description.mipmapLevels = 1;
        description.locationFlag = nw::gfx::res::ResTexture::LOCATION_VRAM_A;
        description.pLocationAddress = NULL;
        description.format = nw::gfx::res::ResTexture::FORMAT_RGB8;
        description.isCleared = false;
        description.isAllocated = true;
        m_PhotoTexture =
            nw::gfx::res::ResImageTexture::CreateDynamic(description, ssys::ma::lyt::GetDeviceAllocator());
        nw::gfx::res::ResImageTextureData* texture = m_PhotoTexture.ptr();
        u8* pixels = static_cast<u8*>(texture->image.To<nw::gfx::res::ResImageData>()->data.ToPtr());
        for (u32 i = 0; i < PHOTO_SIZE; i++) {
            pixels[i] = s_PhotoBuffer[i];
        }
        if (material == NULL) {
            return;
        }
        nw::lyt::TexMap texMap = material->GetTexMapAry()[0];
        const u32 height = texture->height;
        const u32 width = texture->width;
        texMap.m_Size.width = width;
        texMap.m_Size.height = height;
        texMap.Update();
        texMap.m_RealSize.width = width;
        texMap.m_RealSize.height = height;
        texMap.Update();
        texMap.m_Bits.format = nw::lyt::TEXFORMAT_RGB8;
        texMap.Update();
        nw::gfx::res::ResImageData* image = m_PhotoTexture.ptr()->image.To<nw::gfx::res::ResImageData>();
        const void* address = image->pLocationAddress != NULL ? image->pLocationAddress : image->data.ToPtr();
        texMap.m_PhysicalAddress = nngxGetPhysicalAddr(reinterpret_cast<uptr>(address));
        material->GetTexMapAry()[0] = texMap;
        material->SetCacheDirty();
        return;
    }
    const nw::lyt::TextureInfo info = m_Reader.GetResourceAccessorVRAM()->nw::lyt::ArcResourceAccessor::GetTexture(
        (m_pPlayer->playerInfo.playerData.gender & 1) ? "ny_mps_girl_00.bclim" : "ny_mps_boy_00.bclim");
    if (info.physicalAddress != 0 && material != NULL) {
        material->GetTexMapAry()[0].Set(info);
        material->SetCacheDirty();
    }
}

BsMenuModelHomeBoard::BsMenuModelHomeBoard()
    : m_pHouse(NULL), m_pPlayer(NULL), m_IsIn(0), m_IsShown(0), m_Unknown0x188A(0), m_IsFavorite(0),
      m_IsFavoriteOfOther(0), m_IsProfileRequested(0), m_HasPhotoTexture(0), m_IsMarking(0), m_HasCloseButton(false),
      m_Unknown0x1891(0), m_IsMenuBlocked(0), m_HouseIndex(0), m_Section(0), m_LeaveCount(0), m_DialogResult(0),
      m_DialogStep(0), m_DecideState(0)
{
}

// 0x00319010 (name after the RTTI)
// 0x00319000 (deleting dtor)
// 0x00777A50 (thunk)
// 0x00777A3C (deleting thunk)
BsMenuModelHomeBoard::~BsMenuModelHomeBoard()
{
    // (only the members are destroyed)
}

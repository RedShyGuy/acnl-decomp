#include "Bs/dBsMenuBestFriendList.h"

#include "Bs/dBsCommonDialog.h"
#include "Bs/dBsMenuBestFriendListMgr.h"
#include "Bs/dBsMenuFriendChat.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "font/dMgr.h"
#include "net/dNet.h"
#include "netgame/dGameFunctions.h"
#include "netgame/dNetGameMgr.h"
#include "netgame/netgame_Api.h"
#include "nw/lyt/lyt_Pane.h"
#include "nw/lyt/lyt_TextBox.h"
#include "Other/dComDialogA.h"
#include "Other/dControl2Button.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "script/dChip.h"
#include "script/dScriptExtern.h"
#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dUiPhrase.h"
#include "script/dWordFix.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvBestFriendList.h"
#include "Sv/dSvPlayer.h"

namespace {
// the command cache sizes of the layouts
const u32 CMD_CACHE_SIZE = 0x4500;
const u32 LIST_CMD_CACHE_SIZE = 0x9000;
// the entries of the best friends list (SvBestFriendList)
const u32 BEST_FRIEND_NUM = 32;
// the rows that are fully inside the frame (the last two only scroll in)
const s32 VISIBLE_ROW_NUM = 5;
// the scroll bar: the visible rows and the most items
const s32 SCROLL_VISIBLE_ROWS = 6;
const s32 SCROLL_MAX_ITEMS = 32;
// the scissor of the rows: the middle of the screen (the layout has its origin in the middle)
const f32 SCREEN_HALF_WIDTH = 160.0f;
const f32 SCREEN_HALF_HEIGHT = 120.0f;
// the offset of the hand cursor from the buttons
const f32 CURSOR_OFFSET_Y = -60.0f;
// the cursor timer of the controls
const s32 CONTROL_CURSOR_TIMER = 7;
// the frame of the log animation at which the unread sound plays
const f32 LOG_BLINK_FRAME = 25.0f;
// the name word of the rows (script::Func56DE5C)
const s32 NAME_WORD_KIND = 4;
// the error level from which the connection counts as lost
const u8 ERROR_LEVEL_LOST = 2;

// (inline) the control decides a button or plays its ok animations
DECOMP_ALWAYS_INLINE bool IsControlBusy(const ButtonActionControl& control)
{
    return control.IsSelectOkDone() || control.IsSelectOkOngoing();
}

// (inline) the control of the tab bar of the menu
DECOMP_ALWAYS_INLINE const ButtonActionControl& GetTabControl()
{
    return BsMenuMgr::s_pInstance->m_pBsMenuTab->m_ButtonControl1;
}

// (inline) a busy control finishes its ok animations and is reset
DECOMP_ALWAYS_INLINE void FinishControl(ButtonActionControl& control)
{
    if (IsControlBusy(control)) {
        do {
            control.ButtonActionControl::Update();
        } while (!control.IsSelectOkDone());
    }
    control.UnselectCurrent();
    control.ButtonActionControl::Reset();
}

// (inline) a common dialog of SYS_2D_UI with one button
DECOMP_ALWAYS_INLINE void SetUiDialog(s32 label, s32 button)
{
    g_CommonDialogArg.kind = ComDialogA::KIND_ONE_BUTTON;
    g_CommonDialogArg.labels[3] = button;
    g_CommonDialogArg.pFile = "SYS_2D_UI";
    g_CommonDialogArg.labels[0] = label;
    g_CommonDialogArg.isCentered = true;
    g_CommonDialogArg.isLast = true;
}

// (inline) a common dialog of SYS_2D_UI with two buttons
DECOMP_ALWAYS_INLINE void SetUiDialog2(s32 label, s32 left, s32 right)
{
    g_CommonDialogArg.kind = ComDialogA::KIND_TWO_BUTTONS;
    g_CommonDialogArg.labels[3] = right;
    g_CommonDialogArg.pFile = "SYS_2D_UI";
    g_CommonDialogArg.labels[0] = label;
    g_CommonDialogArg.labels[1] = left;
    g_CommonDialogArg.isCentered = true;
    g_CommonDialogArg.isLast = true;
}

// (inline) a word of SYS_2D_UI
template <u32 N>
DECOMP_ALWAYS_INLINE void ReadUiWord(script::WordFix<N>* word, s32 label)
{
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(word, "SYS_2D_UI", label, 0);
    script::UiMgr::s_pInstance->End();
}

// (inline) the font of the text box is narrowed until the word fits
DECOMP_ALWAYS_INLINE void FitText(script::RenderGarden* render, const script::IWord* word)
{
    nw::lyt::TextBox* textBox = render->m_pTextBox;
    if (textBox != NULL) {
        const f32 scale = script::Chip::CalcFitScale(textBox, word);
        textBox->SetFontSize(nw::lyt::Size(textBox->m_FontSize.width * scale, textBox->m_FontSize.height));
    }
    render->SetText(word);
    render->CommitText();
}

// (inline) the connection of the best friends
DECOMP_ALWAYS_INLINE netgame::ConnectMgr* GetConnectMgr()
{
    return &netgame::NetGameMgr::s_pInstance->m_ConnectMgr;
}

// (inline) the network has an error that ends the connection
DECOMP_ALWAYS_INLINE bool IsConnectionLost()
{
    return net::Net::Get()->IsError() && net::Net::Get()->GetErrorLevel() >= ERROR_LEVEL_LOST;
}
} // namespace

// 0x00950704
u8 BsMenuBestFriendList::s_IsOpen;

// 0x008488D0
const BsMenuBestFriendList::Info BsMenuBestFriendList::s_StateInfos[17] = {
    {"In", &BsMenuBestFriendList::Trans_In, &BsMenuBestFriendList::State_In},
    {"Neutral", &BsMenuBestFriendList::Trans_Neutral, &BsMenuBestFriendList::State_Neutral},
    {"Out", &BsMenuBestFriendList::Trans_Out, &BsMenuBestFriendList::State_Out},
    {"Unregistration", &BsMenuBestFriendList::Trans_Unregistration, &BsMenuBestFriendList::State_Unregistration},
    {"Logon", &BsMenuBestFriendList::Trans_Logon, &BsMenuBestFriendList::State_Logon},
    {"Logoff", &BsMenuBestFriendList::Trans_Logoff, &BsMenuBestFriendList::State_Logoff},
    {"LogonWait", &BsMenuBestFriendList::Trans_LogonWait, &BsMenuBestFriendList::State_LogonWait},
    {"LogoffWait", &BsMenuBestFriendList::Trans_LogoffWait, &BsMenuBestFriendList::State_LogoffWait},
    {"CheckSequenceLogon", &BsMenuBestFriendList::Trans_CheckSequenceLogon,
     &BsMenuBestFriendList::State_CheckSequenceLogon},
    {"DialogRequest", &BsMenuBestFriendList::Trans_DialogRequest, &BsMenuBestFriendList::State_DialogRequest},
    {"DialogIn", &BsMenuBestFriendList::Trans_DialogIn, &BsMenuBestFriendList::State_DialogIn},
    {"Dialog", &BsMenuBestFriendList::Trans_Dialog, &BsMenuBestFriendList::State_Dialog},
    {"DialogOut", &BsMenuBestFriendList::Trans_DialogOut, &BsMenuBestFriendList::State_DialogOut},
    {"FadeIn", &BsMenuBestFriendList::Trans_FadeIn, &BsMenuBestFriendList::State_FadeIn},
    {"FadeOut", &BsMenuBestFriendList::Trans_FadeOut, &BsMenuBestFriendList::State_FadeOut},
    {"InputPin", &BsMenuBestFriendList::Trans_InputPin, &BsMenuBestFriendList::State_InputPin},
    {"Idle", &BsMenuBestFriendList::Trans_Idle, &BsMenuBestFriendList::State_Idle},
};

// 0x007F1C5C
template oml::framework::Process* oml::framework::Process::Create<BsMenuBestFriendList>();

// 0x00305D4C (name is ours)
void BsMenuBestFriendList::OpenEulaRetryDialog()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_EULA_RETRY, SYS_2D_UI_BUTTON_OK);
    m_pNextAction = NULL;
    m_pYesAction = &BsMenuBestFriendList::ShowOffline;
    m_pYesState = &BsMenuBestFriendList::State_Logoff;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00305E34 (name is ours)
void BsMenuBestFriendList::UpdateScissor()
{
    const nw::lyt::Pane* frame = m_Layout.FindPane("N_frame_pos_00");
    m_ListLayout.m_IsScissorEnable = true;
    m_ListLayout.m_ScissorX = SCREEN_HALF_WIDTH - (frame->m_GlbMtx.m[0][3] + frame->m_Size.width * 0.5f);
    m_ListLayout.m_ScissorY = frame->m_GlbMtx.m[1][3] - frame->m_Size.height * 0.5f + SCREEN_HALF_HEIGHT;
    m_ListLayout.m_ScissorWidth = frame->m_Size.width;
    m_ListLayout.m_ScissorHeight = frame->m_Size.height;
}

// 0x00305F00 (name is ours)
void BsMenuBestFriendList::SetupTexts()
{
    for (s32 i = 0; i < ROW_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", "T_name", i);
        m_Rows[i].m_Name.SetTextBoxes(m_ListLayout.FindTextBox(g_FormatBuffer.getCString()), NULL);
        g_FormatBuffer.format("%s_%02d", "T_village", i);
        m_Rows[i].m_Town.SetTextBoxes(m_ListLayout.FindTextBox(g_FormatBuffer.getCString()), NULL);
    }
    m_Message.SetTextBoxes(m_ListLayout.FindTextBox("T_msg_00"), NULL);
    m_OnText.SetTextBoxes(m_Layout.FindTextBox("T_on"), NULL);
    m_OffText.SetTextBoxes(m_Layout.FindTextBox("T_off"), NULL);
    m_SendToAllText.SetTextBoxes(m_Layout.FindTextBox("T_sent"), NULL);
}

// 0x00306128 (name is ours)
void BsMenuBestFriendList::SetListOff(bool isOff)
{
    if (isOff) {
        m_Layout.BindAnimation(&m_OffAnim, m_pScreenGroup, false);
        m_OffAnim.SetFrame(0.0f);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_OffAnim, m_pScreenGroup, false);
        m_ListLayout.BindAnimation(&m_ListOffAnim);
        m_ListOffAnim.SetFrame(0.0f);
        m_ListLayout.Animate();
        m_ListLayout.UnbindAnimation(&m_ListOffAnim);
    } else {
        m_Layout.BindAnimation(&m_OffAnim, m_pScreenGroup, false);
        m_OffAnim.SetFrame(1.0f);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_OffAnim, m_pScreenGroup, false);
        m_ListLayout.BindAnimation(&m_ListOffAnim);
        m_ListOffAnim.SetFrame(1.0f);
        m_ListLayout.Animate();
        m_ListLayout.UnbindAnimation(&m_ListOffAnim);
    }
}

// 0x00306248 (name is ours; nothing opens it)
void BsMenuBestFriendList::OpenCheckSettingsDialog()
{
    SetUiDialog(SYS_2D_UI_CHECK_INTERNET_SETTINGS, SYS_2D_UI_BUTTON_OK);
    g_CommonDialogArg.okSe = SE_SYS_DECIDE_L;
    m_pNextAction = NULL;
    m_pYesAction = &BsMenuBestFriendList::ShowOffline;
    m_pYesState = &BsMenuBestFriendList::State_Logoff;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x003062F4 (name is ours)
void BsMenuBestFriendList::OpenIntroDialog2()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_INTRO_2, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenIntroDialog3;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00306424 (name is ours)
void BsMenuBestFriendList::OpenIntroDialog3()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_INTRO_3, SYS_2D_UI_BUTTON_OK);
    g_CommonDialogArg.okSe = SE_SYS_DECIDE_L;
    // the exchange can only be turned on with a connection to the Internet
    m_pNextAction = net::Net::Get()->IsLocal() ? NULL : &BsMenuBestFriendList::OpenTurnOnAskDialog;
    Change(&BsMenuBestFriendList::State_DialogRequest);
    m_IsIntroDone = 1;
}

// 0x00306C94 (name is ours)
void BsMenuBestFriendList::OpenTurnOnAskDialog()
{
    SetUiDialog2(SYS_2D_UI_BEST_FRIEND_TURN_ON_ASK, SYS_2D_UI_NO, SYS_2D_UI_YES);
    g_CommonDialogArg.okSe = SE_SYS_FRIEND_SHOUT_ON;
    m_pYesAction = &BsMenuBestFriendList::ShowConnecting;
    m_pNoAction = &BsMenuBestFriendList::ShowOffline;
    m_pYesState = &BsMenuBestFriendList::State_CheckSequenceLogon;
    m_pNoState = &BsMenuBestFriendList::State_Logoff;
    m_pNextAction = NULL;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00306DBC (name is ours)
void BsMenuBestFriendList::OpenSeeParentalControlsDialog()
{
    SetUiDialog(SYS_2D_UI_COPPA_SEE_PARENTAL_CONTROLS, SYS_2D_UI_BUTTON_OK);
    m_pNextAction = NULL;
    m_pYesAction = &BsMenuBestFriendList::ShowOffline;
    m_pYesState = &BsMenuBestFriendList::State_Logoff;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00307030 (name is ours)
void BsMenuBestFriendList::OpenEnterPinDialog()
{
    SetUiDialog(SYS_2D_UI_PARENTAL_CONTROLS_ENTER_PIN, SYS_2D_UI_BUTTON_OK);
    m_pNextAction = NULL;
    m_pYesState = &BsMenuBestFriendList::State_InputPin;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x003073E0 (name is ours)
void BsMenuBestFriendList::OpenRestrictedDialogA()
{
    SetUiDialog2(SYS_2D_UI_COPPA_RESTRICTED_2, SYS_2D_UI_COPPA_BUTTON_OK, SYS_2D_UI_COPPA_BUTTON_GUARDIANS);
    m_pNextAction = &BsMenuBestFriendList::OpenFeatureExplainDialogA;
    m_pYesAction = &BsMenuBestFriendList::ShowConnecting;
    m_pNoAction = &BsMenuBestFriendList::ShowOffline;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00307484 (name is ours)
void BsMenuBestFriendList::OpenFeatureExplainDialogA()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_FEATURE_EXPLAIN, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenFeatureRestrictedDialogA;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00307500 (name is ours)
void BsMenuBestFriendList::OpenFeatureRestrictedDialogA()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_FEATURE_RESTRICTED, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenRestrictionExplain1DialogA;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x003075F4 (name is ours)
void BsMenuBestFriendList::OpenRestrictionExplain1DialogA()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_RESTRICTION_EXPLAIN_1, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenRestrictionExplain2DialogA;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00307700 (name is ours)
void BsMenuBestFriendList::OpenRestrictionExplain2DialogA()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_RESTRICTION_EXPLAIN_2, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenRestrictionAskDialogA;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x003077E0 (name is ours)
void BsMenuBestFriendList::OpenRestrictionAskDialogA()
{
    SetUiDialog2(SYS_2D_UI_BEST_FRIEND_RESTRICTION_ASK, SYS_2D_UI_NO, SYS_2D_UI_YES);
    m_pNextAction = &BsMenuBestFriendList::OpenEnterPinDialog;
    m_pYesAction = &BsMenuBestFriendList::ShowConnecting;
    m_pNoAction = &BsMenuBestFriendList::ShowOffline;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x003078E0 (name is ours)
void BsMenuBestFriendList::OpenRestrictedDialogB()
{
    SetUiDialog2(SYS_2D_UI_COPPA_RESTRICTED_2, SYS_2D_UI_COPPA_BUTTON_OK, SYS_2D_UI_COPPA_BUTTON_GUARDIANS);
    m_pNextAction = &BsMenuBestFriendList::OpenFeatureExplainDialogB;
    m_pYesAction = &BsMenuBestFriendList::ShowConnecting;
    m_pNoAction = &BsMenuBestFriendList::ShowOffline;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00307A24 (name is ours)
void BsMenuBestFriendList::OpenFeatureExplainDialogB()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_FEATURE_EXPLAIN, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenFeatureRestrictedDialogB;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00307A9C (name is ours)
void BsMenuBestFriendList::OpenFeatureRestrictedDialogB()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_FEATURE_RESTRICTED, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenRestrictionExplain1DialogB;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00307B20 (name is ours)
void BsMenuBestFriendList::OpenRestrictionExplain1DialogB()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_RESTRICTION_EXPLAIN_1, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenRestrictionExplain2DialogB;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00307B98 (name is ours)
void BsMenuBestFriendList::OpenRestrictionExplain2DialogB()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_RESTRICTION_EXPLAIN_2, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenRestrictionsActiveDialogB;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00307C10 (name is ours)
void BsMenuBestFriendList::OpenRestrictionsActiveDialogB()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_RESTRICTIONS_ACTIVE, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenRestrictionAskDialogB;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00307D08 (name is ours)
void BsMenuBestFriendList::OpenRestrictionAskDialogB()
{
    SetUiDialog2(SYS_2D_UI_BEST_FRIEND_RESTRICTION_ASK, SYS_2D_UI_NO, SYS_2D_UI_YES);
    m_pNextAction = &BsMenuBestFriendList::OpenEnterPinDialog;
    m_pYesAction = &BsMenuBestFriendList::ShowConnecting;
    m_pNoAction = &BsMenuBestFriendList::ShowOffline;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00307FA4 (name is ours)
void BsMenuBestFriendList::OpenRestrictedDialogC()
{
    SetUiDialog2(SYS_2D_UI_COPPA_RESTRICTED_2, SYS_2D_UI_COPPA_BUTTON_OK, SYS_2D_UI_COPPA_BUTTON_GUARDIANS);
    m_pNextAction = &BsMenuBestFriendList::OpenFeatureExplainDialogC;
    m_pYesAction = &BsMenuBestFriendList::ShowConnecting;
    m_pNoAction = &BsMenuBestFriendList::ShowOffline;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x003082F8 (name is ours)
void BsMenuBestFriendList::OpenFeatureExplainDialogC()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_FEATURE_EXPLAIN, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenFeatureRestrictedDialogC;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00308624 (name is ours)
void BsMenuBestFriendList::OpenFeatureRestrictedDialogC()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_FEATURE_RESTRICTED, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenRestrictionDisabledDialogC;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00308880 (name is ours)
void BsMenuBestFriendList::OpenRestrictionDisabledDialogC()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_RESTRICTION_DISABLED, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenOtherSystemDialogC;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00308E04 (name is ours)
void BsMenuBestFriendList::OpenOtherSystemDialogC()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_RESTRICTION_OTHER_SYSTEM, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenRestrictionsActiveDialogC;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00309090 (name is ours)
void BsMenuBestFriendList::OpenRestrictionsActiveDialogC()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_RESTRICTIONS_ACTIVE, SYS_2D_UI_BUTTON_NEXT);
    m_pNextAction = &BsMenuBestFriendList::OpenRestrictionsDisableAskDialogC;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x003091F8 (name is ours)
void BsMenuBestFriendList::OpenRestrictionsDisableAskDialogC()
{
    SetUiDialog2(SYS_2D_UI_BEST_FRIEND_RESTRICTIONS_DISABLE_ASK, SYS_2D_UI_NO, SYS_2D_UI_YES);
    m_pNextAction = &BsMenuBestFriendList::OpenEnterPinDialog;
    m_pYesAction = &BsMenuBestFriendList::ShowConnecting;
    m_pNoAction = &BsMenuBestFriendList::ShowOffline;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00309820 Idle
void BsMenuBestFriendList::State_Idle()
{
    // empty (in the original too)
}

// 0x00309824 Idle
void BsMenuBestFriendList::Trans_Idle()
{
    // empty (in the original too)
}

// 0x00309878 (name is ours)
void BsMenuBestFriendList::SetupScrollBar()
{
    for (s32 i = 0; i < ROW_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", "N_list", i);
        nw::lyt::Pane* pane = m_ListLayout.FindPane(g_FormatBuffer.getCString());
        m_ContentNodes[i].m_pPane = pane;
        m_ContentNodes[i].m_BasePosition = pane->m_Translate;
        m_ScrollBar.AddContent(&m_ContentNodes[i]);
    }
    // one step is the distance of two rows
    const f32 space = m_ContentNodes[0].m_pPane->m_Translate.y - m_ContentNodes[1].m_pPane->m_Translate.y;
    u32 num = 0;
    GetSharedData();
    SvBestFriendList* list = SvGetBestFriendList();
    if (list != NULL) {
        num = list->GetFriendNum();
    }
    ScrollBarDescription desc = {ScrollBarSize::SMALL, 0.0f, SCROLL_VISIBLE_ROWS, 0, SCROLL_MAX_ITEMS,
                                 OnScrollCallback, NULL};
    desc.scrollSpace = space;
    desc.scrollSteps2 = num;
    m_ScrollBar.Initialize(static_cast<ScrollBarDescription&&>(desc));
    m_ScrollBar.SetParent(m_Layout.FindPane("N_scrl_pos_00"));
    m_ScrollBar.m_IsScrollByPad = true;
    // the rows start one step higher
    m_pListPane->m_Translate.y -= space;
    m_pListPane->m_Flag &= ~nw::lyt::Pane::FLAG_MTX_CONDITION_MASK;
}

// 0x00309E58 Logon
void BsMenuBestFriendList::State_Logon()
{
    if (ProcessTopButtons() || ProcessNameButtons() || ProcessPassportButtons()) {
        return;
    }
    ProcessScroll();
    netgame::NetGameMgr* mgr = netgame::NetGameMgr::s_pInstance;
    if (mgr->m_BestFriendMgr.GetHistoryCount() != 0) {
        if (m_TopNodes[TOP_BUTTON_LOG].m_IsActive == false) {
            SetLogDisabled(false);
        }
    } else if (m_TopNodes[TOP_BUTTON_LOG].m_IsActive == true) {
        SetLogDisabled(true);
    }
    if (!mgr->m_ConnectMgr.IsConnectedOrConnecting(netgame::ConnectMgr::CONNECTION_BEST_FRIEND) || IsConnectionLost()) {
        ShowOffline();
        Change(&BsMenuBestFriendList::State_Logoff);
        return;
    }
    if (mgr->m_BestFriendMgr.m_IsHistoryCut == true) {
        // the log button blinks
        if (m_LogAnim.IsDone()) {
            m_LogAnim.SetFrame(0.0f);
        }
        m_LogAnim.IncreaseFrame();
        if (m_LogAnim.GetFrame() == LOG_BLINK_FRAME) {
            SoundMgr::PlaySound(SE_SYS_FRIEND_LOG_UNREAD_BLINK, GetPaneSoundPan(m_Layout.FindPane("B_log")));
        }
    }
    UpdateRowLoops();
    for (u32 i = 0; i < BEST_FRIEND_NUM; i++) {
        if (mgr->m_FriendListMgr.GetBestFriendFlag(i)) {
            SetSendToAllDisabled(false);
            const s32 selected = m_NameControl.GetSelectedIndex();
            for (s32 row = 0; row < ROW_NUM; row++) {
                if (m_RowLoopAnims[row].m_IsBound) {
                    m_RowLoopAnims[row].IncreaseFrame();
                } else if (row == selected) {
                    // the friend went offline: its button stops
                    if (IsControlBusy(m_NameControl)) {
                        do {
                            m_NameControl.ButtonActionControl::Update();
                        } while (!m_NameControl.IsSelectOkDone());
                        m_NameControl.UnselectCurrent();
                        m_NameControl.ButtonActionControl::Reset();
                    }
                    m_NameControl.UnselectCurrent();
                }
            }
            m_LoopAnim.IncreaseFrame();
            return;
        }
    }
    // nobody is online
    if (m_TopControl.GetSelectedIndex() == TOP_BUTTON_SEND_TO_ALL) {
        if (IsControlBusy(m_TopControl)) {
            do {
                m_TopControl.ButtonActionControl::Update();
            } while (!m_TopControl.IsSelectOkDone());
            m_TopControl.UnselectCurrent();
            m_TopControl.ButtonActionControl::Reset();
        }
        m_TopControl.UnselectCurrent();
    }
    SetSendToAllDisabled(true);
}

// 0x0030A884 Logon
void BsMenuBestFriendList::Trans_Logon()
{
    m_TopControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_NameControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_PassportControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_ScrollBar.SetFrozen(false);
    BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
}

// 0x0030A8E4 (name is ours)
void BsMenuBestFriendList::ProcessScroll()
{
    const bool isTabBusy = IsControlBusy(GetTabControl());
    const bool isTopBusy = IsControlBusy(m_TopControl);
    const bool isNameBusy = IsControlBusy(m_NameControl);
    const bool isPassportBusy = IsControlBusy(m_PassportControl);
    m_ScrollBar.SetFrozen(isTabBusy | isTopBusy | isNameBusy | isPassportBusy);
    m_ScrollBar.Process();
    if (m_ScrollBar.m_IsPadModeEntered == true) {
        m_TopControl.UnselectCurrent();
        m_NameControl.UnselectCurrent();
        m_PassportControl.UnselectCurrent();
        BsMenuTab* tab = BsMenuMgr::s_pInstance->m_pBsMenuTab;
        if (tab != NULL) {
            tab->UnselectCurrent();
        }
    }
}

// 0x0030AF98 Dialog
void BsMenuBestFriendList::State_Dialog()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        if (BsCommonDialog::GetInstance() == NULL) {
            return;
        }
        const ComDialogA& dialog = BsCommonDialog::GetInstance()->m_Dialog;
        if (!dialog.IsSelectOkDone() || !dialog.m_IsDecided) {
            return;
        }
        const u8 index = BsCommonDialog::GetInstance()->m_Dialog.GetDecidedIndex();
        if (index == Control2Button::BUTTON_LEFT) {
            if (m_pNoAction != NULL) {
                (this->*m_pNoAction)();
            }
        } else if (index == Control2Button::BUTTON_RIGHT) {
            if (m_pYesAction != NULL) {
                (this->*m_pYesAction)();
            }
        }
    } else {
        const u8 result = BsMenuMgr::s_Result;
        if (result == Control2Button::BUTTON_LEFT) {
            if (m_pNoAction != NULL) {
                (this->*m_pNoAction)();
            }
        } else if (result == Control2Button::BUTTON_RIGHT) {
            if (m_pYesAction != NULL) {
                (this->*m_pYesAction)();
            }
        }
    }
    m_pYesAction = NULL;
    m_pNoAction = NULL;
    Change(&BsMenuBestFriendList::State_DialogOut);
}

// 0x0030B158 FadeIn
void BsMenuBestFriendList::State_FadeIn()
{
    if (!m_ListFadeInAnim.IsDone()) {
        m_ListFadeInAnim.IncreaseFrame();
        return;
    }
    m_ListLayout.UnbindAnimation(&m_ListFadeInAnim, m_ListLayout.FindGroup("G_list"), false);
    m_ListLayout.UnbindAnimation(&m_ListFadeInAnim, m_ListLayout.FindGroup("G_msg"), false);
    if (!GetConnectMgr()->IsConnectedOrConnecting(netgame::ConnectMgr::CONNECTION_BEST_FRIEND)) {
        Change(&BsMenuBestFriendList::State_Logoff);
    } else if (m_IsSwitching) {
        Change(&BsMenuBestFriendList::State_LogoffWait);
    } else {
        Change(&BsMenuBestFriendList::State_Logon);
    }
}

// 0x0030B2E0 Logoff
void BsMenuBestFriendList::State_Logoff()
{
    ProcessTopButtons();
    ProcessPassportButtons();
    ProcessScroll();
    netgame::ConnectMgr* connect = GetConnectMgr();
    if (connect->IsConnectedOrConnecting(netgame::ConnectMgr::CONNECTION_BEST_FRIEND) &&
        connect->IsConnected(netgame::ConnectMgr::CONNECTION_BEST_FRIEND)) {
        // the exchange was turned on (from another menu)
        SetUiDialog(SYS_2D_UI_BEST_FRIEND_TURNED_ON, SYS_2D_UI_BUTTON_OK);
        g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_FRIEND_SHOUT_ON;
        g_CommonDialogArg.isIconShown = false;
        m_pNextAction = NULL;
        m_pYesAction = &BsMenuBestFriendList::ShowLogon;
        m_pYesState = &BsMenuBestFriendList::State_Logon;
        Change(&BsMenuBestFriendList::State_DialogRequest);
    }
}

// 0x0030B468 Dialog
void BsMenuBestFriendList::Trans_Dialog()
{
    // empty (in the original too)
}

// 0x0030B46C FadeIn
void BsMenuBestFriendList::Trans_FadeIn()
{
    m_ListLayout.BindAnimation(&m_ListFadeInAnim, m_ListLayout.FindGroup("G_list"), false);
    m_ListLayout.BindAnimation(&m_ListFadeInAnim, m_ListLayout.FindGroup("G_msg"), false);
    m_ListFadeInAnim.SetFrame(0.0f);
}

// 0x0030B548 Logoff
void BsMenuBestFriendList::Trans_Logoff()
{
    m_TopControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_NameControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_PassportControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_ScrollBar.SetFrozen(false);
    BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
}

// 0x0030B6C8 (name is ours)
void BsMenuBestFriendList::ResetControls()
{
    FinishControl(m_TopControl);
    FinishControl(m_PassportControl);
    FinishControl(m_NameControl);
    m_Layout.Animate();
    m_ListLayout.Animate();
}

// 0x0030BAC8 (name is ours)
void BsMenuBestFriendList::SetLogDisabled(bool isDisabled)
{
    ButtonActionNode& node = m_TopNodes[TOP_BUTTON_LOG];
    if (static_cast<s8>(node.m_IsActive) != isDisabled) {
        return;
    }
    m_Layout.BindAnimation(&m_NgAnim, m_pLogGroup, false);
    if (isDisabled) {
        m_NgAnim.SetFrame(0.0f);
        node.m_IsActive = false;
    } else {
        m_NgAnim.SetFrame(1.0f);
        node.m_IsActive = true;
    }
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_NgAnim, m_pLogGroup, false);
}

// 0x0030BBA0 (name is ours)
void BsMenuBestFriendList::ShowLogon()
{
    m_IsSwitching = 0;
    ResetControls();
    SetListOff(false);
    SetFlagVisible(m_pMessagePane, false);
    SetFlagVisible(m_pListPane, true);
    m_ListLayout.Animate();
    netgame::NetGameMgr* mgr = netgame::NetGameMgr::s_pInstance;
    if (mgr->m_BestFriendMgr.GetHistoryCount() != 0) {
        SetLogDisabled(false);
    } else {
        SetLogDisabled(true);
    }
    u32 i;
    for (i = 0; i < BEST_FRIEND_NUM; i++) {
        if (mgr->m_FriendListMgr.GetBestFriendFlag(i)) {
            SetSendToAllDisabled(false);
            break;
        }
    }
    if (i >= BEST_FRIEND_NUM) {
        SetSendToAllDisabled(true);
    }
    SelectOnOff(true);
    m_LoopAnim.SetFrame(0.0f);
    m_LogAnim.SetLastFrame();
    UpdateRowLoops();
}

// 0x0030C06C (name is ours)
void BsMenuBestFriendList::SetOnText()
{
    script::WordFix<15> word;
    ReadUiWord(&word, SYS_2D_UI_BEST_FRIEND_ON);
    m_OnText.SetText(&word);
    m_OnText.CommitText();
}

// 0x0030C3E8 FadeOut
void BsMenuBestFriendList::State_FadeOut()
{
    if (!m_ListFadeOutAnim.IsDone()) {
        m_ListFadeOutAnim.IncreaseFrame();
        return;
    }
    m_ListLayout.UnbindAnimation(&m_ListFadeOutAnim, m_ListLayout.FindGroup("G_list"), false);
    m_ListLayout.UnbindAnimation(&m_ListFadeOutAnim, m_ListLayout.FindGroup("G_msg"), false);
    Change(&BsMenuBestFriendList::State_FadeIn);
}

// 0x0030C634 Neutral
void BsMenuBestFriendList::State_Neutral()
{
    // empty (in the original too)
}

// 0x0030C638 FadeOut
void BsMenuBestFriendList::Trans_FadeOut()
{
    m_ListLayout.BindAnimation(&m_ListFadeOutAnim, m_ListLayout.FindGroup("G_list"), false);
    m_ListLayout.BindAnimation(&m_ListFadeOutAnim, m_ListLayout.FindGroup("G_msg"), false);
    m_ListFadeOutAnim.SetFrame(0.0f);
}

// 0x0030C6B4 Neutral
void BsMenuBestFriendList::Trans_Neutral()
{
    // empty (in the original too)
}

// 0x0030C6B8 (name is ours)
void BsMenuBestFriendList::SetSendToAllDisabled(bool isDisabled)
{
    ButtonActionNode& node = m_TopNodes[TOP_BUTTON_SEND_TO_ALL];
    if (static_cast<s8>(node.m_IsActive) != isDisabled) {
        return;
    }
    m_Layout.BindAnimation(&m_NgAnim, m_pSendGroup, false);
    if (isDisabled) {
        m_NgAnim.SetFrame(0.0f);
        node.m_IsActive = false;
    } else {
        m_NgAnim.SetFrame(1.0f);
        node.m_IsActive = true;
    }
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_NgAnim, m_pSendGroup, false);
}

// 0x0030CB60 (name is ours)
void BsMenuBestFriendList::ShowOffline()
{
    m_IsSwitching = 0;
    ResetControls();
    SetListOff(true);
    SetFlagVisible(m_pMessagePane, false);
    SetFlagVisible(m_pListPane, true);
    m_ListLayout.Animate();
    for (s32 i = 0; i < ROW_NUM; i++) {
        if (m_RowLoopAnims[i].IsBound()) {
            m_RowLoopAnims[i].ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
            m_ListLayout.Animate();
            m_ListLayout.UnbindAnimation(&m_RowLoopAnims[i], m_pLineGroups[i], false);
        }
    }
    if (netgame::NetGameMgr::s_pInstance->m_BestFriendMgr.GetHistoryCount() != 0) {
        SetLogDisabled(false);
    } else {
        SetLogDisabled(true);
    }
    SetSendToAllDisabled(true);
    SelectOnOff(false);
}

// 0x0030CEE8 (name is ours)
void BsMenuBestFriendList::SelectOnOff(bool isOn)
{
    if (isOn) {
        m_TopNodes[TOP_BUTTON_ON].Select(true);
        m_TopNodes[TOP_BUTTON_ON].m_IsActive = false;
        m_TopNodes[TOP_BUTTON_OFF].Select(false);
        m_TopNodes[TOP_BUTTON_OFF].m_IsActive = true;
    } else {
        m_TopNodes[TOP_BUTTON_ON].Select(false);
        m_TopNodes[TOP_BUTTON_ON].m_IsActive = true;
        m_TopNodes[TOP_BUTTON_OFF].Select(true);
        m_TopNodes[TOP_BUTTON_OFF].m_IsActive = false;
    }
}

// 0x0030CF50 (name is ours)
void BsMenuBestFriendList::SetOffText()
{
    script::WordFix<15> word;
    ReadUiWord(&word, SYS_2D_UI_BEST_FRIEND_OFF);
    m_OffText.SetText(&word);
    m_OffText.CommitText();
}

// 0x0030DC30 DialogIn
void BsMenuBestFriendList::State_DialogIn()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        Change(&BsMenuBestFriendList::State_Dialog);
    }
}

// 0x0030DC5C InputPin
void BsMenuBestFriendList::State_InputPin()
{
    BsMenuBestFriendListMgr::s_Request = BsMenuBestFriendListMgr::REQUEST_INPUT_PIN;
    Change(&BsMenuBestFriendList::State_Out);
}

// 0x0030DC94 In
void BsMenuBestFriendList::State_In()
{
    if (!m_InAnim.IsDone() || !m_ListInAnim.IsDone()) {
        m_InAnim.IncreaseFrame();
        m_ListInAnim.IncreaseFrame();
        m_Layout.Animate();
        m_ListLayout.Animate();
        m_ScrollBar.Process();
        UpdateScissor();
        return;
    }
    m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    m_ListLayout.UnbindAnimation(&m_ListInAnim, m_ListLayout.FindGroup("G_inout"), false);
    BsMenuTab::s_Flags |= BsMenuTab::MENU_IN_DONE;
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL && !player->playerFlags.bestFriendListExplained) {
        // the list is explained once (the flag is set when the last page closes, see m_IsIntroDone)
        SetUiDialog(SYS_2D_UI_BEST_FRIEND_INTRO_1, SYS_2D_UI_BUTTON_NEXT);
        m_pNextAction = &BsMenuBestFriendList::OpenIntroDialog2;
        Change(&BsMenuBestFriendList::State_DialogRequest);
        return;
    }
    // the state that Trans_In chose
    Change(m_pYesState);
}

// 0x0030E0B4 DialogIn
void BsMenuBestFriendList::Trans_DialogIn()
{
    // empty (in the original too)
}

// 0x0030E0B8 InputPin
void BsMenuBestFriendList::Trans_InputPin()
{
    // empty (in the original too)
}

// 0x0030E0BC In
void BsMenuBestFriendList::Trans_In()
{
    BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::MENU_IN_DONE) | BsMenuTab::MENU_IN;
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    m_InAnim.SetFrame(0.0f);
    m_ListLayout.BindAnimation(&m_ListInAnim, m_ListLayout.FindGroup("G_inout"), false);
    m_ListInAnim.SetFrame(0.0f);
    m_TopControl.m_Flags |= ButtonActionControl::DISABLED;
    m_NameControl.m_Flags |= ButtonActionControl::DISABLED;
    m_PassportControl.m_Flags |= ButtonActionControl::DISABLED;
    m_ScrollBar.SetFrozen(true);
    BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::MENU_IN_DONE) | BsMenuTab::MENU_IN;
    m_ScrollBar.Scroll(BsMenuBestFriendListMgr::s_Unknown95070C);
    netgame::NetGameMgr* mgr = netgame::NetGameMgr::s_pInstance;
    SetFlagVisible(m_pMarkPane, mgr->m_BestFriendMgr.m_IsHistoryCut == 1);
    if (BsMenuBestFriendListMgr::s_Request == BsMenuBestFriendListMgr::REQUEST_INPUT_PIN &&
        BsMenuMgr::s_Result != Control2Button::BUTTON_LEFT) {
        // back from a correct PIN
        ShowConnecting();
        m_pYesState = &BsMenuBestFriendList::State_CheckSequenceLogon;
        return;
    }
    GetSharedData();
    SvBestFriendList* list = SvGetBestFriendList();
    if (list != NULL && list->HasFriend()) {
        if (mgr->m_ConnectMgr.IsConnectedOrConnecting(netgame::ConnectMgr::CONNECTION_BEST_FRIEND)) {
            ShowLogon();
            m_pYesState = &BsMenuBestFriendList::State_Logon;
        } else {
            ShowOffline();
            m_pYesState = &BsMenuBestFriendList::State_Logoff;
        }
        return;
    }
    ShowNoFriends();
    m_pYesState = &BsMenuBestFriendList::State_Unregistration;
    if (mgr->m_ConnectMgr.IsConnectedOrConnecting(netgame::ConnectMgr::CONNECTION_BEST_FRIEND)) {
        netgame::StopConnectBestFriend();
    }
}

// 0x0030E4F0 Unregistration
// (a nop entry into ProcessTopButtons)
void BsMenuBestFriendList::State_Unregistration()
{
    ProcessTopButtons();
}

// 0x0030E4F4 (name is ours)
bool BsMenuBestFriendList::ProcessTopButtons()
{
    const bool isTabBusy = IsControlBusy(GetTabControl());
    const bool isNameBusy = IsControlBusy(m_NameControl);
    const bool isPassportBusy = IsControlBusy(m_PassportControl);
    if (isTabBusy | isNameBusy | isPassportBusy) {
        m_TopControl.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        m_TopControl.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_TopControl.ButtonActionControl::Update();
    if (m_TopControl.IsSelectingOk()) {
        BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        return true;
    }
    if (m_TopControl.IsSelectOkDone()) {
        const s32 index = m_TopControl.GetPressedIndex();
        m_TopControl.UnselectCurrent();
        switch (index) {
        case TOP_BUTTON_ON:
            SelectOnOff(true);
            SetUiDialog2(SYS_2D_UI_BEST_FRIEND_TURN_ON_CONFIRM, SYS_2D_UI_BEST_FRIEND_BUTTON_QUIT,
                         SYS_2D_UI_BEST_FRIEND_BUTTON_TURN_ON);
            g_CommonDialogArg.isIconShown = false;
            g_CommonDialogArg.okSe = SE_SYS_FRIEND_SHOUT_ON;
            m_pNextAction = NULL;
            m_pYesAction = &BsMenuBestFriendList::ShowConnecting;
            m_pNoAction = &BsMenuBestFriendList::ShowOffline;
            m_pYesState = &BsMenuBestFriendList::State_CheckSequenceLogon;
            m_pNoState = &BsMenuBestFriendList::State_Logoff;
            Change(&BsMenuBestFriendList::State_DialogRequest);
            break;
        case TOP_BUTTON_OFF:
            SelectOnOff(false);
            SetUiDialog2(SYS_2D_UI_BEST_FRIEND_TURN_OFF_CONFIRM, SYS_2D_UI_BEST_FRIEND_BUTTON_NO_CHANGE,
                         SYS_2D_UI_BEST_FRIEND_BUTTON_TURN_OFF);
            g_CommonDialogArg.isIconShown = false;
            g_CommonDialogArg.okSe = SE_SYS_FRIEND_SHOUT_OFF;
            m_pNextAction = NULL;
            m_pYesAction = &BsMenuBestFriendList::ShowDisconnecting;
            m_pNoAction = &BsMenuBestFriendList::ShowLogon;
            m_pYesState = &BsMenuBestFriendList::State_LogoffWait;
            m_pNoState = &BsMenuBestFriendList::State_Logon;
            Change(&BsMenuBestFriendList::State_DialogRequest);
            break;
        case TOP_BUTTON_LOG:
            BsMenuBestFriendListMgr::s_Request = BsMenuBestFriendListMgr::REQUEST_CHAT_LOG;
            Change(&BsMenuBestFriendList::State_Out);
            break;
        case TOP_BUTTON_SEND_TO_ALL:
            BsMenuBestFriendListMgr::s_Request = BsMenuBestFriendListMgr::REQUEST_CHAT;
            g_BestFriendIndex = -1;
            Change(&BsMenuBestFriendList::State_Out);
            break;
        }
    }
    return IsControlBusy(m_TopControl);
}

// 0x0030EE10 (name is ours)
void BsMenuBestFriendList::SetSendToAllText()
{
    script::WordFix<30> word;
    ReadUiWord(&word, SYS_2D_UI_BEST_FRIEND_SEND_TO_ALL);
    m_SendToAllText.SetText(&word);
    m_SendToAllText.CommitText();
}

// 0x0030EFAC DialogOut
void BsMenuBestFriendList::State_DialogOut()
{
    if (BsCommonDialog::GetInstance() != NULL) {
        return;
    }
    if (m_IsIntroDone == 1) {
        m_IsIntroDone = 0;
        SvPlayer* player = SvGetCurrentPlayer();
        if (player != NULL && !BsMenuMgr::Func6D520C()) {
            player->playerFlags.bestFriendListExplained = true;
        }
    }
    const u8 result = BsMenuMgr::s_Result;
    if (result == Control2Button::BUTTON_LEFT) {
        if (m_pNoState != NULL) {
            Change(m_pNoState);
        }
    } else if (result == Control2Button::BUTTON_RIGHT) {
        if (m_pNextAction != NULL) {
            (this->*m_pNextAction)();
            return;
        }
        if (m_pYesState != NULL) {
            Change(m_pYesState);
        }
    }
    if (m_pYesState == NULL && m_pNoState == NULL) {
        Change(&BsMenuBestFriendList::State_Logoff);
    }
    m_pYesState = NULL;
    m_pNoState = NULL;
}

// 0x0030F404 LogonWait
void BsMenuBestFriendList::State_LogonWait()
{
    if (m_WaitIcon.GetState() == &WaitIcon::State_In) {
        return;
    }
    if (netgame::IsConnectedBestFriend()) {
        m_WaitIcon.Hide();
        SetUiDialog(SYS_2D_UI_BEST_FRIEND_TURNED_ON, SYS_2D_UI_BUTTON_OK);
        g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_FRIEND_SHOUT_ON;
        g_CommonDialogArg.isIconShown = false;
        m_pNextAction = NULL;
        m_pYesAction = &BsMenuBestFriendList::ShowLogon;
        m_pYesState = &BsMenuBestFriendList::State_Logon;
        Change(&BsMenuBestFriendList::State_DialogRequest);
    }
    netgame::ConnectMgr* connect = GetConnectMgr();
    if (!IsConnectionLost() && connect->IsConnectedOrConnecting(netgame::ConnectMgr::CONNECTION_BEST_FRIEND)) {
        return;
    }
    // the connection failed
    m_WaitIcon.Hide();
    if (!connect->IsConnectingOrDisconnecting(netgame::ConnectMgr::CONNECTION_FRIEND_MATCH) &&
        !connect->IsConnectingOrDisconnecting(netgame::ConnectMgr::CONNECTION_RANDOM_MATCH) &&
        !connect->IsConnectingOrDisconnecting(netgame::ConnectMgr::CONNECTION_LOCAL) && IsConnectionLost()) {
        netgame::ShowError(net::Net::Get()->GetErrorCode(), false);
    }
    ShowOffline();
    Change(&BsMenuBestFriendList::State_Logoff);
}

// 0x0030F78C Out
void BsMenuBestFriendList::State_Out()
{
    if (!m_OutAnim.IsDone() || !m_ListOutAnim.IsDone()) {
        m_OutAnim.IncreaseFrame();
        m_ListOutAnim.IncreaseFrame();
        m_Layout.Animate();
        m_ListLayout.Animate();
        m_ScrollBar.Process();
        UpdateScissor();
        return;
    }
    m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
    m_ListLayout.UnbindAnimation(&m_ListOutAnim, m_ListLayout.FindGroup("G_inout"), false);
    BsMenuTab::s_Flags &= ~(BsMenuTab::MENU_IN | BsMenuTab::MENU_IN_DONE);
    StopSelf();
    Change(&BsMenuBestFriendList::State_Idle);
}

// 0x0030F8D4 DialogOut
void BsMenuBestFriendList::Trans_DialogOut()
{
    // empty (in the original too)
}

// 0x0030F8D8 LogonWait
void BsMenuBestFriendList::Trans_LogonWait()
{
    BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    netgame::StartConnectBestFriend();
    m_WaitIcon.Show();
}

// 0x0030F908 Out
void BsMenuBestFriendList::Trans_Out()
{
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
    m_OutAnim.SetFrame(0.0f);
    m_ListLayout.BindAnimation(&m_ListOutAnim, m_ListLayout.FindGroup("G_inout"), false);
    m_ListOutAnim.SetFrame(0.0f);
    BsMenuTab::s_Flags &= ~BsMenuTab::MENU_OUT;
    m_TopControl.m_Flags |= ButtonActionControl::DISABLED;
    m_NameControl.m_Flags |= ButtonActionControl::DISABLED;
    m_PassportControl.m_Flags |= ButtonActionControl::DISABLED;
    m_ScrollBar.SetFrozen(true);
    ButtonActionControl::DisableHandCursor();
    if (BsMenuBestFriendListMgr::s_Request != BsMenuBestFriendListMgr::REQUEST_NONE) {
        // the tabs go out with the menu, the scroll is kept for the return
        BsMenuMgr::s_Unknown950D24 = BsMenuTab::REQUEST_ALL_TOP_TABS_OUT;
        BsMenuBestFriendListMgr::s_Unknown95070C = m_ScrollBar.m_Scroll;
    }
}

// 0x0030FABC (name is ours)
void BsMenuBestFriendList::ShowNoFriends()
{
    SetListOff(true);
    SetFlagVisible(m_pMessagePane, true);
    SetFlagVisible(m_pListPane, false);
    m_ListLayout.Animate();
    if (netgame::NetGameMgr::s_pInstance->m_BestFriendMgr.GetHistoryCount() != 0) {
        SetLogDisabled(false);
    } else {
        SetLogDisabled(true);
    }
    SetSendToAllDisabled(true);
    if (m_TopNodes[TOP_BUTTON_ON].m_IsActive == true) {
        m_Layout.BindAnimation(&m_NgAnim, m_pOnGroup, false);
        m_NgAnim.SetFrame(0.0f);
        m_TopNodes[TOP_BUTTON_ON].m_IsActive = false;
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_NgAnim, m_pOnGroup, false);
    }
    m_TopNodes[TOP_BUTTON_OFF].Select(true);
    m_TopNodes[TOP_BUTTON_OFF].m_IsActive = false;
    SetFlagVisible(m_ScrollBar.m_pAll, false);
    script::WordFix<60> word;
    ReadUiWord(&word, SYS_2D_UI_BEST_FRIEND_NONE_REGISTERED);
    m_Message.SetText(&word);
    m_Message.CommitText();
}

// 0x0030FD10 (name is ours)
// (a nop entry into UpdateRows)
void BsMenuBestFriendList::OnScrollCallback(void* container)
{
    static_cast<BsMenuBestFriendList*>(container)->UpdateRows();
}

// 0x0030FD14 (name is ours)
void BsMenuBestFriendList::UpdateRows()
{
    GetSharedData();
    SvBestFriendList* list = SvGetBestFriendList();
    if (list == NULL) {
        return;
    }
    for (s32 i = 0; i < ROW_NUM; i++) {
        m_PassportNodes[i].m_IsActive = false;
        m_NameNodes[i].m_IsActive = false;
        SetFlagVisible(m_ContentNodes[i].m_pPane, false);
    }
    s32 row = 0;
    for (u32 index = m_ScrollBar.m_Scroll; index < BEST_FRIEND_NUM && row < ROW_NUM; index++) {
        const SvPersonalId* id = &list->GetFriend(index)->personalId;
        if (!id->IsValid()) {
            continue;
        }
        {
            script::WordFix<9> name;
            Func56DE5C(&name, NAME_WORD_KIND);
            MakePlayerName(&name, id->playerData.playerName, id->playerData.gender & 1);
            script::WordFix<14> word;
            script::UiMgr::s_pInstance->Begin(NULL);
            script::UiMgr::s_pInstance->GetPhrase()->SetWord2B4(name, 0);
            script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_VISITED_PLAYER_NAME, 0);
            script::UiMgr::s_pInstance->End();
            FitText(&m_Rows[row].m_Name, &word);
        }
        {
            script::WordFix<9> town;
            MakeTownName(&town, &id->townData);
            script::WordFix<14> word;
            script::UiMgr::s_pInstance->Begin(NULL);
            script::UiMgr::s_pInstance->GetPhrase()->SetWord2BC(town, 0);
            script::UiMgr::s_pInstance->ReadWord(&word, "SYS_2D_UI", SYS_2D_UI_VISITED_PLAYER_TOWN, 0);
            script::UiMgr::s_pInstance->End();
            FitText(&m_Rows[row].m_Town, &word);
        }
        // the passport of a boy
        g_FormatBuffer.format("%s_%02d", "P_pspo_M", row);
        SetFlagVisible(m_ListLayout.FindPane(g_FormatBuffer.getCString()), (id->playerData.gender & 1) == 0);
        SetFlagVisible(m_ContentNodes[row].m_pPane, true);
        m_PassportNodes[row].m_IsActive = true;
        m_NameNodes[row].m_IsActive = true;
        row++;
    }
    // the last two rows are not inside the frame
    m_PassportNodes[ROW_NUM - 1].m_IsActive = false;
    m_NameNodes[ROW_NUM - 1].m_IsActive = false;
    m_PassportNodes[VISIBLE_ROW_NUM].m_IsActive = false;
    m_NameNodes[VISIBLE_ROW_NUM].m_IsActive = false;
    UpdateRowLoops();
}

// 0x003108B8 (name is ours)
bool BsMenuBestFriendList::ProcessNameButtons()
{
    const bool isTabBusy = IsControlBusy(GetTabControl());
    const bool isTopBusy = IsControlBusy(m_TopControl);
    const bool isPassportBusy = IsControlBusy(m_PassportControl);
    if (isTabBusy | isTopBusy | isPassportBusy) {
        m_NameControl.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        m_NameControl.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_NameControl.ButtonActionControl::Update();
    if (m_NameControl.IsSelectingOk()) {
        BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        return true;
    }
    if (m_NameControl.IsSelectOkDone()) {
        // the chat with the friend
        g_BestFriendIndex = m_NameControl.GetPressedIndex() + m_ScrollBar.m_Scroll;
        BsMenuBestFriendListMgr::s_Request = BsMenuBestFriendListMgr::REQUEST_CHAT;
        Change(&BsMenuBestFriendList::State_Out);
        m_NameControl.UnselectCurrent();
    }
    return IsControlBusy(m_NameControl);
}

// 0x00310BAC LogoffWait
void BsMenuBestFriendList::State_LogoffWait()
{
    SetUiDialog(SYS_2D_UI_BEST_FRIEND_TURNED_OFF, SYS_2D_UI_BUTTON_OK);
    g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_FRIEND_SHOUT_OFF;
    m_pNextAction = NULL;
    m_pYesAction = &BsMenuBestFriendList::ShowOffline;
    m_pYesState = &BsMenuBestFriendList::State_Logoff;
    Change(&BsMenuBestFriendList::State_DialogRequest);
}

// 0x00310FDC (name is ours)
void BsMenuBestFriendList::SetRowDisabled(bool isDisabled, s32 row)
{
    m_ListLayout.BindAnimation(&m_ListNgAnim, m_pLineGroups[row], false);
    if (isDisabled) {
        m_ListNgAnim.SetFrame(0.0f);
        m_NameNodes[row].m_IsActive = false;
    } else {
        m_ListNgAnim.SetFrame(1.0f);
        m_NameNodes[row].m_IsActive = true;
    }
    m_ListLayout.Animate();
    m_ListLayout.UnbindAnimation(&m_ListNgAnim, m_pLineGroups[row], false);
    m_ListLayout.BindAnimation(&m_ListNgAnim, m_pTextGroups[row], false);
    if (isDisabled) {
        m_ListNgAnim.SetFrame(0.0f);
        m_NameNodes[row].m_IsActive = false;
    } else {
        m_ListNgAnim.SetFrame(1.0f);
        m_NameNodes[row].m_IsActive = true;
    }
    m_ListLayout.Animate();
    m_ListLayout.UnbindAnimation(&m_ListNgAnim, m_pTextGroups[row], false);
}

// 0x00311214 (name is ours)
void BsMenuBestFriendList::ShowConnecting()
{
    m_IsSwitching = 1;
    SetFlagVisible(m_pMessagePane, true);
    SetFlagVisible(m_pListPane, false);
    m_ListLayout.Animate();
    m_TopControl.m_Flags |= ButtonActionControl::DISABLED;
    m_NameControl.m_Flags |= ButtonActionControl::DISABLED;
    m_PassportControl.m_Flags |= ButtonActionControl::DISABLED;
    m_ScrollBar.SetFrozen(true);
    SetListOff(false);
    if (m_TopNodes[TOP_BUTTON_OFF].m_IsActive == true) {
        m_Layout.BindAnimation(&m_NgAnim, m_pOffGroup, false);
        m_NgAnim.SetFrame(0.0f);
        m_TopNodes[TOP_BUTTON_OFF].m_IsActive = false;
        m_Layout.Animate();
        m_Layout.UnbindAnimation(&m_NgAnim, m_pOffGroup, false);
    }
    SetLogDisabled(true);
    SetSendToAllDisabled(true);
    SelectOnOff(true);
    script::WordFix<60> word;
    ReadUiWord(&word, SYS_2D_UI_BEST_FRIEND_PREPARING_LIST);
    m_Message.SetText(&word);
    m_Message.CommitText();
}

// 0x003114A0 (name is ours)
bool BsMenuBestFriendList::ProcessPassportButtons()
{
    const bool isTabBusy = IsControlBusy(GetTabControl());
    const bool isTopBusy = IsControlBusy(m_TopControl);
    const bool isNameBusy = IsControlBusy(m_NameControl);
    if (isTabBusy | isTopBusy | isNameBusy) {
        m_PassportControl.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        m_PassportControl.m_Flags &= ~ButtonActionControl::DISABLED;
    }
    m_PassportControl.ButtonActionControl::Update();
    if (m_PassportControl.IsSelectingOk()) {
        BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        return true;
    }
    if (m_PassportControl.IsSelectOkDone()) {
        // the passport of the friend
        g_BestFriendIndex = m_PassportControl.GetPressedIndex() + m_ScrollBar.m_Scroll;
        BsMenuBestFriendListMgr::s_Request = BsMenuBestFriendListMgr::REQUEST_PASSPORT;
        Change(&BsMenuBestFriendList::State_Out);
        m_PassportControl.UnselectCurrent();
    }
    return IsControlBusy(m_PassportControl);
}

// 0x00311670 (name is ours)
void BsMenuBestFriendList::SetupPanes()
{
    m_pListPane = m_ListLayout.FindPane("N_list");
    m_pMessagePane = m_ListLayout.FindPane("N_msg");
    m_pMarkPane = m_Layout.FindPane("P_mark");
    m_pScreenGroup = m_Layout.FindGroup("G_scrn");
    m_pOnGroup = m_Layout.FindGroup("G_on");
    m_pOffGroup = m_Layout.FindGroup("G_off");
    m_pLogGroup = m_Layout.FindGroup("G_log");
    m_pSendGroup = m_Layout.FindGroup("G_sent");
    for (s32 i = 0; i < ROW_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", "G_line", i);
        m_pLineGroups[i] = m_ListLayout.FindGroup(g_FormatBuffer.getCString());
        g_FormatBuffer.format("%s_%02d", "G_text", i);
        m_pTextGroups[i] = m_ListLayout.FindGroup(g_FormatBuffer.getCString());
    }
}

// 0x003118D4 (name is ours)
void BsMenuBestFriendList::ShowDisconnecting()
{
    m_IsSwitching = 1;
    SetListOff(true);
    SetFlagVisible(m_pMessagePane, false);
    SetFlagVisible(m_pListPane, true);
    m_ListLayout.Animate();
    SetLogDisabled(true);
    SetSendToAllDisabled(true);
    SelectOnOff(false);
}

// 0x00311958 (name is ours)
void BsMenuBestFriendList::UpdateRowLoops()
{
    netgame::NetGameMgr* mgr = netgame::NetGameMgr::s_pInstance;
    if (!mgr->m_ConnectMgr.IsConnectedOrConnecting(netgame::ConnectMgr::CONNECTION_BEST_FRIEND)) {
        return;
    }
    const s32 scroll = m_ScrollBar.m_Scroll;
    for (s32 i = 0; i < ROW_NUM; i++) {
        if (!m_ContentNodes[i].m_pPane->IsVisible()) {
            continue;
        }
        const u32 index = i + scroll;
        if (index < BEST_FRIEND_NUM && mgr->m_FriendListMgr.GetBestFriendFlag(index)) {
            // the friend is online: the row blinks in step with the others
            if (m_RowLoopAnims[i].m_IsBound) {
                continue;
            }
            m_ListLayout.BindAnimation(&m_RowLoopAnims[i], m_pLineGroups[i], false);
            for (s32 j = 0; j < ROW_NUM; j++) {
                if (m_RowLoopAnims[j].IsBound()) {
                    m_RowLoopAnims[i].ssys::ma::lyt::FrameCtrl::SetFrame(m_RowLoopAnims[j].GetFrame());
                }
            }
            SetRowDisabled(false, i);
        } else {
            if (m_RowLoopAnims[i].IsBound()) {
                m_RowLoopAnims[i].ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
                m_ListLayout.Animate();
                m_ListLayout.UnbindAnimation(&m_RowLoopAnims[i], m_pLineGroups[i], false);
            }
            SetRowDisabled(true, i);
        }
    }
}

// 0x00311B94 DialogRequest
void BsMenuBestFriendList::State_DialogRequest()
{
    BsMenuTab* tab = BsMenuMgr::s_pInstance->m_pBsMenuTab;
    if (tab != NULL && IsControlBusy(tab->m_ButtonControl1)) {
        // the menu is left with a tab
        Change(&BsMenuBestFriendList::State_Out);
        return;
    }
    if (BsCommonDialog::GetInstance() != NULL || BsMenuMgr::Func6D406C(true)) {
        Change(&BsMenuBestFriendList::State_DialogIn);
    }
}

// 0x00311C74 DialogRequest
void BsMenuBestFriendList::Trans_DialogRequest()
{
    BsMenuTab* tab = BsMenuMgr::s_pInstance->m_pBsMenuTab;
    if (tab != NULL) {
        if (IsControlBusy(tab->m_ButtonControl1)) {
            return;
        }
        tab->UnselectCurrent();
    }
    m_ScrollBar.SetFrozen(true);
    ResetControls();
    BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
}

// 0x00311D88 (name is ours)
void BsMenuBestFriendList::SetupTopControl()
{
    ButtonActionControl::Description desc = {
        NULL, NULL, NULL, "friend_touch.bclan", "friend_select.bclan", "friend_touch_ok.bclan",
        "friend_select_ok.bclan", CONTROL_CURSOR_TIMER, NULL};
    desc.resAcc = &m_Reader;
    desc.layout = &m_Layout;
    m_TopControl.Initialize(desc, NULL);
    m_TopControl.m_Flags |= ButtonActionControl::ENABLE_BUTTON_SHORTCUT;
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, CURSOR_OFFSET_Y), 0, 0, NULL};
    const char* const panes[TOP_BUTTON_NUM] = {"B_on", "B_off", "B_log", "B_sent"};
    const char* const groups[TOP_BUTTON_NUM] = {"G_on", "G_off", "G_log", "G_sent"};
    for (s32 i = 0; i < TOP_BUTTON_NUM; i++) {
        info.pane = m_Layout.FindPane(panes[i]);
        info.group = m_Layout.FindGroup(groups[i]);
        info.index = i;
        info.input = 0;
        m_TopNodes[i].Initialize(info);
        m_TopControl.AddNode(&m_TopNodes[i], true);
    }
    m_TopControl.SetCursor(false);
    m_TopControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_TopControl.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
    m_TopNodes[TOP_BUTTON_ON].m_SeOk = SE_SYS_FRIEND_SHOUT_SW_ON_SELECTED;
    m_TopNodes[TOP_BUTTON_ON].m_OkSoundEnabled = true;
    m_TopNodes[TOP_BUTTON_ON].m_Se = SE_SYS_FRIEND_SHOUT_SW_ACTIVE;
    m_TopNodes[TOP_BUTTON_ON].m_SoundEnabled = true;
    m_TopNodes[TOP_BUTTON_ON].m_SoundMode = true;
    m_TopNodes[TOP_BUTTON_OFF].m_SeOk = SE_SYS_FRIEND_SHOUT_SW_OFF_SELECTED;
    m_TopNodes[TOP_BUTTON_OFF].m_OkSoundEnabled = true;
    m_TopNodes[TOP_BUTTON_OFF].m_Se = SE_SYS_FRIEND_SHOUT_SW_ACTIVE;
    m_TopNodes[TOP_BUTTON_OFF].m_SoundEnabled = true;
    m_TopNodes[TOP_BUTTON_OFF].m_SoundMode = true;
    m_TopNodes[TOP_BUTTON_LOG].m_SeOk = SE_SYS_FRIEND_LOG_SELECTED;
    m_TopNodes[TOP_BUTTON_LOG].m_OkSoundEnabled = true;
    m_TopNodes[TOP_BUTTON_LOG].m_Se = SE_SYS_FRIEND_LOG_ACTIVE;
    m_TopNodes[TOP_BUTTON_LOG].m_SoundEnabled = true;
    m_TopNodes[TOP_BUTTON_LOG].m_SoundMode = true;
    m_TopNodes[TOP_BUTTON_SEND_TO_ALL].m_SeOk = SE_SYS_FRIEND_SEND_ALL_SELECTED;
    m_TopNodes[TOP_BUTTON_SEND_TO_ALL].m_OkSoundEnabled = true;
    m_TopNodes[TOP_BUTTON_SEND_TO_ALL].m_Se = SE_SYS_FRIEND_SEND_ALL_ACTIVE;
    m_TopNodes[TOP_BUTTON_SEND_TO_ALL].m_SoundEnabled = true;
    m_TopNodes[TOP_BUTTON_SEND_TO_ALL].m_SoundMode = true;
}

// 0x00311FF8 Unregistration
void BsMenuBestFriendList::Trans_Unregistration()
{
    m_TopControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_NameControl.m_Flags &= ~ButtonActionControl::DISABLED;
    m_PassportControl.m_Flags &= ~ButtonActionControl::DISABLED;
    BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
}

// (inline) the control of the buttons of the rows (the groups found before, or by name)
DECOMP_ALWAYS_INLINE static void SetupRowControl(ButtonActionControl* control, ButtonActionNode* nodes, ::Layout* layout,
                                                 ssys::ma::lyt::ArcResAccReader* reader, const char* pane,
                                                 nw::lyt::Group* const* groups, const char* group, SeID seOk)
{
    ButtonActionControl::Description desc = {NULL,
                                             NULL,
                                             NULL,
                                             "friend_cntnt_touch.bclan",
                                             "friend_cntnt_select.bclan",
                                             "friend_cntnt_touch_ok.bclan",
                                             "friend_cntnt_select_ok.bclan",
                                             CONTROL_CURSOR_TIMER,
                                             NULL};
    desc.resAcc = reader;
    desc.layout = layout;
    control->Initialize(desc, NULL);
    control->m_Flags |= ButtonActionControl::ENABLE_BUTTON_SHORTCUT;
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, CURSOR_OFFSET_Y), 0, 0, NULL};
    for (s32 i = 0; i < BsMenuBestFriendList::ROW_NUM; i++) {
        g_FormatBuffer.format("%s_%02d", pane, i);
        info.pane = layout->FindPane(g_FormatBuffer.getCString());
        if (groups != NULL) {
            info.group = groups[i];
        } else {
            g_FormatBuffer.format("%s_%02d", group, i);
            info.group = layout->FindGroup(g_FormatBuffer.getCString());
        }
        info.index = i;
        info.input = 0;
        ButtonActionNode* node = &nodes[i];
        node->Initialize(info);
        control->AddNode(node, true);
        node->m_SeOk = seOk;
        node->m_OkSoundEnabled = true;
        node->m_Se = static_cast<SeID>(seOk - 1);
        node->m_SoundEnabled = true;
        node->m_SoundMode = true;
    }
    control->SetCursor(false);
    control->m_Flags &= ~ButtonActionControl::DISABLED;
    control->m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
}

// 0x00312258 (name is ours)
void BsMenuBestFriendList::SetupNameControl()
{
    SetupRowControl(&m_NameControl, m_NameNodes, &m_ListLayout, &m_Reader, "B_text", m_pTextGroups, NULL,
                    SE_SYS_FRIEND_NAME_SELECTED);
}

// 0x0031267C (name is ours)
void BsMenuBestFriendList::SetupPassportControl()
{
    SetupRowControl(&m_PassportControl, m_PassportNodes, &m_ListLayout, &m_Reader, "B_pspo", NULL, "G_pspo",
                    SE_SYS_FRIEND_PRF_SELECTED);
}

// 0x003128BC CheckSequenceLogon
void BsMenuBestFriendList::State_CheckSequenceLogon()
{
    if (net::Net::Get()->IsLocal()) {
        SetUiDialog(SYS_2D_UI_BEST_FRIEND_LOCAL_WIRELESS, SYS_2D_UI_BUTTON_OK);
        g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
        m_pNextAction = NULL;
        m_pYesAction = &BsMenuBestFriendList::ShowOffline;
        m_pYesState = &BsMenuBestFriendList::State_Logoff;
        Change(&BsMenuBestFriendList::State_DialogRequest);
        return;
    }
    if (netgame::Func350D40() && !netgame::Func23CBF0()) {
        if (!netgame::Func23CB00()) {
            SetUiDialog(SYS_2D_UI_PERSONAL_DATA_AUTHORIZATION, SYS_2D_UI_BUTTON_NEXT);
            m_pNextAction = &BsMenuBestFriendList::OpenSeeParentalControlsDialog;
            Change(&BsMenuBestFriendList::State_DialogRequest);
            return;
        }
        if (!netgame::Func23CBC0()) {
            SetUiDialog(SYS_2D_UI_COPPA_RESTRICTED_1, SYS_2D_UI_BUTTON_NEXT);
            if (netgame::Func23CC18() || netgame::Func23CBE0()) {
                m_pNextAction = &BsMenuBestFriendList::OpenRestrictedDialogA;
            } else if (!netgame::Func23C4DC()) {
                m_pNextAction = &BsMenuBestFriendList::OpenRestrictedDialogB;
            } else if (SvIsTransferableIdOfConsole()) {
                m_pNextAction = &BsMenuBestFriendList::OpenRestrictedDialogA;
            } else {
                m_pNextAction = &BsMenuBestFriendList::OpenRestrictedDialogC;
            }
            Change(&BsMenuBestFriendList::State_DialogRequest);
            return;
        }
    }
    if (!netgame::Func23C4CC() || !netgame::Func23CC18()) {
        SetUiDialog(SYS_2D_UI_BEST_FRIEND_PARENTAL_CONTROLS, SYS_2D_UI_BUTTON_OK);
        g_CommonDialogArg.openSound = CommonDialogArg::OPEN_SOUND_ERROR;
        m_pNextAction = NULL;
        m_pYesAction = &BsMenuBestFriendList::ShowOffline;
        m_pYesState = &BsMenuBestFriendList::State_Logoff;
        Change(&BsMenuBestFriendList::State_DialogRequest);
        return;
    }
    if (!netgame::Func350BA8()) {
        SetUiDialog(SYS_2D_UI_BEST_FRIEND_EULA_REQUIRED, SYS_2D_UI_BUTTON_NEXT);
        m_pNextAction = &BsMenuBestFriendList::OpenEulaRetryDialog;
        Change(&BsMenuBestFriendList::State_DialogRequest);
        return;
    }
    Change(&BsMenuBestFriendList::State_LogonWait);
}

// 0x00312D48 CheckSequenceLogon
void BsMenuBestFriendList::Trans_CheckSequenceLogon()
{
    // empty (in the original too)
}

// 0x00312D4C slot 0x30
oml::framework::Result BsMenuBestFriendList::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_ListLayout, true);
    return oml::framework::RESULT_SUCCESS;
}

// 0x00312D7C slot 0x0C
oml::framework::Result BsMenuBestFriendList::Initialize()
{
    if (!m_Reader.ReadArc("Layout/Friend/friend.arc")) {
        return oml::framework::RESULT_RETRY;
    }
    font::Mgr* fonts = font::Mgr::s_pInstance;
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                    fonts->GetFont(font::GARDEN_MSG_16));
    m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_RUBY)->getCString(),
                                                    fonts->GetFont(font::GARDEN_RUBY));
    m_Layout.m_pArcReader = &m_Reader;
    m_Layout.Build("friend.bclyt", NULL, CMD_CACHE_SIZE);
    m_InAnim.Initialize("friend_in.bclan", &m_Reader);
    m_OutAnim.Initialize("friend_out.bclan", &m_Reader);
    m_OffAnim.Initialize("friend_off.bclan", &m_Reader);
    m_NgAnim.Initialize("friend_ng.bclan", &m_Reader);
    m_LoopAnim.Initialize("friend_loop.bclan", &m_Reader);
    m_LogAnim.Initialize("friend_log.bclan", &m_Reader);
    m_ListLayout.m_pArcReader = &m_Reader;
    m_ListLayout.Build("friend_cntnt.bclyt", NULL, LIST_CMD_CACHE_SIZE);
    m_ListInAnim.Initialize("friend_cntnt_in.bclan", &m_Reader);
    m_ListOutAnim.Initialize("friend_cntnt_out.bclan", &m_Reader);
    m_ListFadeInAnim.Initialize("friend_cntnt_fade_in.bclan", &m_Reader);
    m_ListFadeOutAnim.Initialize("friend_cntnt_fade_out.bclan", &m_Reader);
    m_ListOffAnim.Initialize("friend_cntnt_off.bclan", &m_Reader);
    m_ListNgAnim.Initialize("friend_cntnt_ng.bclan", &m_Reader);
    for (s32 i = 0; i < ROW_NUM; i++) {
        m_RowLoopAnims[i].Initialize("friend_cntnt_loop.bclan", &m_Reader);
    }
    m_SelectOkAnim.Initialize("friend_cntnt_select_ok.bclan", &m_Reader);
    SetupPanes();
    SetupTexts();
    SetOnText();
    SetOffText();
    SetSendToAllText();
    SetupScrollBar();
    UpdateScissor();
    SetupTopControl();
    SetupNameControl();
    SetupPassportControl();
    m_Layout.BindAnimation(&m_LoopAnim, m_pSendGroup, false);
    m_Layout.BindAnimation(&m_LogAnim, m_pLogGroup, false);
    m_WaitIcon.Initialize();
    m_WaitIcon.SetParent(m_Layout.FindPane("N_wait_pos_00"));
    m_WaitIcon.m_Sound = SE_SYS_WAITING_CONNECT;
    Start("BsMenuBestFriendList", s_StateInfos, 17);
    s_IsOpen = 1;
    return oml::framework::RESULT_SUCCESS;
}

// 0x003133E0 slot 0x24
oml::framework::Result BsMenuBestFriendList::Calc()
{
    // the menu closes with the others (not while it goes in or out)
    if (state::Mode<BsMenuBestFriendList>::GetState() != &BsMenuBestFriendList::State_In &&
        state::Mode<BsMenuBestFriendList>::GetState() != &BsMenuBestFriendList::State_Out &&
        (BsMenuTab::s_Flags & BsMenuTab::MENU_OUT)) {
        Change(&BsMenuBestFriendList::State_Out);
    }
    Call();
    m_WaitIcon.Calc();
    m_Layout.Animate();
    m_ListLayout.Animate();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00313524 slot 0x18
oml::framework::Result BsMenuBestFriendList::Finalize()
{
    m_Reader.Clear();
    m_Layout.UnbindAllAnimation();
    m_ListLayout.UnbindAllAnimation();
    m_ScrollBar.Finalize();
    m_WaitIcon.Finalize();
    s_IsOpen = 0;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00313574 (name after the RTTI)
BsMenuBestFriendList::BsMenuBestFriendList()
    : m_ScrollBar(this), m_pListPane(NULL), m_pMessagePane(NULL), m_pMarkPane(NULL), m_pScreenGroup(NULL),
      m_pOnGroup(NULL), m_pOffGroup(NULL), m_pLogGroup(NULL), m_pSendGroup(NULL), m_pYesAction(NULL),
      m_pNoAction(NULL), m_pYesState(NULL), m_pNoState(NULL), m_pNextAction(NULL), m_OnText(15), m_OffText(15),
      m_SendToAllText(30), m_Message(60), m_IsSwitching(0), m_IsIntroDone(0)
{
}

// 0x00313898 slot 0x00
// 0x00313888 (deleting dtor)
// 0x00777A2C (thunk)
// 0x00777A18 (deleting thunk)
BsMenuBestFriendList::~BsMenuBestFriendList()
{
    // (only the members are destroyed)
}

// 0x00627404 (folded) LogoffWait
void BsMenuBestFriendList::Trans_LogoffWait()
{
    netgame::StopConnectBestFriend();
}

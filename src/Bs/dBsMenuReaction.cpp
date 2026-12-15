#include "Bs/dBsMenuReaction.h"
#include "Player/dPlayerApi.h"

#include <new>

#include "ambcam/dCameraImports.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsMenuTab.h"
#include "Other/dControl1Button.h"
#include "Other/dFormatBuffer.h"
#include "Player/player_Extern.h"
#include "script/dSys2DUiLabel.h"
#include "Sound/dSoundLabel.h"
#include "sead/seadNew.h"
#include "Sound/dSoundMgr.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"

extern const nn::math::VEC3 VEC3_ZERO;

namespace {
// the command cache size of the layout
const u32 CMD_CACHE_SIZE = 0x6000;
// the frames a dragged icon waits on a page button before the page changes
const s32 PAGE_REPEAT_DELAY = 11;
// the frames the name window stays
const s32 NAME_TIME = 60;
// the page buttons choose by the pad
const u32 PAGE_LEFT_INPUT = BsMenuMgr::INPUT_DPAD_LEFT;
const u32 PAGE_RIGHT_INPUT = BsMenuMgr::INPUT_DPAD_RIGHT;
// the input of the close button on the amiibo Camera stage
const u32 CAMERA_CLOSE_INPUT = BsMenuMgr::INPUT_B;
// the result of BsMenuMgr while the menu is open
const u8 MENU_RESULT_OPEN = 2;
const u8 MENU_RESULT_CLOSED = 0;
// the empty value of emotePage of the player: the first page is shown
const s8 EMOTE_PAGE_FIRST = -1;
const s8 EMOTE_PAGE_SECOND = 0;

// (inline) the icon of the control was dropped on another one
DECOMP_ALWAYS_INLINE bool IsDropped(const DragIconControl& control)
{
    return control.IsSelectOkDone() && control.m_pDropTarget != NULL;
}

// (inline) the control chooses (or chose) an icon that was dropped on another one
DECOMP_ALWAYS_INLINE bool IsDropChosen(const DragIconControl& control)
{
    return (control.IsSelectOkDone() || control.IsSelectOkOngoing()) && control.m_pDropTarget != NULL;
}

// (inline) the control chooses (or chose) a button
DECOMP_ALWAYS_INLINE bool IsDeciding(const ButtonActionControl& control)
{
    return control.IsSelectOkDone() || control.IsSelectOkOngoing();
}

// (inline) the disabled flag of a control
DECOMP_ALWAYS_INLINE void SetControlDisabled(ButtonActionControl& control, bool isDisabled)
{
    if (isDisabled) {
        control.m_Flags |= ButtonActionControl::DISABLED;
    } else {
        control.m_Flags &= ~ButtonActionControl::DISABLED;
    }
}
} // namespace

// 0x00951020
BsMenuReaction* BsMenuReaction::s_pInstance;

// 0x00853BB8
const BsMenuReaction::Info BsMenuReaction::s_StateInfos[7] = {
    {"入場", &BsMenuReaction::Trans_In, &BsMenuReaction::State_In},
    {"退場", &BsMenuReaction::Trans_Out, &BsMenuReaction::State_Out},
    {"ボタン入場", &BsMenuReaction::Trans_ButtonIn, &BsMenuReaction::State_ButtonIn},
    {"ボタン退場", &BsMenuReaction::Trans_ButtonOut, &BsMenuReaction::State_ButtonOut},
    {"監視処理", &BsMenuReaction::Trans_Main, &BsMenuReaction::State_Main},
    {"ページ切り替え", &BsMenuReaction::Trans_PageChange, &BsMenuReaction::State_PageChange},
    {"何もしない", &BsMenuReaction::Trans_None, &BsMenuReaction::State_None},
};

// 0x007EEC84
template oml::framework::Process* oml::framework::Process::Create<BsMenuReaction>();

// (inline) the player whose reactions are shown on the amiibo Camera stage
DECOMP_ALWAYS_INLINE SvPlayer* BsMenuReaction::GetCameraPlayer()
{
    SvPlayer* player = Func27AC0C(&GetGardenData()->players);
    if (player == NULL) {
        for (u32 i = 0; i < 4; i++) {
            player = GetGardenData()->players.Get(static_cast<u8>(i));
            if (player != NULL) {
                break;
            }
        }
    }
    return player;
}

// 0x0025D28C 入場
void BsMenuReaction::State_In()
{
    if (m_IsClosed) {
        Stop();
        Change(&BsMenuReaction::State_None);
        return;
    }
    bool isButtonsDone = true;
    if (m_pCameraButtons != NULL) {
        isButtonsDone = !m_pCameraButtons->IsBusy();
    }
    if (m_InAnim.IsDone() && isButtonsDone) {
        m_Layout.UnbindAnimation(&m_InAnim);
        Change(&BsMenuReaction::State_ButtonIn);
    } else {
        m_InAnim.IncreaseFrame();
    }
}

// 0x0025D330 入場
void BsMenuReaction::Trans_In()
{
    BsMenuTab::s_Flags = (BsMenuTab::s_Flags & ~BsMenuTab::MENU_IN_DONE) | BsMenuTab::MENU_IN;
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
    if (m_pCameraButtons != NULL) {
        m_pCameraButtons->StartIn();
        SoundMgr::PlaySound(SE_SYS_MAIN_TAB_UI_OPEN, 0.0f);
    }
}

// 0x0025D3B4 (name is ours)
void BsMenuReaction::UpdateEnabled()
{
    if (m_IsChosen) {
        return;
    }
    if (m_IsCamera == true) {
        const bool isRewound = !ambcam::g_pUnknown1ED34->Func14FF88();
        if (m_IsGroupAnimRewound == isRewound) {
            return;
        }
        m_IsGroupAnimRewound = !m_IsGroupAnimRewound;
        for (s32 i = 0; i < REACTION_NUM; i++) {
            ReactionDragIconNode* node = &m_Nodes[i];
            node->UpdateIcon();
            if (node->IsIconVisible()) {
                node->SetGroupAnimation(m_IsGroupAnimRewound);
                node->m_IsActive = !m_IsGroupAnimRewound;
            }
        }
        return;
    }
    if (PlayerCanUseReaction() != m_IsEnabled) {
        if (m_IsEnabled == true) {
            m_Control.Cancel();
        }
        m_IsEnabled = !m_IsEnabled;
        for (s32 i = 0; i < REACTION_NUM; i++) {
            m_Nodes[i].m_IsDropTarget = m_IsEnabled;
            if (m_IsEnabled == true) {
                m_Nodes[i].UpdateIcon();
            } else {
                m_Nodes[i].m_IsActive = m_IsEnabled;
            }
        }
        if (m_IsEnabled == true && !m_Control.IsSelectOkDone() && !m_Control.IsSelectOkOngoing()) {
            m_Control.Reset();
            m_Control.UnselectActive();
        }
    }
    if (PlayerIsBusyForReaction() != m_IsGroupAnimRewound) {
        m_IsGroupAnimRewound = !m_IsGroupAnimRewound;
        for (s32 i = 0; i < REACTION_NUM; i++) {
            m_Nodes[i].SetGroupAnimation(m_IsGroupAnimRewound);
        }
    }
}

// 0x0025D5A4 slot 0x44
void BsMenuReaction::OnClose()
{
    m_IsClosed = true;
}

// 0x0025D5B8 退場
void BsMenuReaction::State_Out()
{
    bool isButtonsDone = true;
    if (m_pCameraButtons != NULL) {
        isButtonsDone = !m_pCameraButtons->IsBusy();
    }
    if (m_OutAnim.IsDone() && isButtonsDone) {
        m_Layout.UnbindAnimation(&m_OutAnim);
        BsMenuTab::s_Flags &= ~(BsMenuTab::MENU_IN | BsMenuTab::MENU_IN_DONE);
        BsMenuMgr::s_pInstance->m_pBsMenuReaction = NULL;
        Change(&BsMenuReaction::State_None);
        Stop();
    } else {
        m_OutAnim.IncreaseFrame();
    }
}

// 0x0025D654 退場
void BsMenuReaction::Trans_Out()
{
    m_Layout.BindAnimation(&m_OutAnim);
    m_OutAnim.SetFrame(0.0f);
    if (m_NameWindow.m_IsShown == true) {
        m_NameWindow.Hide();
    }
    if (m_pCameraButtons != NULL) {
        m_pCameraButtons->StartOut();
    }
}

// 0x0025D6B4 何もしない
void BsMenuReaction::State_None()
{
    // empty (in the original too)
}

// 0x0025D6B8 ページ切り替え
void BsMenuReaction::State_PageChange()
{
    if (m_Control.m_pFunc == &ButtonActionControl::FUN_002f7300) {
        m_IsBusy = true;
    }
    if (!m_pPageAnim->IsDone()) {
        m_pPageAnim->IncreaseFrame();
        return;
    }
    m_Layout.UnbindAnimation(m_pPageAnim);
    if (m_PageButton != -1) {
        m_PageButtons[m_PageButton].EndSelectOk();
        m_PageButtons[m_PageButton].Select(false);
    } else {
        m_Control.Reset();
        m_Control.UnselectActive();
    }
    m_IconGroup.m_IsDropEnabled = true;
    m_PageGroup.m_IsDropEnabled = true;
    // the button to the page that is shown is off
    m_PageButtons[0].m_IsActive = !m_IsFirstPage;
    m_PageButtons[0].m_IsDropTarget = !m_IsFirstPage;
    m_PageButtons[1].m_IsActive = m_IsFirstPage;
    m_PageButtons[1].m_IsDropTarget = m_IsFirstPage;
    if (m_IsCamera && m_NameIndex != -1) {
        if (m_IsFirstPage ? m_NameIndex < PAGE_REACTION_NUM : m_NameIndex >= PAGE_REACTION_NUM) {
            m_PendingNameIndex = -1;
        }
    }
    Change(&BsMenuReaction::State_Main);
}

// 0x0025D87C 監視処理
void BsMenuReaction::State_Main()
{
    UpdateName();
    // the tabs take no input while an icon is touched
    if (BsMenuTab::s_Flags & BsMenuTab::DO_NOT_UPDATE_BUTTONS) {
        if (m_Control.m_pCurrent == NULL) {
            BsMenuTab::s_Flags &= ~BsMenuTab::DO_NOT_UPDATE_BUTTONS;
        }
    } else if (m_Control.m_pCurrent != NULL) {
        BsMenuTab::s_Flags |= BsMenuTab::DO_NOT_UPDATE_BUTTONS;
    }
    // the name window closes after a while
    if (m_NameWindow.m_IsShown && m_IsCamera != true) {
        if (m_NameTimer < m_NameTime) {
            m_NameTimer++;
        }
        if (m_NameTimer >= m_NameTime) {
            m_NameWindow.Close();
            m_PendingNameIndex = -1;
            m_NameIndex = -1;
        }
    }
    if (m_IsClosed) {
        m_Control.Cancel();
        m_IsBusy = true;
        Change(&BsMenuReaction::State_ButtonOut);
        return;
    }
    DragIconControl* control = &m_Control;
    if (control->IsSelectOkDone()) {
        if (IsDropped(*control)) {
            // the icons trade places
            const s32 src = control->GetCurrentIndex();
            const s32 dst = control->GetDropTargetIndex();
            if (src < REACTION_NUM && dst < REACTION_NUM) {
                SvPlayer* player = m_IsCamera ? GetCameraPlayer() : SvGetCurrentPlayer();
                if (player != NULL) {
                    if (m_IsCamera) {
                        if (m_NameIndex == src) {
                            m_NameIndex = dst;
                        } else if (m_NameIndex == dst) {
                            m_NameIndex = src;
                        }
                    }
                    player->emotes.Swap(src, dst);
                    m_Nodes[src].UpdateIcon();
                    m_Nodes[dst].UpdateIcon();
                }
            }
            control->EndDrag(true, SE_SYS_ITEM_ICON_SET);
        } else {
            m_IsChosen = false;
            control->UnselectCurrent();
            control->Reset();
        }
    } else if (control->IsSelectingOk()) {
        if (!IsDropChosen(*control)) {
            const s32 index = control->GetSelectedIndex();
            if (index < REACTION_NUM) {
                m_IsChosen = true;
                React(index);
                m_IconGroup.m_IsEnabled = false;
                m_IsReacting = true;
                return;
            }
            // a page button
            m_PageButton = -1;
            const bool isFirst = index == REACTION_NUM;
            m_IsFirstPage = isFirst;
            m_pPageAnim = isFirst ? &m_ToLeftAnim : &m_ToRightAnim;
            m_IsBusy = true;
            Change(&BsMenuReaction::State_PageChange);
            return;
        }
    } else if (m_Control.m_IsDragging) {
        const s32 target = m_Control.GetDropTargetIndex();
        if (m_NameWindow.m_IsShown == true && m_IsCamera) {
            m_NameWindow.Hide();
            m_PendingNameIndex = -1;
        }
        if (target != -1) {
            if (target < REACTION_NUM) {
                m_PageRepeat = PAGE_REPEAT_DELAY;
            } else if (--m_PageRepeat <= 0) {
                // the icon waited on a page button
                m_PageButton = target - REACTION_NUM;
                m_PageButtons[m_PageButton].BeginSelectOk();
                const bool isFirst = target == REACTION_NUM;
                m_IsFirstPage = isFirst;
                m_pPageAnim = isFirst ? &m_ToLeftAnim : &m_ToRightAnim;
                Change(&BsMenuReaction::State_PageChange);
                return;
            }
        }
    }
    // the close buttons
    bool isCameraClosed = false;
    if (m_pCameraControl != NULL) {
        isCameraClosed = m_pCameraControl->IsSelectOkDone();
    }
    if (m_Button.m_Control.IsSelectOkDone() || isCameraClosed) {
        BsMenuMgr::s_Result = MENU_RESULT_CLOSED;
        m_IsBusy = true;
        Change(&BsMenuReaction::State_ButtonOut);
        return;
    }
    // the buttons of the camera
    if (m_pCameraButtons != NULL) {
        ambcam::Unknown1ED34* camera = ambcam::g_pUnknown1ED34;
        if (m_pCameraButtons->m_Unknown0x468 == 0) {
            camera->Func14FF98();
            m_pCameraButtons->Func14FFA8(camera->Func14FFA0());
            m_HasCameraReaction = false;
            m_pCameraButtons->Func14FFB0(false);
            m_pCameraButtons->m_Unknown0x468 = -1;
            m_NameIndex = -1;
            m_PendingNameIndex = -1;
        } else if (m_pCameraButtons->m_Unknown0x468 == 1) {
            camera->Func14FFB8(0);
            m_HasCameraReaction = false;
            m_pCameraButtons->Func14FFB0(false);
            m_pCameraButtons->m_Unknown0x468 = -1;
            m_NameIndex = -1;
            m_PendingNameIndex = -1;
        }
    }
    // after a reaction the icons take input again
    if (m_IsReacting) {
        if (m_IsCamera == true) {
            m_PageRepeat = PAGE_REPEAT_DELAY;
            m_PageButton = -1;
            m_IconGroup.m_IsEnabled = true;
            m_IsReacting = false;
        } else if (PlayerCanUseReaction()) {
            BsMenuTab::s_Flags &= ~BsMenuTab::FLAG_NO_DEMO_CHECK;
            m_PageRepeat = PAGE_REPEAT_DELAY;
            m_PageButton = -1;
            m_IconGroup.m_IsEnabled = true;
            m_IsReacting = false;
        }
    }
}

// 0x0025DEE0 何もしない
void BsMenuReaction::Trans_None()
{
    // empty (in the original too)
}

// 0x0025DEE4 ページ切り替え
void BsMenuReaction::Trans_PageChange()
{
    if (m_IsCamera && m_NameWindow.m_IsShown == true) {
        m_NameWindow.Hide();
    }
    m_Layout.BindAnimation(m_pPageAnim);
    m_pPageAnim->SetFrame(0.0f);
    m_IconGroup.m_IsDropEnabled = false;
    m_PageGroup.m_IsDropEnabled = false;
}

// 0x0025DF64 監視処理
void BsMenuReaction::Trans_Main()
{
    m_IsBusy = false;
    m_PageRepeat = PAGE_REPEAT_DELAY;
    m_PageButton = -1;
}

// 0x0025DFA0 (name is ours)
bool BsMenuReaction::React(s32 index)
{
    bool result = false;
    SvPlayer* player = m_IsCamera ? GetCameraPlayer() : g_pSvCurrentPlayer;
    if (player == NULL) {
        return false;
    }
    if (m_IsCamera == true) {
        ambcam::g_pUnknown1ED34->Func14FFB8(player->emotes.emoticons[index]);
        m_HasCameraReaction = true;
        if (m_pCameraButtons != NULL) {
            m_pCameraButtons->Func14FFB0(true);
        }
        m_NameIndex = index;
    } else if (PlayerCanUseReaction()) {
        BsMenuTab::s_Flags |= BsMenuTab::FLAG_NO_DEMO_CHECK;
        result = PlayerDoEmoticon(player->emotes.emoticons[index], 1, 0, 0, 0);
    }
    return result;
}

// 0x0025E0E8 (name is ours)
void BsMenuReaction::UpdateName()
{
    if (m_IsCamera != true) {
        if (!m_Control.UpdateNameWindow(&m_NameWindow, &m_NameIndex, &m_PendingNameIndex,
                                        &DragIconControl::GetNameIndex)) {
            return;
        }
        if (!m_IsEnabled || m_NameIndex >= REACTION_NUM) {
            m_PendingNameIndex = -1;
            m_NameIndex = -1;
            return;
        }
        script::WordFix<32> word;
        m_Nodes[m_NameIndex].GetName(&word);
        m_NameWindow.Open(&word, m_Nodes[m_NameIndex].GetParentPane(), &VEC3_ZERO);
        m_NameTimer = 0;
        return;
    }
    // the reaction of the camera, on its page
    if (m_IsEnabled && m_NameIndex != -1 && m_NameIndex < REACTION_NUM &&
        (m_IsFirstPage ? m_NameIndex < PAGE_REACTION_NUM : m_NameIndex >= PAGE_REACTION_NUM)) {
        if (m_PendingNameIndex == m_NameIndex) {
            return;
        }
        if (m_NameWindow.m_IsShown == true) {
            m_NameWindow.Hide();
        }
        script::WordFix<32> word;
        m_Nodes[m_NameIndex].GetName(&word);
        m_NameWindow.Open(&word, m_Nodes[m_NameIndex].GetParentPane(), &VEC3_ZERO);
        m_PendingNameIndex = m_NameIndex;
        return;
    }
    if (m_NameWindow.m_IsShown == true) {
        m_NameWindow.Hide();
    }
}

// 0x0025E3FC ボタン入場
void BsMenuReaction::State_ButtonIn()
{
    if (m_IsClosed) {
        Stop();
        Change(&BsMenuReaction::State_None);
        return;
    }
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuReaction::State_Main);
    }
}

// 0x0025E464 ボタン入場
void BsMenuReaction::Trans_ButtonIn()
{
    if (!m_IsButtonHidden) {
        m_Button.m_Control.StartIn();
    }
    BsMenuTab::s_Flags |= BsMenuTab::MENU_IN_DONE;
}

// 0x0025E49C (name is ours)
bool BsMenuReaction::CanDrop(s32, s32)
{
    return false;
}

// 0x0025E4A4 ボタン退場
void BsMenuReaction::State_ButtonOut()
{
    if (!m_Button.m_Control.IsBusy()) {
        Change(&BsMenuReaction::State_Out);
    }
}

// 0x0025E4D8 ボタン退場
void BsMenuReaction::Trans_ButtonOut()
{
    if (!m_IsButtonHidden) {
        m_Button.m_Control.StartOut();
    }
    BsMenuTab::s_Flags &= ~BsMenuTab::MENU_OUT;
}

// 0x0025E510 (name is ours)
void BsMenuReaction::UpdateFromCamera()
{
    ambcam::Unknown1ED34* camera = ambcam::g_pUnknown1ED34;
    SvPlayer* player = m_IsCamera ? GetCameraPlayer() : g_pSvCurrentPlayer;
    m_NameIndex = -1;
    m_PendingNameIndex = -1;
    if (camera->Func14FFC0() && player != NULL) {
        const u8 reaction = camera->Func14FFC8();
        for (s32 i = 0; i < REACTION_NUM; i++) {
            if (player->emotes.IsSet(i) && player->emotes.emoticons[i] == reaction) {
                m_NameIndex = i;
                break;
            }
        }
    }
    m_pCameraButtons->Func14FFD0();
    m_HasCameraReaction = camera->Func14FFC0();
    m_pCameraButtons->Func14FFB0(m_HasCameraReaction);
    m_pCameraButtons->Func14FFA8(camera->Func14FFA0());
}

// 0x0025E674 slot 0x30
oml::framework::Result BsMenuReaction::Draw()
{
    if (!m_IsButtonHidden) {
        m_Button.Draw();
    }
    m_Layout.Animate();
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
    if (m_pCameraButtons != NULL) {
        m_pCameraButtons->Draw();
    }
    m_Control.DrawDraggedIcons();
    m_NameWindow.Draw();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0025E6E0 slot 0x0C
oml::framework::Result BsMenuReaction::Initialize()
{
    BsMenuMgr::s_pInstance->m_pBsMenuReaction = this;
    if (BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) {
        m_IsClosed = true;
    }
    const bool isRead = m_Reader.ReadArc("Layout/Menu/react.arc") & m_NameWindow.ReadArchive();
    if (!(m_Button.ReadArchive() & isRead)) {
        return oml::framework::RESULT_RETRY;
    }
    if (m_IsClosed == true) {
        return oml::framework::RESULT_FAIL;
    }
    switch (m_InitStep) {
    case 0: {
        if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
            m_IsCamera = true;
        }
        BsMenuMgr::s_Result = MENU_RESULT_OPEN;
        m_Layout.m_pArcReader = &m_Reader;
        g_FormatBuffer.format("%s.bclyt", "react");
        m_Layout.Build(g_FormatBuffer.getCString(), NULL, CMD_CACHE_SIZE);
        g_FormatBuffer.format("%s_%s.bclan", "react_icon", "kind");
        m_KindAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        g_FormatBuffer.format("%s_%s.bclan", "react", "in");
        m_InAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        g_FormatBuffer.format("%s_%s.bclan", "react", "out");
        m_OutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        g_FormatBuffer.format("%s_%s.bclan", "react", "to_R");
        m_ToRightAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        g_FormatBuffer.format("%s_%s.bclan", "react", "to_L");
        m_ToLeftAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        // the page of the player
        SvPlayer* player = m_IsCamera ? GetCameraPlayer() : g_pSvCurrentPlayer;
        if (player != NULL) {
            m_IsFirstPage = player->emotePage != 0;
        }
        // on the amiibo Camera stage the page of the reaction of the camera
        if (m_IsCamera) {
            ambcam::Unknown1ED34* camera = ambcam::g_pUnknown1ED34;
            if (camera->Func14FFC0() && player != NULL) {
                const u8 reaction = camera->Func14FFC8();
                for (s32 i = 0; i < REACTION_NUM; i++) {
                    if (player->emotes.IsSet(i) && player->emotes.emoticons[i] == reaction) {
                        m_NameIndex = i;
                        m_IsFirstPage = i < PAGE_REACTION_NUM;
                        break;
                    }
                }
            }
        }
        // the layout shows the page
        m_pPageAnim = m_IsFirstPage ? &m_ToLeftAnim : &m_ToRightAnim;
        m_Layout.BindAnimation(m_pPageAnim);
        m_pPageAnim->SetLastFrame();
        m_Layout.Animate();
        m_Layout.UnbindAnimation(m_pPageAnim);
        m_PageButtons[0].m_IsActive = !m_IsFirstPage;
        m_PageButtons[0].m_IsDropTarget = !m_IsFirstPage;
        m_PageButtons[1].m_IsActive = m_IsFirstPage;
        m_PageButtons[1].m_IsDropTarget = m_IsFirstPage;
        break;
    }
    case 1: {
        if (m_IsCamera) {
            // the buttons of the camera with a close button of their own
            ssys::ma::lyt::ArcResAccReader* reader = &ambcam::g_pUnknown1ED3C->m_Reader;
            sead::Heap* heap = ssys::ma::lyt::GetAllocator()->m_pHeap;
            m_pCameraButtons = new (heap, 4) LytReactionButton(reader);
            m_pCameraButtons->Initialize();
            ambcam::Unknown1ED34* camera = ambcam::g_pUnknown1ED34;
            m_pCameraButtons->Func14FFD0();
            m_HasCameraReaction = camera->Func14FFC0();
            m_pCameraButtons->Func14FFB0(m_HasCameraReaction);
            m_pCameraButtons->Func14FFA8(camera->Func14FFA0());
            m_pCameraControl = new (heap, 4) Control1Button();
            m_pCameraControl->Initialize();
            m_pCameraControl->m_pLayout = &m_pCameraButtons->m_Layout;
            m_pCameraControl->SetText(SYS_2D_UI_BUTTON_CLOSE, "SYS_2D_UI");
            m_pCameraControl->SetDecide(false);
            m_pCameraControl->SetPane(m_pCameraButtons->GetButtonPane());
            m_pCameraControl->SetInput(CAMERA_CLOSE_INPUT);
            m_pCameraControl->m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_NODE_SHORTCUT;
            m_pCameraControl->m_Flags |= ButtonActionControl::DISABLED;
            m_pCameraControl->SetIn();
            if (BsMenuMgr::s_Unknown950D22 == 0) {
                m_pCameraControl->SetDisabled(true);
            }
        }
        m_Button.Setup(0);
        m_Button.m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH;
        m_Button.m_Control.SetDecide(false);
        m_Button.m_Control.SetText(SYS_2D_UI_BUTTON_CLOSE, "SYS_2D_UI");
        m_Control.InitializeDrag();
        m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH;
        m_Control.m_pCanDrop = &BsMenuReaction::CanDrop;
        DragIconGroup::SetupArg arg = {
            NULL,
            NULL,
            NULL,
            NULL,
            NULL,
            NULL,
            "react_icon_touch.bclan",
            "react_icon_select.bclan",
            "react_icon_touch_ok.bclan",
            "react_icon_select_ok.bclan",
            "react_icon_catch.bclan",
        };
        arg.markerResAcc = &m_Reader;
        arg.layout = &m_Layout;
        arg.marker = m_Layout.FindPane("N_slct");
        g_FormatBuffer.format("%s_%s.bclan", "react", "on_itm_hole");
        arg.markerAnim = g_FormatBuffer.getCString();
        arg.resAcc = &m_Reader;
        m_IconGroup.Setup(arg);
        g_FormatBuffer.format("%s_%s.bclan", "react_icon", "ng");
        m_IconGroup.InitializeExtra(g_FormatBuffer.getCString(), &m_Reader);
        DragIconGroup::SetupArg pageArg = {
            NULL,
            NULL,
            NULL,
            NULL,
            NULL,
            NULL,
            "react_touch.bclan",
            "react_select.bclan",
            "react_touch_ok.bclan",
            "react_select_ok.bclan",
            NULL,
        };
        pageArg.layout = &m_Layout;
        pageArg.resAcc = &m_Reader;
        m_PageGroup.Setup(pageArg);
        m_PageGroup.m_IsDragEnabled = false;
        break;
    }
    case 2:
        for (s32 i = 0; i < REACTION_NUM; i++) {
            ReactionDragIconNode* node = &m_Nodes[i];
            node->Setup(i, &m_KindAnim, &m_Reader);
            node->UpdateIcon();
            g_FormatBuffer.format("%s_%02d", i < PAGE_REACTION_NUM ? "B_pos_L" : "B_pos_R", i % PAGE_REACTION_NUM);
            m_IconGroup.AddNode(node, m_Layout.FindPane(g_FormatBuffer.getCString()));
        }
        m_Control.AddGroup(&m_IconGroup);
        if (m_IsCamera) {
            m_IconGroup.m_IsDragEnabled = false;
        }
        break;
    case 3: {
        ButtonActionNode::Info leftInfo = {m_Layout.FindPane("B_btn_L"), m_Layout.FindGroup("G_btn_L"),
                                           nn::math::VEC2(0.0f, 0.0f), PAGE_LEFT_INPUT, REACTION_NUM, NULL};
        m_PageButtons[0].Initialize(leftInfo);
        m_PageButtons[0].m_Se = SE_SYS_BTN_ACTIVE_S;
        m_PageButtons[0].m_SoundEnabled = true;
        m_PageButtons[0].m_SoundMode = true;
        m_PageButtons[0].m_SeOk = SE_SYS_REACT_PAGE_DEC;
        m_PageButtons[0].m_OkSoundEnabled = true;
        m_PageGroup.AddNode(&m_PageButtons[0], leftInfo.pane);
        ButtonActionNode::Info rightInfo = {m_Layout.FindPane("B_btn_R"), m_Layout.FindGroup("G_btn_R"),
                                            nn::math::VEC2(0.0f, 0.0f), PAGE_RIGHT_INPUT, REACTION_NUM + 1, NULL};
        m_PageButtons[1].Initialize(rightInfo);
        m_PageButtons[1].m_Se = SE_SYS_BTN_ACTIVE_S;
        m_PageButtons[1].m_SoundEnabled = true;
        m_PageButtons[1].m_SoundMode = true;
        m_PageButtons[1].m_SeOk = SE_SYS_REACT_PAGE_INC;
        m_PageButtons[1].m_OkSoundEnabled = true;
        m_PageGroup.AddNode(&m_PageButtons[1], rightInfo.pane);
        m_Control.AddGroup(&m_PageGroup);
        m_NameWindow.Setup(NULL);
        if (m_IsCamera == true) {
            m_IsButtonHidden = true;
        } else {
            m_IsButtonHidden = !BsMenuMgr::s_Unknown950D22;
        }
        Start("BsMenuReaction", s_StateInfos, 7);
        // (the argument of a removed debug output)
        stage::GetCurrent();
        m_InitStep++;
    }
        // fall through
    case 4:
        s_pInstance = this;
        return oml::framework::RESULT_SUCCESS;
    default:
        break;
    }
    m_InitStep++;
    return oml::framework::RESULT_RETRY;
}

// 0x0025F1E8 slot 0x24
oml::framework::Result BsMenuReaction::Calc()
{
    if (BsMenuTab::s_Flags & BsMenuTab::MENU_OUT) {
        m_IsClosed = true;
    }
    UpdateEnabled();
    bool isCameraDeciding = false;
    if (m_pCameraControl != NULL) {
        isCameraDeciding = IsDeciding(*m_pCameraControl);
    }
    bool isButtonsDeciding = false;
    if (m_pCameraButtons != NULL) {
        isButtonsDeciding = IsDeciding(m_pCameraButtons->m_Control);
    }
    // the reactions
    SetControlDisabled(m_Control, m_IsLocked || m_IsBusy || IsDeciding(m_Button.m_Control) || isCameraDeciding ||
                                      isButtonsDeciding);
    m_Control.Update();
    // the close button
    SetControlDisabled(m_Button.m_Control, m_IsLocked || m_IsBusy || IsDeciding(m_Control) || m_Control.m_IsDragging ||
                                               isButtonsDeciding);
    if (!m_IsButtonHidden) {
        m_Button.Update();
    }
    // the buttons of the camera
    if (m_pCameraButtons != NULL) {
        m_pCameraButtons->m_IsDisabled = m_IsLocked || m_IsBusy || IsDeciding(m_Control) || m_Control.m_IsDragging ||
                                         IsDeciding(m_Button.m_Control) || isCameraDeciding;
        m_pCameraButtons->Update();
    }
    if (m_pCameraControl != NULL) {
        SetControlDisabled(*m_pCameraControl,
                           m_IsLocked || m_IsBusy || IsDeciding(m_Control) || m_Control.m_IsDragging);
        m_pCameraControl->Update();
    }
    Call();
    m_NameWindow.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0025F574 (name is ours)
void BsMenuReaction::SetLocked(bool locked)
{
    m_IsLocked = locked;
    if (m_IsLocked == true) {
        m_Control.Cancel();
    }
}

// 0x0025F59C slot 0x18
oml::framework::Result BsMenuReaction::Finalize()
{
    if (m_InitStep > 0) {
        m_Layout.UnbindAllAnimation();
    }
    m_Control.Finalize();
    m_Reader.Clear();
    m_NameWindow.Finalize();
    m_Button.Finalize();
    if (m_pCameraControl != NULL) {
        m_pCameraControl->Finalize();
        delete m_pCameraControl;
        m_pCameraControl = NULL;
    }
    if (m_pCameraButtons != NULL) {
        m_pCameraButtons->Finalize();
        delete m_pCameraButtons;
        m_pCameraButtons = NULL;
    }
    BsMenuMgr::s_Unknown950D22 = 1;
    // the page is kept for the next time
    SvPlayer* player = m_IsCamera ? GetCameraPlayer() : SvGetCurrentPlayer();
    if (player != NULL) {
        player->emotePage = m_IsFirstPage ? EMOTE_PAGE_FIRST : EMOTE_PAGE_SECOND;
    }
    // (the argument of a removed debug output)
    stage::GetCurrent();
    BsMenuTab::s_Flags &= ~(BsMenuTab::FLAG_NO_DEMO_CHECK | BsMenuTab::DO_NOT_UPDATE_BUTTONS | BsMenuTab::MENU_IN |
                            BsMenuTab::MENU_IN_DONE | BsMenuTab::MENU_OUT);
    BsMenuMgr::s_pInstance->m_pBsMenuReaction = NULL;
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x0025F73C
BsMenuReaction::BsMenuReaction()
    : m_pPageAnim(NULL), m_pCameraButtons(NULL), m_pCameraControl(NULL), m_NameTimer(0), m_NameTime(NAME_TIME),
      m_IsFirstPage(true), m_IsBusy(true), m_IsLocked(false), m_IsButtonHidden(false), m_IsClosed(false),
      m_IsReacting(false), m_IsGroupAnimRewound(false), m_IsChosen(false), m_IsEnabled(true), m_IsCamera(false),
      m_HasCameraReaction(false), m_PageRepeat(0), m_PageButton(-1), m_NameIndex(-1), m_PendingNameIndex(-1),
      m_InitStep(0)
{
}

// 0x0025F94C slot 0x00
// 0x0025F93C (deleting dtor)
// 0x007773A4 (thunk)
// 0x00777390 (deleting thunk)
BsMenuReaction::~BsMenuReaction()
{
    // (only the members are destroyed)
}

#include "Other/dPostDragWindow.h"

#include "Bs/dBsMenuMailbox.h"
#include "Bs/dBsMenuSendMailLand.h"
#include "Bs/dBsStrcMgr.h"
#include "Letter/dLetterDragPostWindow.h"
#include "Other/dFormatBuffer.h"
#include "script/dSys2DUiLabel.h"
#include "sead/seadSafeStringBase.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvShared.h"

namespace {
// the command cache of the layout (Layout::Build)
const u32 POST_WINDOW_CMD_CACHE_SIZE = 0x6000;
// the layer of the layout
const u8 POST_WINDOW_LAYER = 141;
// the frame of the loop animation when the structure has no value
const f32 LOOP_FRAME_DEFAULT = 4.0f;
} // namespace

// 0x00887D90
const PostDragWindow::Info PostDragWindow::s_StateInfos[6] = {
    {"何もしない", &PostDragWindow::Trans_None, &PostDragWindow::State_None},
    {"入場", &PostDragWindow::Trans_In, &PostDragWindow::State_In},
    {"退場", &PostDragWindow::Trans_Out, &PostDragWindow::State_Out},
    {"ボタン入場", &PostDragWindow::Trans_ButtonIn, &PostDragWindow::State_ButtonIn},
    {"ボタン退場", &PostDragWindow::Trans_ButtonOut, &PostDragWindow::State_ButtonOut},
    {"監視", &PostDragWindow::Trans_Wait, &PostDragWindow::State_Wait},
};

// 0x0027481C (name is ours)
void PostDragWindow::StartIn()
{
    Change(&PostDragWindow::State_In);
}

// 0x00274928 (name is ours)
void PostDragWindow::StartOut()
{
    Change(&PostDragWindow::State_Out);
}

// 0x00273F0C 入場
void PostDragWindow::Trans_In()
{
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
    m_IsBusy = true;
}

// 0x00274A1C (name is ours)
void PostDragWindow::StartButtonIn()
{
    Change(&PostDragWindow::State_ButtonIn);
}

// 0x00273F9C 退場
void PostDragWindow::Trans_Out()
{
    m_Layout.BindAnimation(&m_OutAnim);
    m_OutAnim.SetFrame(0.0f);
    m_IsBusy = true;
}

// 0x00273FD4 何もしない
void PostDragWindow::State_None()
{
    // empty (in the original too)
}

// 0x00273FD8 監視
void PostDragWindow::State_Wait()
{
    m_Button.ControlButtonBase::Update();
}

// 0x00273FE4 何もしない
void PostDragWindow::Trans_None()
{
    // empty (in the original too)
}

// 0x00273FE8 監視
void PostDragWindow::Trans_Wait()
{
    // empty (in the original too)
}

// 0x00273E74 (name is ours)
void PostDragWindow::StartButtonOut()
{
    Change(&PostDragWindow::State_ButtonOut);
}

// 0x00274030 ボタン入場
void PostDragWindow::Trans_ButtonIn()
{
    m_Button.StartIn();
    m_IsBusy = true;
}

// 0x00274058 (name is ours)
nw::lyt::Pane* PostDragWindow::GetParentPane(s32 slot)
{
    return m_Nodes[slot - m_FirstSlot].GetParentPane();
}

// 0x00273E8C 入場
void PostDragWindow::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim);
        m_IsBusy = false;
        if (m_IsPlayerMailbox) {
            Change(&PostDragWindow::State_Wait);
        } else {
            Change(&PostDragWindow::State_None);
        }
        return;
    }
    m_InAnim.IncreaseFrame();
}

// 0x002740C4 ボタン退場
void PostDragWindow::Trans_ButtonOut()
{
    m_Button.StartOut();
    m_IsBusy = true;
}

// 0x002740EC (name is ours)
void PostDragWindow::UpdateIcon(s32 slot)
{
    const u32 index = slot - m_FirstSlot;
    if (m_IsPlayerMailbox) {
        SvMailbox* mailbox = GetCurrentMailbox(GetSharedData());
        if (mailbox != NULL) {
            m_Nodes[index].m_pMail = mailbox->GetLetter(index);
        }
    }
    m_Nodes[index].Update();
}

// 0x00274164 (name is ours)
void PostDragWindow::Draw()
{
    m_Layout.Animate();
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x00274188 (name is ours)
bool PostDragWindow::Setup(u32 firstSlot, ssys::ma::lyt::ArcResAccReader* resAcc, bool isPlayerMailbox)
{
    if (!m_Reader.ReadArc("Layout/Letter/ltr_win.arc")) {
        return false;
    }
    switch (m_SetupStep) {
    case 0: {
        m_Layout.SetArcResAccReader(&m_Reader);
        g_FormatBuffer.format("%s.bclyt", "ltr_win_post");
        m_Layout.Build(g_FormatBuffer.getCString(), NULL, POST_WINDOW_CMD_CACHE_SIZE);
        m_Layout.SetLayer(POST_WINDOW_LAYER);
        Control2Button* button = &m_Button;
        button->Initialize();
        button->m_pLayout = &m_Layout;
        if (isPlayerMailbox) {
            button->SetPanes(m_Layout.FindPane("N_pos_cmn"), NULL);
            button->SetDecide(false, false);
            button->SetText(SYS_2D_UI_BUTTON_CLOSE, SYS_2D_UI_BUTTON_CLOSE, "SYS_2D_UI");
            button->SetIn();
        } else {
            nw::lyt::Pane* right = m_Layout.FindPane("N_pos_cmn");
            button->SetPanes(m_Layout.FindPane("N_pos_cmn_L"), right);
            button->SetDecide(false, true);
            button->SetText(SYS_2D_UI_EDIT_BUTTON_BACK, SYS_2D_UI_EDIT_BUTTON_OK, "SYS_2D_UI");
        }
        button->SetSeOk(SE_SYS_CANCEL, SE_SYS_DECIDE_L);
        m_Button.m_Flags |= ButtonActionControl::DISABLED;
        break;
    }
    case 1: {
        m_IsPlayerMailbox = isPlayerMailbox;
        g_FormatBuffer.format("%s_%s.bclan", "ltr_win_post", "in");
        m_InAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        g_FormatBuffer.format("%s_%s.bclan", "ltr_win_post", "out");
        m_OutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        g_FormatBuffer.format("%s_%s.bclan", "ltr_icon", "letr_icon");
        m_IconAnim.Initialize(g_FormatBuffer.getCString(), resAcc);
        {
            // the kind of the window: the frame 0 for the mailbox of the player, else the last one
            ssys::ma::lyt::Animation kindAnim;
            g_FormatBuffer.format("%s_%s.bclan", "ltr_win_post", "kind");
            kindAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
            m_Layout.BindAnimation(&kindAnim);
            if (m_IsPlayerMailbox) {
                kindAnim.SetFrame(0.0f);
            } else {
                kindAnim.SetLastFrame();
            }
            m_Layout.Animate();
            m_Layout.UnbindAnimation(&kindAnim);
        }
        LetterDragIconGroup::SetupArg arg;
        arg.markerResAcc = &m_Reader;
        arg.layout = &m_Layout;
        arg.marker = NULL;
        arg.markerGroup = NULL;
        arg.markerAnim = NULL;
        arg.resAcc = NULL;
        arg.marker = m_Layout.FindPane("N_ltr_crsl");
        g_FormatBuffer.format("%s_%s.bclan", "ltr_win", "on_itm_hole");
        arg.markerAnim = g_FormatBuffer.getCString();
        arg.resAcc = resAcc;
        m_Group.Setup(arg);
        m_Group.m_IsTapEnabled = false;
        break;
    }
    case 2: {
        m_FirstSlot = firstSlot;
        for (u32 i = 0; i < LETTER_NUM; i++) {
            LetterDragIconNode* node = &m_Nodes[i];
            node->Setup(m_FirstSlot + i, &m_IconAnim, resAcc);
            node->m_IsAlwaysDropTarget = true;
            g_FormatBuffer.format("%s_%02d", "B_pst", i);
            m_Group.AddNode(node, m_Layout.FindPane(g_FormatBuffer.getCString()));
        }
        for (u32 i = 0; i < LETTER_NUM; i++) {
            UpdateIcon(m_FirstSlot + i);
        }
        // the loop animation: loop_hi while all slots hold a letter
        const char* loop = "loop_hi";
        for (u32 i = 0; i < LETTER_NUM; i++) {
            const SvMail* mail = m_Nodes[i].m_pMail;
            if (mail == NULL || mail->Func759120()) {
                loop = "loop";
                break;
            }
        }
        g_FormatBuffer.format("%s_%s.bclan", "ltr_win_post", loop);
        m_LoopAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        m_Layout.BindAnimation(&m_LoopAnim);
        m_LoopAnim.SetLastFrame();
        Start("PostDragWindow", s_StateInfos, 6);
    }
    // fall through
    default:
        return true;
    }
    m_SetupStep++;
    return false;
}

// 0x002747FC (in the file of PostDragWindow: falls into PostDragWindow::StartIn)
void BsMenuMailbox::Trans_In()
{
    m_LetterWindow.RequestIn();
    m_Post.StartIn();
}

// 0x00273F44 退場
void PostDragWindow::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim);
        m_IsBusy = false;
        Change(&PostDragWindow::State_None);
        return;
    }
    m_OutAnim.IncreaseFrame();
}

// 0x00274834 (name is ours)
void PostDragWindow::Update()
{
    m_Button.ControlButtonBase::Update();
    Call();
}

// 0x002CD684 (name is ours)
void PostDragWindow::Finalize()
{
    m_Layout.UnbindAllAnimation();
    m_Reader.Clear();
    m_Button.Finalize();
}

// 0x002CD228 (name is ours)
void PostDragWindow::SetOkDisabled(bool disabled)
{
    m_Button.SetButtonDisabled(1, disabled);
}

// 0x0027490C (in the file of PostDragWindow: falls into PostDragWindow::StartOut)
void BsMenuSendMailLand::Trans_Out()
{
    m_LetterWindow.RequestOut();
    m_Post.StartOut();
}

// 0x00274A14 (in the file of PostDragWindow: falls into PostDragWindow::StartButtonIn)
void BsMenuSendMailLand::Trans_ButtonIn()
{
    m_Post.StartButtonIn();
}

// 0x002748C8 (name is ours)
LetterDragIconNode* PostDragWindow::GetNode(s32 slot)
{
    if (IsLetterSlot(slot)) {
        return &m_Nodes[slot - m_FirstSlot];
    }
    return &m_Nodes[0];
}

// 0x00273FEC ボタン入場
void PostDragWindow::State_ButtonIn()
{
    if (!m_Button.IsBusy()) {
        m_IsBusy = false;
        Change(&PostDragWindow::State_Wait);
    }
}

// 0x00274940 (name is ours)
bool PostDragWindow::ReadArchive()
{
    return m_Reader.ReadArc("Layout/Letter/ltr_win.arc");
}

// 0x00274950 (name is ours)
SvMail* PostDragWindow::GetMail(s32 slot)
{
    return m_Nodes[slot - m_FirstSlot].m_pMail;
}

// 0x00274978 (name is ours)
void PostDragWindow::SetMail(s32 slot, SvMail* mail)
{
    m_Nodes[slot - m_FirstSlot].m_pMail = mail;
    UpdateIcon(slot);
}

// 0x00274080 ボタン退場
void PostDragWindow::State_ButtonOut()
{
    if (!m_Button.IsBusy()) {
        m_IsBusy = false;
        Change(&PostDragWindow::State_None);
    }
}

// 0x00274A34 (name is ours)
void PostDragWindow::UpdateLoopAnim()
{
    if (BsStrcMgr::s_InitState == BsStrcMgr::INIT_STATE_READY && BsStrcMgr::s_pInstance != NULL) {
        const u8 saveNo = SvGetPlayerSaveNo(static_cast<netgame::PlayerNo>(4));
        BsStrcMgr* mgr = BsStrcMgr::s_InitState == BsStrcMgr::INIT_STATE_READY ? BsStrcMgr::s_pInstance : NULL;
        const f32 frame = mgr->Func6DD968(saveNo);
        if (frame == -1.0f) {
            m_LoopAnim.SetFrame(LOOP_FRAME_DEFAULT);
        } else {
            m_LoopAnim.SetFrame(frame);
        }
    }
}

// 0x00274ABC (name after the RTTI)
PostDragWindow::PostDragWindow() : m_FirstSlot(0), m_SetupStep(0), m_IsBusy(false), m_IsPlayerMailbox(false)
{
}

// 0x00274BC8 slot 0x00
// 0x00274BB8 (deleting dtor)
PostDragWindow::~PostDragWindow()
{
    // (only the members are destroyed)
}

// 0x007198E8
bool PostDragWindow::IsLetterSlot(s32 slot) const
{
    return m_FirstSlot <= slot && slot < m_FirstSlot + LETTER_NUM;
}

// 0x00719914
u32 PostDragWindow::GetLetterIndex(s32 slot) const
{
    return slot - m_FirstSlot;
}

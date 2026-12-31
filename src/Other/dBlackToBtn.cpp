#include "Other/dBlackToBtn.h"

#include <new>

#include "Bs/dBsHandCursor.h"
#include "Bs/dBsMenuMgr.h"
#include "Other/dComButton1Lyt.h"
#include "Other/dCommonButtonSingle.h"
#include "sead/seadHeap.h"
#include "sead/seadNew.h"
#include "Sound/dSoundLabel.h"
#include "ssys/ma/dAllocator.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "ssys/ma/lyt/lyt_Api.h"

namespace {
// the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x2000;
// the layer of the mask
const u8 LAYOUT_LAYER = 155;
} // namespace

// 0x00846F60
const BlackToBtn::Info BlackToBtn::s_StateInfos[4] = {
    {"待機", &BlackToBtn::Trans_Wait, &BlackToBtn::State_Wait},
    {"インアニメ", &BlackToBtn::Trans_In, &BlackToBtn::State_In},
    {"ボタンチェック", &BlackToBtn::Trans_Check, &BlackToBtn::State_Check},
    {"アウトアニメ", &BlackToBtn::Trans_Out, &BlackToBtn::State_Out},
};

// 0x0018EF84 インアニメ
void BlackToBtn::State_In()
{
    if (m_InAnim.IsDone()) {
        if (!m_pButton->m_Control.IsBusy()) {
            m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
            Change(&BlackToBtn::State_Check);
            return;
        }
    }
    m_InAnim.IncreaseFrame();
}

// 0x0018F000 インアニメ
void BlackToBtn::Trans_In()
{
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    m_InAnim.SetFrame(0.0f);
    m_pButton->m_Control.StartIn();
    m_pButton->SetInactive(true);
}

// 0x0018F080 アウトアニメ
void BlackToBtn::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
        m_IsShown = false;
        Change(&BlackToBtn::State_Wait);
        return;
    }
    m_OutAnim.IncreaseFrame();
}

// 0x0018EF64 (name is ours)
void BlackToBtn::Open()
{
    m_IsShown = true;
    Change(&BlackToBtn::State_In);
}

// 0x0018F068 (name is ours)
void BlackToBtn::Close()
{
    Change(&BlackToBtn::State_Out);
}

// 0x0018F0F0 アウトアニメ
void BlackToBtn::Trans_Out()
{
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup("G_inout"), false);
    m_OutAnim.SetFrame(0.0f);
    m_pButton->m_Control.StartOut();
}

// 0x0018F144 待機
void BlackToBtn::State_Wait()
{
    // empty (in the original too)
}

// 0x0018F148 ボタンチェック
void BlackToBtn::State_Check()
{
    if (m_pButton->m_Control.IsSelectOkDone()) {
        m_IsDecided = true;
        Change(&BlackToBtn::State_Wait);
    }
}

// 0x0018F184 待機
void BlackToBtn::Trans_Wait()
{
    // empty (in the original too)
}

// 0x0018F188 ボタンチェック
void BlackToBtn::Trans_Check()
{
    // empty (in the original too)
}

// 0x0018F18C (name is ours)
void BlackToBtn::Draw()
{
    if (m_IsShown == true) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
        m_pButton->Draw();
    }
}

// 0x0018F1C0 (name is ours)
bool BlackToBtn::Setup(u32 msgId)
{
    if (m_pButton == NULL) {
        m_pButton = new (ssys::ma::lyt::GetAllocator()->m_pHeap, 4) ComButton1Lyt();
    }
    if (!m_pButton->ReadArchive()) {
        return false;
    }
    m_ResAcc.SetData(CommonButtonSingle::s_Archive.m_pData, ".");
    // (the layout keeps the accessor as a reader)
    m_Layout.m_pArcReader = static_cast<ssys::ma::lyt::ArcResAccReader*>(&m_ResAcc);
    m_Layout.Build("cmn_btn_mask.bclyt", NULL, CMD_CACHE_SIZE);
    m_InAnim.Initialize("cmn_btn_mask_in.bclan", &m_ResAcc);
    m_OutAnim.Initialize("cmn_btn_mask_out.bclan", &m_ResAcc);
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    m_InAnim.SetFrame(0.0f);
    m_Layout.Animate();
    m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup("G_inout"), false);
    m_Layout.m_Layer = LAYOUT_LAYER;
    m_pButton->Setup(1);
    m_pButton->m_Control.SetText(msgId, "SYS_2D_UI");
    m_pButton->m_Control.SetDecide(false);
    m_pButton->m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR_PERMANENT |
                                    ButtonActionControl::ENABLE_NODE_SHORTCUT;
    m_pButton->m_Control.SetPane(m_Layout.FindPane("N_btn_pos"));
    m_pButton->m_Control.SetSeOk(SE_SYS_CANCEL);
    BsMenuMgr::Get()->m_pBsHandCursor->Disable();
    Start("BlackToBtn", s_StateInfos, 4);
    return true;
}

// 0x0018F4AC (name is ours)
void BlackToBtn::Finalize()
{
    if (m_pButton != NULL) {
        m_pButton->Finalize();
        delete m_pButton;
        m_pButton = NULL;
    }
    m_Layout.UnbindAllAnimation();
}

// 0x0018F4F0 (name is ours)
bool BlackToBtn::IsChecking() const
{
    return IsState(&BlackToBtn::State_Check);
}

// 0x0018F540 (name after the RTTI)
BlackToBtn::BlackToBtn() : m_pButton(NULL), m_IsShown(false), m_IsDecided(false)
{
}

// 0x0018F5E4 slot 0x00
// 0x0018F5AC (deleting dtor)
BlackToBtn::~BlackToBtn()
{
    // (only the members are destroyed)
}

// 0x0070B2A8 (name is ours)
bool BlackToBtn::IsReady()
{
    if (m_pButton == NULL) {
        return true;
    }
    return m_pButton->ReadArchive();
}

// 0x002CD1A0 (name is ours)
void BlackToBtn::EnableButton()
{
    m_pButton->SetInactive(false);
}

// 0x0056964C (name is ours)
void BlackToBtn::Update()
{
    if (m_IsShown == 1) {
        m_pButton->Update();
    }
    Call();
    m_Layout.Animate();
}

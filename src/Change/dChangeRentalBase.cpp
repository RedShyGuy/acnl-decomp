#include "Change/dChangeRentalBase.h"

#include "font/dMgr.h"
#include "Other/dFormatBuffer.h"
#include "script/dSys2DUiLabel.h"
#include "sead/seadSafeStringBase.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

namespace {
// the command cache of the layout
const u32 CMD_CACHE_SIZE = 0x8000;
// the layer of the window
const u8 LAYOUT_LAYER = 138;
} // namespace

// 0x0087B17C
const ChangeRentalBase::Info ChangeRentalBase::s_StateInfos[3] = {
    {"何もしない", &ChangeRentalBase::Trans_Idle, &ChangeRentalBase::State_Idle},
    {"入場", &ChangeRentalBase::Trans_In, &ChangeRentalBase::State_In},
    {"退場", &ChangeRentalBase::Trans_Out, &ChangeRentalBase::State_Out},
};

// 0x002B7A38 入場
void ChangeRentalBase::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim);
        m_Button.m_Flags &= ~ButtonActionControl::DISABLED;
        Change(&ChangeRentalBase::State_Idle);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x002B7A94 入場
void ChangeRentalBase::Trans_In()
{
    m_Layout.BindAnimation(&m_InAnim);
    m_InAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
    m_Button.m_Flags |= ButtonActionControl::DISABLED;
}

// 0x002B7AD0 退場
void ChangeRentalBase::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim);
        Change(&ChangeRentalBase::State_Idle);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.m_IsAnimationChanged = true;
}

// 0x002B7B20 退場
void ChangeRentalBase::Trans_Out()
{
    m_Layout.BindAnimation(&m_OutAnim);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.m_IsAnimationChanged = true;
    m_Button.m_Flags |= ButtonActionControl::DISABLED;
}

// 0x002B7B5C 何もしない
void ChangeRentalBase::State_Idle()
{
    // empty (in the original too)
}

// 0x002B7B60 何もしない
void ChangeRentalBase::Trans_Idle()
{
    // empty (in the original too)
}

// 0x002B7B64 (name is ours)
void ChangeRentalBase::Draw()
{
    m_Layout.Animate();
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x002B7B88 (name is ours)
void ChangeRentalBase::StartIn()
{
    Change(&ChangeRentalBase::State_In);
}

// 0x002B7BA0 slot 0x0C
void ChangeRentalBase::Finalize()
{
    m_Reader.Clear();
    m_Button.Finalize();
    m_Layout.UnbindAllAnimation();
}

// 0x002B7BC8 slot 0x18
bool ChangeRentalBase::Initialize()
{
    if (!m_Reader.ReadArc("Layout/Change/change.arc")) {
        return false;
    }
    switch (m_InitStep) {
    case 0: {
        font::Mgr* fonts = font::Mgr::s_pInstance;
        m_Reader.GetResourceAccessorVRAM()->RegistFont(fonts->GetFontName(font::GARDEN_MSG_16)->getCString(),
                                                        fonts->GetFont(font::GARDEN_MSG_16));
        m_Layout.m_pArcReader = &m_Reader;
        g_FormatBuffer.format("%s.bclyt", m_pLayoutName);
        m_Layout.Build(g_FormatBuffer.getCString(), NULL, CMD_CACHE_SIZE);
        m_Layout.m_Layer = LAYOUT_LAYER;
        g_FormatBuffer.format("%s_%s.bclan", m_pLayoutName, "in");
        m_InAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        g_FormatBuffer.format("%s_%s.bclan", m_pLayoutName, "out");
        m_OutAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        break;
    }
    case 1:
        m_Button.Initialize();
        m_Button.m_pLayout = &m_Layout;
        m_Button.SetPane(m_Layout.FindPane("N_cmn_btn_pos_00"));
        m_Button.SetDecide(false);
        m_Button.SetText(SYS_2D_UI_BUTTON_CLOSE, "SYS_2D_UI");
        m_Button.m_Flags |= ButtonActionControl::DISABLED;
        m_Button.SetIn();
        Start("ChangeRentalBase", s_StateInfos, 3);
        break;
    default:
        return true;
    }
    m_InitStep++;
    return false;
}

// 0x002B7E48 slot 0x10
void ChangeRentalBase::Update()
{
    m_Button.ControlButtonBase::Update();
    Call();
}

// 0x002B7EDC (name is ours)
void ChangeRentalBase::StartOut()
{
    Change(&ChangeRentalBase::State_Out);
}

// 0x002B7EF4 (name is ours)
bool ChangeRentalBase::ReadArchive()
{
    return m_Reader.ReadArc("Layout/Change/change.arc");
}

// 0x002B7F04 (name after the RTTI)
ChangeRentalBase::ChangeRentalBase() : m_pLayoutName(NULL), m_InitStep(0)
{
    // (only the members are constructed)
}

// 0x002B7FB4 slot 0x00
ChangeRentalBase::~ChangeRentalBase()
{
    // (only the members are destroyed)
}

// 0x0071DC60 slot 0x14
bool ChangeRentalBase::IsIdle() const
{
    return GetState() == &ChangeRentalBase::State_Idle;
}

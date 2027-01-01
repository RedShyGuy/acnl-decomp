#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionCstmNode.h"
#include "Other/dFormatBuffer.h"
#include "Other/dLayout.h"
#include "Other/dPaneVisible.h"
#include "Sound/dSoundLabel.h"
#include "nw/lyt/lyt_Pane.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "state/dMode.h"

// (inline, name is ours) a button of the control was chosen: its animation still plays or is done
inline bool IsChoosing(const ButtonActionControl& control)
{
    return control.IsSelectOkDone() || control.IsSelectOkOngoing();
}

// (inline, names are ours) the animations of a button show whether it is pressed
inline void AnimatePressed(ButtonActionNode& node)
{
    node.Animate(node.m_TouchOk, node.m_IsPressed);
    node.Animate(node.m_SelectOk, node.m_IsPressed);
}
// the button is shown as not pressed
inline void ShowUnpressed(ButtonActionNode& node)
{
    node.m_IsPressed = false;
    AnimatePressed(node);
}

// (inline, names are ours) the name of a numbered pane, e.g. "N_pos_00"
inline void FormatPaneName(const char* prefix, s32 index)
{
    g_FormatBuffer.format("%s_%02d", prefix, index);
}

// The tabs above the lists of the catalog-like menus: N buttons (layout "ctlg_tab" each, hung into the panes N_pos_NN
// of the layout "ctlg_tabpos") that are animated in and out together; the list keeps the selection and the scroll of
// each tab. A state machine (do nothing, enter, exit, wait) whose state names are in the binary. Only the class name
// is from the RTTI; all other names are ours.
// Instantiations found in the binary:
//   Tab<2>  typeinfo 0x008CD154  vtable 0x008F8310
//   Tab<4>  typeinfo 0x008CD160  vtable 0x008F8324
//   Tab<7>  typeinfo 0x008CD16C  vtable 0x008F8338
template <int N>
class Tab : public ::state::Mode<Tab<N> >
{
public:
    typedef typename ::state::Mode<Tab<N> >::Func Func;
    typedef typename ::state::Mode<Tab<N> >::Info Info;

    // (inline, in the lists that have tabs)
    Tab() : m_IsAnimating(false), m_Current(0) {}
    virtual ~Tab();
    const char* GetName(Func func) const { return this->FindName(func); }

    // the layouts, animations and buttons of the tabs (ARMCC embeds it in the lists; only Tab<4>, which two lists use,
    // has a copy)
    void Initialize(ssys::ma::lyt::ArcResAccReader* arcReader);
    // (inline) the buttons and the state; the layout of the positions is animated
    void Update(bool isDisabled)
    {
        m_Control.SetFlags(ButtonActionControl::DISABLED, isDisabled);
        m_Control.Update();
        this->Call();
        m_Layout.Animate();
    }
    // (inline) a tab is being chosen
    bool IsBusy() const { return IsChoosing(m_Control); }
    // (inline) no tab is selected by the cursor any more
    void UnselectCurrent() { m_Control.UnselectCurrent(); }
    // (inline) the selection and the scroll that the list keeps for a tab
    void SetSelected(s32 tab, s32 selected) { m_Selected[tab] = selected; }
    void SetScroll(s32 tab, s32 scroll) { m_Scroll[tab] = scroll; }

    // the states
    void State_None();
    void Enter_None();
    void State_In();
    void Enter_In();
    void State_Out();
    void Enter_Out();
    void State_Wait();
    void Enter_Wait();

    // (ARMCC embeds them in the lists; names are ours)
    // the layouts of the tabs leave the layout of the positions
    void Finalize();
    // shows the icon pane of a tab
    void ShowIcon(s32 tab, const char* paneName);
    // the tabs come in / go out
    void StartIn();
    void StartOut();
    void Draw();
    // the selection and the scroll of the tab shown
    s32 GetSelected() const;
    s32 GetScroll() const;

    static const Info s_StateInfos[4];

    ::Layout m_Layout;                          // 0x024 ctlg_tabpos
    ::Layout m_TabLayouts[N];                   // 0x170 ctlg_tab, one per tab
    ssys::ma::lyt::Animation m_InAnims[N];      // ctlg_tab_in
    ssys::ma::lyt::Animation m_OutAnims[N];     // ctlg_tab_out
    ButtonActionCstmNode m_Nodes[N];            // B_itm_00 / G_tab_00 of each tab
    ButtonActionControl m_Control;
    bool m_IsAnimating;                         // in or out
    s32 m_Current;                              // the tab shown
    s32 m_Selected[N];                          // the selection of each tab (-1: none)
    s32 m_Scroll[N];                            // the scroll of each tab
};
ASSERT_OFFSET(Tab<4>, m_TabLayouts, 0x170);
ASSERT_OFFSET(Tab<4>, m_Control, 0xB60);
ASSERT_OFFSET(Tab<4>, m_Current, 0xC48);
ASSERT_SIZE(Tab<4>, 0xC6C);
ASSERT_OFFSET(Tab<7>, m_Control, 0x12D4);
ASSERT_OFFSET(Tab<7>, m_Selected, 0x13C0);

// the states with their names (Japanese, debug): do nothing, entering, exiting, waiting
template <int N>
const typename Tab<N>::Info Tab<N>::s_StateInfos[4] = {
    {"何もしない", &Tab<N>::Enter_None, &Tab<N>::State_None},
    {"入場処理", &Tab<N>::Enter_In, &Tab<N>::State_In},
    {"退場処理", &Tab<N>::Enter_Out, &Tab<N>::State_Out},
    {"待機処理", &Tab<N>::Enter_Wait, &Tab<N>::State_Wait},
};

template <int N>
void Tab<N>::Initialize(ssys::ma::lyt::ArcResAccReader* arcReader)
{
    m_Layout.m_pArcReader = arcReader;
    g_FormatBuffer.format("%s.bclyt", "ctlg_tabpos");
    m_Layout.Build(g_FormatBuffer.getCString(), NULL, 0x6000);
    m_Layout.SetLayer(3);
    for (s32 i = 0; i < N; i++) {
        g_FormatBuffer.format("%s_%s.bclan", "ctlg_tab", "in");
        m_InAnims[i].Initialize(g_FormatBuffer.getCString(), arcReader);
        g_FormatBuffer.format("%s_%s.bclan", "ctlg_tab", "out");
        m_OutAnims[i].Initialize(g_FormatBuffer.getCString(), arcReader);
    }
    // the buttons of the tabs
    const ButtonActionControl::Description controlDescription = {arcReader, &m_Layout, NULL, NULL, NULL, NULL, NULL, 7, NULL};
    m_Control.Initialize(controlDescription, NULL);
    m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
    ButtonActionCstmNode::Description nodeDescription = {
        arcReader,
        NULL,
        "ctlg_tab_touch.bclan",
        "ctlg_tab_select.bclan",
        "ctlg_tab_touch_ok.bclan",
        "ctlg_tab_select_ok.bclan",
        {NULL, NULL, nn::math::VEC2(0.0f, 0.0f), 0, -1, NULL},
    };
    for (s32 i = 0; i < N; i++) {
        m_TabLayouts[i].m_pArcReader = arcReader;
        g_FormatBuffer.format("%s.bclyt", "ctlg_tab");
        m_TabLayouts[i].ssys::ma::lyt::Layout::Build(g_FormatBuffer.getCString(), NULL, 4);
        g_FormatBuffer.format("%s_%02d", "N_pos", i);
        m_Layout.FindPane(g_FormatBuffer.getCString())->AppendChild(m_TabLayouts[i].GetRootPane());
        nodeDescription.layout = &m_TabLayouts[i];
        nodeDescription.info.pane = m_TabLayouts[i].FindPane("B_itm_00");
        nodeDescription.info.group = m_TabLayouts[i].FindGroup("G_tab_00");
        nodeDescription.info.index = i;
        m_Nodes[i].Initialize(nodeDescription);
        m_Nodes[i].m_SeOk = SE_SYS_DECIDE_S;
        m_Nodes[i].m_OkSoundEnabled = true;
        m_Control.AddNode(&m_Nodes[i], false);
        m_Selected[i] = -1;
        m_Scroll[i] = 0;
    }
    // the first tab is shown
    m_Current = 0;
    m_Nodes[0].m_IsActive = false;
    m_Nodes[0].m_IsPressed = true;
    m_Nodes[0].Animate(m_Nodes[0].m_TouchOk, true);
    m_Nodes[0].Animate(m_Nodes[0].m_SelectOk, m_Nodes[0].m_IsPressed);
    this->Start("Tab", s_StateInfos, 4);
}

template <int N>
Tab<N>::~Tab()
{
    // (only the members are destroyed)
}

template <int N>
void Tab<N>::State_None()
{
    // empty (in the original too)
}

template <int N>
void Tab<N>::Enter_None()
{
    // empty (in the original too)
}

template <int N>
void Tab<N>::State_In()
{
    if (m_InAnims[0].IsDone()) {
        for (s32 i = 0; i < N; i++) {
            m_TabLayouts[i].UnbindAnimation(&m_InAnims[i]);
        }
        m_IsAnimating = false;
        m_Control.SetFlags(ButtonActionControl::DISABLED, false);
        this->Change(&Tab::State_Wait);
        return;
    }
    for (s32 i = 0; i < N; i++) {
        m_InAnims[i].IncreaseFrame();
        m_TabLayouts[i].ssys::ma::lyt::Layout::Animate();
    }
}

template <int N>
void Tab<N>::Enter_In()
{
    for (s32 i = 0; i < N; i++) {
        m_TabLayouts[i].BindAnimation(&m_InAnims[i]);
        m_InAnims[i].ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
        m_TabLayouts[i].ssys::ma::lyt::Layout::Animate();
    }
    m_IsAnimating = true;
}

template <int N>
void Tab<N>::State_Out()
{
    if (m_OutAnims[0].IsDone()) {
        for (s32 i = 0; i < N; i++) {
            m_TabLayouts[i].UnbindAnimation(&m_OutAnims[i]);
        }
        m_IsAnimating = false;
        this->Change(&Tab::State_None);
        return;
    }
    for (s32 i = 0; i < N; i++) {
        m_OutAnims[i].IncreaseFrame();
        m_TabLayouts[i].ssys::ma::lyt::Layout::Animate();
    }
}

template <int N>
void Tab<N>::Enter_Out()
{
    for (s32 i = 0; i < N; i++) {
        m_TabLayouts[i].BindAnimation(&m_OutAnims[i]);
        m_OutAnims[i].ssys::ma::lyt::FrameCtrl::SetFrame(0.0f);
        m_TabLayouts[i].ssys::ma::lyt::Layout::Animate();
    }
    m_IsAnimating = true;
    m_Control.SetFlags(ButtonActionControl::DISABLED, true);
}

template <int N>
void Tab<N>::State_Wait()
{
    // a tab was chosen: it becomes the current one
    if (m_Control.IsSelectOkDone()) {
        ShowUnpressed(m_Nodes[m_Current]);
        m_Nodes[m_Current].Select(false);
        m_Nodes[m_Current].Activate();
        m_Current = m_Control.GetPressedIndex();
        m_Nodes[m_Current].Deactivate();
        m_Control.Reset();
    }
    for (s32 i = 0; i < N; i++) {
        m_TabLayouts[i].ssys::ma::lyt::Layout::Animate();
    }
}

template <int N>
void Tab<N>::Enter_Wait()
{
    // empty (in the original too)
}

template <int N>
void Tab<N>::Finalize()
{
    for (s32 i = 0; i < N; i++) {
        FormatPaneName("N_pos", i);
        m_Layout.FindPane(g_FormatBuffer.getCString())->RemoveChild(m_TabLayouts[i].GetRootPane());
    }
}

template <int N>
void Tab<N>::ShowIcon(s32 tab, const char* paneName)
{
    m_TabLayouts[tab].SetGroupVisible("G_tab_00", false);
    SetFlagVisible(m_TabLayouts[tab].FindPane("N_itm_scrn_00"), true);
    SetFlagVisible(m_TabLayouts[tab].FindPane("P_tab_00"), true);
    SetFlagVisible(m_TabLayouts[tab].FindPane(paneName), true);
}

template <int N>
void Tab<N>::StartIn()
{
    this->Change(&Tab::State_In);
}

template <int N>
void Tab<N>::StartOut()
{
    this->Change(&Tab::State_Out);
}

template <int N>
void Tab<N>::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

template <int N>
s32 Tab<N>::GetSelected() const
{
    return m_Selected[m_Current];
}

template <int N>
s32 Tab<N>::GetScroll() const
{
    return m_Scroll[m_Current];
}

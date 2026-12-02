#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Other/dFormatBuffer.h"
#include "Other/dInOutWindow.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

// An InOutWindow with N buttons "<pane>_nn" / groups "<group>_nn" (names from the derived class) in a control whose
// animations are named after the layout. Class name from the RTTI, all other names are ours.
// Instantiations found in the binary:
//   InOutWindowInButton<3>  typeinfo 0x008CC9FC  vtable 0x008F5018
//   InOutWindowInButton<4>  typeinfo 0x008CCA08  vtable 0x008F5064
template <u32 N>
class InOutWindowInButton : public ::InOutWindow
{
public:
    // (inline in the derived classes)
    InOutWindowInButton() {}
    ~InOutWindowInButton() override;
    // the control lets go of its buttons
    bool Finalize() override;
    // the control and the buttons
    void SetupExtra(const InitArg& arg) override;
    // the names of the groups and the panes of the buttons and their number
    virtual const char* GetButtonGroupName() = 0;
    virtual const char* GetButtonPaneName() = 0;
    virtual s32 GetButtonNum() = 0;
    // after the buttons are set up (empty here)
    virtual void SetupButtons();

    ButtonActionNode m_Buttons[N];      // 0x1B0
    ButtonActionControl m_Control;      // 0x1B0 + N * 0xE0
};

template <u32 N>
bool InOutWindowInButton<N>::Finalize()
{
    m_Control.UnselectActive();
    m_Control.Clear();
    return InOutWindow::Finalize();
}

template <u32 N>
void InOutWindowInButton<N>::SetupExtra(const InitArg& arg)
{
    ButtonActionControl::PrefixedDescription desc = {{NULL, NULL, NULL, NULL, NULL, NULL, NULL, 0, NULL}, NULL};
    desc.desc.resAcc = arg.reader;
    desc.desc.layout = &m_Layout;
    desc.animNamePrefix = arg.name;
    m_Control.Initialize(desc);
    m_Control.SetCursor(false);
    m_Control.m_Flags |= ButtonActionControl::DISABLED;
    m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, 0.0f), 0, 0, NULL};
    const char* group = GetButtonGroupName();
    const char* pane = GetButtonPaneName();
    for (u32 i = 0; i < N; i++) {
        g_FormatBuffer.format("%s_%02d", pane, i);
        info.pane = m_Layout.FindPane(g_FormatBuffer.getCString());
        g_FormatBuffer.format("%s_%02d", group, i);
        info.group = m_Layout.FindGroup(g_FormatBuffer.getCString());
        info.index = i;
        info.input = 0;
        m_Buttons[i].Initialize(info);
        m_Buttons[i].m_IsActive = true;
        m_Control.AddNode(&m_Buttons[i], true);
    }
    SetupButtons();
}

template <u32 N>
void InOutWindowInButton<N>::SetupButtons()
{
    // empty (in the original too)
}

template <u32 N>
InOutWindowInButton<N>::~InOutWindowInButton()
{
    // (only the members are destroyed)
}

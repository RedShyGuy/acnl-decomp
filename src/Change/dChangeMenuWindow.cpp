#include "Change/dChangeMenuWindow.h"

#include "Other/dMenuBase.h"
#include "sead/seadSafeStringBase.h"
#include "Sound/dSoundLabel.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"

namespace {
// the census tab
const u32 TAB_CENSUS = 1;
const u32 TAB_PASSPORT = 2;
// the first pane of the tabs without the census tab
const u32 FIRST_PANE_WITHOUT_CENSUS = 3;
// the frame of the kind animation without the census tab
const f32 KIND_FRAME_WITHOUT_CENSUS = 1.0f;
} // namespace

// 0x002B75F4 slot 0x2C
void ChangeMenuWindow::SetupExtra(const InitArg& arg)
{
    ButtonActionControl::PrefixedDescription desc = {{NULL, NULL, NULL, NULL, NULL, NULL, NULL, 0, NULL}, NULL};
    desc.desc.resAcc = arg.reader;
    desc.desc.layout = &m_Layout;
    desc.animNamePrefix = arg.name;
    m_Control.Initialize(desc);
    m_Control.SetCursor(false);
    m_Control.m_Flags |= ButtonActionControl::DISABLED;
    m_Control.m_Flags2 = ButtonActionControl::ENABLE_TOUCH | ButtonActionControl::ENABLE_CURSOR;
    const SvPlayer* player = SvGetCurrentPlayer();
    m_CanUseCensus = player != NULL && player->playerFlags.canUseCensusMenu;
    g_FormatBuffer.format("%s_%s.bclan", arg.name, "kind");
    ssys::ma::lyt::Animation* kind = &m_KindAnim;
    kind->Initialize(g_FormatBuffer.getCString(), arg.reader);
    if (!m_CanUseCensus) {
        nw::lyt::Group* group = m_Layout.FindGroup("G_kind_00");
        m_Layout.BindAnimation(kind, group, false);
        kind->SetFrame(KIND_FRAME_WITHOUT_CENSUS);
        m_Layout.Animate();
        m_Layout.UnbindAnimation(kind, group, false);
    }
    ButtonActionNode::Info info = {NULL, NULL, nn::math::VEC2(0.0f, 0.0f), 0, 0, NULL};
    const char* group = GetButtonGroupName();
    const char* pane = GetButtonPaneName();
    const u32 firstPane = m_CanUseCensus ? 0 : FIRST_PANE_WITHOUT_CENSUS;
    u32 paneIndex = 0;
    for (u32 i = 0; i < TAB_NUM; i++, paneIndex++) {
        while (!m_CanUseCensus && i == TAB_CENSUS) {
            i = TAB_PASSPORT;
        }
        const u32 number = paneIndex + firstPane;
        g_FormatBuffer.format("%s_%02d", pane, number);
        info.pane = m_Layout.FindPane(g_FormatBuffer.getCString());
        g_FormatBuffer.format("%s_%02d", group, number);
        info.group = m_Layout.FindGroup(g_FormatBuffer.getCString());
        info.input = 0;
        info.index = i;
        m_SoundPans[i] = GetPaneSoundPan(info.pane);
        m_Buttons[i].Initialize(info);
        m_Buttons[i].m_IsActive = true;
        m_Control.AddNode(&m_Buttons[i], true);
    }
    SetupButtons();
}

// 0x002B78EC slot 0x40
void ChangeMenuWindow::SetupButtons()
{
    for (u32 i = 0; i < TAB_NUM; i++) {
        m_Buttons[i].m_SeOk = SE_SYS_PRF_TAB_SELECTED;
        m_Buttons[i].m_OkSoundEnabled = true;
        m_Buttons[i].m_Se = SE_SYS_PRF_TAB_ACTIVE;
        m_Buttons[i].m_SoundEnabled = true;
        m_Buttons[i].m_SoundMode = true;
    }
}

// 0x002B793C slot 0x20
ssys::ma::lyt::ArcResAccReader* ChangeMenuWindow::GetReader()
{
    return &m_Reader;
}

// 0x002B7948 slot 0x1C
bool ChangeMenuWindow::ReadArchive()
{
    return m_Reader.ReadArc("Layout/passWin/m_pset.arc");
}

// 0x002B79E0 slot 0x00
// 0x002B7984 (deleting dtor)
ChangeMenuWindow::~ChangeMenuWindow()
{
    // (only the members are destroyed)
}

#include "Letter/dLetterDragWindowBase.h"
#include "ssys/ma/dVec3.h"

#include "Bs/dBsMenuMgr.h"
#include "Other/dFormatBuffer.h"
#include "Other/dPaneVisible.h"
#include "script/dSys2DUiLabel.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"
#include "nw/lyt/lyt_Pane.h"
#include "script/dChoiceStandardItem.h"
#include "script/dWordFix.h"
#include "sead/seadFixedSafeString.h"

namespace {
// the size of the command cache of the layout of the window
const u32 LETTER_WINDOW_CMD_CACHE_SIZE = 0x5000;
// the values of these choices
const s32 CHOICE_READ = 0;
const s32 CHOICE_TOSS = 1;
const s32 CHOICE_CANCEL = 2;
} // namespace

// 0x003202B0 (name is ours)
void LetterDragWindowBase::SetParentPane(nw::lyt::Pane* pane)
{
    if (m_pParentPane != NULL) {
        m_pParentPane->RemoveChild(m_Layout.GetRootPane());
    }
    m_pParentPane = pane;
    if (pane != NULL) {
        pane->AppendChild(m_Layout.GetRootPane());
    }
}

// 0x003202E8 (name is ours)
void LetterDragWindowBase::SetDropTarget(u32 slot, bool isDropTarget)
{
    GetNode(slot)->m_IsDropTarget = isDropTarget;
}

// 0x00320330 (name is ours)
nw::lyt::Pane* LetterDragWindowBase::GetIconParentPane(u32 slot)
{
    return m_Nodes[slot - m_FirstSlot].GetParentPane();
}

// 0x00320350 (name is ours)
void LetterDragWindowBase::SetDropTargets(bool onlyCanAttach)
{
    m_Group.m_IsDropEnabled = true;
    for (u32 i = 0; i < LETTER_NUM; i++) {
        m_Nodes[i].m_IsDropTarget = !onlyCanAttach ? true : m_Nodes[i].m_CanAttach;
    }
}

// 0x003203A4 (name is ours)
void LetterDragWindowBase::SetupLetterChoices(script::ChoiceStandardItem* choice, const SvMail* mail)
{
    script::ChoiceItemData choices[3];
    s32 num = 0;
    {
        script::WordFix<33> title;
        mail->GetSenderName(&title);
        choice->SetTitle(title);
    }
    choices[num].SetLabel("SYS_2D_UI", SYS_2D_UI_READ, 0, 0, CHOICE_READ, 7);
    num++;
    if (mail->attachedItem.IsEmpty()) {
        bool canToss;
        if (mail->letterType & 0x80) {
            canToss = (mail->letterType & 8) != 0;
        } else {
            canToss = mail->GetStatus() != SvMail::STATUS_UNREAD;
        }
        if (canToss) {
            choices[num].SetLabel("SYS_2D_UI", SYS_2D_UI_TOSS, 0, 0, CHOICE_TOSS, 7);
            num++;
        }
    }
    choices[num].SetLabel("SYS_2D_UI", SYS_2D_UI_CANCEL, 0, 0, CHOICE_CANCEL, 1);
    const s32 count = num + 1;
    choice->Start(count, num);
    for (s32 i = 0; i < count; i++) {
        choice->SetItem(i, &choices[i]);
    }
    choice->Stop();
    choice->CallBegin(NULL, NULL, NULL);
}

// 0x003205A8 (name is ours)
void LetterDragWindowBase::SetDropEnabled(bool isEnabled)
{
    m_Group.m_IsDropEnabled = isEnabled;
}

// 0x003205B4 slot 0x04 (name is ours)
bool LetterDragWindowBase::Setup(ssys::ma::lyt::ArcResAccReader* reader)
{
    switch (m_SetupStep) {
    case 0: {
        m_Layout.SetArcResAccReader(reader);
        g_FormatBuffer.format("%s.bclyt", m_pLayoutName);
        m_Layout.Build(g_FormatBuffer.getCString(), NULL, LETTER_WINDOW_CMD_CACHE_SIZE);
        m_Control.InitializeDrag();
        m_Control.m_CursorInput = BsMenuMgr::INPUT_B;
        g_FormatBuffer.format("%s_%s.bclan", m_pLayoutName, "on_itm_hole");
        const sead::FixedSafeString<64> markerAnim(g_FormatBuffer);
        LetterDragIconGroup::SetupArg arg;
        arg.markerResAcc = reader;
        arg.layout = &m_Layout;
        arg.marker = NULL;
        arg.markerGroup = NULL;
        arg.markerAnim = NULL;
        arg.resAcc = NULL;
        arg.marker = m_Layout.FindPane("N_ltr_crsl");
        arg.markerAnim = markerAnim.getCString();
        arg.resAcc = &m_Reader;
        m_Group.Setup(arg);
        break;
    }
    case 1: {
        g_FormatBuffer.format("%s_%s.bclan", "ltr_icon", "letr_icon");
        m_IconAnim.Initialize(g_FormatBuffer.getCString(), &m_Reader);
        SvMail* letters = SvGetCurrentPlayer()->letters;
        for (u32 i = 0; i < LETTER_NUM / 2; i++) {
            const u32 slot = m_FirstSlot + i;
            m_Nodes[i].Setup(slot, &m_IconAnim, &m_Reader);
            m_Nodes[i].m_pMail = GetMailboxLetter(letters, i);
            m_Nodes[slot - m_FirstSlot].Update();
            g_FormatBuffer.format("%s_%02d", m_pButtonName, i);
            m_Group.AddNode(&m_Nodes[i], m_Layout.FindPane(g_FormatBuffer.getCString()));
        }
        break;
    }
    case 2: {
        SvMail* letters = SvGetCurrentPlayer()->letters;
        for (u32 i = LETTER_NUM / 2; i < LETTER_NUM; i++) {
            const u32 slot = m_FirstSlot + i;
            m_Nodes[i].Setup(slot, &m_IconAnim, &m_Reader);
            m_Nodes[i].m_pMail = GetMailboxLetter(letters, i);
            m_Nodes[slot - m_FirstSlot].Update();
            g_FormatBuffer.format("%s_%02d", m_pButtonName, i);
            m_Group.AddNode(&m_Nodes[i], m_Layout.FindPane(g_FormatBuffer.getCString()));
        }
        nw::lyt::Pane* all = m_Layout.FindPane("N_All");
        if (all != NULL) {
            all->SetTranslate(ssys::ma::Vec3(0.0f, 0.0f, 0.0f));
        }
        m_Layout.Animate();
        break;
    }
    default:
        return true;
    }
    m_SetupStep++;
    return false;
}

// 0x00320A3C slot 0x10 (name is ours)
void LetterDragWindowBase::Finalize()
{
    m_Reader.Clear();
    m_Control.Finalize();
    m_Layout.UnbindAllAnimation();
    if (m_pParentPane != NULL) {
        m_pParentPane->RemoveChild(m_Layout.GetRootPane());
    }
    m_pParentPane = NULL;
}

// 0x00320A7C slot 0x08 (name is ours)
void LetterDragWindowBase::Update()
{
    m_Control.Update();
}

// 0x00320A88 (name is ours)
LetterDragIconNode* LetterDragWindowBase::GetNode(u32 slot)
{
    if (IsLetterSlot(slot)) {
        return &m_Nodes[slot - m_FirstSlot];
    }
    return &m_Nodes[0];
}

// 0x00320AC4 slot 0x00 (name is ours)
bool LetterDragWindowBase::ReadArchive()
{
    return m_Reader.ReadArc("Layout/ItemWin/ltr_icon.arc");
}

// 0x00320AEC (name is ours)
void LetterDragWindowBase::ShowDropMarker(u32 slot)
{
    GetNode(slot)->SetDropMarker(true);
}

// 0x00320B34 (name is ours)
SvMail* LetterDragWindowBase::GetMail(u32 slot)
{
    if (IsLetterSlot(slot)) {
        return m_Nodes[slot - m_FirstSlot].m_pMail;
    }
    return NULL;
}

// 0x00320B70 (name is ours)
void LetterDragWindowBase::SelectNode(u32 slot, bool select)
{
    GetNode(slot)->Select(select);
}

// 0x00320BB8 (name is ours)
void LetterDragWindowBase::SetNodeActive(u32 slot, bool active)
{
    GetNode(slot)->m_IsActive = active;
}

// 0x00320C00 (name after the RTTI)
LetterDragWindowBase::LetterDragWindowBase()
    : m_pLayoutName(NULL), m_pButtonName(NULL), m_FirstSlot(0), m_pOwnerLayout(NULL), m_pParentPane(NULL),
      m_Unknown0x2134(0), m_SetupStep(0)
{
}

// 0x0029BB60 slot 0x0C (name is ours; armlink moved it in front of DragIconControl::DrawDraggedIcons, into which it falls)
void LetterDragWindowBase::Draw()
{
    m_Layout.Animate();
    m_Control.DrawDraggedIcons();
}

// 0x00724C3C
bool LetterDragWindowBase::IsLetterSlot(u32 slot) const
{
    return m_FirstSlot <= slot && slot < m_FirstSlot + LETTER_NUM;
}

// 0x002E3B18
void LetterDragWindowBase::UpdateLetterIcon(u32 slot)
{
    m_Nodes[slot - m_FirstSlot].Update();
}

// 0x00724C58
s32 LetterDragWindowBase::GetLetterIndex(u32 slot) const
{
    return slot - m_FirstSlot;
}

// 0x002E3B7C
void LetterDragWindowBase::SetLetterDisabled(u32 slot, bool disabled)
{
    m_Nodes[slot - m_FirstSlot].SetDisabled(disabled);
}

// 0x00724C20
SvMail* LetterDragWindowBase::GetNodeMail(u32 slot)
{
    return m_Nodes[slot - m_FirstSlot].m_pMail;
}

// 0x002E3D24
void LetterDragWindowBase::SetLetterSounds(u32 slot, bool isOn)
{
    m_Nodes[slot - m_FirstSlot].SetSounds(isOn);
}

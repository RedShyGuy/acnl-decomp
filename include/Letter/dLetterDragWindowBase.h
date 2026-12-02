#pragma once

#include "decomp.h"
#include "Letter/dLetterDragIconGroup.h"
#include "Letter/dLetterDragIconNode.h"
#include "Other/dDragIconControl.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

struct SvMail;
namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw
namespace script {
class ChoiceStandardItem;
} // namespace script

// The base of the letter windows (the letters of the item window, the mailbox, the letter stock): ten letter icons
// (LetterDragIconNode, the letters of the mailbox of the current player) on the layout of the window, dragged with a
// DragIconControl; the slots of the letters are m_FirstSlot.. (the item window uses 20..29). The layout is built in Setup
// in three calls. Class name from the RTTI, all other names are ours.
// RTTI 20LetterDragWindowBase @ 0x008CCBD4
// vtable 0x008F58D0 (vptr 0x008F58D8), offset_to_top 0, 5 entries
class LetterDragWindowBase
{
public:
    static const u32 LETTER_NUM = 10;

    LetterDragWindowBase(); // 0x00320C00

    // the archive ltr_icon.arc is read
    virtual bool ReadArchive(); // 0x00320AC4 slot 0x00
    // the layout of the window is built from reader (one part per call; true: done)
    virtual bool Setup(ssys::ma::lyt::ArcResAccReader* reader); // 0x003205B4 slot 0x04
    virtual void Update(); // 0x00320A7C slot 0x08
    // (armlink moved it in front of DragIconControl::DrawDraggedIcons, into which it falls)
    virtual void Draw(); // 0x0029BB60 slot 0x0C
    virtual void Finalize(); // 0x00320A3C slot 0x10

    // the layout of the window hangs on pane (NULL: on nothing)
    void SetParentPane(nw::lyt::Pane* pane); // 0x003202B0
    // the icon of the slot accepts drops (or not)
    void SetDropTarget(u32 slot, bool isDropTarget); // 0x003202E8
    // the parent pane of the icon of the slot
    nw::lyt::Pane* GetIconParentPane(u32 slot); // 0x00320330
    // the icons accept drops: all, or only the letters without a present (onlyCanAttach)
    void SetDropTargets(bool onlyCanAttach); // 0x00320350
    // the choices of a letter of the letter windows (Read, Toss without a present, Cancel)
    static void SetupLetterChoices(script::ChoiceStandardItem* choice, const SvMail* mail); // 0x003203A4
    // the group of the letters accepts drops (or not)
    void SetDropEnabled(bool isEnabled); // 0x003205A8
    // the icon of the slot (the first one outside of the letters)
    LetterDragIconNode* GetNode(u32 slot); // 0x00320A88
    // the drop marker is on the icon of the slot
    void ShowDropMarker(u32 slot); // 0x00320AEC
    // the letter of the slot (NULL outside of the letters)
    SvMail* GetMail(u32 slot); // 0x00320B34
    // the icon of the slot is chosen (or not)
    void SelectNode(u32 slot, bool select); // 0x00320B70
    // the icon of the slot is usable (or not)
    void SetNodeActive(u32 slot, bool active); // 0x00320BB8

    // (inline, copies in the shared areas) the letter of the slot (no range check); whether the slot is a letter; the
    // index of the letter of the slot; the icon of the slot is updated / disabled / gets its sounds
    DECOMP_EMIT_COPY DECOMP_NOINLINE SvMail* GetNodeMail(u32 slot) // 0x00724C20
    {
        return m_Nodes[slot - m_FirstSlot].m_pMail;
    }
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsLetterSlot(u32 slot) const // 0x00724C3C
    {
        return m_FirstSlot <= slot && slot < m_FirstSlot + LETTER_NUM;
    }
    DECOMP_EMIT_COPY DECOMP_NOINLINE s32 GetLetterIndex(u32 slot) const { return slot - m_FirstSlot; } // 0x00724C58
    DECOMP_EMIT_COPY DECOMP_NOINLINE void UpdateLetterIcon(u32 slot) // 0x002E3B18
    {
        m_Nodes[slot - m_FirstSlot].Update();
    }
    DECOMP_EMIT_COPY DECOMP_NOINLINE void SetLetterDisabled(u32 slot, bool disabled) // 0x002E3B7C
    {
        m_Nodes[slot - m_FirstSlot].SetDisabled(disabled);
    }
    DECOMP_EMIT_COPY DECOMP_NOINLINE void SetLetterSounds(u32 slot, bool isOn) // 0x002E3D24
    {
        m_Nodes[slot - m_FirstSlot].SetSounds(isOn);
    }

    const char* m_pLayoutName;                   // 0x0004 the layout of the window
    const char* m_pButtonName;                   // 0x0008 the panes of the icons ("<name>_NN")
    u32 m_FirstSlot;                             // 0x000C
    ssys::ma::lyt::ArcResAccReader m_Reader;     // 0x0010 ltr_icon.arc
    ::Layout m_Layout;                           // 0x0258
    ::Layout* m_pOwnerLayout;                    // 0x03A4 the layout of the menu (the item window sets its own)
    ssys::ma::lyt::Animation m_IconAnim;         // 0x03A8 the pictures of the letters (a frame each)
    nw::lyt::Pane* m_pParentPane;                // 0x03D0
    LetterDragIconNode m_Nodes[LETTER_NUM];      // 0x03D4
    LetterDragIconGroup m_Group;                 // 0x1EDC
    DragIconControl m_Control;                   // 0x201C
    u8 m_Unknown0x2134;                          // 0x2134 (only cleared)
    s32 m_SetupStep;                             // 0x2138
};
ASSERT_OFFSET(LetterDragWindowBase, m_Reader, 0x10);
ASSERT_OFFSET(LetterDragWindowBase, m_pOwnerLayout, 0x3A4);
ASSERT_OFFSET(LetterDragWindowBase, m_Nodes, 0x3D4);
ASSERT_OFFSET(LetterDragWindowBase, m_Group, 0x1EDC);
ASSERT_OFFSET(LetterDragWindowBase, m_Control, 0x201C);
ASSERT_OFFSET(LetterDragWindowBase, m_SetupStep, 0x2138);
ASSERT_SIZE(LetterDragWindowBase, 0x213C);

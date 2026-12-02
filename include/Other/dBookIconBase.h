#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "state/dMode.h"

class SvFgName;
namespace nw {
namespace lyt {
class Group;
class Pane;
} // namespace lyt
} // namespace nw
namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// An icon of the encyclopedia (BsMenuBook; m_book_icn.bclyt): the icon of an insect, a fish or a sea creature (the
// kind shows its frame and pictures) that fades in and out and can be chosen. Class name from the RTTI, the state names
// from the table, all other names are ours.
// RTTI 12BookIconBase @ 0x008CB508
// vtable 0x008EDFC4 (vptr 0x008EDFCC), offset_to_top 0, 3 entries
class BookIconBase : public ::state::Mode<BookIconBase>
{
public:
    // the kinds of the icons (the tabs of the encyclopedia)
    enum Kind
    {
        KIND_INSECT = 0,
        KIND_FISH = 1,
        KIND_SEA_CREATURE = 2,
        KIND_NUM = 3,
    };

    BookIconBase(); // 0x001F903C (name after the RTTI)
    // 0x001F90EC (deleting dtor)
    virtual ~BookIconBase(); // 0x001F912C slot 0x00

    // the icon of the item (with its shadow; icn_000.bclim when the item has no icon)
    void SetIcon(ssys::ma::lyt::ArcResAccReader* reader, const SvFgName* item); // 0x001F8794
    // the button (B_icn_00) with the animations m_book_icn_*
    void SetupButton(ssys::ma::lyt::ArcResAccReader* reader); // 0x001F8D54
    // the state machine
    void Update(); // 0x001F8E50
    // the frame, the pictures and the group of a kind (Kind)
    void SetKind(s32 kind); // 0x001F8ED8

    // the states (names from the table)
    void State_Neutral(); // 0x001F8CF4 Neutral
    void Trans_Neutral(); // 0x001F8D50 Neutral
    void State_FadeIn(); // 0x001F8A1C FadeIn
    void Trans_FadeIn(); // 0x001F8B6C FadeIn
    void State_FadeOut(); // 0x001F8BA4 FadeOut
    void Trans_FadeOut(); // 0x001F8D20 FadeOut
    void State_Idle(); // 0x001F8A14 Idle
    void Trans_Idle(); // 0x001F8A18 Idle

    static const Info s_StateInfos[4]; // 0x0084943C

    ::Layout m_Layout;                              // 0x024 m_book_icn
    ssys::ma::lyt::Animation m_FadeInAnim;          // 0x170
    ssys::ma::lyt::Animation m_FadeOutAnim;         // 0x198
    nw::lyt::Pane* m_pAllPane;                      // 0x1C0 N_All
    nw::lyt::Pane* m_pButtonPane;                   // 0x1C4 B_icn_00
    nw::lyt::Pane* m_pKindPanes[KIND_NUM];          // 0x1C8 P__bug_00 / P__fish_00 / P_sea_00
    nw::lyt::Group* m_pKindGroups[KIND_NUM];        // 0x1D4 G_bug00 / G_fish_00 / G_sea_00
    nw::lyt::Pane* m_pIconPanes[KIND_NUM][2];       // 0x1E0 P_icnB/F/S_00 and their shadows _sh_00
    nw::lyt::Pane* m_pIcon;                         // 0x1F8 the icon of the kind
    nw::lyt::Pane* m_pIconShadow;                   // 0x1FC
    nw::lyt::Group* m_pGroup;                       // 0x200 the group of the kind
    ButtonActionNode m_Button;                      // 0x204
    ButtonActionControl m_Control;                  // 0x2E4
};
ASSERT_OFFSET(BookIconBase, m_Layout, 0x24);
ASSERT_OFFSET(BookIconBase, m_FadeInAnim, 0x170);
ASSERT_OFFSET(BookIconBase, m_pAllPane, 0x1C0);
ASSERT_OFFSET(BookIconBase, m_pIconPanes, 0x1E0);
ASSERT_OFFSET(BookIconBase, m_pGroup, 0x200);
ASSERT_OFFSET(BookIconBase, m_Button, 0x204);
ASSERT_OFFSET(BookIconBase, m_Control, 0x2E4);
ASSERT_SIZE(BookIconBase, 0x3C8);

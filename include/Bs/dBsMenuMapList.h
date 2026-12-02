#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "nn/math/math_Vector2.h"
#include "nn/math/math_Vector3.h"
#include "nw/lyt/lyt_Types.h"
#include "Other/dMapIcon.h"
#include "Other/dNameList.h"
#include "ssys/ma/lyt/dAnimation.h"

class Layout;
namespace nw {
namespace lyt {
class Pane;
} // namespace lyt
} // namespace nw
namespace script {
class IWord;
} // namespace script
namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// The list next to the town map (layout list_00, used by BsMenuMapVillage): up to 28 entries shown in pages of seven
// rows, each row with a map icon and a name; a button that slides the list in and out, two page buttons and a cursor
// on the selected row. Class name from the RTTI, all other names are ours.
// RTTI 13BsMenuMapList @ 0x008CB93C
// vtable 0x008EEFD8 (vptr 0x008EEFE0), offset_to_top 0, 2 entries
class BsMenuMapList
{
public:
    // an entry of the list
    struct Entry
    {
        u32 id;    // 0x0
        u8 type;   // 0x4 the icon type
        u8 kind;   // 0x5 (8: the icon types from 15 on)
    };
    ASSERT_SIZE(Entry, 0x8);

    // the animations (m_Anims, groups in s_AnimGroups)
    enum AnimIndex
    {
        ANIM_IN = 0,
        ANIM_NG_NEXT = 1,    // the page button to the next page is disabled (frame 0) or enabled (frame 1)
        ANIM_NG_PREV = 2,
        ANIM_IN_LIST = 3,
        ANIM_OUT_LIST = 4,
        ANIM_OUT = 5,
        ANIM_NUM = 6,
    };
    static const s32 ROW_NUM = 7;
    static const s32 ENTRY_NUM = 28;
    static const s32 PAGE_BUTTON_NUM = 2;

    BsMenuMapList(); // 0x002250CC
    // 0x002251FC slot 0x04 (deleting dtor)
    virtual ~BsMenuMapList(); // 0x002252D0 slot 0x00

    void Setup(::Layout* layout, ssys::ma::lyt::ArcResAccReader* reader, u8 iconKind); // 0x00224874
    void SetupIcons(); // 0x0022466C
    void SetupControls(); // 0x00223E3C
    void Finalize(); // 0x00224EA8
    void Update(); // 0x00224A98
    void Draw(); // 0x00224828

    // the entries (the index is not used)
    void AddEntry(s32 index, u32 id, u8 kind, u8 type); // 0x002247C0
    // a row shows an entry
    void SetRow(s32 row, u32 entry, const script::IWord* text, bool isVisible); // 0x00224C48
    // the rows are cleared (and back at their positions)
    void ResetRows(); // 0x00224224
    // the row that shows an entry id (-1: none)
    s32 FindRow(u8 id); // 0x00223C7C
    // the entry is selected and its page shown (false when it is already selected)
    bool Select(u8 kind, u32 id); // 0x002239EC
    void SetSelectedRow(s32 row, bool isSelected); // 0x002242A8
    // the page buttons (true when one was pressed)
    bool ProcessPageButtons(); // 0x002244C0
    DECOMP_NOINLINE void UpdatePageArrows(); // 0x002243F4

    // the list pane
    void SetOffset(const nn::math::VEC2& offset); // 0x00224A60
    void SetScale(const nn::math::VEC2& scale); // 0x00224FB4
    void SetAlpha(u8 alpha); // 0x00224F58
    // the icons follow the list pane
    void UpdateIconPositions(); // 0x00223D7C
    void HideIcons(); // 0x00223E08

    // the animations
    void SetAnimFrame(u32 index, f32 frame); // 0x00224FD8
    DECOMP_NOINLINE void SetAnimFrameOnce(u32 index, f32 frame); // 0x00225038
    void UnbindAnim(u32 index); // 0x00223D34
    // the list is in (the in animation at its end) and its arrow hidden
    void SetListInDone(); // 0x00224F0C

    static const char* s_PageButtonPanes[PAGE_BUTTON_NUM]; // 0x00950CAC
    static const char* s_PageButtonGroups[PAGE_BUTTON_NUM]; // 0x00950CB4
    static const char* s_AnimNames[ANIM_NUM]; // 0x00950CBC
    static const char* s_AnimGroups[ANIM_NUM]; // 0x00950CD4
    static const char* s_RowGroups[ROW_NUM]; // 0x00950CEC

    ::Layout* m_pLayout;                                // 0x0004
    ssys::ma::lyt::ArcResAccReader* m_pArcReader;       // 0x0008
    ssys::ma::lyt::Animation m_Anims[ANIM_NUM];         // 0x000C
    nw::lyt::Pane* m_pListPane;                         // 0x00FC N_list
    nw::lyt::Pane* m_pScalePane;                        // 0x0100 the icons take its alpha and scale (when set)
    nn::math::VEC3 m_BasePosition;                      // 0x0104 of the list pane
    MapIcon m_Icons[ROW_NUM];                           // 0x0110
    NameList m_Names[ROW_NUM];                          // 0x169C
    Entry m_Entries[ENTRY_NUM];                         // 0x1CD8
    ButtonActionControl m_SlideControl;                 // 0x1DB8
    ButtonActionNode m_SlideNode;                       // 0x1E9C B_list_slide
    ButtonActionControl m_PageControl;                  // 0x1F7C
    ButtonActionNode m_PageNodes[PAGE_BUTTON_NUM];      // 0x2060 next, previous
    ButtonActionControl m_RowControl;                   // 0x2220
    ButtonActionNode m_RowNodes[ROW_NUM];               // 0x2304 B_name
    nw::lyt::Size m_FontSize;                           // 0x2924 of the names
    u8 m_IconKind;                                      // 0x292C MapIcon::LayoutKind
    s32 m_Page;                                         // 0x2930
    s32 m_EntryNum;                                     // 0x2934
    s32 m_SelectedRow;                                  // 0x2938 (-1: none)
    s32 m_SelectedKind;                                 // 0x293C
    s32 m_SelectedId;                                   // 0x2940 (-1: none)
};
ASSERT_OFFSET(BsMenuMapList, m_pListPane, 0xFC);
ASSERT_OFFSET(BsMenuMapList, m_Icons, 0x110);
ASSERT_OFFSET(BsMenuMapList, m_Names, 0x169C);
ASSERT_OFFSET(BsMenuMapList, m_Entries, 0x1CD8);
ASSERT_OFFSET(BsMenuMapList, m_SlideControl, 0x1DB8);
ASSERT_OFFSET(BsMenuMapList, m_PageControl, 0x1F7C);
ASSERT_OFFSET(BsMenuMapList, m_RowControl, 0x2220);
ASSERT_OFFSET(BsMenuMapList, m_FontSize, 0x2924);
ASSERT_OFFSET(BsMenuMapList, m_Page, 0x2930);
ASSERT_SIZE(BsMenuMapList, 0x2944);

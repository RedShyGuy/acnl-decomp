#pragma once

#include "decomp.h"
#include "Change/dChangeListBase.h"
#include "Letter/dLetterDragIconGroup.h"
#include "Letter/dLetterDragIconNode.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "state/dMode.h"

struct SvMail;

// The letters stored in the letter stock as a list (cng_base with the sub layout cng_ltr): three holders of six pages of
// ten letters (svholder::Mail), shown as letter icons. Class name from the RTTI, all other names are ours.
// RTTI 17ChangeStockLetter @ 0x008CC4FC
// vtable 0x008F3760 (vptr 0x008F3768), offset_to_top 0, 9 entries
// vtable 0x008F378C (vptr 0x008F3794), offset_to_top -2624, 3 entries
// vtable 0x008F37A0 (vptr 0x008F37A8), offset_to_top -6280, 3 entries
class ChangeStockLetter : public ::ChangeListBase, public ::state::Mode<ChangeStockLetter>
{
public:
    static const u32 ICON_NUM = 10;

    ChangeStockLetter(); // 0x002CCA88 (name after the RTTI)
    // 0x002CCB80 (deleting dtor)
    // 0x002CCB80 (deleting dtor)
    // 0x007787A8 (thunk 6280)
    // 0x0077622C (thunk 2624)
    // 0x00776218 (deleting thunk 2624)
    // 0x00778790 (deleting thunk 6280)
    ~ChangeStockLetter() // 0x002CCB90 slot 0x00
    {
        // (only the members are destroyed)
    }
    // the letters of the current page
    void UpdateList(); // 0x002CCA08 slot 0x20

    // the list and the icons (once; the icons get the node indices from firstIndex + 6)
    bool Setup(s32 firstIndex, ssys::ma::lyt::ArcResAccReader* reader); // 0x002CC7C0
    // the parent pane of the icon of a node index / the icon is drawn again / the letter of a node index (NULL: none)
    nw::lyt::Pane* GetParentPane(s32 index); // 0x002CC730
    void UpdateIcon(s32 index); // 0x002CC77C
    SvMail* GetLetter(s32 index); // 0x002CC9BC
    // (inline copy) the node index is one of the icons
    bool IsIconIndex(s32 index) const; // 0x0071FA1C
    // (inline) the slot of a node index (-1: not an icon)
    s32 GetSlot(s32 index) const
    {
        if (m_FirstIconIndex <= index && index < m_FirstIconIndex + ICON_NUM) {
            return index - m_FirstIconIndex;
        }
        return -1;
    }

    ssys::ma::lyt::Animation m_IconAnim;           // 0x18AC ltr_icon_letr_icon (its frame is the picture of an icon)
    LetterDragIconNode m_Icons[ICON_NUM];          // 0x18D4
    LetterDragIconGroup m_IconGroup;               // 0x33DC
    bool m_IsSetUp;                                // 0x351C
    s32 m_FirstIconIndex;                          // 0x3520 the index of the first icon in the control
};
ASSERT_OFFSET(ChangeStockLetter, m_IconAnim, 0x18AC);
ASSERT_OFFSET(ChangeStockLetter, m_Icons, 0x18D4);
ASSERT_OFFSET(ChangeStockLetter, m_IconGroup, 0x33DC);
ASSERT_OFFSET(ChangeStockLetter, m_IsSetUp, 0x351C);
ASSERT_SIZE(ChangeStockLetter, 0x3524);

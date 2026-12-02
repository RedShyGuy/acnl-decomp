#pragma once

#include "decomp.h"
#include "Button/dButtonActionControl.h"
#include "Button/dButtonActionNode.h"
#include "Other/dLayout.h"
#include "ssys/ma/lyt/dAnimation.h"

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

// An item of the bag of presents (SantaBagWindow): its own item_icon layout with the picture of the item and a button.
// Class name from the RTTI, all other names are ours.
// RTTI 12SantaBagIcon @ 0x008CB7E4
// vtable 0x008EE7D8 (vptr 0x008EE7E0), offset_to_top 0, 2 entries
class SantaBagIcon
{
public:
    SantaBagIcon(); // 0x00207648 (name after the RTTI)
    // 0x00207690 (deleting dtor)
    virtual ~SantaBagIcon(); // 0x002076C8 slot 0x00

    // the picture of the item (the texture from reader; icn_000 when it has none)
    void SetItem(ssys::ma::lyt::ArcResAccReader* reader, const SvFgName* item); // 0x0020734C
    // the button of the icon (the animations from resAcc)
    void SetupButton(ssys::ma::lyt::ResAccInterface* resAcc); // 0x00207538

    ::Layout m_Layout;                            // 0x004 item_icon
    ssys::ma::lyt::Animation m_SelectAnim;        // 0x150 item_icon_in_Select (G_item_slct)
    nw::lyt::Pane* m_pRootPane;                   // 0x178
    nw::lyt::Group* m_pGroup;                     // 0x17C G_All
    ButtonActionNode m_Node;                      // 0x180 B_itm_00
    ButtonActionControl m_Control;                // 0x260
    bool m_IsEmpty;                               // 0x344 no item (the icon is hidden)
};
ASSERT_OFFSET(SantaBagIcon, m_Layout, 0x4);
ASSERT_OFFSET(SantaBagIcon, m_SelectAnim, 0x150);
ASSERT_OFFSET(SantaBagIcon, m_pRootPane, 0x178);
ASSERT_OFFSET(SantaBagIcon, m_Node, 0x180);
ASSERT_OFFSET(SantaBagIcon, m_Control, 0x260);
ASSERT_OFFSET(SantaBagIcon, m_IsEmpty, 0x344);
ASSERT_SIZE(SantaBagIcon, 0x348);

#pragma once

#include "decomp.h"
#include "Other/dLayout.h"

namespace ssys {
namespace ma {
namespace lyt {
class ArcResAccReader;
} // namespace lyt
} // namespace ma
} // namespace ssys

// The letter icon of the item screen (item_scrn_ltr), hung on the pane N_pos_ltr of ItemDragWindow (BsMenuItemChange; the
// class and all names are ours: it has no virtual functions of its own, so no RTTI).
class ItemLetterLayout : public ::Layout
{
public:
    // (a nop entry that falls into Layout::Layout)
    ItemLetterLayout(); // 0x0012654C

    // the layout from the archive, its N_All at the origin and the in animation at its start
    void Setup(ssys::ma::lyt::ArcResAccReader* reader); // 0x002CE31C
    // the layout is hung on pane / taken off its parent again
    void Attach(nw::lyt::Pane* pane); // 0x002CE30C
    // (in the code of nw::lyt: falls into nw::lyt::Pane::RemoveChild)
    void Detach(); // 0x004B7444
};
ASSERT_SIZE(ItemLetterLayout, 0x14C);

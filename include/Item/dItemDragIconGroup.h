#pragma once

#include "decomp.h"
#include "Other/dDragIconGroup.h"

class ItemDragIconNode;

// The item icons of the item window (class name from the RTTI, all other names are ours): the animations of the icons
// are the item_icon ones, the group adds the ng animation (disabled icon) and the animations of a present (wrapping).
// RTTI 17ItemDragIconGroup @ 0x008CC668
// vtable 0x008F3AB4 (vptr 0x008F3ABC), offset_to_top 0, 2 entries
// vtable 0x008F3AC4 (vptr 0x008F3ACC), offset_to_top -12, 2 entries
class ItemDragIconGroup : public ::DragIconGroup
{
public:
    // the first words of DragIconGroup::SetupArg (the animations of the icons are fixed)
    struct SetupArg
    {
        const ssys::ma::lyt::ResAccInterface* markerResAcc;  // 0x00
        ssys::ma::lyt::Layout* layout;                       // 0x04
        nw::lyt::Pane* marker;                               // 0x08
        nw::lyt::Group* markerGroup;                         // 0x0C
        const char* markerAnim;                              // 0x10
        const ssys::ma::lyt::ResAccInterface* resAcc;        // 0x14
    };

    ItemDragIconGroup(); // 0x002CE27C
    // 0x002CE2BC (deleting dtor)
    ~ItemDragIconGroup() override; // 0x002CE2CC slot 0x00

    void Setup(const SetupArg& arg); // 0x002CDFF4
    // the icon gets the animations of the group and rests on pane
    void AddNode(ItemDragIconNode* node, nw::lyt::Pane* pane); // 0x002CE1C0

    // m_Extra (0x114) is item_icon_ng (the disabled icon)
    ssys::ma::lyt::Animation m_Anims[4]; // 0x140 present, present_01, wrapping, out_icon
};
ASSERT_OFFSET(ItemDragIconGroup, m_Anims, 0x140);
ASSERT_SIZE(ItemDragIconGroup, 0x1E0);

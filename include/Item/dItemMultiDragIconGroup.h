#pragma once

#include "decomp.h"
#include "Other/dDragIconGroup.h"

class ItemMultiDragIconNode;

// The markable item icons of the item window (class name from the RTTI, all other names are ours): the group only holds
// the item_icon animations (it has no layout and no marker).
// RTTI 22ItemMultiDragIconGroup @ 0x008CCDEC
// vtable 0x008F6A54 (vptr 0x008F6A5C), offset_to_top 0, 2 entries
// vtable 0x008F6A64 (vptr 0x008F6A6C), offset_to_top -12, 2 entries
class ItemMultiDragIconGroup : public ::DragIconGroup
{
public:
    struct SetupArg
    {
        const ssys::ma::lyt::ResAccInterface* resAcc; // 0x00
    };

    ItemMultiDragIconGroup(); // 0x00330308
    // 0x00330328 (deleting dtor)
    // 0x007742E0 (thunk)
    // 0x00774288 (deleting thunk)
    ~ItemMultiDragIconGroup() {} // 0x00330380 slot 0x00

    void Setup(const SetupArg& arg); // 0x003300B8
    // the icon gets the animations of the group and rests on pane
    void AddNode(ItemMultiDragIconNode* node, nw::lyt::Pane* pane); // 0x0033024C
};
ASSERT_SIZE(ItemMultiDragIconGroup, 0x140);

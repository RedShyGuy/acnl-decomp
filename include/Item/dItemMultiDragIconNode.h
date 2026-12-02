#pragma once

#include "decomp.h"
#include "Item/dItemDragIconNode.h"

// An item icon that can be marked (several icons are chosen at once: the select circle of the icon with its in_Select
// animation). Class name from the RTTI, slot names after DragIconNode, the others are ours.
// RTTI 21ItemMultiDragIconNode @ 0x008CCCEC
// vtable 0x008F62D8 (vptr 0x008F62E0), offset_to_top 0, 30 entries
class ItemMultiDragIconNode : public ::ItemDragIconNode
{
public:
    ItemMultiDragIconNode(); // 0x003289D0
    // 0x00328A58 (deleting dtor)
    ~ItemMultiDragIconNode() override; // 0x00328AC4 slot 0x00
    void FUN_002b72e0() override; // 0x00328948 slot 0x10 (name after libgarden)
    void SetMarker(bool show) override; // 0x00328994 slot 0x48
    void Release() override; // 0x003288F8 slot 0x54
    void OnDropTargetEnter() override; // 0x0032883C slot 0x64
    void OnDropTargetLeave() override; // 0x00328858 slot 0x68
    void Setup(s32 index, ssys::ma::lyt::ArcResAccReader* reader) override; // 0x00328874 slot 0x74

    ssys::ma::lyt::Animation m_SelectAnim; // 0x36C item_icon_in_Select
};
ASSERT_OFFSET(ItemMultiDragIconNode, m_SelectAnim, 0x36C);
ASSERT_SIZE(ItemMultiDragIconNode, 0x394);

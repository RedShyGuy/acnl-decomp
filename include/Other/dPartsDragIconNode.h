#pragma once

#include "decomp.h"
#include "Other/dDragIconNode.h"

// A drag icon that is a pane of the window's own layout (the parts of the item window: the icon is the pane of the node;
// it is chosen like a button and never dragged, it only takes drops). Names of the slots after DragIconNode.
// RTTI 17PartsDragIconNode @ 0x008CC694
// vtable 0x008F3B38 (vptr 0x008F3B40), offset_to_top 0, 29 entries
class PartsDragIconNode : public ::DragIconNode
{
public:
    DECOMP_NOINLINE PartsDragIconNode(); // 0x002D0688
    // 0x002D06A0 (deleting dtor)
    ~PartsDragIconNode() override; // 0x001FFF90 slot 0x00
    // (the copies are inline in the shared area)
    nw::lyt::Pane* GetIconPane() override { return m_pPane; } // 0x0072032C slot 0x40
    void SetAttached(bool attach) override; // 0x002D0680 slot 0x44
    void Release() override; // 0x002D0684 slot 0x54
    void DrawDragged() override; // 0x002D067C slot 0x58
    void SetParentPane(nw::lyt::Pane* pane) override; // 0x002D05EC slot 0x5C
    nw::lyt::Pane* GetParentPane() override; // 0x002D05E4 slot 0x60
    void OnDropTargetEnter() override; // 0x002D05F4 slot 0x64
    void OnDropTargetLeave() override; // 0x002D0648 slot 0x68
    bool IsNotDraggable() override { return true; } // 0x00720334 slot 0x6C
    f32 GetPan() override { return m_pPane->m_GlbMtx.m[0][3] * 0.00625f; } // 0x0072033C slot 0x70
};
ASSERT_SIZE(PartsDragIconNode, 0x130);

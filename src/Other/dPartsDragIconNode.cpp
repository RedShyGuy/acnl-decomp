#include "Other/dPartsDragIconNode.h"

#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"

// 0x001FFF90 (a nop that falls into DragIconNode::~DragIconNode)
// 0x002D06A0 (deleting dtor)
PartsDragIconNode::~PartsDragIconNode()
{
    // (only the base is destroyed)
}

// 0x002D05E4
nw::lyt::Pane* PartsDragIconNode::GetParentPane()
{
    return m_pPane;
}

// 0x002D05EC
void PartsDragIconNode::SetParentPane(nw::lyt::Pane* pane)
{
    m_pParentPane = pane;
}

// 0x002D05F4
void PartsDragIconNode::OnDropTargetEnter()
{
    SetDropMarker(true);
    SoundMgr::SPlaySystemSound(SE_SYS_ITEM_SLOT_ACTIVE, GetPan());
    Select(true, false);
}

// 0x002D0648
void PartsDragIconNode::OnDropTargetLeave()
{
    SetDropMarker(false);
    Select(false, false);
}

// 0x002D067C
void PartsDragIconNode::DrawDragged()
{
    // empty (in the original too)
}

// 0x002D0680
void PartsDragIconNode::SetAttached(bool)
{
    // empty (in the original too)
}

// 0x002D0684
void PartsDragIconNode::Release()
{
    // empty (in the original too)
}

// 0x002D0688
PartsDragIconNode::PartsDragIconNode()
{
    // (only the base is constructed)
}

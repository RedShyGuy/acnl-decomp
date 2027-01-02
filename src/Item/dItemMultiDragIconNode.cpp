#include "Item/dItemMultiDragIconNode.h"

#include "Other/dFormatBuffer.h"
#include "Sound/dSoundLabel.h"
#include "sead/seadFixedSafeString.h"
#include "ssys/ma/lyt/dArcResAccReader.h"

// 0x0032883C
void ItemMultiDragIconNode::OnDropTargetEnter()
{
    m_pSelectCircle->m_Alpha = 255;
    m_IsMarked = true;
    m_IconLayout.m_IsAnimationChanged = true;
}

// 0x00328858
void ItemMultiDragIconNode::OnDropTargetLeave()
{
    m_pSelectCircle->m_Alpha = 0;
    m_IsMarked = false;
    m_IconLayout.m_IsAnimationChanged = true;
}

// 0x00328874
void ItemMultiDragIconNode::Setup(s32 index, ssys::ma::lyt::ArcResAccReader* reader)
{
    ItemDragIconNode::Setup(index, reader);
    g_FormatBuffer.format("%s_%s.bclan", "item_icon", "in_Select");
    m_SelectAnim.Initialize(g_FormatBuffer.getCString(), reader);
    m_IconLayout.BindAnimation(&m_SelectAnim);
    m_pSelectCircle->m_Alpha = 0;
}

// 0x003288F8
void ItemMultiDragIconNode::Release()
{
    DragIconNode::Release();
    m_IconLayout.UnbindAnimation(&m_SelectAnim);
}

// 0x00328948 (name after libgarden)
void ItemMultiDragIconNode::FUN_002b72e0()
{
    ItemDragIconNode::FUN_002b72e0();
    if (m_IsMarked) {
        m_SelectAnim.IncreaseFrame();
        m_IconLayout.m_IsAnimationChanged = true;
    }
    if (m_IconLayout.m_IsAnimationChanged) {
        m_IconLayout.Animate();
    }
}

// 0x00328994
void ItemMultiDragIconNode::SetMarker(bool show)
{
    if (show) {
        m_pSelectCircle->m_Alpha = 255;
    } else {
        m_pSelectCircle->m_Alpha = 0;
    }
    m_IsMarked = show;
    m_SeOk = show ? SE_SYS_ITEM_ICON_MARKING_OFF : SE_SYS_ITEM_ICON_MARKING_ON;
    m_OkSoundEnabled = true;
    m_IconLayout.m_IsAnimationChanged = true;
}

// 0x003289D0 (name after the RTTI)
ItemMultiDragIconNode::ItemMultiDragIconNode()
{
    // (only the members and the base are constructed)
}

// 0x00328AC4
// 0x00328A58 (deleting dtor)
ItemMultiDragIconNode::~ItemMultiDragIconNode()
{
    // (only the members are destroyed)
}

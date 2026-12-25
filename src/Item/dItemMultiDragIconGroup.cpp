#include "Item/dItemMultiDragIconGroup.h"

#include "Item/dItemMultiDragIconNode.h"
#include "Other/dFormatBuffer.h"
#include "sead/seadFixedSafeString.h"

// 0x003300B8 (name is ours)
void ItemMultiDragIconGroup::Setup(const SetupArg& arg)
{
    g_FormatBuffer.format("%s_%s.bclan", "item_icon", "touch");
    m_Touch.Initialize(g_FormatBuffer.getCString(), arg.resAcc);
    g_FormatBuffer.format("%s_%s.bclan", "item_icon", "select");
    m_Select.Initialize(g_FormatBuffer.getCString(), arg.resAcc);
    g_FormatBuffer.format("%s_%s.bclan", "item_icon", "touch_ok");
    m_TouchOk.Initialize(g_FormatBuffer.getCString(), arg.resAcc);
    g_FormatBuffer.format("%s_%s.bclan", "item_icon", "select_ok");
    m_SelectOk.Initialize(g_FormatBuffer.getCString(), arg.resAcc);
    g_FormatBuffer.format("%s_%s.bclan", "item_icon", "catch");
    m_Drag.Initialize(g_FormatBuffer.getCString(), arg.resAcc);
    g_FormatBuffer.format("%s_%s.bclan", "item_icon", "ng");
    m_Extra.Initialize(g_FormatBuffer.getCString(), arg.resAcc);
}

// 0x0033024C (name is ours)
void ItemMultiDragIconGroup::AddNode(ItemMultiDragIconNode* node, nw::lyt::Pane* pane)
{
    node->m_Touch.SetAnimTransform(m_Touch.GetAnimTransform());
    node->m_Select.SetAnimTransform(m_Select.GetAnimTransform());
    node->m_TouchOk.SetAnimTransform(m_TouchOk.GetAnimTransform());
    node->m_SelectOk.SetAnimTransform(m_SelectOk.GetAnimTransform());
    node->m_DragAnim.SetAnimTransform(m_Drag.GetAnimTransform());
    node->m_pChangeAnims[0] = NULL;
    node->m_pDisableAnim = &m_Extra;
    node->m_pChangeAnims[1] = NULL;
    node->m_pIconGroup = this;
    node->m_pChangeAnims[2] = NULL;
    node->m_pMainAnim = NULL;
    node->SetParentPane(pane);
    node->SetAttached(true);
    PushBack(node);
}

// 0x00330308 (name after the RTTI)
ItemMultiDragIconGroup::ItemMultiDragIconGroup()
{
    // (only the base is constructed)
}

// 0x00330380
// 0x00330328 (deleting dtor)
// 0x007742E0 (thunk)
// 0x00774288 (deleting thunk)
ItemMultiDragIconGroup::~ItemMultiDragIconGroup()
{
    // (only the base is destroyed)
}

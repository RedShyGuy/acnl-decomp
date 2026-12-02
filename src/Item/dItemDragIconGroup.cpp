#include "Item/dItemDragIconGroup.h"

#include "Item/dItemDragIconNode.h"
#include "Other/dFormatBuffer.h"
#include "sead/seadFixedSafeString.h"

namespace {
// the prefix of the animations of the group
const char* const ICON_ANIM_PREFIX = "item_icon";
} // namespace

// 0x002CDFF4 (name is ours)
void ItemDragIconGroup::Setup(const SetupArg& arg)
{
    const DragIconGroup::SetupArg setupArg = {
        arg.markerResAcc,          arg.layout,
        arg.marker,                arg.markerGroup,
        arg.markerAnim,            arg.resAcc,
        "item_icon_touch.bclan",   "item_icon_select.bclan",
        "item_icon_touch_ok.bclan", "item_icon_select_ok.bclan",
        "item_icon_catch.bclan",
    };
    DragIconGroup::Setup(setupArg);
    g_FormatBuffer.format("%s_%s.bclan", ICON_ANIM_PREFIX, "ng");
    m_Extra.Initialize(g_FormatBuffer.getCString(), arg.resAcc);
    g_FormatBuffer.format("%s_%s.bclan", ICON_ANIM_PREFIX, "present");
    m_Anims[0].Initialize(g_FormatBuffer.getCString(), arg.resAcc);
    g_FormatBuffer.format("%s_%s.bclan", ICON_ANIM_PREFIX, "present_01");
    m_Anims[1].Initialize(g_FormatBuffer.getCString(), arg.resAcc);
    g_FormatBuffer.format("%s_%s.bclan", ICON_ANIM_PREFIX, "wrapping");
    m_Anims[2].Initialize(g_FormatBuffer.getCString(), arg.resAcc);
    g_FormatBuffer.format("%s_%s.bclan", ICON_ANIM_PREFIX, "out_icon");
    m_Anims[3].Initialize(g_FormatBuffer.getCString(), arg.resAcc);
}

// 0x002CE1C0 (name is ours)
void ItemDragIconGroup::AddNode(ItemDragIconNode* node, nw::lyt::Pane* pane)
{
    node->m_Touch.SetAnimTransform(m_Touch.GetAnimTransform());
    node->m_Select.SetAnimTransform(m_Select.GetAnimTransform());
    node->m_TouchOk.SetAnimTransform(m_TouchOk.GetAnimTransform());
    node->m_SelectOk.SetAnimTransform(m_SelectOk.GetAnimTransform());
    node->m_DragAnim.SetAnimTransform(m_Drag.GetAnimTransform());
    node->m_pIconGroup = this;
    node->m_pDisableAnim = &m_Extra;
    node->m_pChangeAnims[0] = &m_Anims[0];
    node->m_pChangeAnims[1] = &m_Anims[1];
    node->m_pChangeAnims[2] = &m_Anims[2];
    node->m_pMainAnim = &m_Anims[3];
    node->SetParentPane(pane);
    node->SetAttached(true);
    PushBack(node);
}

// 0x002CE27C (name after the RTTI)
ItemDragIconGroup::ItemDragIconGroup()
{
    // (only the members and the base are constructed)
}

// 0x002CE2CC
// 0x002CE2BC (deleting dtor)
// 0x007741CC (thunk)
// 0x007741B8 (deleting thunk)
ItemDragIconGroup::~ItemDragIconGroup()
{
    // (only the members are destroyed)
}

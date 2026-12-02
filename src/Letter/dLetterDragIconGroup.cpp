#include "Letter/dLetterDragIconGroup.h"

#include "Letter/dLetterDragIconNode.h"
#include "Other/dFormatBuffer.h"
#include "sead/seadFixedSafeString.h"

// 0x002F9828 (name is ours)
void LetterDragIconGroup::Setup(const SetupArg& arg)
{
    const DragIconGroup::SetupArg setupArg = {
        arg.markerResAcc,       arg.layout, arg.marker, arg.markerGroup, arg.markerAnim, arg.resAcc,
        "ltr_icon_touch.bclan", "ltr_icon_select.bclan", NULL, "ltr_icon_select_ok.bclan", "ltr_icon_catch.bclan",
    };
    DragIconGroup::Setup(setupArg);
    g_FormatBuffer.format("%s_%s.bclan", "ltr_icon", "ng");
    m_Extra.Initialize(g_FormatBuffer.getCString(), arg.resAcc);
}

// 0x002F9918 (name is ours)
void LetterDragIconGroup::AddNode(LetterDragIconNode* node, nw::lyt::Pane* pane)
{
    node->m_Touch.SetAnimTransform(m_Touch.GetAnimTransform());
    node->m_Select.SetAnimTransform(m_Select.GetAnimTransform());
    node->m_TouchOk.SetAnimTransform(m_TouchOk.GetAnimTransform());
    node->m_SelectOk.SetAnimTransform(m_SelectOk.GetAnimTransform());
    node->m_DragAnim.SetAnimTransform(m_Drag.GetAnimTransform());
    node->m_DisableAnim.SetAnimTransform(m_Extra.GetAnimTransform());
    node->m_pIconGroup = this;
    node->SetParentPane(pane);
    node->SetAttached(true);
    PushBack(node);
}

// 0x002F9AC0 (name after the RTTI)
LetterDragIconGroup::LetterDragIconGroup()
{
    // (only the base is constructed)
}

// 0x002F9B38
// 0x002F9AE0 (deleting dtor)
// 0x00774234 (thunk)
// 0x007741DC (deleting thunk)
LetterDragIconGroup::~LetterDragIconGroup()
{
    // (only the base is destroyed)
}

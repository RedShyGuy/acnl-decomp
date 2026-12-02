#include "Button/dButtonActionControlTouchOkAnmSwitch.h"

// 0x004DC044 (name is ours)
void ButtonActionControlTouchOkAnmSwitch::Initialize(const Description& desc)
{
    m_CursorTimer = desc.cursorTimer;
    m_pLayout = desc.layout;
    m_pCheckInput = desc.checkInput;
    m_pBounding = desc.bounding;
    m_Flags = FLAG_4 | DISABLED;
    if (desc.touch != NULL) {
        m_Touch.Initialize(desc.touch, desc.resAcc);
    }
    if (desc.select != NULL) {
        m_Select.Initialize(desc.select, desc.resAcc);
    }
    if (desc.touchOk != NULL) {
        m_TouchOk.Initialize(desc.touchOk, desc.resAcc);
    }
    if (desc.selectOk != NULL) {
        m_SelectOk.Initialize(desc.selectOk, desc.resAcc);
    }
    if (desc.touchOkAlt != NULL) {
        m_TouchOkAlt.Initialize(desc.touchOkAlt, desc.resAcc);
    }
    if (desc.selectOkAlt != NULL) {
        m_SelectOkAlt.Initialize(desc.selectOkAlt, desc.resAcc);
    }
}

// 0x004DC110 (name is ours)
void ButtonActionControlTouchOkAnmSwitch::AddNode(ButtonActionAllGroupBindNode* node, bool updateAnimations)
{
    if (updateAnimations) {
        node->SetAnimTransforms(m_Touch.GetAnimTransform(), m_Select.GetAnimTransform(), m_TouchOk.GetAnimTransform(),
                                m_SelectOk.GetAnimTransform(), m_pLayout);
        node->m_TouchOkAlt.SetAnimTransform(m_TouchOkAlt.GetAnimTransform());
        node->m_SelectOkAlt.SetAnimTransform(m_SelectOkAlt.GetAnimTransform());
        node->m_TouchOkAlt.SetFrame(0.0f);
        node->m_SelectOkAlt.SetFrame(0.0f);
    }
    PushBack(node);
}

// 0x004DC1D8 (name after the RTTI)
ButtonActionControlTouchOkAnmSwitch::ButtonActionControlTouchOkAnmSwitch()
{
    // (only the members are constructed)
}

// 0x004DC22C (name after the RTTI)
// 0x004DC200 (deleting dtor)
ButtonActionControlTouchOkAnmSwitch::~ButtonActionControlTouchOkAnmSwitch()
{
    // (only the members are destroyed)
}

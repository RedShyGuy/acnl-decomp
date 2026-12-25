#include "Other/dRollText.h"

#include "nw/lyt/lyt_Pane.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

// 0x0087AD14
const RollText::Info RollText::s_StateInfos[2] = {
    {"Idle", &RollText::Trans_Idle, &RollText::State_Idle},
    {"Move", &RollText::Trans_Move, &RollText::State_Move},
};

// 0x00954358
f32 RollText::s_Speed;
// 0x0095435C
f32 RollText::s_FadeOutY;

// 0x006B25CC (name after the RTTI)
// 0x006B2594 (deleting dtor)
RollText::~RollText()
{
    // (only the members are destroyed)
}

// 0x006B2210 (name is ours)
void RollText::StartStates()
{
    Start("RollText", s_StateInfos, 2);
}

// 0x006B229C (name is ours)
void RollText::SetTextBoxes(s32 index, nw::lyt::TextBox* textBox, nw::lyt::TextBox* textBox2)
{
    switch (index) {
    case 0:
        m_Text0.SetTextBoxes(textBox, textBox2);
        break;
    case 1:
        m_Text1.SetTextBoxes(textBox, textBox2);
        break;
    }
}

// 0x006B22D0 (name from the state table)
void RollText::State_Idle()
{
    // empty (in the original too)
}

// 0x006B22D4 (name from the state table)
void RollText::State_Move()
{
    nw::lyt::Pane* root = m_Layout.GetRootPane();
    const nn::math::VEC3 translate = root->m_Translate;
    if (translate.y > END_Y) {
        ChangeInline(&RollText::State_Idle);
        return;
    }
    if (s_FadeOutY < translate.y) {
        m_FadeOutAnim.IncreaseFrame();
    }
    root->SetTranslate(nn::math::VEC3(translate.x, translate.y + s_Speed, translate.z));
    m_Layout.Animate();
}

// 0x006B2470 (name from the state table)
void RollText::Trans_Idle()
{
    // empty (in the original too)
}

// 0x006B2474 (name from the state table)
void RollText::Trans_Move()
{
    m_FadeOutAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x006B2498 (name is ours)
void RollText::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, false);
}

// 0x006B24B4 (name is ours)
void RollText::Calc()
{
    Call();
}

// 0x006B253C (name is ours)
void RollText::SetText(const script::IWord* word)
{
    m_Text0.SetText(word);
    m_Text0.CommitText();
    m_Text1.SetText(word);
    m_Text1.CommitText();
}

// 0x006B2570 (name is ours)
void RollText::Finalize()
{
    m_Layout.UnbindAllAnimation();
}

// 0x006B2578 (name is ours)
void RollText::SetY(f32 y)
{
    nw::lyt::Pane* root = m_Layout.GetRootPane();
    root->m_Translate.y = y;
    nw::ut::ClearBits(&root->m_Flag, nw::lyt::Pane::FLAG_MTX_CONDITION_MASK);
    m_Layout.Animate();
}

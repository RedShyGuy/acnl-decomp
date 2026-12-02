#include "Other/dRollTextLicence.h"

#include "script/dSys2DUiLabel.h"
#include "script/dUiMgr.h"
#include "script/dWordFix.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "ssys/ma/lyt/dLayoutMgr.h"

namespace {
// the group of all animations
const char* const LICENCE_GROUP = "G_licence_00";
} // namespace

// 0x0087AD3C
const RollTextLicence::Info RollTextLicence::s_StateInfos[5] = {
    {"Idle", &RollTextLicence::Trans_Idle, &RollTextLicence::State_Idle},
    {"In", &RollTextLicence::Trans_In, &RollTextLicence::State_In},
    {"FadeOut", &RollTextLicence::Trans_FadeOut, &RollTextLicence::State_FadeOut},
    {"FadeIn", &RollTextLicence::Trans_FadeIn, &RollTextLicence::State_FadeIn},
    {"Out", &RollTextLicence::Trans_Out, &RollTextLicence::State_Out},
};

// 0x002A30F4 (name after the RTTI)
// 0x002A30A4 (deleting dtor)
RollTextLicence::~RollTextLicence()
{
    // (only the members are destroyed)
}

inline void RollTextLicence::SetText(u32 label)
{
    script::WordFix<TEXT_LENGTH> text;
    script::UiMgr::s_pInstance->Begin(NULL);
    script::UiMgr::s_pInstance->ReadWord(&text, "SYS_2D_UI", label, 0);
    script::UiMgr::s_pInstance->End();
    m_Text0.SetText(&text);
    m_Text0.CommitText();
    m_Text1.SetText(&text);
    m_Text1.CommitText();
}

inline void RollTextLicence::StartAnimation(ssys::ma::lyt::Animation* anim)
{
    m_Layout.BindAnimation(anim, m_Layout.FindGroup(LICENCE_GROUP), false);
    anim->SetFrame(0.0f);
    m_Layout.Animate();
}

inline bool RollTextLicence::UpdateAnimation(ssys::ma::lyt::Animation* anim)
{
    if (anim->IsDone()) {
        m_Layout.UnbindAnimation(anim, m_Layout.FindGroup(LICENCE_GROUP), false);
        return true;
    }
    anim->IncreaseFrame();
    m_Layout.Animate();
    return false;
}

// 0x002A289C (name from the state table)
void RollTextLicence::State_In()
{
    if (UpdateAnimation(&m_InAnim)) {
        Change(&RollTextLicence::State_FadeOut);
    }
}

// 0x002A2914 (name from the state table)
void RollTextLicence::Trans_In()
{
    SetText(SYS_2D_UI_COPYRIGHT_NOTICE);
    StartAnimation(&m_InAnim);
}

// 0x002A2A6C (name from the state table)
void RollTextLicence::State_Out()
{
    if (m_Timer != 0) {
        m_Timer--;
        return;
    }
    if (UpdateAnimation(&m_OutAnim)) {
        Change(&RollTextLicence::State_Idle);
    }
}

// 0x002A2AF8 (name from the state table)
void RollTextLicence::Trans_Out()
{
    StartAnimation(&m_OutAnim);
    m_Timer = SHOW_FRAMES;
}

// 0x002A2B58 (name from the state table)
void RollTextLicence::State_Idle()
{
    // empty (in the original too)
}

// 0x002A2B5C (name from the state table)
void RollTextLicence::Trans_Idle()
{
    // empty (in the original too)
}

// 0x002A2B60 (name from the state table)
void RollTextLicence::State_FadeIn()
{
    if (UpdateAnimation(&m_FadeInAnim)) {
        Change(&RollTextLicence::State_Out);
    }
}

// 0x002A2BD8 (name from the state table)
void RollTextLicence::Trans_FadeIn()
{
    SetText(SYS_2D_UI_COPYRIGHT);
    StartAnimation(&m_FadeInAnim);
}

// 0x002A2D30 (name from the state table)
void RollTextLicence::State_FadeOut()
{
    if (m_Timer != 0) {
        m_Timer--;
        return;
    }
    if (UpdateAnimation(&m_FadeOutAnim)) {
        Change(&RollTextLicence::State_FadeIn);
    }
}

// 0x002A2DBC (name from the state table)
void RollTextLicence::Trans_FadeOut()
{
    StartAnimation(&m_FadeOutAnim);
    m_Timer = SHOW_FRAMES;
}

// 0x002A2E1C (name is ours)
void RollTextLicence::Draw()
{
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, false);
}

// 0x002A2E38 (name is ours)
void RollTextLicence::Initialize(ssys::ma::lyt::ArcResAccReader* reader)
{
    m_Layout.SetArcResAccReader(reader);
    m_Layout.Build("crdt_licence.bclyt", NULL, 0x8000);
    m_Layout.SetLayer(130);
    m_InAnim.Initialize("crdt_licence_in.bclan", reader);
    m_FadeOutAnim.Initialize("crdt_licence_fade_out.bclan", reader);
    m_FadeInAnim.Initialize("crdt_licence_fade_in.bclan", reader);
    m_OutAnim.Initialize("crdt_licence_out.bclan", reader);
    const char* const names[] = {"T_licence_00", "T_licence_01"};
    for (s32 i = 0; i < 2; i++) {
        nw::lyt::TextBox* textBox = m_Layout.FindTextBox(names[i]);
        switch (i) {
        case 0:
            m_Text0.SetTextBoxes(textBox, NULL);
            break;
        case 1:
            m_Text1.SetTextBoxes(textBox, NULL);
            break;
        }
    }
    Start("RollTextLicence", s_StateInfos, 5);
}

// 0x002A3014 (name is ours)
void RollTextLicence::Calc()
{
    Call();
}

// 0x002A309C (name is ours)
void RollTextLicence::Finalize()
{
    m_Layout.UnbindAllAnimation();
}

#include "Other/dSetDateTimeBg.h"

#include "ssys/ma/lyt/dArcResAccReader.h"

namespace {
// the group of the in and out animations
const char* const INOUT_GROUP = "G_inout_00";
} // namespace

// 0x008542C0
const SetDateTimeBg::Info SetDateTimeBg::s_StateInfos[4] = {
    {"Idle", &SetDateTimeBg::Trans_Idle, &SetDateTimeBg::State_Idle},
    {"In", &SetDateTimeBg::Trans_In, &SetDateTimeBg::State_In},
    {"Neutral", &SetDateTimeBg::Trans_Neutral, &SetDateTimeBg::State_Neutral},
    {"Out", &SetDateTimeBg::Trans_Out, &SetDateTimeBg::State_Out},
};

// 0x00244C6C (name from the state table)
void SetDateTimeBg::State_Idle()
{
    // empty (in the original too)
}

// 0x00244C70 (name from the state table)
void SetDateTimeBg::Trans_Idle()
{
    // empty (in the original too)
}

// 0x00244C74 (name from the state table)
void SetDateTimeBg::State_Neutral()
{
    m_LoopAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x00244C90 (name from the state table)
void SetDateTimeBg::Trans_Neutral()
{
    // empty (in the original too)
}

// 0x00244C94 (name from the state table)
void SetDateTimeBg::State_In()
{
    if (m_InAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_InAnim, m_Layout.FindGroup(INOUT_GROUP), false);
        Change(&SetDateTimeBg::State_Neutral);
        return;
    }
    m_InAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x00244D08 (name from the state table)
void SetDateTimeBg::Trans_In()
{
    m_Layout.BindAnimation(&m_InAnim, m_Layout.FindGroup(INOUT_GROUP), false);
    m_InAnim.SetFrame(0.0f);
    m_LoopAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x00244D74 (name from the state table)
void SetDateTimeBg::State_Out()
{
    if (m_OutAnim.IsDone()) {
        m_Layout.UnbindAnimation(&m_OutAnim, m_Layout.FindGroup(INOUT_GROUP), false);
        // (back to Neutral, in the original too)
        Change(&SetDateTimeBg::State_Neutral);
        return;
    }
    m_OutAnim.IncreaseFrame();
    m_Layout.Animate();
}

// 0x00244DE8 (name from the state table)
void SetDateTimeBg::Trans_Out()
{
    m_Layout.BindAnimation(&m_OutAnim, m_Layout.FindGroup(INOUT_GROUP), false);
    m_OutAnim.SetFrame(0.0f);
    m_Layout.Animate();
}

// 0x00244E3C (name is ours)
void SetDateTimeBg::Initialize(ssys::ma::lyt::ArcResAccReader* reader)
{
    m_Layout.SetArcResAccReader(reader);
    m_Layout.Build("clk_BG.bclyt", NULL, 0x1000);
    m_InAnim.Initialize("clk_BG_in.bclan", reader);
    m_OutAnim.Initialize("clk_BG_out.bclan", reader);
    m_LoopAnim.Initialize("clk_BG_loop.bclan", reader);
    m_Layout.BindAnimation(&m_LoopAnim, m_Layout.FindGroup("G_loop_00"), false);
    m_LoopAnim.SetFrame(0.0f);
    Start("SetDateTimeBg", s_StateInfos, 4);
}

// 0x00244F88 (name after the RTTI)
// 0x00244F50 (deleting dtor)
SetDateTimeBg::~SetDateTimeBg()
{
    // (only the members are destroyed)
}

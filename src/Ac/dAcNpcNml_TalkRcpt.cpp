#include "Npc/dNpcTalkRecept.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"

// ctor candidate(s) 0x0064CD50 (unverified)
AcNpcNml::TalkRcpt::TalkRcpt()
{
}

// 0x0064CE00 slot 0x00 | slot vf_0x00 of script::ITalkRecept
AcNpcNml::TalkRcpt::~TalkRcpt()
{
}

// 0x00634F08 slot 0x08
void AcNpcNml::TalkRcpt::GetNumber(script::WordNumDigit*, s32, u32)
{
}

// 0x0063A3C4 slot 0x24
void AcNpcNml::TalkRcpt::GetTag5_2(script::IWord*)
{
}

// 0x0063A2F8 slot 0x28
void AcNpcNml::TalkRcpt::GetTag5_3(script::IWord*)
{
}

// 0x0063E7E0 slot 0x2C
void AcNpcNml::TalkRcpt::GetWord228(script::WordKey<9, int>*, u32)
{
}

// 0x00635400 slot 0x30
void AcNpcNml::TalkRcpt::GetTag5_7(script::IWord*)
{
}

// 0x00637738 slot 0x34
void AcNpcNml::TalkRcpt::GetWord238(script::IWord*)
{
}

// 0x00643C60 slot 0x38
void AcNpcNml::TalkRcpt::GetTag5_12(script::IWord*)
{
}

// 0x0063567C slot 0x3C
void AcNpcNml::TalkRcpt::GetTag5_31(script::IWord*, u32)
{
}

// 0x0063A0DC slot 0x40
void AcNpcNml::TalkRcpt::GetWord298(script::WordKey<9, int>*, u32)
{
}

// 0x006413BC slot 0x44
void AcNpcNml::TalkRcpt::GetTag5_35(script::IWord*, u32)
{
}

// 0x00636C88 slot 0x48
void AcNpcNml::TalkRcpt::GetTag5_32(script::IWord*, u32)
{
}

// 0x0063570C slot 0x4C
void AcNpcNml::TalkRcpt::GetWord2AC(script::IWord*, u32, u32)
{
}

// 0x00639FE0 slot 0x88
s32 AcNpcNml::TalkRcpt::GetValue88(u8)
{
}

// 0x00636828 slot 0x9C
void AcNpcNml::TalkRcpt::OnMessageStart(script::TalkLabel*)
{
}

// 0x00634DB4 slot 0xA0
void AcNpcNml::TalkRcpt::OnBegin(u8)
{
}

// 0x00636518 slot 0xA4
void AcNpcNml::TalkRcpt::OnPageEnd(u8)
{
}

// 0x00639E28 slot 0xA8
void AcNpcNml::TalkRcpt::OnChoice(const script::ChoiceItem*, s32)
{
}

// 0x00639E9C slot 0xAC
void AcNpcNml::TalkRcpt::OnEnd()
{
}

// 0x0063D280 slot 0xB8
void AcNpcNml::TalkRcpt::GetWord198(script::IWord*)
{
}

// 0x00641180 slot 0xBC
void AcNpcNml::TalkRcpt::OnTag7(u32)
{
}

// 0x00642D60 slot 0xC0
void AcNpcNml::TalkRcpt::OnTag7_18(u8, u8, u16, u16)
{
}

// 0x0063E734 slot 0xC4
s32 AcNpcNml::TalkRcpt::GetBranch10_0()
{
}

// 0x00634EA4 slot 0xC8
s32 AcNpcNml::TalkRcpt::GetBranch10_11()
{
}

// 0x0063D424 slot 0xCC
s32 AcNpcNml::TalkRcpt::GetBranch10_23()
{
}

// 0x0063A070 slot 0xD4
s32 AcNpcNml::TalkRcpt::GetBranch10_30()
{
}

// 0x0064CC98 slot 0xD8
void AcNpcNml::TalkRcpt::OnTag11(const script::Tag*)
{
}

// 0x006412E0 slot 0xE8
bool AcNpcNml::TalkRcpt::ProcessTag13_3(const script::Tag*)
{
}

// 0x00761668 slot 0xF4
s32 AcNpcNml::TalkRcpt::GetMood()
{
}

// 0x00636584 slot 0x100 | virtual slot, introduced by NpcTalkRecept
void AcNpcNml::TalkRcpt::vf_0x100()
{
}

// 0x00635930 slot 0x104 | virtual slot, introduced by NpcTalkRecept
void AcNpcNml::TalkRcpt::vf_0x104()
{
}

// 0x006407A4 slot 0x108 | virtual slot, introduced by NpcTalkRecept
void AcNpcNml::TalkRcpt::vf_0x108(const Event*)
{
}

// 0x0063CE9C slot 0x10C | virtual slot, introduced by NpcTalkRecept
void AcNpcNml::TalkRcpt::vf_0x10C(const Event*)
{
}

// 0x00762BE8 slot 0x118 | virtual slot, introduced by NpcTalkRecept
u8 AcNpcNml::TalkRcpt::GetVoice()
{
}

// 0x006335F8 slot 0x11C | virtual slot, introduced by NpcTalkRecept
s32 AcNpcNml::TalkRcpt::OnEvent(libms::Flow*, const libms::FlowNodeEvent&)
{
}

// 0x00633C90 slot 0x120 | virtual slot, introduced by NpcTalkRecept
s32 AcNpcNml::TalkRcpt::OnBranch(u32*, const libms::FlowNodeBranch&)
{
}

// 0x0064A600 slot 0x128 | virtual slot, introduced by NpcTalkRecept
void AcNpcNml::TalkRcpt::vf_0x128(bool)
{
}

// 0x00633BC4 slot 0x12C | virtual slot, introduced by NpcTalkRecept
void AcNpcNml::TalkRcpt::OnFlowEnd()
{
}

// 0x00230A50 slot 0x130 | virtual slot, introduced by NpcTalkRecept
void AcNpcNml::TalkRcpt::vf_0x130()
{
}

// 0x0076184C slot 0x138 | virtual slot, introduced by NpcTalkRecept
bool AcNpcNml::TalkRcpt::GetName(script::WordFix<9>*, u8*)
{
}

// 0x00762090 slot 0x140 | virtual slot, introduced by AcNpcNml::TalkRcpt
void AcNpcNml::TalkRcpt::vf_0x140()
{
}

// 0x00761F68 slot 0x144 | virtual slot, introduced by AcNpcNml::TalkRcpt
void AcNpcNml::TalkRcpt::vf_0x144()
{
}

// 0x007628F0 slot 0x148 | virtual slot, introduced by AcNpcNml::TalkRcpt
void AcNpcNml::TalkRcpt::vf_0x148()
{
}

// 0x00761FE8 slot 0x14C | virtual slot, introduced by AcNpcNml::TalkRcpt
void AcNpcNml::TalkRcpt::vf_0x14C()
{
}

// 0x00644878 slot 0x150 | virtual slot, introduced by AcNpcNml::TalkRcpt
void AcNpcNml::TalkRcpt::vf_0x150()
{
}


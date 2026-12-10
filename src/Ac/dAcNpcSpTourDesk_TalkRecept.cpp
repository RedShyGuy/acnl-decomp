#include "Npc/dNpcSpTalkRecept.h"
#include "Ac/dAcNpcSpTourDesk_TalkRecept.h"

// ctor address unknown
AcNpcSpTourDesk::TalkRecept::TalkRecept()
{
}

// 0x00282F18 slot 0x00 | slot vf_0x00 of script::ITalkRecept
AcNpcSpTourDesk::TalkRecept::~TalkRecept()
{
}

// 0x00282ECC slot 0x98
void AcNpcSpTourDesk::TalkRecept::OnMessage(script::TalkLabel*)
{
}

// 0x00282E9C slot 0x104 | virtual slot, introduced by NpcTalkRecept
void AcNpcSpTourDesk::TalkRecept::vf_0x104()
{
}

// 0x002825EC slot 0x11C | virtual slot, introduced by NpcTalkRecept
s32 AcNpcSpTourDesk::TalkRecept::OnEvent(libms::Flow*, const libms::FlowNodeEvent&)
{
}

// 0x00282BB8 slot 0x120 | virtual slot, introduced by NpcTalkRecept
s32 AcNpcSpTourDesk::TalkRecept::OnBranch(u32*, const libms::FlowNodeBranch&)
{
}

// 0x00282E58 slot 0x134 | virtual slot, introduced by NpcTalkRecept
void AcNpcSpTourDesk::TalkRecept::vf_0x134()
{
}


#include "Utl/dUtlBase.h"
#include "Other/dDemoActor.h"
#include "Ac/dAcNpc.h"

// ctor address unknown
AcNpc::AcNpc()
{
}

// 0x0057C3E0 slot 0x00 | slot vf_0x00 of oml::framework::Process
AcNpc::~AcNpc()
{
}

// 0x0010C669 slot 0x10 | slot vf_0x10 of oml::framework::Process
void AcNpc::HandleInitializationResult(oml::framework::Result)
{
}

// 0x0057AF5C slot 0x24 | slot vf_0x24 of oml::framework::Process
oml::framework::Result AcNpc::Calc()
{
}

// 0x0057ADCC slot 0x30 | slot vf_0x30 of oml::framework::Process
oml::framework::Result AcNpc::Draw()
{
}

// 0x007536AC slot 0x48 | virtual slot, introduced by DemoActor
bool AcNpc::vf_0x48(DemoActor*)
{
}

// 0x0057BBBC slot 0x50 | virtual slot, introduced by DemoActor
void AcNpc::vf_0x50(u8, netgame::PlayerNo)
{
}

// 0x00752DB8 slot 0x58 | virtual slot, introduced by DemoActor
void AcNpc::vf_0x58()
{
}

// 0x00752DAC slot 0x5C | virtual slot, introduced by DemoActor
void AcNpc::vf_0x5C()
{
}

// 0x00753238 slot 0x60 | virtual slot, introduced by DemoActor
void AcNpc::vf_0x60()
{
}

// 0x00578A78 slot 0x68 | virtual slot, introduced by DemoActor
bool AcNpc::vf_0x68(u32)
{
}

// 0x00578C24 slot 0x6C | virtual slot, introduced by DemoActor
void AcNpc::vf_0x6C()
{
}

// 0x00752DD8 slot 0x70 | virtual slot, introduced by DemoActor
bool AcNpc::vf_0x70(DemoActor*)
{
}

// 0x00306990 slot 0x78
bool AcNpc::StartInitialize()
{
}

// 0x00304175 slot 0x7C
oml::framework::Result AcNpc::UpdateInitialize()
{
}

// 0x003064C4 slot 0x80
bool AcNpc::EndInitialize()
{
}

// 0x0010C6E1 slot 0x84
bool AcNpc::StartFinalize()
{
}

// 0x003041A9 slot 0x88
oml::framework::Result AcNpc::UpdateFinalize()
{
}

// 0x0010C6AD slot 0x8C
bool AcNpc::EndFinalize()
{
}

// 0x00578480 slot 0x90 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x90()
{
}

// 0x00578A1C slot 0x94 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x94()
{
}

// 0x0075327C slot 0x98 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x98()
{
}

// 0x00579B54 slot 0x9C | virtual slot, introduced by AcNpc
u32 AcNpc::vf_0x9C()
{
}

// 0x0057A514 slot 0xA0 | virtual slot, introduced by AcNpc
void AcNpc::vf_0xA0()
{
}

// 0x00579EB8 slot 0xA4 | virtual slot, introduced by AcNpc
void AcNpc::vf_0xA4()
{
}

// 0x00752F54 slot 0xA8 | virtual slot, introduced by AcNpc
void AcNpc::vf_0xA8()
{
}

// 0x007531EC slot 0xAC | virtual slot, introduced by AcNpc
bool AcNpc::GetHandOffset(nn::math::VEC3* out, bool isFish)
{
}

// 0x007536A4 slot 0xB0 | virtual slot, introduced by AcNpc
void AcNpc::vf_0xB0()
{
}

// 0x007531B8 slot 0xB4 | virtual slot, introduced by AcNpc
void AcNpc::vf_0xB4()
{
}

// 0x0057BA04 slot 0xB8 | virtual slot, introduced by AcNpc
void AcNpc::vf_0xB8()
{
}

// 0x00578534 slot 0xBC | virtual slot, introduced by AcNpc
void AcNpc::OnBuild(s32 /* x0 */, s32 /* z0 */, s32 /* x1 */, s32 /* z1 */, u8 /* flag */)
{
}

// 0x00578DAC slot 0xC0 | virtual slot, introduced by AcNpc
void AcNpc::OnPreview(s32 /* x0 */, s32 /* z0 */, s32 /* x1 */, s32 /* z1 */, u8 /* flag */)
{
}

// 0x005795EC slot 0xC4 | virtual slot, introduced by AcNpc
void AcNpc::OnPreviewEnd()
{
}

// 0x00579338 slot 0xC8 | virtual slot, introduced by AcNpc
s32 AcNpc::vf_0xC8(u32 /* a */, u32 /* b */)
{
}

// 0x00579D0C slot 0xCC | virtual slot, introduced by AcNpc
void AcNpc::OnFallToPitfall()
{
}

// 0x0057A03C slot 0xD0 | virtual slot, introduced by AcNpc
void AcNpc::OnStrugglePitfall()
{
}

// 0x00579EC8 slot 0xD4 | virtual slot, introduced by AcNpc
void AcNpc::OnMoveOutPitfall()
{
}

// 0x0057A680 slot 0xD8 | virtual slot, introduced by AcNpc
void AcNpc::OnPlayerStartEmoticon(u8 /* emoticon */)
{
}

// 0x0057A64C slot 0xDC | virtual slot, introduced by AcNpc
void AcNpc::OnPlayerEndEmoticon(u8 /* emoticon */)
{
}

// 0x00578B90 slot 0xE0 | virtual slot, introduced by AcNpc
void AcNpc::vf_0xE0()
{
}

// 0x00578DE0 slot 0xE4 | virtual slot, introduced by AcNpc
void AcNpc::vf_0xE4()
{
}

// 0x0057BF74 slot 0xE8 | virtual slot, introduced by AcNpc
s32 AcNpc::vf_0xE8(const void* /* arg */)
{
}

// 0x00578D40 slot 0xEC | virtual slot, introduced by AcNpc
bool AcNpc::vf_0xEC(const void* /* arg */)
{
}

// 0x0057A064 slot 0xF0 | virtual slot, introduced by AcNpc
s32 AcNpc::vf_0xF0()
{
}

// 0x00579EB0 slot 0xF4 | virtual slot, introduced by AcNpc
void AcNpc::vf_0xF4()
{
}

// 0x0075328C slot 0xF8 | virtual slot, introduced by AcNpc
void AcNpc::vf_0xF8()
{
}

// 0x00579C58 slot 0xFC | virtual slot, introduced by AcNpc
void AcNpc::vf_0xFC()
{
}

// 0x00753274 slot 0x100 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x100()
{
}

// 0x00579D04 slot 0x104 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x104()
{
}

// 0x00753284 slot 0x108 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x108()
{
}

// 0x0057A5F4 slot 0x10C | virtual slot, introduced by AcNpc
void AcNpc::vf_0x10C()
{
}

// 0x00753294 slot 0x110 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x110()
{
}

// 0x00579CA4 slot 0x114 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x114()
{
}

// 0x0057BF7C slot 0x118 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x118()
{
}

// 0x00578EDC slot 0x11C | virtual slot, introduced by AcNpc
void AcNpc::vf_0x11C()
{
}

// 0x0057848C slot 0x120 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x120()
{
}

// 0x00578C40 slot 0x124 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x124()
{
}

// 0x00579430 slot 0x128 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x128()
{
}

// 0x00579CA0 slot 0x12C | virtual slot, introduced by AcNpc
void AcNpc::vf_0x12C()
{
}

// 0x00579CA8 slot 0x130 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x130()
{
}

// 0x0057A4BC slot 0x134 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x134()
{
}

// 0x00579334 slot 0x138 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x138()
{
}

// 0x00578484 slot 0x13C | virtual slot, introduced by AcNpc
void AcNpc::vf_0x13C()
{
}

// 0x00578DA8 slot 0x140 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x140()
{
}

// 0x0057850C slot 0x144 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x144()
{
}

// 0x00579754 slot 0x148 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x148()
{
}

// 0x00579CE4 slot 0x14C | virtual slot, introduced by AcNpc
void AcNpc::vf_0x14C()
{
}

// 0x00579340 slot 0x150 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x150()
{
}

// 0x00579C28 slot 0x154 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x154()
{
}

// 0x0057A5FC slot 0x158 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x158()
{
}

// 0x00578C38 slot 0x15C | virtual slot, introduced by AcNpc
void AcNpc::vf_0x15C()
{
}

// 0x00578C3C slot 0x160 | virtual slot, introduced by AcNpc
void AcNpc::vf_0x160()
{
}


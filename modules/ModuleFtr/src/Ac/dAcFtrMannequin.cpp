#include "Ac/dAcFtr.h"
#include "Ac/dAcFtrMannequin.h"

// (the constructor is in the factory of the main program, Process::Create<AcFtrMannequin> 0x007EE310)

// ModuleFtr.cro +0x0117BC slot 0x00
// ModuleFtr.cro +0x00CE08 (deleting dtor)
// ModuleFtr.cro +0x01F634 (thunk 104)
// ModuleFtr.cro +0x01F5E4 (deleting thunk 104)
// ModuleFtr.cro +0x0204D4 (thunk 176)
// ModuleFtr.cro +0x020484 (deleting thunk 176)
// ModuleFtr.cro +0x021670 (thunk 300)
// ModuleFtr.cro +0x021620 (deleting thunk 300)
AcFtrMannequin::~AcFtrMannequin()
{
}

// ModuleFtr.cro +0x00CC20 slot 0x50
void AcFtrMannequin::vf_0x50(u8 message, netgame::PlayerNo player)
{
}

// ModuleFtr.cro +0x00C1B8 slot 0xB8
bool AcFtrMannequin::OnCalc()
{
}

// ModuleFtr.cro +0x00AB08 slot 0xCC
void AcFtrMannequin::AddToScene()
{
}

// ModuleFtr.cro +0x00AEA4 slot 0xD0
void AcFtrMannequin::UpdateModelMatrix()
{
}

// ModuleFtr.cro +0x00B2C0 slot 0xE8
bool AcFtrMannequin::LoadExtra(const SvFgName* item, sead::Heap* heap)
{
}

// ModuleFtr.cro +0x00C6D8 slot 0xEC
bool AcFtrMannequin::LoadExtraAsync(const SvFgName* item, sead::Heap* heap)
{
}

// ModuleFtr.cro +0x00B264 slot 0x10C
// ModuleFtr.cro +0x02041C (thunk 176, with a copy of the body)
void AcFtrMannequin::OnPageEnd(u8 value)
{
}

// ModuleFtr.cro +0x00B738 slot 0x110
// ModuleFtr.cro +0x00B730 (thunk 176)
void AcFtrMannequin::OnChoice(const script::ChoiceItem* item, s32 cursor)
{
}

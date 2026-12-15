#include "Ac/dAcObjectBase.h"
#include "Ac/dAcInsectCommon.h"
#include "Bs/dBsInsectFieldMgrExtern.h"

// ctor address unknown
AcInsectCommon::AcInsectCommon()
{
}

// 0x0024FA60 slot 0x00 | slot vf_0x00 of oml::framework::Process
AcInsectCommon::~AcInsectCommon()
{
}

// 0x0024F7F4 slot 0x20 | slot vf_0x20 of oml::framework::Process
bool AcInsectCommon::CanCalc() const
{
}

// 0x007191BC slot 0x44 (name is ours)
SvFgName AcInsectCommon::GetItem() const
{
    return MakeInsectItem(m_InsectId, m_ItemUnique);
}

// 0x002D5F2C slot 0x50 | virtual slot, introduced by AcObjectBase
void AcInsectCommon::vf_0x50()
{
}

// 0x0024F8CC slot 0x58 | virtual slot, introduced by AcObjectBase
void AcInsectCommon::vf_0x58()
{
}

// 0x0024F95C slot 0x5C | virtual slot, introduced by AcObjectBase
void AcInsectCommon::vf_0x5C()
{
}

// 0x007191D0 slot 0x84 | virtual slot, introduced by AcObjectBase
void AcInsectCommon::vf_0x84()
{
}

// 0x0011C12F slot 0x8C | slot vf_0x00 of ChangeRentalBase
u32 AcInsectCommon::vf_0x8C()
{
}

// 0x007191B4 slot 0x90 | virtual slot, introduced by AcInsectCommon
void AcInsectCommon::vf_0x90()
{
}

// 0x007191C8 slot 0x94 | virtual slot, introduced by AcInsectCommon
void AcInsectCommon::vf_0x94()
{
}

// 0x0011C12F slot 0x98 | slot vf_0x00 of ChangeRentalBase
void AcInsectCommon::vf_0x98()
{
}

// 0x0011C12F slot 0x9C | slot vf_0x00 of ChangeRentalBase
void AcInsectCommon::vf_0x9C()
{
}


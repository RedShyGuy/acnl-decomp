#include "Ac/dAcObjectBase.h"
#include "Ac/dAcFishCommon.h"
#include "Bs/dBsFishFieldMgrExtern.h"

// ctor address unknown
AcFishCommon::AcFishCommon()
{
}

// 0x0057C650 slot 0x00 | slot vf_0x00 of oml::framework::Process
AcFishCommon::~AcFishCommon()
{
}

// 0x00712548 slot 0x44 (name is ours)
SvFgName AcFishCommon::GetItem() const
{
    return Func616DB8(m_FishId, m_ItemUnique);
}

// 0x001E928C slot 0x58 | virtual slot, introduced by AcObjectBase
void AcFishCommon::vf_0x58()
{
}

// 0x001E92B0 slot 0x5C | virtual slot, introduced by AcObjectBase
void AcFishCommon::vf_0x5C()
{
}

// 0x00712554 slot 0x68 | virtual slot, introduced by AcObjectBase
void AcFishCommon::vf_0x68()
{
}

// 0x001E9340 slot 0x8C | virtual slot, introduced by AcFishCommon
void AcFishCommon::vf_0x8C()
{
}

// 0x001E95DC slot 0x90 | virtual slot, introduced by AcFishCommon
void AcFishCommon::vf_0x90()
{
}

// 0x0011C12F slot 0x94 | slot vf_0x00 of ChangeRentalBase
void AcFishCommon::vf_0x94()
{
}

// 0x0011C12F slot 0x98 | slot vf_0x00 of ChangeRentalBase
void AcFishCommon::vf_0x98()
{
}


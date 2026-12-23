#include "Resource/dResourceGetSklVis.h"
#include "Object/dObjectState.h"
#include "Ac/dAcInsectFieldRestless.h"
#include "Ac/dAcIsFdLeaf.h"
#include "Bs/dBsInsectFieldMgrExtern.h"

// ModuleOutdoor.cro +0x00426C
AcIsFdLeaf::AcIsFdLeaf()
    : AcInsectFieldRestless(&IsCrawlingInsectUnit), m_TurnStep(0), m_Unknown258(false), m_IsBlocked(false)
{
}

// ModuleOutdoor.cro +0x004334 slot 0x00
AcIsFdLeaf::~AcIsFdLeaf()
{
}

// ModuleOutdoor.cro +0x07D21C slot 0x8C
u32 AcIsFdLeaf::vf_0x8C()
{
}

// ModuleOutdoor.cro +0x07D1F8 slot 0x48
const char* AcIsFdLeaf::vf_0x48()
{
}

// ModuleOutdoor.cro +0x003F38 slot 0x70
void AcIsFdLeaf::SetupModel()
{
}

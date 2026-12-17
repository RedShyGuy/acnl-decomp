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


#include "Resource/dResourceGetSklVis.h"
#include "Object/dObjectState.h"
#include "Ac/dAcInsectFieldRestless.h"
#include "Ac/dAcIsFdSeaSlater.h"

// ModuleOutdoor.cro +0x02FB54
AcIsFdSeaSlater::AcIsFdSeaSlater()
    : AcInsectFieldRestless(&TestUnit), m_FadeRatio(1.0f), m_IsBlocked(false)
{
}

// ModuleOutdoor.cro +0x02FC0C slot 0x00
AcIsFdSeaSlater::~AcIsFdSeaSlater()
{
}

// ModuleOutdoor.cro +0x02F0B4
bool AcIsFdSeaSlater::TestUnit(s32, s32, f32)
{
    // (module code: not decompiled yet; see the header)
    return false;
}

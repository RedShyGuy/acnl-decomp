#include "Resource/dResourceGetSklVis.h"
#include "Object/dObjectState.h"
#include "Ac/dAcInsectFieldRestless.h"
#include "Ac/dAcIsFdHermitCrab.h"

// ModuleOutdoor.cro +0x03605C
AcIsFdHermitCrab::AcIsFdHermitCrab()
    : AcInsectFieldRestless(&TestUnit), m_TurnStep(0), m_Unknown258(false), m_IsBlocked(false)
{
}

// ModuleOutdoor.cro +0x036124 slot 0x00
AcIsFdHermitCrab::~AcIsFdHermitCrab()
{
}

// ModuleOutdoor.cro +0x035564
bool AcIsFdHermitCrab::TestUnit(s32, s32, f32)
{
    // (module code: not decompiled yet; see the header)
    return false;
}

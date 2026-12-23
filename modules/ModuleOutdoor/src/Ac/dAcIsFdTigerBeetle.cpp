#include "Resource/dResourceGetSklVis.h"
#include "Object/dObjectState.h"
#include "Ac/dAcInsectFieldRestless.h"
#include "Ac/dAcIsFdTigerBeetle.h"

// ModuleOutdoor.cro +0x051D00
AcIsFdTigerBeetle::AcIsFdTigerBeetle()
    : AcInsectFieldRestless(&AcIsFdTigerBeetle::TestUnit), m_Unknown234(), m_Unknown23C(), m_Unknown244(),
      m_Unknown258(1.0f), m_Unknown25C(0), m_Unknown25D(1)
{
}

// ModuleOutdoor.cro +0x050C5C
bool AcIsFdTigerBeetle::TestUnit(s32 x, s32 z, f32 height)
{
    return false;
}

// ModuleOutdoor.cro +0x051DC8 slot 0x00
AcIsFdTigerBeetle::~AcIsFdTigerBeetle()
{
}

// ModuleOutdoor.cro +0x07E2A8 slot 0x8C
u32 AcIsFdTigerBeetle::vf_0x8C()
{
}

// ModuleOutdoor.cro +0x07E284 slot 0x48
const char* AcIsFdTigerBeetle::vf_0x48()
{
}

// ModuleOutdoor.cro +0x05184C slot 0x70
void AcIsFdTigerBeetle::SetupModel()
{
}

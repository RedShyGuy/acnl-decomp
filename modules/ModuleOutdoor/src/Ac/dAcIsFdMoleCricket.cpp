#include "Resource/dResourceGetSklVis.h"
#include "Object/dObjectState.h"
#include "Ac/dAcInsectFieldRestless.h"
#include "Ac/dAcIsFdMoleCricket.h"

// ModuleOutdoor.cro +0x04FD10
AcIsFdMoleCricket::AcIsFdMoleCricket()
    : AcInsectFieldRestless(&AcIsFdMoleCricket::TestUnit), m_Unknown234(), m_Unknown23C(), m_Unknown244(),
      m_Unknown24C(), m_Unknown254(1.0f), m_Unknown258(0), m_Unknown25A(1), m_Unknown25B(0)
{
}

// ModuleOutdoor.cro +0x04ED0C
bool AcIsFdMoleCricket::TestUnit(s32 x, s32 z, f32 height)
{
    return false;
}

// ModuleOutdoor.cro +0x04FDF0 slot 0x00
AcIsFdMoleCricket::~AcIsFdMoleCricket()
{
}

// ModuleOutdoor.cro +0x04FB80 slot 0x30
oml::framework::Result AcIsFdMoleCricket::Draw()
{
}

// ModuleOutdoor.cro +0x07E23C slot 0x8C
u32 AcIsFdMoleCricket::vf_0x8C()
{
}

// ModuleOutdoor.cro +0x07E218 slot 0x48
const char* AcIsFdMoleCricket::vf_0x48()
{
}

// ModuleOutdoor.cro +0x04F690 slot 0x70
void AcIsFdMoleCricket::SetupModel()
{
}

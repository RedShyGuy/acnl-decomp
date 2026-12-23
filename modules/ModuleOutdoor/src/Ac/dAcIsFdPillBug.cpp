#include "Resource/dResourceGetSklVis.h"
#include "Object/dObjectState.h"
#include "Ac/dAcInsectFieldRestless.h"
#include "Ac/dAcIsFdPillBug.h"

// ModuleOutdoor.cro +0x01B400
AcIsFdPillBug::AcIsFdPillBug()
    : AcInsectFieldRestless(&AcIsFdPillBug::TestUnit), m_Unknown234(), m_Unknown23C(), m_Unknown244(), m_Unknown24C(),
      m_Unknown254(1.0f), m_Unknown258(0), m_Unknown25A(1), m_Unknown25B(0), m_Unknown25C(0)
{
}

// ModuleOutdoor.cro +0x01A1F0
bool AcIsFdPillBug::TestUnit(s32 x, s32 z, f32 height)
{
    return false;
}

// ModuleOutdoor.cro +0x01B4E4 slot 0x00
AcIsFdPillBug::~AcIsFdPillBug()
{
}

// ModuleOutdoor.cro +0x01B24C slot 0x30
oml::framework::Result AcIsFdPillBug::Draw()
{
}

// ModuleOutdoor.cro +0x07D9A4 slot 0x8C
u32 AcIsFdPillBug::vf_0x8C()
{
}

// ModuleOutdoor.cro +0x07D980 slot 0x48
const char* AcIsFdPillBug::vf_0x48()
{
}

// ModuleOutdoor.cro +0x01AB7C slot 0x70
void AcIsFdPillBug::SetupModel()
{
}

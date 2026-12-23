#include "Resource/dResourceGetSklVis.h"
#include "Object/dObjectState.h"
#include "Ac/dAcInsectFieldStraight.h"
#include "Ac/dAcIsFdLocust.h"
#include "Bs/dBsInsectFieldMgrExtern.h"

// ModuleOutdoor.cro +0x01150C
AcIsFdLocust::AcIsFdLocust()
    : AcInsectFieldStraight(&IsLocustUnit, &IsScaredLocustUnit), m_Frames248(0), m_FrameLimit24C(0), m_Frames250(0),
      m_FrameLimit254(0), m_Frames258(0), m_FrameLimit25C(0), m_Unknown264(0.0f), m_Unknown268(0.0f),
      m_Unknown26C(1.0f), m_Unknown270(1)
{
}

// ModuleOutdoor.cro +0x0115E8 slot 0x00
AcIsFdLocust::~AcIsFdLocust()
{
}

// ModuleOutdoor.cro +0x07D780 slot 0x8C
u32 AcIsFdLocust::vf_0x8C()
{
}

// ModuleOutdoor.cro +0x07D75C slot 0x48
const char* AcIsFdLocust::vf_0x48()
{
}

// ModuleOutdoor.cro +0x011228 slot 0x70
void AcIsFdLocust::SetupModel()
{
}

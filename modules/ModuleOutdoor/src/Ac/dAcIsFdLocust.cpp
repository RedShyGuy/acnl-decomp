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

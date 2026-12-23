#include "Resource/dResourceGetSklVis.h"
#include "Object/dObjectState.h"
#include "Ac/dAcInsectFieldRestless.h"
#include "Ac/dAcIsFdScorpion.h"
#include "Bs/dBsInsectFieldMgrExtern.h"

// ModuleOutdoor.cro +0x0220FC
AcIsFdScorpion::AcIsFdScorpion()
    : AcInsectFieldRestless(&IsCrawlingInsectUnit), m_Frames234(0), m_FrameLimit238(0), m_Frames23C(0), m_FrameLimit240(0),
      m_Frames244(0), m_FrameLimit248(0), m_Frames24C(0), m_FrameLimit250(0), m_Unknown25A(), m_Unknown25C(0),
      m_Unknown260(0), m_Unknown261(0), m_Unknown262(0)
{
}

// ModuleOutdoor.cro +0x0221D8 slot 0x00
AcIsFdScorpion::~AcIsFdScorpion()
{
}

// ModuleOutdoor.cro +0x07DAA4 slot 0x8C
u32 AcIsFdScorpion::vf_0x8C()
{
}

// ModuleOutdoor.cro +0x07DA80 slot 0x48
const char* AcIsFdScorpion::vf_0x48()
{
}

// ModuleOutdoor.cro +0x021910 slot 0x70
void AcIsFdScorpion::SetupModel()
{
}

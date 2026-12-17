#include "Resource/dResourceGetSklVis.h"
#include "Object/dObjectState.h"
#include "Ac/dAcInsectFieldStraight.h"
#include "Ac/dAcIsFdDragonfly.h"
#include "Bs/dBsInsectFieldMgrExtern.h"

// ModuleOutdoor.cro +0x02EEA0
AcIsFdDragonfly::AcIsFdDragonfly()
    : AcInsectFieldStraight(&IsInsectFlyUnit, &IsInsectFlyUnit), m_Frames248(0), m_FrameLimit24C(0), m_Frames250(0),
      m_FrameLimit254(static_cast<s32>(GetSharedParam()->unk14 * 30.0f)), m_Frames258(0),
      m_FrameLimit25C(static_cast<s32>(GetSharedParam()->unk18 * 30.0f)), m_Frames260(0), m_FrameLimit264(0),
      m_SinePhase(0), m_Unknown26C(0.0f), m_Unknown270(0), m_Unknown27C(0.0f), m_PrevUnitX(-1), m_PrevUnitZ(-1)
{
}

// ModuleOutdoor.cro +0x02EFB8 slot 0x00
AcIsFdDragonfly::~AcIsFdDragonfly()
{
}

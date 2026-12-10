#include "Road/dRoadSearchCandCore.h"

// 0x002E6098 slot 0x04
bool RoadSearchCandCore::IsCandidateXZ(s32 x, s32 z)
{
    if (m_pFilter == NULL) {
        return false;
    }
    return m_pFilter(x, z, m_pUserData);
}

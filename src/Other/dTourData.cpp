#include "Other/dTourData.h"

// (name is ours)
// 0x0095D6F0
TourData* TourData::s_pInstance;

// 0x006C5CD0 (name is ours)
TourData::Params::Params()
    : m_Seed(0), m_TourItem(SvFgName::s_Empty), m_TreasurePairNum(0), m_Tour(-1), m_Unknown1D(0), m_Unknown1E(0), m_Unknown1F(0)
{
    m_Unknown20[0] = 1;
    m_Unknown20[1] = 2;
    m_Unknown20[2] = 3;
}

// 0x006C5D20 (name is ours)
TourData::Params::~Params()
{
    // (only the members are destroyed)
}

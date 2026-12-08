#include "Other/dClockHands.h"

// 0x0058E73C (name is ours)
ClockHands::ClockHands() : m_HourJoint(-1), m_MinuteJoint(-1), m_pModel(NULL), m_IsSaved(false)
{
}

// 0x0058E758 (name is ours)
ClockHands::~ClockHands()
{
    m_pModel = NULL;
}

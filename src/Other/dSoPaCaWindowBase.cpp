#include "Other/dSoPaCaWindowBase.h"

// 0x002BCF14 slot 0x00
// 0x002BCF10 (deleting dtor)
SoPaCaWindowBase::~SoPaCaWindowBase()
{
    // empty (in the original too)
}

// 0x002BCEF4
SoPaCaWindowBase::SoPaCaWindowBase() : m_IsLocked(false), m_IsDecided(false)
{
}

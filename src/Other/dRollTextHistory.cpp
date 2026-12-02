#include "Other/dRollTextHistory.h"

// 0x002A27BC (name after the RTTI)
RollTextHistory::RollTextHistory() : RollText(TEXT_LENGTH)
{
}

// 0x002A2868 (name after the RTTI)
// 0x002A2830 (deleting dtor)
RollTextHistory::~RollTextHistory()
{
    // (only the members are destroyed)
}

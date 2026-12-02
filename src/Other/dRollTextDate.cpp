#include "Other/dRollTextDate.h"

// 0x0020726C (name after the RTTI)
RollTextDate::RollTextDate() : RollText(TEXT_LENGTH)
{
}

// 0x00207318 (name after the RTTI)
// 0x002072E0 (deleting dtor)
RollTextDate::~RollTextDate()
{
    // (only the members are destroyed)
}

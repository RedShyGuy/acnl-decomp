#include "field/dStrcMap.h"

#include <string.h>

// The maps of the units of the structures (the functions lie in another file 0x002E6018..0x002E6098, the two getters in
// the shared area; names are ours).

// 0x002E6018 (name is ours)
void StrcUnitMap::Set(s32 x, s32 z, u8 index)
{
    m_Units[z][x] = index;
}

// 0x002E6034 (name is ours)
void StrcUnitMap::Clear()
{
    for (s32 z = 0; z < HEIGHT; z++) {
        for (s32 x = 0; x < WIDTH; x++) {
            m_Units[z][x] = NONE;
        }
    }
}

// 0x002E6080 (name is ours)
StrcUnitMap::StrcUnitMap()
{
    memset(this, 0, sizeof(*this));
}

// 0x00721370 (name is ours)
bool StrcUnitMap::Has(s32 x, s32 z) const
{
    return m_Units[z][x] != NONE;
}

// 0x00721398 (name is ours)
s32 StrcUnitMap::Get(s32 x, s32 z) const
{
    if (m_Units[z][x] >= NONE) {
        return -1;
    }
    return m_Units[z][x];
}

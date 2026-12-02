#include "Other/dCabinet.h"

// 0x0060CD10 slot 0x00
// 0x0060CCC0 (deleting dtor)
// 0x0077634C (thunk)
// 0x007762FC (deleting thunk)
Cabinet::~Cabinet()
{
    // (only the members are destroyed)
}

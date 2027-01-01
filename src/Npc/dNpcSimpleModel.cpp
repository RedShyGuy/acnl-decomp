#include "Npc/dNpcSimpleModel.h"

// 0x00270B0C
// 0x00270AFC (deleting dtor)
__declspec(noinline) NpcSimpleModel::~NpcSimpleModel()
{
    // (only the bases are destroyed)
}

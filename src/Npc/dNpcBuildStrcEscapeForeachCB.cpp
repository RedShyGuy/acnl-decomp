#include "Npc/dNpcBuildStrcEscapeForeachCB.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "field/dFdInfo.h"

// 0x00343114 slot 0x00
void NpcBuildStrcEscapeForeachCB::Call(RoadSearchNode* node)
{
    const u8 x = node->pos.x;
    const u8 z = node->pos.z;
    if (!Func51D0FC(x, z) || !FdInfo::IsFlat(x, z, FIELD_NAME_CURRENT)) {
        m_pSearch->Block(x, z);
    }
}

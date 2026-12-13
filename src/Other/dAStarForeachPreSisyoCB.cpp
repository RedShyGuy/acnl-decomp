#include "Other/dAStarForeachPreSisyoCB.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "field/dFdInfo.h"

// 0x0032D524
void AStarForeachPreSisyoCB::Call(RoadSearchNode* node)
{
    const u8 x = node->pos.x;
    const u8 z = node->pos.z;
    const f32 height = FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT);
    const f32 limit = Func6FA0C4() + FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
    if (Func51D0FC(x, z) && !FdInfo::HasPartIn89166C(x, z, FIELD_NAME_CURRENT) &&
        (FdInfo::HasPartIn891697(x, z, FIELD_NAME_CURRENT) || FdInfo::IsFlat(x, z, FIELD_NAME_CURRENT)) &&
        height <= limit) {
        return;
    }
    m_pSearch->Block(x, z);
}

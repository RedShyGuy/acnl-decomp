#include "Road/dRoadSearchForeachNodeCB.h"
#include "Other/dHalloweenWalk_AStarForeachCB.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "field/dFdInfo.h"

// ctor address unknown
HalloweenWalk::AStarForeachCB::AStarForeachCB()
{
}

// 0x0022D204 slot 0x00 | virtual slot, introduced by HalloweenWalk::AStarForeachCB
void HalloweenWalk::AStarForeachCB::Call(RoadSearchNode* node)
{
    const u8 x = node->pos.x;
    const u8 z = node->pos.z;
    if (!Func51D0FC(x, z) ||
        !(FdInfo::HasPartIn891697(x, z, FIELD_NAME_CURRENT) || FdInfo::IsFlat(x, z, FIELD_NAME_CURRENT))) {
        m_pSearch->Block(x, z);
        return;
    }
    const f32 height = FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT);
    const f32 limit = Func6FA0C4() - FdInfo::UNIT_WORLD_SIZE_ZF;
    if (height < limit) {
        m_pSearch->Block(x, z);
    }
}

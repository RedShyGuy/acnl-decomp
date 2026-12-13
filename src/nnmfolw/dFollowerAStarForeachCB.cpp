#include "Road/dRoadSearchForeachNodeCB.h"
#include "nnmfolw/dFollowerAStarForeachCB.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "field/dFdInfo.h"

namespace nnmfolw {
// 0x0062D414 slot 0x00
void nnmfolw::FollowerAStarForeachCB::Call(RoadSearchNode* node)
{
    const u8 x = node->pos.x;
    const u8 z = node->pos.z;
    const f32 limit = Func6FA0C4() - FdInfo::UNIT_WORLD_SIZE_ZF;
    if (Func51D0FC(x, z) && !(limit > FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT))) {
        return;
    }
    if (m_Start.x == x && m_Start.z == z) {
        return;
    }
    m_pSearch->Block(x, z);
}

} // namespace nnmfolw

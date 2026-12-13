#include "Road/dRoadSearchForeachNodeCB.h"
#include "shopfollower/dShopFollowerAStarForeachCB.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "Sv/dSvFgName.h"

namespace shopfollower {
// 0x0020E77C slot 0x00
void shopfollower::ShopFollowerAStarForeachCB::Call(RoadSearchNode* node)
{
    const u8 x = node->pos.x;
    const u8 z = node->pos.z;
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return;
    }
    if (Func51FDB8(x, z, true, true) && FdInfo::GetUnitHeight(x, z, FIELD_NAME_CURRENT) < 1.0f) {
        const SvFgName* fg = field->GetFg(x, z, 0);
        if (fg != NULL && fg->IsEmpty()) {
            return;
        }
    }
    m_pSearch->Block(x, z);
}

} // namespace shopfollower

#include "Road/dRoadSearchForeachNodeCB.h"
#include "Other/dPlHouseGhostSetForeachCB.h"
#include "field/dFieldAttribute.h"
#include "field/dFieldTypes.h"
#include "ftr/dFtrApi.h"

// 0x0010BAF5 slot 0x00 (Thumb)
#pragma thumb
void PlHouseGhostSetForeachCB::Call(RoadSearchNode* node)
{
    const s32 x = node->pos.x;
    const s32 z = node->pos.z;
    // the units with the attribute and without furniture stay free
    if (HasAttributeFlag02At(x, z, FIELD_NAME_CURRENT) && !ftr::IsUnitBlocked(x, z, true)) {
        return;
    }
    // (the two units where the player enters stay free too)
    if (z == 13 && (x == 7 || x == 8)) {
        return;
    }
    static_cast<RoadSearch<IRootLocateZero>*>(m_pSearch)->Block(x, z);
}

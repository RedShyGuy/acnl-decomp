#include "fgobj/fgobj_Api.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsNpcMgr.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/dFieldAttribute.h"
#include "netgame/netgame_Api.h"
#include "Player/dPlayerApi.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvFgName.h"

namespace fgobj {
// 0x00165460 (name is ours)
bool IsPlaceableUnit(s32 x, s32 z, stage::Name stage, FindUnitForPlayerCheck check, bool avoidPlayers)
{
    if (stage == stage::NAME_CURRENT) {
        stage = stage::GetCurrent();
    }
    Field* field;
    if (stage == stage::NAME_CURRENT) {
        field = FdInfo::GetCurrentField();
    } else {
        field = stage::GetField(GetFieldName(stage));
    }
    const SvFgName* fg = field->GetFg(x, z, 0);
    if (fg == NULL) {
        return false;
    }
    const FieldName fieldName = GetFieldName(stage);
    if (FdInfo::IsAttribute02_03_04_A2_A5_F8(x, z, fieldName)) {
        return false;
    }
    if (GetUnitLockHandle(x, z, stage) != -1) {
        return false;
    }
    if (!fg->IsEmpty()) {
        return false;
    }
    if (avoidPlayers) {
        const netgame::PlayerNo myPlayer = netgame::GetMyPlayerNo();
        if (netgame::IsMultiplePlayer()) {
            ssys::ma::Vec3 center;
            FdInfo::ToCenterWorld(&center, x, z);
            const f32 radiusSq = FdInfo::UNIT_WORLD_SIZE_HALF_XF * FdInfo::UNIT_WORLD_SIZE_HALF_XF;
            for (u32 player = 0; player < netgame::PLAYER_NO_MAX; player++) {
                if (player == myPlayer) {
                    continue;
                }
                const ssys::ma::Vec3* position = PlayerGetActorPosition(player, false);
                if (position == NULL) {
                    continue;
                }
                const f32 dx = center.x - position->x;
                const f32 dz = center.z - position->z;
                if (radiusSq > dx * dx + dz * dz) {
                    return false;
                }
            }
        }
    }
    if (BsNpcMgr::s_pInstance != NULL && BsNpcMgr::s_pInstance->IsActorUnit(x, z)) {
        return false;
    }
    switch (check) {
    case FIND_UNIT_FOR_PLAYER_CHECK_PUT:
        return HasAttributeFlag02At(x, z, fieldName);
    case FIND_UNIT_FOR_PLAYER_CHECK_PLANT:
        return GetAttribute95EA3DAt(x, z, fieldName) != 0;
    case FIND_UNIT_FOR_PLAYER_CHECK_DISPLAY:
        return HasAttributeFlag04At(x, z, fieldName);
    default:
        return false;
    }
}
} // namespace fgobj

#include "Other/dModuleHelpers27F8C0.h"
#include "ssys/ma/dVec3.h"
#include "Player/dPlayerWork.h"
#include "Bs/dBsSvMgr.h"
#include "Other/dOrderList.h"
#include "Player/player_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvPlayer.h"
#include "script/dScriptExtern.h"
#include "ssys/ma/ma_Math.h"

namespace {

// the parameter value of Func769264 that excludes an item (meaning unknown)
const u8 ITEM_PARAM_EXCLUDED = 61;
const f32 DISTANCE_FACTOR = 0.3f;

// the item passes the tests of Func27F978 (ARMCC inlines this test at every use)
inline bool IsAllowedItem(const SvFgName* item)
{
    return !item->IsEmpty() && Func769264(item) != ITEM_PARAM_EXCLUDED && !item->Func3107F4() && !Func76A650(item) &&
           !Func76BBF0(item);
}

// the seven Halloween costume pieces
inline bool IsHalloweenCostume(const SvFgName* item)
{
    return item->IsName(SvFgName::NAME_GHOST_MASK) || item->IsName(SvFgName::NAME_MONSTER_MASK) ||
           item->IsName(SvFgName::NAME_BUG_MASK) || item->IsName(SvFgName::NAME_WEREWOLF_HOOD) ||
           item->IsName(SvFgName::NAME_MUMMY_MASK) || item->IsName(SvFgName::NAME_SKELETON_HOOD) ||
           item->IsName(SvFgName::NAME_PUMPKIN_HEAD);
}

} // namespace

// 0x0027F8C0 (name is ours)
void Func27F8C0(ssys::ma::Vec3* out, const ssys::ma::Vec3* target, const ssys::ma::Vec3* base)
{
    ssys::ma::Vec3 dir(target->x - base->x, target->y - base->y, target->z - base->z);
    if (!ssys::ma::Normalize(&dir)) {
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
    }
    const f32 scale = g_ModuleWinterUnk12060 * DISTANCE_FACTOR;
    dir.x *= scale;
    dir.y *= scale;
    dir.z *= scale;
    out->x = base->x + dir.x;
    out->y = base->y + dir.y;
    out->z = base->z + dir.z;
}

// 0x0027F978 (name is ours)
s32 Func27F978(s32* slot)
{
    *slot = -1;
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return 8;
    }
    const SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;

    const SvFgName* hat = outfit->GetHat();
    if (hat->IsEmpty()) {
        return 0;
    }
    if (IsAllowedItem(hat) && !IsHalloweenCostume(hat)) {
        return 1;
    }

    const SvFgName* tops = outfit->GetTopWear();
    const item::Kind kind = tops->GetKind();
    if (kind != item::KIND_TOPS_WET_SUIT) {
        if (kind == item::KIND_ONE_PIECE_OUTFIT) {
            if (IsAllowedItem(tops)) {
                return 3;
            }
        } else {
            if (IsAllowedItem(tops)) {
                return 2;
            }
            if (IsAllowedItem(outfit->GetShownBottomWear())) {
                return 4;
            }
        }
    }
    if (IsAllowedItem(outfit->GetShoes())) {
        return 5;
    }

    if (player->inventory.FindEmptySlot() >= 0) {
        return 7;
    }
    const s32 found = Func27FCC4();
    if (found != -1) {
        *slot = found;
        return 6;
    }
    return 8;
}

// 0x0027FCC4 (name is ours)
s32 Func27FCC4()
{
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL) {
        return -1;
    }
    const SvPlayerInventory* inventory = &player->inventory;
    BitSet32 slots;
    slots.Init(SvPlayerInventory::SIZE, false);
    for (u32 i = 0; i < SvPlayerInventory::SIZE; i++) {
        const SvFgName* item = inventory->GetItem(i, NULL);
        if (item->IsUsual() && !item->IsName(SvFgName::NAME_JACK_IN_THE_BOX) && !item->Func3107F4() &&
            !Func76A650(item) && !item->Func30BB68() && !IsHalloweenCostume(item)) {
            slots.Add(i);
        }
    }
    if (slots.count > 0) {
        return slots.PickRandom();
    }
    return -1;
}

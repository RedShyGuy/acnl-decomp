// The requests of this console for changes of the field objects at a unit (by the action of the player: picking up,
// throwing, planting, burying, displaying a pattern, shaking, cutting, digging), changes that are made directly, the
// locks of the units and the actions that run at them (the name of the file and all names but GetShake are ours).
#include "Ac/dAcPlayer.h"
#include "Audio/dAudioObj1.h"
#include "Audio/dAudioObjPlayer.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsSvMgr.h"
#include "Bs/dBsTourMgr.h"
#include "demo/demo_Api.h"
#include "fgobj/dObjectBury.h"
#include "fgobj/dObjectSwing.h"
#include "fgobj/dPacket.h"
#include "fgobj/dPlace.h"
#include "fgobj/dProc.h"
#include "fgobj/fgobj_Api.h"
#include "fgobj/fgobj_Exe.h"
#include "fgobj/fgobj_Extern.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "ftr/dFtrApi.h"
#include "Item/item_Api.h"
#include "netgame/netgame_Api.h"
#include "Npc/dNpcNetShareInfo.h"
#include "Other/dActor.h"
#include "Other/dSeadParticle.h"
#include "Other/dTourData.h"
#include "Other/dTourResult.h"
#include "Particle/dParticleId.h"
#include "Player/dPlayerApi.h"
#include "Player/dPlayerWork.h"
#include "script/dScriptExtern.h"
#include "ssys/ma/dFileData.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"

namespace fgobj {
namespace {
// the action at the unit x, z of the current stage ends at once and the objects of the unit are made new
inline void FinishPlaceActionAt(s32 x, s32 z)
{
    s32 index = FindPlaceAction(x, z, stage::GetCurrent());
    if (index != -1) {
        PlaceAction& action = s_PlaceActions[index];
        action.PlaceResult();
        action.SendUnlockRequest();
        action.placeType = PLACE_TYPE_NONE;
        action.state = PlaceAction::STATE_NONE;
    }
    RefreshUnit(x, z, true);
}

// the field of stage (NAME_CURRENT: the current field)
inline Field* GetFieldOfStage(stage::Name stage)
{
    if (stage == stage::NAME_CURRENT) {
        return FdInfo::GetCurrentField();
    }
    return stage::GetField(GetFieldName(stage));
}

// whether a shaken bee tree lets the bees out (only for the player alone, after the first day, while the bees are not out
// and without the flag 0x00951155; meaning of it unknown)
inline bool CanReleaseBees()
{
    if (netgame::IsMultiPlayer()) {
        return false;
    }
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL || !player->playerFlags.finishedFirstDay) {
        return false;
    }
    if (BsInsectFieldMgr::s_pInstance == NULL ||
        BsInsectFieldMgr::s_pInstance->GetPermanentEntry(item::INSECT_ID_BEE)->actor != NULL) {
        return false;
    }
    return BsNpcMgr::s_Unknown951155 == 0;
}

// the shake types of GetShake
inline TreeShakeType GetBeesShake()
{
    return CanReleaseBees() ? TREE_SHAKE_TYPE_BEES : TREE_SHAKE_TYPE_NONE;
}

// the angle within which the player looks in one of the eight directions
const s16 DIRECTION_TOLERANCE = 0x105B;
// the type of the request for a rock that is hit with a tool: the coin stone of this player, a rock that breaks into an
// ore or a stone egg (after: the item), else a hit
inline PlaceType GetRockPlaceType(const SvFgName* fg, SvFgName* after)
{
    if (!netgame::IsMultiplePlayer() && fg->GetCoinStonePlayer() == SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO)) {
        return PLACE_TYPE_HIT_COIN_STONE;
    }
    if (fg->IsOreRock()) {
        u32 index = fg->GetOreIndex();
        *after = SvFgName(static_cast<SvFgName::ID>(s_OreRockItems[index < 6 ? index : 0]));
        if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
            SvGetCurrentPlayer()->AddInitiativeProgress(SvInitiative::RockOn, 1);
        }
        return PLACE_TYPE_BREAK_ROCK;
    }
    if (!fg->IsEggRock()) {
        return PLACE_TYPE_HIT_ITEM;
    }
    *after = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_STONE_EGG));
    return PLACE_TYPE_BREAK_ROCK;
}

// a pick-up with full pockets waits for a confirmation (not for a pattern)
inline PlaceType GetPickUpType(const SvFgName& item, PlaceType type)
{
    if (!item.IsPattern() && PlayerGetOwnSvPlayer()->inventory.FindEmptySlot() < 0) {
        if (type == PLACE_TYPE_PICK_UP) {
            return PLACE_TYPE_PICK_UP_FULL;
        }
        if (type == PLACE_TYPE_PICK_UP_SPECIAL) {
            return PLACE_TYPE_PICK_UP_SPECIAL_FULL;
        }
        if (type == PLACE_TYPE_DIG_ITEM) {
            return PLACE_TYPE_UNKNOWN_15;
        }
    }
    return type;
}

// the chance (in percent) for a special stump (always with the silver axe)
const s32 SPECIAL_STUMP_CHANCE = 5;
} // namespace

// (name is ours)
// 0x009536B4
s32 s_LastCutUnitX;
// (name is ours)
// 0x009536B8
s32 s_LastCutUnitZ;

// (name is ours)
// 0x009536C0
CoinStone s_CoinStone;

// (name is ours)
// 0x009B517C
PlaceRequest s_PlaceRequests[PLACE_REQUEST_NUM];
// 0x009B51C4
UnitLock s_UnitLocks[UNIT_LOCK_NUM];
// (name after libgarden)
// 0x009B5264
PlaceAction s_PlaceActions[PLACE_ACTION_NUM];
// (name is ours)
// 0x009B5524
u32 s_TreeCutCounters[320];

// 0x005990AC | libgarden [tier A]
bool FindPlaceableUnitAroundPlayer(s32& x, s32& z, u8& layer, FindUnitForPlayerCheck check, bool placeInFront)
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return false;
    }
    long playerX;
    long playerZ;
    if (!PlayerGetPosition(playerX, playerZ, netgame::PLAYER_NO_MY_NO, true)) {
        return false;
    }
    Actor* actor = static_cast<Actor*>(player);
    // the direction of the player (within 23 degrees of one of the eight)
    u8 direction = 0;
    for (s32 i = 0; i < 8; i++) {
        s16 difference = actor->m_Rotation.y.value - s_PlayerDirectionAngles[i];
        if (difference < 0) {
            difference = -difference;
        }
        if (difference < DIRECTION_TOLERANCE) {
            direction = i;
            break;
        }
    }
    const s32* order = s_PlaceUnitOrders[direction];
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        // indoors first on something in front of the player
        s32 unitX = s_PlaceUnitOffsets[0][order[1]] + playerX;
        s32 unitZ = s_PlaceUnitOffsets[1][order[1]] + playerZ;
        if (ftr::CanPutOnFtrAt(unitX, unitZ)) {
            x = unitX;
            z = unitZ;
            layer = 1;
            return true;
        }
    }
    for (s32 i = 0; i < static_cast<s32>(PLACE_UNIT_NUM); i++) {
        s32 index = i;
        if (placeInFront) {
            index = (i + 1) % static_cast<s32>(PLACE_UNIT_NUM);
        }
        s32 unitX = s_PlaceUnitOffsets[0][order[index]] + playerX;
        s32 unitZ = s_PlaceUnitOffsets[1][order[index]] + playerZ;
        if (IsPlaceableUnit(unitX, unitZ, stage::NAME_CURRENT, check, true)) {
            if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) ||
                Func614B90(unitX, unitZ, static_cast<const ssys::ma::Vec3*>(&actor->m_Position))) {
                x = unitX;
                z = unitZ;
                layer = 0;
                return true;
            }
        }
        if (!stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
            continue;
        }
        if (ftr::CanPutOnFtrAt(unitX, unitZ)) {
            x = unitX;
            z = unitZ;
            layer = 1;
            return true;
        }
        if (i == 3) {
            // the unit two steps in front of the player in the four main directions
            s32 frontX = s_PlaceUnitOffsets[0][order[1]] + playerX;
            s32 frontZ = s_PlaceUnitOffsets[1][order[1]] + playerZ;
            if (direction == 0) {
                frontZ++;
            } else if (direction == 2) {
                frontX++;
            } else if (direction == 4) {
                frontZ--;
            } else if (direction == 6) {
                frontX--;
            } else {
                continue;
            }
            if (!ftr::CanPutOnFtrAt(frontX, frontZ)) {
                continue;
            }
            x = frontX;
            z = frontZ;
            layer = 1;
            return true;
        }
    }
    return false;
}

// 0x005993A8 (name is ours)
s32 RequestCut(const SvFgName* fg, s32 x, s32 z)
{
    SvFgName after(*fg);
    if (fg->IsFg()) {
        const item::ParamFgEntry* param = item::GetParamFgEntry(*fg);
        if (fg->IsGrownTree() && param->size >= 1) {
            s32 size = param->size;
            PlaceType type = PLACE_TYPE_CUT_TREE;
            u8 shake = GetShake(after, *fg);
            if (shake == TREE_SHAKE_TYPE_BEES) {
                type = PLACE_TYPE_CUT_TREE_BEES;
            }
            const u32 counter = GetTreeCutCounter(x, z);
            if (size >= 4) {
                size--;
            }
            // the tree falls with the last cut
            bool isFelled = false;
            if (size <= static_cast<s32>(counter + 1)) {
                isFelled = true;
                GetStumpOfTree(&after);
                // (the shake type is compared with a place type here, so this never happens)
                if (shake == PLACE_TYPE_CUT_TREE_BEES) {
                    shake = TREE_SHAKE_TYPE_NONE;
                    type = PLACE_TYPE_CUT_TREE;
                }
            }
            AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
            bool fallDirection = player == NULL ? false : static_cast<s16>(static_cast<Actor*>(player)->m_Rotation.y.value) > 0;
            s32 handle = RequestPlace(type, *fg, after, SvFgName::s_Empty, x, z, 0, fallDirection, shake, isFelled, counter);
            if (isFelled) {
                GetCensus()->AddTreesCutDown(1);
            }
            return handle;
        }
    }
    if (fg->GetFgKind() != SvFgName::FG_KIND_ROCK) {
        return -1;
    }
    PlaceType type = GetRockPlaceType(fg, &after);
    return RequestPlace(type, *fg, after, SvFgName::s_Empty, x, z, 0, 0, TREE_SHAKE_TYPE_NONE, false, 0);
}

// 0x0059990C (name is ours)
s32 RequestDig(const SvFgName* fg, s32 x, s32 z)
{
    SvFgName after(*fg);
    PlaceType type;
    if (fg->IsEmpty()) {
        // an empty unit: a hole in the ground, nothing on the stone ground
        switch (GetGroundKind(x, z, FIELD_NAME_CURRENT)) {
        case GROUND_KIND_SOIL:
        case GROUND_KIND_SAND:
            type = PLACE_TYPE_DIG_HOLE;
            after = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_HOLE));
            break;
        case GROUND_KIND_UNKNOWN_2:
            type = PLACE_TYPE_NONE;
            break;
        default:
            return -1;
        }
    } else if (fg->IsBuried()) {
        type = fg->GetKind() == item::KIND_TIME_CAPSULE ? PLACE_TYPE_UNKNOWN_16 : PLACE_TYPE_DIG_ITEM;
        after = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_HOLE));
    } else if (fg->IsName(SvFgName::NAME_HOLE)) {
        after = SvFgName::s_Empty;
        type = PLACE_TYPE_FILL;
    } else if (fg->GetFgKind() == SvFgName::FG_KIND_ROCK) {
        type = GetRockPlaceType(fg, &after);
    } else {
        const u8 fgKind = fg->GetFgKind();
        if (SvFgName::IsFlowerFgKind(fgKind) || fg->IsName(SvFgName::NAME_LUCKY_CLOVERS_00C9) || fgKind == SvFgName::FG_KIND_WEED ||
            fgKind == SvFgName::FG_KIND_WILTED_FLOWER || fg->IsName(SvFgName::NAME_CLOVERS_WEED)) {
            type = PLACE_TYPE_DIG_HOLE;
            after = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_HOLE));
        } else {
            const u8 kind = fg->GetFgKind();
            if (kind == SvFgName::FG_KIND_STUMP_OR_CUT_TREE || SvFgName::IsSaplingFgKind(kind) || kind == SvFgName::FG_KIND_BUSH ||
                kind == SvFgName::FG_KIND_WILTED_PLANT) {
                type = PLACE_TYPE_DIG_STUMP;
                after = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_HOLE));
            } else {
                type = PLACE_TYPE_NONE;
            }
        }
    }
    SvPlayer* player = PlayerGetOwnSvPlayer();
    switch (type) {
    case PLACE_TYPE_NONE:
        type = PLACE_TYPE_HIT_ITEM;
        break;
    case PLACE_TYPE_DIG_ITEM: {
        // the item goes into the pockets: with full pockets the request waits for a confirmation
        if (!fg->IsPattern() && player->inventory.FindEmptySlot() < 0) {
            type = PLACE_TYPE_UNKNOWN_15;
            break;
        }
        SvFgName item(*fg);
        if (player != NULL && player->inventory.Func72503C(item)) {
            type = PLACE_TYPE_UNKNOWN_19;
        }
        break;
    }
    case PLACE_TYPE_DIG_HOLE: {
        SvFgName item(*fg);
        if (player != NULL && player->inventory.Func72503C(item)) {
            type = PLACE_TYPE_UNKNOWN_1A;
        }
        break;
    }
    case PLACE_TYPE_UNKNOWN_16:
        if (!PlayerIsOwnSaveValid()) {
            type = PLACE_TYPE_UNKNOWN_18;
        } else if (Func71E954(player->letters) < 0) {
            type = PLACE_TYPE_UNKNOWN_17;
        }
        break;
    default:
        break;
    }
    return RequestPlace(type, *fg, after, SvFgName::s_Empty, x, z, 0, 0, TREE_SHAKE_TYPE_NONE, false, 0);
}

// 0x00599DE4 (name is ours)
void SwayFgAt(s32 x, s32 z)
{
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return;
    }
    const SvFgName* fg = FdInfo::GetCurrentField()->GetFg(x, z, 0);
    if (fg == NULL || fg->GetFgKind() == SvFgName::FG_KIND_INVALID) {
        return;
    }
    SwayFieldObject(x, z);
}

// 0x00599E44 (name is ours)
s32 RequestPickUpIndoor(s32 x, s32 z)
{
    SvFgName item;
    PlaceType type = PLACE_TYPE_NONE;
    u32 layer;
    // the item on the floor first, then the one on something
    for (layer = 0; layer < 2; layer++) {
        const SvFgName* fg = FdInfo::GetCurrentField()->GetFg(x, z, layer);
        if (fg == NULL || fg->IsEmpty()) {
            continue;
        }
        type = PLACE_TYPE_NONE;
        if (fg->IsUsual() && !fg->Func30B658()) {
            type = PLACE_TYPE_PICK_UP;
        }
        if (fg->Func769190()) {
            type = PLACE_TYPE_PICK_UP;
        }
        if (type == PLACE_TYPE_NONE) {
            continue;
        }
        item = *fg;
        break;
    }
    if (type == PLACE_TYPE_NONE) {
        return -1;
    }
    type = GetPickUpType(item, type);
    return RequestPlace(type, item, SvFgName::s_Empty, SvFgName::s_Empty, x, z, layer, 0, TREE_SHAKE_TYPE_NONE, false, 0);
}

// 0x0059A02C (name is ours)
void SwayFgAtPosition(const ssys::ma::Vec3* position)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    SwayFieldObject(x, z);
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return;
    }
    const SvFgName* fg = field->GetFg(x, z, 0);
    if (fg == NULL) {
        return;
    }
    const u8 fgKind = fg->GetFgKind();
    if (fgKind != SvFgName::FG_KIND_WILTED_FLOWER && !SvFgName::IsFlowerFgKind(fgKind)) {
        return;
    }
    PlayFlowerStepEffect(fg, x, z, false);
}

// 0x0059A09C (name is ours)
s32 RequestPickUpOutdoor(s32 x, s32 z)
{
    const SvFgName* fg = FdInfo::GetCurrentField()->GetFg(x, z, 0);
    if (fg == NULL || fg->IsEmpty()) {
        return -1;
    }
    fg->GetFgKind();
    PlaceType type;
    if (fg->IsName(SvFgName::NAME_LUCKY_CLOVERS_00C9) || fg->GetKind() == item::KIND_MUSH_FTR) {
        type = PLACE_TYPE_PICK_UP_SPECIAL;
    } else if (fg->GetKind() == item::KIND_LOST_QUEST) {
        type = PlayerIsOwnSaveValid() ? PLACE_TYPE_PICK_UP_SPECIAL : PLACE_TYPE_PICK_UP_SPECIAL_RELEASE;
    } else {
        const u8 fgKind = fg->GetFgKind();
        if (fgKind == SvFgName::FG_KIND_WEED || fgKind == SvFgName::FG_KIND_WILTED_FLOWER || fg->IsName(SvFgName::NAME_CLOVERS_WEED)) {
            type = PLACE_TYPE_PULL;
        } else if ((fg->IsUsual() && !fg->IsBuried()) || (fg->Func769190() && !fg->IsBuried()) || fg->IsFlower()) {
            type = PLACE_TYPE_PICK_UP;
        } else {
            return -1;
        }
    }
    type = GetPickUpType(*fg, type);
    return RequestPlace(type, *fg, SvFgName::s_Empty, SvFgName::s_Empty, x, z, 0, 0, TREE_SHAKE_TYPE_NONE, false, 0);
}

// 0x0059A26C (name is ours)
void ResetPlaceRequests()
{
    for (s32 i = 0; i < static_cast<s32>(PLACE_REQUEST_NUM); i++) {
        PlaceRequest& request = s_PlaceRequests[i];
        request.type = PLACE_TYPE_NONE;
        request.state = PlaceRequest::STATE_NONE;
        request.index = i;
    }
    s_CoinStone.isStarted = false;
    s_CoinStone.timer = -1;
}

namespace {
// the height above the falling position up to which a unit can take the item
const f32 DROP_HEIGHT_LIMIT = 8.0f;
} // namespace

// 0x0059A2B4 (name is ours)
bool DropItem(const ssys::ma::Vec3* position, const SvFgName* item)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, *position);
    if (FdInfo::IsPart95E93ENonZero(*position, FIELD_NAME_CURRENT)) {
        PlacePresent(*item, x, z, position, 4);
        return false;
    }
    const stage::Name stage = stage::GetCurrent();
    const f32 limit = FdInfo::GetHeight(*position, FIELD_NAME_CURRENT) + DROP_HEIGHT_LIMIT;
    for (u32 i = 0; i < PLACE_UNIT_NUM; i++) {
        const s32 unitX = s_DropUnitOffsets[0][i] + x;
        const s32 unitZ = s_DropUnitOffsets[1][i] + z;
        if (!IsPlaceableUnit(unitX, unitZ, stage, FIND_UNIT_FOR_PLAYER_CHECK_PUT, false) || GetUnitLockHandle(unitX, unitZ, stage) != -1) {
            continue;
        }
        if (i != 0 && FdInfo::GetUnitHeight(unitX, unitZ, FIELD_NAME_CURRENT) > limit) {
            continue;
        }
        LockUnit(PLACE_TYPE_FALL_ITEM, unitX, unitZ, stage::GetCurrent(), true);
        Packet packet;
        packet.SetFallItem(item, unitX, unitZ, stage::GetCurrent());
        packet.Place();
        PlacePresent(*item, unitX, unitZ, position, 0);
        return true;
    }
    PlacePresent(*item, x, z, position, 2);
    return false;
}

// 0x0059A4A0 (name is ours)
s32 RequestThrowSwap(const SvFgName* item)
{
    FindPendingRequest();
    s32 x;
    s32 z;
    u8 layer;
    if (!FindPlaceableUnitAroundPlayer(x, z, layer, FIND_UNIT_FOR_PLAYER_CHECK_PUT, false)) {
        return -1;
    }
    SvFgName placed(*item);
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) && item->IsName(SvFgName::NAME_FOUNTAIN_FIREWORK)) {
        placed = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_USED_FIREWORK));
    }
    return RequestPlace(PLACE_TYPE_THROW_SWAP_AFTER_PICK_UP, SvFgName::s_Empty, placed, *item, x, z, layer, 0, TREE_SHAKE_TYPE_NONE,
                        false, 0);
}

// 0x0059A58C (name is ours)
bool FindHoleAroundPlayer(s32* x, s32* z)
{
    if (PlayerGetOwnSvPlayer()->playerAppearance.playerOutfit.GetHeldItem()->GetKind() != item::KIND_SHOVEL) {
        return false;
    }
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return false;
    }
    long playerX;
    long playerZ;
    if (!PlayerGetPosition(playerX, playerZ, netgame::PLAYER_NO_MY_NO, true)) {
        return false;
    }
    Actor* actor = static_cast<Actor*>(player);
    u8 direction = 0;
    for (s32 i = 0; i < 8; i++) {
        s16 difference = actor->m_Rotation.y.value - s_PlayerDirectionAngles[i];
        if (difference < 0) {
            difference = -difference;
        }
        if (difference < DIRECTION_TOLERANCE) {
            direction = i;
            break;
        }
    }
    const s32* order = s_PlaceUnitOrders[direction];
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return false;
    }
    // the unit in front and the two next to it
    for (s32 i = 1; i < 4; i++) {
        const s32 unitX = s_PlaceUnitOffsets[0][order[i]] + playerX;
        const s32 unitZ = s_PlaceUnitOffsets[1][order[i]] + playerZ;
        const SvFgName* fg = field->GetFg(unitX, unitZ, 0);
        if (fg == NULL || !fg->IsName(SvFgName::NAME_HOLE) || GetUnitLockHandle(unitX, unitZ, stage::NAME_CURRENT) != -1) {
            continue;
        }
        ssys::ma::Vec3 position;
        FdInfo::ToCenterWorldWithUnitHeight(&position, playerX, playerZ);
        if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) || Func614B90(unitX, unitZ, &position)) {
            *x = unitX;
            *z = unitZ;
            return true;
        }
    }
    return false;
}

// 0x0059A754 (name is ours)
bool CanPutItemAroundPlayer()
{
    s32 x;
    s32 z;
    u8 layer;
    return FindPlaceableUnitAroundPlayer(x, z, layer, FIND_UNIT_FOR_PLAYER_CHECK_PUT, false);
}

// 0x0059A894 (name is ours)
void StartBuryAction(s32 x, s32 z)
{
    s32 index = FindPlaceAction(x, z, stage::GetCurrent());
    if (index == -1) {
        return;
    }
    PlaceAction& action = s_PlaceActions[index];
    bool isStarted;
    if (action.placeType == PLACE_TYPE_BURY) {
        isStarted = action.StartBury(true, ObjectBury::ANIMATION_PRESS);
    } else if (action.placeType == PLACE_TYPE_FILL) {
        isStarted = action.StartBury(false, ObjectBury::ANIMATION_PRESS);
    } else {
        return;
    }
    if (isStarted) {
        return;
    }
    action.PlaceResult();
    action.SendUnlockRequest();
    action.placeType = PLACE_TYPE_NONE;
    action.state = PlaceAction::STATE_NONE;
    RefreshUnit(action.pos.x, action.pos.y, false);
}

// 0x0059967C (name is ours)
bool LockPitfall(s32 x, s32 z)
{
    if (netgame::IsMultiplePlayer()) {
        return false;
    }
    SvFgName pitfall;
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        const SvFgName* fg = FdInfo::GetCurrentField()->GetFg(x, z, 0);
        if (fg != NULL && GetUnitLockHandle(x, z, stage::NAME_CURRENT) == -1 && fg->IsBuried() && fg->GetKind() == item::KIND_PITFALL_SEED) {
            pitfall = *fg;
            const stage::Name stage = stage::GetCurrent();
            if (GetUnitLockHandle(x, z, stage) == -1 && LockUnit(PLACE_TYPE_UNKNOWN_24, x, z, stage, true) != -1) {
                return true;
            }
        }
    }
    return false;
}

// 0x0059978C (name is ours)
bool SwingTreeAt(s32 x, s32 z)
{
    const SvFgName* fg = FdInfo::GetCurrentField()->GetFg(x, z, 0);
    if (fg == NULL) {
        return false;
    }
    if (fg->IsFg()) {
        const item::ParamFgEntry* param = item::GetParamFgEntry(*fg);
        if (fg->IsGrownTree() && param->size >= 2) {
            return SwingTreeObject(fg, x, z, ObjectSwing::KIND_SHAKE_L_WAIT);
        }
    }
    return false;
}

// 0x00599808 (name is ours)
bool SwingFgAt(s32 x, s32 z)
{
    const stage::Name stage = stage::GetCurrent();
    const SvFgName* fg = FdInfo::GetCurrentField()->GetFg(x, z, 0);
    if (fg == NULL) {
        return false;
    }
    if (GetUnitLockHandle(x, z, stage) != -1) {
        return false;
    }
    if (fg->IsFg()) {
        const item::ParamFgEntry* param = item::GetParamFgEntry(*fg);
        if (fg->IsGrownTree() && param->size >= 1) {
            return SwingTreeObject(fg, x, z, ObjectSwing::KIND_SHAKE_S);
        }
    }
    if (fg->IsBush() && item::GetParamFgEntry(*fg)->size >= 1) {
        return SwingBushObject(fg, x, z);
    }
    if (fg->GetFgKind() != SvFgName::FG_KIND_RAFFLESIA) {
        return false;
    }
    SwayFieldObject(x, z);
    return true;
}

// 0x00596D80 (name is ours)
void PlaceBuryResult(s32 x, s32 z)
{
    s32 index = FindPlaceAction(x, z, stage::GetCurrent());
    if (index == -1) {
        return;
    }
    PlaceAction& action = s_PlaceActions[index];
    if (action.placeType != PLACE_TYPE_BURY) {
        return;
    }
    if (action.fg1.IsBuried()) {
        PlaceScale(action.fg1, x, z, false);
        return;
    }
    PlacePlant(action.fg1, x, z, true);
    action.OnPlanted(&action.fg1);
}

// 0x00596E1C (name is ours)
void CancelPendingRequest()
{
    s32 index = FindPendingRequest();
    if (index == -1) {
        return;
    }
    PlaceRequest& request = s_PlaceRequests[index];
    Packet packet;
    packet.Assign(request, Packet::UNLOCK_UNIT_ALL);
    packet.SendToHost();
    request.Clear(index);
}

// 0x00596ED8 (name is ours)
void FillHole(s32 x, s32 z, stage::Name stage)
{
    Field* field = GetFieldOfStage(stage);
    if (field == NULL) {
        return;
    }
    const SvFgName* fg = field->GetFg(x, z, 0);
    if (fg == NULL) {
        return;
    }
    if (!fg->IsName(SvFgName::NAME_HOLE)) {
        return;
    }
    ReplaceFieldItem(x, z, 0, stage, SvFgName::s_Empty);
    if (stage != stage::NAME_CURRENT && stage::GetCurrent() != stage) {
        return;
    }
    RefreshUnit(x, z, false);
    SvFgName hole(static_cast<SvFgName::ID>(SvFgName::NAME_HOLE));
    PlaceBury(hole, x, z, ObjectBury::FINISH_MODE_KEEP, ObjectBury::ANIMATION_SHRINK);
}

// 0x00596FD4 (name is ours)
s32 FinishPendingRequest()
{
    s32 index = FindPendingRequest();
    if (index == -1) {
        return index;
    }
    PlaceRequest& request = s_PlaceRequests[index];
    if (request.type == PLACE_TYPE_UNKNOWN_1A) {
        // the item of the first place of the pockets is taken out
        SvPlayerInventory* inventory = &SvGetCurrentPlayer()->inventory;
        SvFgName item(*inventory->GetItem(0, NULL));
        Func2BFF98(inventory, 0, &SvFgName::s_Empty, 0, 1);
        ConfirmPendingRequest(&item, index, true);
    } else {
        ConfirmPendingRequest(&request.replace, index, true);
    }
    request.Clear(index);
    return index;
}

// 0x00597154 (name is ours)
s32 RequestUnitAction(s32 x, s32 z, UnitAction action)
{
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return -1;
    }
    const SvFgName* fg = FdInfo::GetCurrentField()->GetFg(x, z, 0);
    if (fg == NULL) {
        return -1;
    }
    if (GetUnitLockHandle(x, z, stage::NAME_CURRENT) != -1) {
        // the action at the unit is still running (only for the player alone)
        if (netgame::IsMultiplePlayer() || action == UNIT_ACTION_SHOVEL) {
            return -1;
        }
        if (action == UNIT_ACTION_SHAKE) {
            FinishPlaceActionAt(x, z);
        } else if (action == UNIT_ACTION_AXE) {
            s32 index = FindPlaceAction(x, z, stage::GetCurrent());
            if (index == -1 || (s_PlaceActions[index].param.isCutdown)) {
                return -1;
            }
            FinishPlaceActionAt(x, z);
        }
    }
    switch (action) {
    case UNIT_ACTION_SHAKE: {
        if (!fg->IsFg()) {
            return -1;
        }
        SvFgName item(*fg);
        if (!fg->IsFg()) {
            return -1;
        }
        const item::ParamFgEntry* param = item::GetParamFgEntry(*fg);
        if (!fg->IsGrownTree() || param->size < 2) {
            return -1;
        }
        PlaceType type = PLACE_TYPE_SHAKE_TREE;
        TreeShakeType shake = GetShake(item, *fg);
        if (shake == TREE_SHAKE_TYPE_BEES) {
            type = PLACE_TYPE_SHAKE_TREE_BEES;
        }
        AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
        bool fallDirection = player == NULL ? false : static_cast<s16>(static_cast<Actor*>(player)->m_Rotation.y.value) > 0;
        return RequestPlace(type, *fg, item, SvFgName::s_Empty, x, z, 0, fallDirection, shake, false, 0);
    }
    case UNIT_ACTION_AXE:
        return RequestCut(fg, x, z);
    case UNIT_ACTION_SHOVEL:
        return RequestDig(fg, x, z);
    default:
        return -1;
    }
}

// 0x00597440 (name is ours)
s32 RequestPickUp(s32 x, s32 z)
{
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        return RequestPickUpIndoor(x, z);
    }
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return -1;
    }
    return RequestPickUpOutdoor(x, z);
}

// 0x005974A8 (name is ours)
s32 RequestBury(const SvFgName& item, s32 x, s32 z)
{
    SvFgName buried(item);
    SvFgName sprite(item);
    bool isFlower = ConvertForBury(&buried, &sprite);
    SvFgName hole(static_cast<SvFgName::ID>(SvFgName::NAME_HOLE));
    return RequestPlace(PLACE_TYPE_BURY, hole, buried, sprite, x, z, 0, isFlower, TREE_SHAKE_TYPE_NONE, false, 0);
}

// 0x00597548 (name is ours)
s32 FinishPendingRequest(const SvFgName* item)
{
    s32 index = FindPendingRequest();
    if (index != -1) {
        ConfirmPendingRequest(item, index, false);
        s_PlaceRequests[index].Clear(index);
    }
    return index;
}

// 0x00597598 (name is ours)
bool ConvertLuckyClover(SvFgName* item)
{
    if (!item->IsName(SvFgName::NAME_LUCKY_CLOVERS_00C9)) {
        return false;
    }
    *item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_LUCKY_CLOVERS_2959));
    return true;
}

// 0x005975DC (name is ours)
void RemoveFgOfUnit(s32 x, s32 z)
{
    s32 handle = GetUnitLockHandle(x, z, stage::GetCurrent());
    if (handle != -1) {
        UnitLock& lock = s_UnitLocks[handle];
        if (lock.type == PLACE_TYPE_UNKNOWN_23 || lock.type == PLACE_TYPE_UNKNOWN_24) {
            lock.stage = stage::NAME_NONE;
        }
    }
    const stage::Name stage = stage::GetCurrent();
    const SvFgName* fg = GetFieldOfStage(stage)->GetFg(x, z, 0);
    PlayFieldItemRemoveEffect(fg, x, z, false);
    ReplaceFieldItem(x, z, 0, stage, SvFgName::s_Empty);
    RefreshUnit(x, z, false);
}

// 0x005976B4 (name is ours)
s32 RequestPlant(const SvFgName* item)
{
    s32 x;
    s32 z;
    u8 layer;
    if (!FindPlaceableUnitAroundPlayer(x, z, layer, FIND_UNIT_FOR_PLAYER_CHECK_PLANT, false)) {
        return -1;
    }
    SvFgName planted;
    Func768A60(item, &planted);
    return RequestPlace(PLACE_TYPE_PLANT, SvFgName::s_Empty, planted, *item, x, z, 0, 0, TREE_SHAKE_TYPE_NONE, false, 0);
}

// 0x0059774C (name is ours)
s32 RequestThrow(const SvFgName* item)
{
    // a fountain firework is put in front of the player outdoors
    bool placeInFront = false;
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) && item->IsName(SvFgName::NAME_FOUNTAIN_FIREWORK)) {
        placeInFront = true;
    }
    s32 x;
    s32 z;
    u8 layer;
    if (!FindPlaceableUnitAroundPlayer(x, z, layer, FIND_UNIT_FOR_PLAYER_CHECK_PUT, placeInFront)) {
        return -1;
    }
    SvFgName placed(*item);
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) && item->IsName(SvFgName::NAME_FOUNTAIN_FIREWORK)) {
        placed = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_USED_FIREWORK));
    }
    return RequestPlace(PLACE_TYPE_THROW, SvFgName::s_Empty, placed, *item, x, z, layer, 0, TREE_SHAKE_TYPE_NONE, false, 0);
}

// 0x00597878 (name is ours)
void SwingTree(s32 x, s32 z)
{
    const stage::Name stage = stage::GetCurrent();
    const SvFgName* fg = GetFieldOfStage(stage)->GetFg(x, z, 0);
    if (!fg->IsFg()) {
        return;
    }
    const item::ParamFgEntry* param = item::GetParamFgEntry(*fg);
    if (!fg->IsGrownTree() || param->size < 2) {
        return;
    }
    SvFgName tree(*fg);
    PlaceParam placeParam = {0};
    AddPlaceAction(PLACE_TYPE_UNKNOWN_23, netgame::PLAYER_NO_HOST, tree, tree, tree, x, z, stage, placeParam, NULL);
    PlaceSwing(tree, SvFgName::s_Empty, x, z, NULL, ObjectSwing::KIND_SHAKE_L, false);
}

// 0x0059797C (name is ours)
bool GetStumpOfTree(SvFgName* item)
{
    const item::ParamFgEntry* param = item::GetParamFgEntry(*item);
    SvFgName stump(static_cast<SvFgName::ID>(static_cast<u32>(param->unk_0x0) < item::FG_NUM ? param->unk_0x0 : 0));
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player == NULL || !player->playerAppearance.playerOutfit.GetHeldItem()->IsName(SvFgName::NAME_SILVER_AXE)) {
        if (GetRandom(100) >= SPECIAL_STUMP_CHANCE) {
            *item = stump;
            return true;
        }
    }
    // a special stump: the six forms of the tree or cedar stump
    const s32 random = GetRandom(100);
    if (stump.IsName(SvFgName::NAME_TREE_STUMP)) {
        if (random < 20) {
            stump = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_TREE_STUMP_HEART));
        } else if (random < 40) {
            stump = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_TREE_STUMP_BUTTERFLY));
        } else if (random < 60) {
            stump = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_TREE_STUMP_CITRUS));
        } else if (random < 80) {
            stump = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_TREE_STUMP_REDDS_LEAF));
        } else if (random < 90) {
            stump = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_TREE_STUMP_CROSS));
        } else {
            stump = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_TREE_STUMP_TRIFORCE));
        }
    } else if (stump.IsName(SvFgName::NAME_CEDAR_STUMP)) {
        if (random < 20) {
            stump = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CEDAR_STUMP_STAR));
        } else if (random < 40) {
            stump = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CEDAR_STUMP_CAT));
        } else if (random < 60) {
            stump = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CEDAR_STUMP_FLOWER));
        } else if (random < 80) {
            stump = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CEDAR_STUMP_LEAF));
        } else if (random < 90) {
            stump = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CEDAR_STUMP_MUSICAL_NOTE));
        } else {
            stump = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CEDAR_STUMP_CLOVER));
        }
    }
    *item = stump;
    return true;
}

// 0x005980BC (name is ours)
void PlaceHole(s32 x, s32 z)
{
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return;
    }
    const SvFgName* fg = field->GetFg(x, z, 0);
    if (fg == NULL || fg->IsName(SvFgName::NAME_HOLE)) {
        return;
    }
    RefreshUnit(x, z, true);
    SvFgName hole(static_cast<SvFgName::ID>(SvFgName::NAME_HOLE));
    ReplaceFieldItem(x, z, 0, stage::GetCurrent(), hole);
    PlaceScale(hole, x, z, true);
}

// 0x00598160 (name is ours)
s32 RequestUnknown1E(s32 x, s32 z)
{
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return -1;
    }
    const SvFgName* fg = FdInfo::GetCurrentField()->GetFg(x, z, 0);
    if (fg == NULL) {
        return -1;
    }
    if (GetUnitLockHandle(x, z, stage::NAME_CURRENT) != -1) {
        return -1;
    }
    if (fg->IsName(SvFgName::NAME_HOLE)) {
        return RequestPlace(PLACE_TYPE_UNKNOWN_1F, *fg, SvFgName::s_Empty, SvFgName::s_Empty, x, z, 0, 0, TREE_SHAKE_TYPE_NONE, false, 0);
    }
    if (fg->IsFg() && (item::GetParamFgEntry(*fg)->unk_0xF & 8) != 0) {
        return -1;
    }
    return RequestPlace(PLACE_TYPE_UNKNOWN_1E, *fg, SvFgName::s_Empty, SvFgName::s_Empty, x, z, 0, 0, TREE_SHAKE_TYPE_NONE, false, 0);
}

// 0x00598278 (name is ours)
void StartPlaceActionAt(s32 x, s32 z)
{
    s32 index = FindPlaceAction(x, z, stage::GetCurrent());
    if (index == -1) {
        return;
    }
    s_PlaceActions[index].Start();
}

// 0x005982C0 (name is ours)
void PlaceItemOnCurrentStage(s32 x, s32 z, u8 layer, const SvFgName& item)
{
    ReplaceFieldItem(x, z, layer, stage::GetCurrent(), item);
}

// 0x005982F4 (name is ours)
bool GetPlaceableLayer(s32 x, s32 z, u8* layer)
{
    if (IsPlaceableUnit(x, z, stage::NAME_CURRENT, FIND_UNIT_FOR_PLAYER_CHECK_PUT, false)) {
        *layer = 0;
        return true;
    }
    if (ftr::CanPutOnFtrAt(x, z)) {
        *layer = 1;
        return true;
    }
    return false;
}

// 0x005985D8 (name is ours)
void PlantDirect(const SvFgName* item, s32 x, s32 z)
{
    const stage::Name stage = stage::GetCurrent();
    SvFgName replace(*GetFieldOfStage(stage)->GetFg(x, z, 0));
    SvFgName planted;
    Func768A60(item, &planted);
    PlaceParam param = {0};
    AddPlaceAction(PLACE_TYPE_UNKNOWN_23, netgame::PLAYER_NO_HOST, replace, planted, replace, x, z, stage, param, NULL);
    PlacePlant(planted, x, z, true);
}

// 0x005986B0 (name is ours)
bool LockUnitOfType23(u8 x, u8 z)
{
    if (netgame::IsMultiplePlayer()) {
        return false;
    }
    const stage::Name stage = stage::GetCurrent();
    if (GetUnitLockHandle(x, z, stage) != -1) {
        return false;
    }
    if (LockUnit(PLACE_TYPE_UNKNOWN_23, x, z, stage, true) == -1) {
        return false;
    }
    return true;
}

// 0x00598718 (name is ours)
s32 RequestPitfall(s32 x, s32 z)
{
    SvFgName pitfall;
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        const SvFgName* fg = FdInfo::GetCurrentField()->GetFg(x, z, 0);
        if (fg != NULL && GetUnitLockHandle(x, z, stage::NAME_CURRENT) == -1 && fg->IsBuried() && fg->GetKind() == item::KIND_PITFALL_SEED) {
            pitfall = *fg;
            return RequestPlace(PLACE_TYPE_PITFALL, pitfall, SvFgName::s_Empty, SvFgName::s_Empty, x, z, 0, 0, TREE_SHAKE_TYPE_NONE, false, 0);
        }
    }
    return -1;
}

// 0x00598810 (name after libgarden)
TreeShakeType GetShake(SvFgName& out, const SvFgName& shaken)
{
    // 0x009536AC (guard 0x009536A8)
    static const SvFgName s_Tree(static_cast<SvFgName::ID>(SvFgName::NAME_TREE));
    // 0x009536B0 (guard 0x009536A4)
    static const SvFgName s_Cedar(static_cast<SvFgName::ID>(SvFgName::NAME_CEDAR));
    if (shaken.IsName(SvFgName::NAME_TREE_BEES)) {
        out = s_Tree;
        return GetBeesShake();
    }
    if (shaken.IsName(SvFgName::NAME_CEDAR_BEES)) {
        out = s_Cedar;
        return GetBeesShake();
    }
    if (shaken.IsFruitRipe()) {
        out = shaken;
        out.ResetFruitAfterHarvest();
        // a perfect tree may die when its fruit is shaken (the more likely the more it decayed)
        s32 decay = shaken.GetPerfectFruitDecay();
        if (decay == -1 || decay <= 3) {
            return TREE_SHAKE_TYPE_FRUIT;
        }
        if (decay - 3 <= static_cast<s32>(GetRandom(4))) {
            return TREE_SHAKE_TYPE_FRUIT;
        }
        out = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_DEAD_PERFECT_TREE));
        return TREE_SHAKE_TYPE_FRUIT_DIE;
    }
    if (shaken.IsName(SvFgName::NAME_TREE_ITEM) || shaken.IsName(SvFgName::NAME_TREE_MONEY_1) || shaken.IsName(SvFgName::NAME_TREE_EGG_0075)) {
        out = s_Tree;
        return TREE_SHAKE_TYPE_ITEM;
    }
    if (shaken.IsName(SvFgName::NAME_TREE_MONEY_2)) {
        if (IsTownState(1)) {
            return TREE_SHAKE_TYPE_NONE;
        }
        out = s_Tree;
        return TREE_SHAKE_TYPE_ITEM;
    }
    if (shaken.IsName(SvFgName::NAME_CEDAR_ITEM) || shaken.IsName(SvFgName::NAME_CEDAR_MONEY_1) || shaken.IsName(SvFgName::NAME_CEDAR_EGG)) {
        out = s_Cedar;
        return TREE_SHAKE_TYPE_ITEM;
    }
    if (shaken.IsName(SvFgName::NAME_CEDAR_MONEY_2)) {
        if (IsTownState(1)) {
            return TREE_SHAKE_TYPE_NONE;
        }
        out = s_Cedar;
        return TREE_SHAKE_TYPE_ITEM;
    }
    return TREE_SHAKE_TYPE_NONE;
}

// 0x00598BA8 (name is ours)
bool IsLargeFgAt(s32 x, s32 z)
{
    stage::GetCurrent();
    const SvFgName* fg = FdInfo::GetCurrentField()->GetFg(x, z, 0);
    if (fg == NULL) {
        return false;
    }
    if (fg->IsFg()) {
        const item::ParamFgEntry* param = item::GetParamFgEntry(*fg);
        if (fg->IsGrownTree() && param->size >= 1) {
            return true;
        }
    }
    if (fg->IsBush() && item::GetParamFgEntry(*fg)->size >= 1) {
        return true;
    }
    return fg->GetFgKind() == SvFgName::FG_KIND_RAFFLESIA;
}

// 0x00598C4C (name is ours)
bool FindRafflesiaPosition(ssys::ma::Vec3* out)
{
    Field* field = FdInfo::GetCurrentField();
    if (field != NULL) {
        const s32 width = field->GetUnitWidth();
        const s32 height = field->GetUnitHeight();
        for (u32 z = 0; z < static_cast<u32>(height); z++) {
            for (u32 x = 0; x < static_cast<u32>(width); x++) {
                const SvFgName* fg = field->GetFg(x, z, 0);
                if (fg != NULL && fg->IsName(SvFgName::NAME_RAFFLESIA)) {
                    GetObjectPosition(out, *fg, x, z, false);
                    return true;
                }
            }
        }
    }
    return false;
}

// 0x00598D00 (name is ours)
s32 RequestUnknown07(s32 x, s32 z)
{
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return -1;
    }
    const SvFgName* fg = FdInfo::GetCurrentField()->GetFg(x, z, 0);
    if (fg == NULL || fg->IsEmpty()) {
        return -1;
    }
    if (!fg->IsName(SvFgName::NAME_HOLE) && !fg->IsName(SvFgName::NAME_PATTERN)) {
        return -1;
    }
    return RequestPlace(PLACE_TYPE_UNKNOWN_07, *fg, SvFgName::s_Empty, SvFgName::s_Empty, x, z, 0, 0, TREE_SHAKE_TYPE_NONE, false, 0);
}

// 0x00598DC0 (name is ours)
s32 RequestDisplayPattern(u32 design, u32 saveNo)
{
    if (saveNo == netgame::PLAYER_NO_MY_NO) {
        saveNo = SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO);
    }
    s32 x;
    s32 z;
    u8 layer;
    if (!FindPlaceableUnitAroundPlayer(x, z, layer, FIND_UNIT_FOR_PLAYER_CHECK_DISPLAY, false)) {
        return -1;
    }
    SvFgName pattern(static_cast<SvFgName::ID>(SvFgName::NAME_PATTERN));
    if (!pattern.Func304EA0(0, saveNo, design)) {
        return -1;
    }
    return RequestPlace(PLACE_TYPE_DISPLAY, SvFgName::s_Empty, pattern, SvFgName::s_Empty, x, z, 0, 0, TREE_SHAKE_TYPE_NONE, false, 0);
}

// 0x00598E94 (name is ours)
s32 RequestUnknown1D(s32 x, s32 z)
{
    if (!stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return -1;
    }
    const SvFgName* fg = FdInfo::GetCurrentField()->GetFg(x, z, 0);
    if (fg == NULL) {
        return -1;
    }
    if (GetUnitLockHandle(x, z, stage::NAME_CURRENT) != -1) {
        return -1;
    }
    if (!fg->Func769DE0(true)) {
        return -1;
    }
    return RequestPlace(PLACE_TYPE_UNKNOWN_1D, *fg, *fg, SvFgName::s_Empty, x, z, 0, 0, TREE_SHAKE_TYPE_NONE, false, 0);
}
// 0x005A11BC | libgarden [tier A]
s32 GetUnitLockHandle(u8 x, u8 y, stage::Name stage)
{
    if (stage == stage::NAME_CURRENT) {
        stage = stage::GetCurrent();
    }
    for (s32 i = 0; i < static_cast<s32>(UNIT_LOCK_NUM); i++) {
        const UnitLock& lock = s_UnitLocks[i];
        if (lock.stage != stage::NAME_NONE && lock.pos.x == x && lock.pos.y == y && lock.stage == stage) {
            return i;
        }
    }
    return -1;
}

// 0x005A1228 (name is ours)
void UnlockUnitOfType23Or24(u8 x, u8 y)
{
    s32 handle = GetUnitLockHandle(x, y, stage::GetCurrent());
    if (handle != -1) {
        UnitLock& lock = s_UnitLocks[handle];
        if (lock.type == PLACE_TYPE_UNKNOWN_23 || lock.type == PLACE_TYPE_UNKNOWN_24) {
            lock.stage = stage::NAME_NONE;
        }
    }
}

// 0x005A1278 | libgarden [tier A]
void UnlockUnit(u8 x, u8 y, stage::Name stage, netgame::PlayerNo player)
{
    s32 handle = GetUnitLockHandle(x, y, stage);
    if (handle == -1) {
        return;
    }
    UnitLock& lock = s_UnitLocks[handle];
    if (player == netgame::PLAYER_NO_TARGET_ALL) {
        lock.confirm = 0;
    } else {
        lock.confirm &= ~static_cast<u8>(1 << player);
        if (lock.confirm != 0) {
            return;
        }
    }
    if (netgame::IsMultiplePlayer() && netgame::IsHost()) {
        Packet packet;
        packet.player = netgame::GetMyPlayerNo();
        packet.placeType = PLACE_TYPE_NONE;
        packet.action = Packet::REQUEST_DONE_UNLOCK_UNIT;
        packet.unknown = 0;
        packet.param.layer = 0;
        packet.param.fallDirection = 0;
        packet.param.treeShakeType = TREE_SHAKE_TYPE_NONE;
        packet.param.isCutdown = 0;
        packet.param.cutCounter = 0;
        packet.pos.x = x;
        packet.pos.y = y;
        packet.replace = SvFgName::s_Empty;
        packet.fg1 = SvFgName::s_Empty;
        packet.fg2 = SvFgName::s_Empty;
        packet.stage = stage;
        packet.Send(netgame::PLAYER_NO_TARGET_ALL);
    }
    lock.stage = stage::NAME_NONE;
}

// 0x005A13C4 | libgarden [tier A]
s32 LockUnit(PlaceType type, u8 x, u8 y, stage::Name stage, bool netgameSend)
{
    s32 handle;
    for (handle = 0; handle < static_cast<s32>(UNIT_LOCK_NUM); handle++) {
        if (s_UnitLocks[handle].stage == stage::NAME_NONE) {
            break;
        }
    }
    if (handle == static_cast<s32>(UNIT_LOCK_NUM)) {
        handle = -1;
    } else if (handle != -1) {
        UnitLock& lock = s_UnitLocks[handle];
        lock.pos.x = x;
        lock.pos.y = y;
        lock.stage = stage;
        lock.type = type;
        if (netgameSend) {
            if (netgame::IsMultiplePlayer() && netgame::IsHost()) {
                Packet packet;
                packet.player = netgame::GetMyPlayerNo();
                packet.placeType = PLACE_TYPE_NONE;
                packet.action = Packet::REQUEST_BEGIN_LOCK_UNIT;
                packet.unknown = 0;
                packet.param.layer = 0;
        packet.param.fallDirection = 0;
        packet.param.treeShakeType = TREE_SHAKE_TYPE_NONE;
        packet.param.isCutdown = 0;
        packet.param.cutCounter = 0;
                packet.pos.x = x;
                packet.pos.y = y;
                packet.replace = SvFgName::s_Empty;
                packet.fg1 = SvFgName::s_Empty;
                packet.fg2 = SvFgName::s_Empty;
                packet.stage = stage;
                packet.Send(netgame::PLAYER_NO_TARGET_ALL);
            }
            lock.ResetConfirm();
        }
    }
    return handle;
}

// 0x005A19E0 (name is ours)
s32 FindPlaceAction(s32 x, s32 y, stage::Name stage)
{
    for (s32 i = 0; i < static_cast<s32>(PLACE_ACTION_NUM); i++) {
        const PlaceAction& action = s_PlaceActions[i];
        if (action.state != PlaceAction::STATE_NONE && action.pos.x == x && action.pos.y == y &&
            action.stage == stage) {
            return i;
        }
    }
    return -1;
}

namespace {
// the height above the player from which an item is thrown
const f32 THROW_START_HEIGHT = 20.0f;
// the coin stone: its frames, the most hits, the chance of a lucky stone with the silver shovel, the weights of the ores
const s16 COIN_STONE_FRAMES = 270;
const u8 COIN_STONE_MAX_HITS = 8;
const f32 LUCKY_STONE_PERCENT = 20.0f;
const u32 LUCKY_WEIGHT_TOTAL = 110;
// the height from which the items of rocks fall
const f32 DROP_START_HEIGHT = 10.0f;
// the most weeds of the player counter
const u32 PULLED_WEED_MAX = 30;
const s32 PULLED_WEED_PACKET_KIND = 4;
} // namespace

// 0x005A1A44 (name is ours)
void fgobj::PlaceAction::PlaceResult()
{
    switch (placeType) {
    case PLACE_TYPE_NONE:
    case PLACE_TYPE_HIT_ITEM:
    case PLACE_TYPE_HIT_COIN_STONE:
    case PLACE_TYPE_UNKNOWN_1D:
    case PLACE_TYPE_UNKNOWN_1E:
        break;
    case PLACE_TYPE_SHAKE_TREE:
        if (param.treeShakeType != TREE_SHAKE_TYPE_NONE) {
            ReplaceFieldItem(pos.x, pos.y, param.layer, stage, fg1);
        }
        break;
    case PLACE_TYPE_CUT_TREE: {
        if (param.treeShakeType != TREE_SHAKE_TYPE_NONE || param.isCutdown) {
            ReplaceFieldItem(pos.x, pos.y, param.layer, stage, fg1);
        }
        u32 counter;
        if (param.isCutdown) {
            counter = 0;
        } else {
            counter = param.cutCounter + 1;
            if (counter >= 3) {
                counter = 0;
            }
        }
        SetTreeCutCounter(pos.x, pos.y, counter);
        break;
    }
    case PLACE_TYPE_CUT_TREE_BEES:
        ReplaceFieldItem(pos.x, pos.y, param.layer, stage, fg1);
        SetTreeCutCounter(pos.x, pos.y, param.cutCounter + 1);
        break;
    case PLACE_TYPE_BREAK_ROCK:
        ReplaceFieldItem(pos.x, pos.y, param.layer, stage, fg1);
        break;
    case PLACE_TYPE_PICK_UP:
    case PLACE_TYPE_PICK_UP_FULL:
    case PLACE_TYPE_PICK_UP_SPECIAL:
    case PLACE_TYPE_PICK_UP_SPECIAL_FULL:
    case PLACE_TYPE_PICK_UP_SPECIAL_RELEASE:
    case PLACE_TYPE_PULL:
    case PLACE_TYPE_UNKNOWN_07:
    case PLACE_TYPE_SHAKE_TREE_BEES:
    case PLACE_TYPE_THROW:
    case PLACE_TYPE_BURY:
    case PLACE_TYPE_PLANT:
    case PLACE_TYPE_DISPLAY:
    case PLACE_TYPE_DIG_HOLE:
    case PLACE_TYPE_DIG_ITEM:
    case PLACE_TYPE_UNKNOWN_15:
    case PLACE_TYPE_UNKNOWN_16:
    case PLACE_TYPE_UNKNOWN_17:
    case PLACE_TYPE_UNKNOWN_18:
    case PLACE_TYPE_UNKNOWN_19:
    case PLACE_TYPE_UNKNOWN_1A:
    case PLACE_TYPE_DIG_STUMP:
    case PLACE_TYPE_FILL:
    case PLACE_TYPE_UNKNOWN_1F:
    case PLACE_TYPE_PITFALL:
    case PLACE_TYPE_FALL_ITEM:
    case PLACE_TYPE_THROW_SWAP_AFTER_PICK_UP:
    case PLACE_TYPE_UNKNOWN_23:
    case PLACE_TYPE_UNKNOWN_24:
        ReplaceFieldItem(pos.x, pos.y, param.layer, stage, fg1);
        break;
    }
}

// 0x005A1C5C (name is ours)
void fgobj::PlaceAction::OnPlanted(const SvFgName* planted)
{
    if (netgame::GetMyPlayerNo() != player) {
        return;
    }
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return;
    }
    if (SvFgName::IsSaplingFgKind(planted->GetFgKind())) {
        SvAddActivity(SV_ACTIVITY_SAPLING_PLANTED, 1);
        AddBadgeValue(SV_BADGE_VALUE_PLANTING, 1);
        Func2A83B0();
        return;
    }
    if (TourData::s_pInstance->GetCurrentTourType() == isfactory::TOUR_TYPE_FLOWER_PICKING &&
        FdInfo::GetAttribute(pos.x, pos.y, FIELD_NAME_CURRENT) == FIELD_ATTRIBUTE_SOIL_AC &&
        BsTourMgr::GetState() != BsTourMgr::STATE_NONE) {
        TourResult* tourResult = TourResult::s_pInstance;
        if (tourResult != NULL) {
            tourResult->ChangeScore(player, 1, *planted);
        }
    }
    if (TourData::s_pInstance->GetCurrentTourType() == isfactory::TOUR_TYPE_FLOWER_PICKING) {
        return;
    }
    if (fg2.GetKind() == item::KIND_SEED || (fg2.IsName(SvFgName::NAME_FLOWER_SEED_SPRITE) && !param.fallDirection)) {
        SvAddActivity(SV_ACTIVITY_FLOWER_PLANTED, 1);
        AddBadgeValue(SV_BADGE_VALUE_PLANTING, 1);
        Func2A83B0();
    }
}

// 0x005A22F4 (name is ours)
void fgobj::PlaceAction::Update()
{
    if (stage::GetCurrent() != stage) {
        PlaceResult();
        SendUnlockRequest();
        placeType = PLACE_TYPE_NONE;
        state = STATE_NONE;
        return;
    }
    if (state != STATE_PENDING) {
        return;
    }
    switch (placeType) {
    case PLACE_TYPE_BURY: {
        ssys::ma::Vec3 from;
        f32 scale;
        if (param.fallDirection) {
            scale = 1.0f;
            if (!PlayerGetHandItemPosition(&from, player)) {
                return;
            }
        } else {
            scale = 0.0f;
            AcPlayer* actor = PlayerGetActorEntry(player, false);
            if (actor == NULL) {
                return;
            }
            from = actor->m_Position;
            from.y += THROW_START_HEIGHT;
        }
        AudioObjPlayer* object = PlayerGetAudioObj(player);
        if (object != NULL) {
            object->StartSound(SE_ACT_ITEM_CMN_THROW_OUT);
        }
        if (!PlaceThrowHole(fg2, pos.x, pos.y, &from, scale)) {
            return;
        }
        if (netgame::GetMyPlayerNo() == player) {
            PlayerStartBuryItem(pos.x, pos.y, demo::CheckOrder(demo::PLAYER_THINK, false), &fg2);
        }
        break;
    }
    case PLACE_TYPE_THROW:
    case PLACE_TYPE_THROW_SWAP_AFTER_PICK_UP: {
        ssys::ma::Vec3 from;
        f32 scale;
        if (param.fallDirection) {
            scale = 1.0f;
            if (!PlayerGetHandItemPosition(&from, player)) {
                return;
            }
        } else {
            scale = 0.0f;
            AcPlayer* actor = PlayerGetActorEntry(player, false);
            if (actor == NULL) {
                return;
            }
            from = actor->m_Position;
            from.y += THROW_START_HEIGHT;
        }
        AudioObjPlayer* object = PlayerGetAudioObj(player);
        if (object != NULL) {
            object->StartSound(SE_ACT_ITEM_CMN_THROW_OUT);
        }
        if (!PlaceThrow(fg2, pos.x, pos.y, param.layer, scale, &from)) {
            return;
        }
        if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
            ReplaceFieldItem(pos.x, pos.y, param.layer, stage, fg1);
            SetFieldBit(pos.x, pos.y);
        }
        break;
    }
    case PLACE_TYPE_PLANT: {
        AudioObjPlayer* object = PlayerGetAudioObj(player);
        if (object != NULL) {
            object->StartSound(SE_OBJ_PLANT_CMN_GROW);
        }
        OnPlanted(&fg1);
        if (!PlacePlant(fg1, pos.x, pos.y, false)) {
            return;
        }
        break;
    }
    case PLACE_TYPE_DISPLAY: {
        AudioObjPlayer* object = PlayerGetAudioObj(player);
        if (object != NULL) {
            object->StartSound(SE_ACT_MYDESIGN_S_CHANGE);
        }
        if (!PlaceScale(fg1, pos.x, pos.y, false)) {
            return;
        }
        break;
    }
    default:
        break;
    }
    state = STATE_FINISHED;
}

// 0x005A1D9C (name is ours)
void fgobj::PlaceAction::Start()
{
    bool isBush = true;
    if (netgame::GetMyPlayerNo() == player &&
        (placeType == PLACE_TYPE_PICK_UP || placeType == PLACE_TYPE_PICK_UP_FULL) &&
        TourData::s_pInstance != NULL && TourData::s_pInstance->GetCurrentTourType() == isfactory::TOUR_TYPE_MINING) {
        u32 kind = replace.GetKind();
        if (kind == item::KIND_ORE || kind == item::KIND_RUDE_ORE) {
            TourResult::s_pInstance->ReportTourItem(&replace);
        }
    }
    switch (placeType) {
    case PLACE_TYPE_PICK_UP:
    case PLACE_TYPE_PICK_UP_FULL:
    case PLACE_TYPE_PICK_UP_SPECIAL:
    case PLACE_TYPE_PICK_UP_SPECIAL_FULL:
    case PLACE_TYPE_PICK_UP_SPECIAL_RELEASE:
    case PLACE_TYPE_BURY:
        ReplaceFieldItem(pos.x, pos.y, param.layer, stage, fg1);
        RefreshUnit(pos.x, pos.y, false);
        break;
    case PLACE_TYPE_PULL: {
        ReplaceFieldItem(pos.x, pos.y, param.layer, stage, fg1);
        RefreshUnit(pos.x, pos.y, false);
        PlayFieldItemRemoveEffect(&replace, pos.x, pos.y, false);
        if (netgame::GetMyPlayerNo() != player) {
            break;
        }
        SvAddActivity(SV_ACTIVITY_WEED_PULLED, 1);
        AddBadgeValue(SV_BADGE_VALUE_WEEDS, 1);
        Func2A83B0();
        if (PlayerIsOwnSaveValid() && replace.GetFgKind() == SvFgName::FG_KIND_WEED) {
            SvPlayer* current = SvGetCurrentPlayer();
            if (current != NULL) {
                Func20C6E0(current);
            }
        }
        PlayerSaveNumber save = SvGetPlayerSaveNo(player);
        GetGardenData();
        if (!SvIsNetPlayerSaveNo(save)) {
            break;
        }
        SvPlayer* data = SvGetPlayer(save);
        u32 weeds = data->unk_0x8F77.unk_0x7_0;
        if (weeds + 1 > PULLED_WEED_MAX) {
            weeds = PULLED_WEED_MAX;
        } else {
            weeds++;
        }
        data->unk_0x8F77.unk_0x7_0 = weeds;
        u16 pid = data->playerInfo.playerData.pid;
        NpcNetShareInfo* info = NpcNetShareInfo::s_pInstance;
        if (info != NULL && player < netgame::PLAYER_NO_INVALID) {
            info->weedPullerPids[player] = pid;
        }
        PulledWeedPacket packet;
        packet.pid = pid;
        packet.player = player;
        Func7D1DCC(PULLED_WEED_PACKET_KIND, &packet);
        break;
    }
    case PLACE_TYPE_UNKNOWN_07:
        if (StartBury(false, ObjectBury::ANIMATION_PRESS_DEEP)) {
            return;
        }
        break;
    case PLACE_TYPE_SHAKE_TREE:
        if (StartSwing(false)) {
            return;
        }
        break;
    case PLACE_TYPE_SHAKE_TREE_BEES:
        if (StartSwing(false)) {
            return;
        }
        break;
    case PLACE_TYPE_CUT_TREE:
        if (StartSwing(true)) {
            return;
        }
        break;
    case PLACE_TYPE_CUT_TREE_BEES:
        if (StartSwing(true)) {
            return;
        }
        break;
    case PLACE_TYPE_HIT_COIN_STONE:
        if (HitCoinStone()) {
            return;
        }
        break;
    case PLACE_TYPE_BREAK_ROCK:
        if (BreakRock()) {
            return;
        }
        break;
    case PLACE_TYPE_DIG_HOLE: {
        SvFgName hole(static_cast<SvFgName::ID>(SvFgName::NAME_HOLE));
        bool failed = !PlaceDig(hole, pos.x, pos.y);
        if (failed) {
            PlaceResult();
            SendUnlockRequest();
            placeType = PLACE_TYPE_NONE;
            state = STATE_NONE;
            RefreshUnit(pos.x, pos.y, false);
            return;
        }
        ReplaceFieldItem(pos.x, pos.y, param.layer, stage, SvFgName::s_Empty);
        RefreshUnit(pos.x, pos.y, false);
        PlayFieldItemRemoveEffect(&replace, pos.x, pos.y, true);
        return;
    }
    case PLACE_TYPE_DIG_ITEM:
    case PLACE_TYPE_UNKNOWN_15:
    case PLACE_TYPE_UNKNOWN_16:
    case PLACE_TYPE_UNKNOWN_17:
    case PLACE_TYPE_UNKNOWN_18:
    case PLACE_TYPE_UNKNOWN_19:
    case PLACE_TYPE_UNKNOWN_1A: {
        SvFgName hole(static_cast<SvFgName::ID>(SvFgName::NAME_HOLE));
        bool failed = !PlaceDig(hole, pos.x, pos.y);
        if (failed) {
            PlaceResult();
            SendUnlockRequest();
            placeType = PLACE_TYPE_NONE;
            state = STATE_NONE;
            RefreshUnit(pos.x, pos.y, false);
            return;
        }
        ReplaceFieldItem(pos.x, pos.y, param.layer, stage, SvFgName::s_Empty);
        RefreshUnit(pos.x, pos.y, false);
        return;
    }
    case PLACE_TYPE_DIG_STUMP:
        if (!replace.IsBush() || item::GetParamFgEntry(replace)->size < 1) {
            isBush = false;
        }
        if (!PlaceStump(replace, pos.x, pos.y, player, isBush)) {
            break;
        }
        ReplaceFieldItem(pos.x, pos.y, param.layer, stage, SvFgName::s_Empty);
        RefreshUnit(pos.x, pos.y, false);
        return;
    case PLACE_TYPE_FILL:
        ReplaceFieldItem(pos.x, pos.y, param.layer, stage, SvFgName::s_Empty);
        RefreshUnit(pos.x, pos.y, false);
        break;
    default:
        break;
    }
    SendUnlockRequest();
    placeType = PLACE_TYPE_NONE;
    state = STATE_NONE;
}

// 0x005A2688 (name is ours)
bool fgobj::PlaceAction::StartBury(bool deep, u8 animation)
{
    u8 finishMode = deep ? ObjectBury::FINISH_MODE_TAKE_UP : ObjectBury::FINISH_MODE_END;
    SvFgName buried;
    if (replace.IsFg()) {
        buried = replace;
    } else {
        buried = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_HOLE));
    }
    if (!PlaceBury(buried, pos.x, pos.y, finishMode, animation)) {
        return false;
    }
    ReplaceFieldItem(pos.x, pos.y, param.layer, stage, SvFgName::s_Empty);
    RefreshUnit(pos.x, pos.y, false);
    return true;
}

// 0x005A2774 (name is ours)
bool fgobj::PlaceAction::StartSwing(bool isCut)
{
    const u8* drop = NULL;
    if (param.treeShakeType == TREE_SHAKE_TYPE_FRUIT || param.treeShakeType == TREE_SHAKE_TYPE_FRUIT_DIE) {
        drop = dropOffset;
    }
    SvFgName after(SvFgName::s_Empty);
    u8 kind;
    if (!isCut) {
        kind = ObjectSwing::KIND_SHAKE_L;
    } else {
        kind = ObjectSwing::KIND_SHAKE_M;
        if (param.isCutdown) {
            after = fg1;
            kind = param.fallDirection ? ObjectSwing::KIND_CUT_RIGHT : ObjectSwing::KIND_CUT_LEFT;
            if (netgame::GetMyPlayerNo() == player) {
                SvAddActivity(SV_ACTIVITY_TREE_CUT, 1);
            }
            s_LastCutUnitX = pos.x;
            s_LastCutUnitZ = pos.y;
        }
    }
    SvFgName item(replace);
    bool isFallAll = false;
    if (param.treeShakeType == TREE_SHAKE_TYPE_FRUIT_DIE) {
        item = fg1;
        isFallAll = true;
    }
    if (!PlaceSwing(item, after, pos.x, pos.y, drop, kind, isFallAll)) {
        return false;
    }
    if (param.treeShakeType == TREE_SHAKE_TYPE_ITEM && dropOffset[0] != 0) {
        PlaceFall(fg2, pos.x, pos.y, dropOffset[0], param.fallDirection);
    }
    if (param.treeShakeType == TREE_SHAKE_TYPE_BEES && dropOffset[0] != 0) {
        PlaceHoneycomb(fg2, pos.x, pos.y, dropOffset[0], param.fallDirection);
    }
    return true;
}

// 0x005A2930 (name is ours)
bool fgobj::PlaceAction::HitCoinStone()
{
    if (!fgobj::HitCoinStone(pos.x, pos.y)) {
        return false;
    }
    stage::Name actionStage = stage;
    u8 x = pos.x;
    u8 z = pos.y;
    for (s32 dz = -1; dz <= 1; dz++) {
        s32 dropZ = z + dz;
        for (s32 dx = -1; dx <= 1; dx++) {
            if ((dz | dx) == 0) {
                continue;
            }
            s32 dropX = x + dx;
            if (!IsPlaceableUnit(dropX, dropZ, actionStage, FIND_UNIT_FOR_PLAYER_CHECK_PUT, true)) {
                continue;
            }
            PlaceCoinStone(replace, pos.x, pos.y);
            u16 name;
            if (s_CoinStone.isLucky) {
                u32 random = GetRandom(LUCKY_WEIGHT_TOTAL);
                u32 sum = 0;
                u32 i;
                for (i = 0; i < 6; i++) {
                    sum += s_LuckyStoneWeights[i];
                    if (!(random > sum)) {
                        break;
                    }
                }
                name = i < 6 ? s_LuckyStoneItems[i] : static_cast<u16>(SvFgName::NAME_GOLD_NUGGET);
            } else {
                s32 level = 1;
                if (netgame::GetNetgameType() != netgame::TYPE_DREAM && PlayerGetOwnSvPlayer() != NULL) {
                    if (g_Unk954F88 == 0) {
                        level = 2;
                    } else if (g_Unk954F88 == 1) {
                        level = 0;
                    }
                }
                name = s_CoinStoneItems[s_CoinStone.hits + level - 1];
            }
            SvFgName item(static_cast<SvFgName::ID>(name));
            if (item::IsMoney(item)) {
                item.SetUnkFlag0();
            }
            u32 sound = SE_OBJ_1UP;
            if (item.GetModelID() == item::MODEL_ID_COIN) {
                sound--;
            }
            ssys::ma::Vec3 soundPosition;
            GetObjectPosition(&soundPosition, item, pos.x, pos.y, false);
            {
                AudioObj1 audio;
                audio.Start(&soundPosition);
                audio.StartSound(sound);
            }
            if (LockUnit(PLACE_TYPE_FALL_ITEM, dropX, dropZ, actionStage, true) != -1) {
                {
                    Packet packet;
                    packet.SetFallItem(&item, dropX, dropZ, actionStage);
                    packet.Place();
                }
                ssys::ma::Vec3 from;
                GetObjectPosition(&from, replace, pos.x, pos.y, false);
                from.y += DROP_START_HEIGHT;
                if (PlaceThrow(item, dropX, dropZ, false, 0.0f, &from)) {
                    SvGetCurrentPlayer()->AddInitiativeProgress(SvInitiative::StrikeItRich, 1);
                }
            }
            return true;
        }
    }
    return false;
}

// 0x005A2C24 (name is ours)
bool fgobj::PlaceAction::BreakRock()
{
    ssys::ma::Vec3 position;
    GetObjectPosition(&position, replace, pos.x, pos.y, false);
    SeadParticle::Start(PARTICLE_CGU_FOB_STONE_BREAK, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true,
                        SeadParticle::GROUP_DEFAULT);
    ssys::ma::Vec3 soundPosition;
    GetObjectPosition(&soundPosition, replace, pos.x, pos.y, false);
    {
        AudioObj1 audio;
        audio.Start(&soundPosition);
        audio.StartSound(SE_OBJ_FG_STON_BRAKE);
    }
    ReplaceFieldItem(pos.x, pos.y, param.layer, stage, SvFgName::s_Empty);
    RefreshUnit(pos.x, pos.y, false);
    position.y += DROP_START_HEIGHT;
    PlaceThrow(fg1, pos.x, pos.y, false, 0.0f, &position);
    return true;
}

// 0x005A334C (name is ours)
bool HitCoinStone(s32 x, s32 z)
{
    if (!s_CoinStone.isStarted) {
        s_CoinStone.isStarted = true;
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player != NULL &&
            player->playerAppearance.playerOutfit.GetHeldItem()->IsName(SvFgName::NAME_SILVER_SHOVEL) &&
            !(GetRandomF(100.0f) > LUCKY_STONE_PERCENT)) {
            s_CoinStone.isLucky = true;
        } else {
            s_CoinStone.isLucky = false;
        }
        s_CoinStone.timer = COIN_STONE_FRAMES;
        s_CoinStone.x = x;
        s_CoinStone.z = z;
        s_CoinStone.hits = 1;
        return true;
    }
    if (s_CoinStone.timer == 0) {
        return false;
    }
    if (s_CoinStone.hits < COIN_STONE_MAX_HITS && s_CoinStone.x == x && s_CoinStone.z == z) {
        s_CoinStone.hits++;
        return true;
    }
    return false;
}

// 0x005A3434 (name is ours)
void UpdateCoinStone()
{
    if (!s_CoinStone.isStarted || s_CoinStone.timer <= 0) {
        return;
    }
    s_CoinStone.timer--;
    if (s_CoinStone.timer != 0) {
        return;
    }
    Field* field = FdInfo::GetCurrentField();
    SvFgName rock(*field->GetFg(s_CoinStone.x, s_CoinStone.z, 0));
    rock.ClearUnique();
    field->PlaceItem(rock, s_CoinStone.x, s_CoinStone.z, 0);
}

// 0x005A34C4 (name is ours)
void FinishCoinStone()
{
    if (!s_CoinStone.isStarted || s_CoinStone.timer <= 0) {
        return;
    }
    Field* field = FdInfo::GetCurrentField();
    {
        SvFgName rock(*field->GetFg(s_CoinStone.x, s_CoinStone.z, 0));
        rock.ClearUnique();
        field->PlaceItem(rock, s_CoinStone.x, s_CoinStone.z, 0);
    }
    s_CoinStone.timer = 0;
}

// 0x005A2D34 (name is ours)
void FinishPlaceRequest(s32 x, s32 z, stage::Name stage)
{
    s32 index = FindPlaceAction(x, z, stage);
    if (index != -1) {
        PlaceAction& action = s_PlaceActions[index];
        action.PlaceResult();
        action.SendUnlockRequest();
        action.placeType = PLACE_TYPE_NONE;
        action.state = PlaceAction::STATE_NONE;
    }
}

// 0x005A2D78 (name is ours)
void AddPlaceAction(PlaceType type, netgame::PlayerNo player, const SvFgName& replace, const SvFgName& fg1,
                    const SvFgName& fg2,
                    u8 x, u8 y, stage::Name stage, PlaceParam param, const u8* dropOffset)
{
    s32 index = FindPlaceAction(x, y, stage);
    if (index != -1) {
        PlaceAction& old = s_PlaceActions[index];
        old.PlaceResult();
        old.placeType = PLACE_TYPE_NONE;
        old.state = PlaceAction::STATE_NONE;
    }
    s32 free;
    for (free = 0; free < static_cast<s32>(PLACE_ACTION_NUM); free++) {
        if (s_PlaceActions[free].state == PlaceAction::STATE_NONE) {
            break;
        }
    }
    if (free >= static_cast<s32>(PLACE_ACTION_NUM)) {
        free = -1;
    }
    PlaceAction& action = s_PlaceActions[free];
    action.placeType = type;
    action.player = player;
    action.replace = replace;
    action.fg1 = fg1;
    action.fg2 = fg2;
    action.pos.x = x;
    action.pos.y = y;
    action.param = param;
    action.stage = stage;
    if (dropOffset != NULL) {
        action.dropOffset[0] = dropOffset[0];
        action.dropOffset[1] = dropOffset[1];
        action.dropOffset[2] = dropOffset[2];
    } else {
        action.dropOffset[0] = 0;
        action.dropOffset[1] = 0;
        action.dropOffset[2] = 0;
    }
    action.state = PlaceAction::STATE_PENDING;
    bool isHere = stage::GetCurrent() == action.stage;
    isHere &= Proc::Exists();
    if (PlayerGetReadyActor(action.player, true) != 0 && isHere) {
        action.Update();
        return;
    }
    action.PlaceResult();
    action.SendUnlockRequest();
    action.placeType = PLACE_TYPE_NONE;
    action.state = PlaceAction::STATE_NONE;
}

// 0x005A2EE8 (name is ours)
void UpdatePlaceActions()
{
    for (s32 i = 0; i < static_cast<s32>(PLACE_ACTION_NUM); i++) {
        PlaceAction& action = s_PlaceActions[i];
        if (action.state != PlaceAction::STATE_NONE) {
            action.Update();
        }
    }
}

// 0x005A2F20 (name is ours)
void fgobj::PlaceAction::SendUnlockRequest()
{
    Packet packet;
    u8 x = pos.x;
    u8 y = pos.y;
    stage::Name actionStage = stage;
    packet.player = netgame::GetMyPlayerNo();
    packet.placeType = PLACE_TYPE_NONE;
    packet.requestIndex = 0;
    packet.action = Packet::REQUEST_UNLOCK_UNIT;
    packet.param.layer = 0;
    packet.param.fallDirection = 0;
    packet.param.treeShakeType = 0;
    packet.param.isCutdown = 0;
    packet.param.cutCounter = 0;
    packet.pos.x = x;
    packet.pos.y = y;
    packet.replace = SvFgName::s_Empty;
    packet.fg1 = SvFgName::s_Empty;
    packet.fg2 = SvFgName::s_Empty;
    packet.stage = actionStage;
    if (!netgame::IsMultiplePlayer() || netgame::IsHost()) {
        packet.Process();
    } else {
        packet.Send(netgame::PLAYER_NO_HOST);
    }
}

// 0x005A301C (name is ours)
void FinishPlaceActions()
{
    for (s32 i = 0; i < static_cast<s32>(PLACE_ACTION_NUM); i++) {
        PlaceAction& action = s_PlaceActions[i];
        if (action.state != PlaceAction::STATE_NONE) {
            action.PlaceResult();
            action.SendUnlockRequest();
            action.placeType = PLACE_TYPE_NONE;
            action.state = PlaceAction::STATE_NONE;
        }
    }
}

// 0x005A30B4 (name is ours)
void ClearTreeCutCounters()
{
    std::memset(s_TreeCutCounters, 0, sizeof(s_TreeCutCounters));
    s_LastCutUnitX = -1;
    s_LastCutUnitZ = -1;
}

// 0x005A30E0 (name is ours)
bool IsLastCutUnit(s32 x, s32 z)
{
    return s_LastCutUnitX == x && s_LastCutUnitZ == z;
}

} // namespace fgobj

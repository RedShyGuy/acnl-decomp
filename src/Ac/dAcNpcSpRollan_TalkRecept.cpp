// The talk of Saharah (AcNpcSpRollan::TalkRecept).
#include "Ac/dAcNpcSpRollan.h"
#include "ftr/dFtrApi.h"
#include "Ac/dAcPlayer.h"
#include "Ac/dAcNpcSpMaikoExtern.h"
#include "hha/dHha.h"
#include "Player/dPlayerApi.h"
#include "Bs/dBsNpcMgr.h"
#include "Camera/camera_Api.h"
#include "fgobj/fgobj_Extern.h"
#include "Human/dHumanAnimName.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/field_Extern.h"
#include "Item/item_Api.h"
#include "math/dAngle16.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "Npc/dNpcAction.h"
#include "Npc/npc_Extern.h"
#include "Other/dActor.h"
#include "script/dScriptExtern.h"
#include "script/dTalkSystem.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sound/sound_Extern.h"
#include "stage/dTransitionMgr.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvProcExtern.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "time/time_Extern.h"

namespace {
// the frames of a walk in front of the house (m_Timer)
const s32 WALK_FRAMES = 90;
// the angle 0xC000 (to the left)
const s16 ANGLE_LEFT = static_cast<s16>(0xC000);

// the angle of the player actor of the own player (PlayerGetReadyActor: not NULL)
inline s16 GetPlayerActorAngle()
{
    return static_cast<Actor*>(PlayerGetReadyActor(netgame::PLAYER_NO_MY_NO, true))->m_Rotation.y.value;
}

// an item on the unit x, z of the room where the player cannot stand (ftr::IsUnitBlocked)
inline bool IsBlockedUnit(const Field* field, s32 x, s32 z)
{
    return field->GetFg(x, z, 0) != NULL && !field->GetFg(x, z, 0)->IsEmpty() && ftr::IsUnitBlocked(x, z, 1);
}
} // namespace

// 0x00210430 (a b into the destructor of NpcTalkRecept)
// 0x00210420 (deleting dtor)
// 0x00773624 (thunk)
// 0x00773610 (deleting thunk)
AcNpcSpRollan::TalkRecept::~TalkRecept()
{
    // (only the bases are destroyed)
}

// 0x0020EDF4
void AcNpcSpRollan::TalkRecept::vf_0x104()
{
    UpdateName();
    switch (m_Mode) {
    case MODE_FIRST: {
        const char* const file = "NPC_Rollan";
        SetStart(file, file);
        break;
    }
    case MODE_WAIT:
    case MODE_UNKNOWN_2:
    case MODE_TOO_FAR:
    case MODE_IDLE:
    case MODE_TIMEOUT: {
        const char* const file = "NPC_Rollan2";
        SetStart(file, file);
        break;
    }
    case MODE_HOUSE: {
        const char* const file = "NPC_Rollan3";
        SetStart(file, file);
        break;
    }
    case MODE_REDECORATE: {
        const char* const file = "NPC_Rollan4";
        SetStart(file, file);
        break;
    }
    }
    const SvRoom* room = static_cast<const SvRoom*>(Func30521C(PlayerGetOwnHouse2(), 0));
    m_IsWallpaperUnknown = Func30F704(room->GetWallpaper());
    m_IsFlooringUnknown = Func30F704(room->GetFlooring());
    m_Timer = 0;
}

// 0x0020EF18
s32 AcNpcSpRollan::TalkRecept::vf_0x140(u16 param0, u16 /* param1 */)
{
    AcNpcSpRollan* npc = GetRollan();
    switch (m_Mode) {
    case MODE_FIRST:
        if (param0 != 0) {
            return RESULT_NONE;
        }
        break;
    case MODE_WAIT:
    case MODE_UNKNOWN_2:
    case MODE_TOO_FAR:
    case MODE_IDLE:
    case MODE_TIMEOUT:
        if (param0 == 0) {
            // she does not wait any longer
            npc->ReleaseGuard();
            return RESULT_DONE;
        }
        if (param0 != 1) {
            return RESULT_NONE;
        }
        break;
    case MODE_HOUSE:
        if (param0 == 0) {
            switch (GetEventState()) {
            case 0: {
                script::TalkSystem* talk = script::ITalkRecept::m_pOwner;
                if (talk != NULL && talk->IsKept()) {
                    talk->RequestQuit(0, false, true);
                }
                NextEventState();
                break;
            }
            case 1: {
                script::TalkSystem* talk = script::ITalkRecept::m_pOwner;
                if (talk != NULL && talk->IsClosed()) {
                    NextEventState();
                }
                break;
            }
            case 2:
                // the player leaves the house without the redecoration
                Func2FC0D0()[FLAG_REDECORATE] = false;
                stage::GetTransitionMgr()->TransitionByEntrance(0, 0, 0, 1, 1);
                NextEventState();
                break;
            }
            return RESULT_WAIT;
        }
        if (param0 == 1) {
            switch (GetEventState()) {
            case 0: {
                // the player walks to the middle of the room in front of her
                nn::math::VEC3 position;
                nn::math::VEC3 target;
                Field* field = FdInfo::GetCurrentField();
                const bool isBlocked = field == NULL || IsBlockedUnit(field, 7, 11) || IsBlockedUnit(field, 8, 11) ||
                                       IsBlockedUnit(field, 7, 12) || IsBlockedUnit(field, 8, 12);
                if (isBlocked) {
                    FdInfo::ToCenterWorld(&position, 8, 13);
                    FdInfo::ToCenterWorld(&target, 8, 14);
                } else {
                    FdInfo::ToCenterWorld(&position, 8, 11);
                    FdInfo::ToCenterWorld(&target, 8, 12);
                }
                target.x -= FdInfo::UNIT_WORLD_SIZE_HALF_XF;
                target.z += FdInfo::UNIT_WORLD_SIZE_HALF_ZF;
                m_PlayerAngle = math::Angle16::Atan2(target.x - position.x, target.z - position.z).value;
                PlayerStartApproachDoorEx(&position, NULL, false, AcPlayer::WALK_KIND_DEFAULT, netgame::PLAYER_NO_MY_NO);
                npc->m_Action.RequestState1(0, &target, &g_Unknown9547DC, 0, NpcAction::ARRIVE_DISTANCES[0]);
                NextEventState();
                break;
            }
            case 1:
                if (!PlayerIsApproachDoor(netgame::PLAYER_NO_MY_NO) && PlayerGetReadyActor(netgame::PLAYER_NO_MY_NO, true) != NULL &&
                    GetPlayerActorAngle() !=
                        m_PlayerAngle) {
                    const math::Angle16 angle = {static_cast<u16>(m_PlayerAngle)};
                    PlayerStartWaitNpc(&angle, false, 9, 0, 0);
                }
                if (!PlayerIsApproachDoor(netgame::PLAYER_NO_MY_NO) && npc->m_Action.m_IsInterruptible) {
                    NextEventState();
                }
                break;
            case 2:
                npc->m_HeadCtrl.LookAtMyPlayer(1);
                npc->m_Flags.Set(5, false);
                StartCamera(true);
                npc->Func605B94();
                npc->TurnToPlayer();
                NextEventState();
                break;
            case 3:
                if (npc->m_Action.m_IsInterruptible) {
                    NextEventState();
                }
                break;
            default:
                // the player pays the 3,000 bells
                m_ItemCtrl.m_Item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_3_000_BELLS));
                m_ItemCtrl.m_Wrap = 0;
                npc->m_Flags.Set(2, true);
                npc->m_Flags.Set(1, true);
                npc->m_Action.RequestState0(0, g_Unknown8816A4);
                return RESULT_DONE;
            }
            return RESULT_WAIT;
        }
        if (param0 == 2) {
            switch (GetEventState()) {
            case 0: {
                script::TalkSystem* talk = script::ITalkRecept::m_pOwner;
                if (talk != NULL && talk->IsKept()) {
                    talk->RequestQuit(0, false, true);
                }
                NextEventState();
                break;
            }
            case 1: {
                script::TalkSystem* talk = script::ITalkRecept::m_pOwner;
                if (talk != NULL && talk->IsClosed()) {
                    NextEventState();
                }
                break;
            }
            case 2:
                // the player leaves the house for the redecoration
                Func2FC0D0()[FLAG_REDECORATE] = true;
                stage::GetTransitionMgr()->TransitionByEntrance(0, 0, 0, 1, 1);
                NextEventState();
                break;
            }
            return RESULT_WAIT;
        }
        return RESULT_NONE;
    case MODE_REDECORATE:
        if (param0 == 0) {
            nn::math::VEC3 house;
            netgame::GetStructurePosition(&house, SvGetPlayerSaveNo());
            switch (GetEventState()) {
            case 0: {
                // the player stands in front of the house and the music starts
                nn::math::VEC3 position(house.x, house.y, house.z + FdInfo::UNIT_WORLD_SIZE_XF * 2.0f);
                PlayerStartApproachDoorEx(&position, NULL, false, AcPlayer::WALK_KIND_DEFAULT, netgame::PLAYER_NO_MY_NO);
                SoundMgr::SStartHeldSound(STRM_BGM_FLD_CML, 0.0f);
                NextEventState();
                break;
            }
            case 1:
                if (!PlayerIsApproachDoor(netgame::PLAYER_NO_MY_NO)) {
                    NextEventState();
                }
                break;
            case 2:
                npc->Func605B94();
                NextEventState();
                break;
            case 3:
                if (!PlayerIsWaitNpc(netgame::PLAYER_NO_MY_NO)) {
                    NextEventState();
                }
                break;
            case 4: {
                // the house shakes
                RollanDemoCamera& camera = npc->m_Camera;
                camera.m_Offset = VEC3_ZERO;
                camera.m_Timer = 0;
                camera.m_Index = 0;
                camera.m_pUpdate = &RollanDemoCamera::Shake;
                camera::SetTargetInterface(&camera, 0, 1);
                NextEventState();
                break;
            }
            case 5:
                if (!camera::IsInTransition()) {
                    npc->m_Camera.m_IsShaking = true;
                    NextEventState();
                }
                break;
            case 6:
                m_Timer = WALK_FRAMES;
                NextEventState();
                break;
            case 7:
                if (npc->m_Camera.m_IsDone) {
                    NextEventState();
                }
                break;
            case 8:
                camera::EndState();
                NextEventState();
                break;
            case 9:
                if (!camera::IsInTransition()) {
                    NextEventState();
                }
                break;
            case 10: {
                nn::math::VEC3 position = *PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
                position.x += FdInfo::UNIT_WORLD_SIZE_XF;
                PlayerStartApproachDoorEx(&position, NULL, false, AcPlayer::WALK_KIND_DEFAULT, netgame::PLAYER_NO_MY_NO);
                npc->m_Action.RequestState26(0, HumanAnimName::DOOR_OUT_1);
                NextEventState();
                break;
            }
            case 11: {
                if (npc->m_Action.m_IsInterruptible) {
                    NextEventState();
                }
                const math::Angle16 angle =
                    math::Angle16::Atan2(-FdInfo::UNIT_WORLD_SIZE_XF, -FdInfo::UNIT_WORLD_SIZE_HALF_ZF);
                if (!PlayerIsApproachDoor(netgame::PLAYER_NO_MY_NO) && PlayerGetReadyActor(netgame::PLAYER_NO_MY_NO, true) != NULL &&
                    GetPlayerActorAngle() != static_cast<s16>(angle.value)) {
                    PlayerStartWaitNpc(&angle, false, 9, 0, 0);
                }
                break;
            }
            case 12:
                npc->m_HeadCtrl.LookAtMyPlayer(1);
                npc->m_Flags.Set(5, false);
                if (Func2FC0D0()[FLAG_REDECORATE]) {
                    npc->TurnToPlayer();
                    StartCamera(true);
                }
                NextEventState();
                break;
            case 13:
                if (npc->m_Action.m_IsInterruptible) {
                    NextEventState();
                }
                break;
            default:
                Redecorate();
                Func5C4E10(AcNpcSpRollan::s_Params.unknown0);
                npc->m_Action.RequestState0(0, g_Unknown8816A4);
                npc->m_Flags.Set(2, true);
                npc->m_Flags.Set(1, true);
                SvGetCurrentPlayer()->initiative.AddProgress(SvInitiative::InteriorDesign, 1);
                GetCensus()->AddSaharaRedecorations(1);
                return RESULT_DONE;
            }
            return RESULT_WAIT;
        }
        if (param0 == 1) {
            nn::math::VEC3 house;
            netgame::GetStructurePosition(&house, SvGetPlayerSaveNo());
            switch (GetEventState()) {
            case 0: {
                script::TalkSystem* talk = script::ITalkRecept::m_pOwner;
                if (talk != NULL && talk->IsKept()) {
                    talk->RequestQuit(0, false, true);
                }
                NextEventState();
                break;
            }
            case 1: {
                script::TalkSystem* talk = script::ITalkRecept::m_pOwner;
                if (talk != NULL && talk->IsClosed()) {
                    NextEventState();
                }
                break;
            }
            case 2: {
                // she walks away from the house
                nn::math::VEC3 target(house.x, house.y, house.z + FdInfo::UNIT_WORLD_SIZE_XF * 2.0f);
                const s16 angle = 0;
                npc->m_Action.RequestState5(0, &target, &angle, &g_Unknown9547E2, 0, NpcAction::ARRIVE_DISTANCES[0]);
                const math::Angle16 playerAngle = {static_cast<u16>(ANGLE_LEFT)};
                PlayerStartWaitNpc(&playerAngle, false, 9, 0, 0);
                m_Timer = WALK_FRAMES;
                NextEventState();
                break;
            }
            case 3:
            case 5:
                if (m_Timer > 0) {
                    m_Timer--;
                }
                if (npc->m_Action.m_IsInterruptible || m_Timer <= 0) {
                    NextEventState();
                }
                break;
            case 4: {
                AcNpcSpRollan* self = GetRollan();
                nn::math::VEC3 target(self->m_Position.x - FdInfo::UNIT_WORLD_SIZE_XF, self->m_Position.y,
                                      self->m_Position.z);
                const s16 angle = ANGLE_LEFT;
                npc->m_Action.RequestState5(0, &target, &angle, &g_Unknown9547E2, 0, NpcAction::ARRIVE_DISTANCES[0]);
                m_Timer = WALK_FRAMES;
                NextEventState();
                break;
            }
            case 6:
                npc->TurnToPlayer();
                NextEventState();
                break;
            case 7:
                if (npc->m_Action.m_IsInterruptible) {
                    NextEventState();
                }
                break;
            default:
                Func2FC0D0()[FLAG_REDECORATE] = false;
                return RESULT_DONE;
            }
            return RESULT_WAIT;
        }
        return RESULT_NONE;
    default:
        return RESULT_NONE;
    }
    // she waits for the player (MODE_FIRST with 0, the other modes with 1)
    Func2FC0D0()[FLAG_WAITING] = true;
    g_Byte0x951155 = 1;
    if (BsNpcMgr::s_pInstance->m_GuardOwner == NULL) {
        BsNpcMgr::s_pInstance->SetGuardOwner(npc);
    }
    time::SvTimeSetNow(&npc->m_WaitStart);
    return RESULT_DONE;
}

// 0x0020FEF0
s32 AcNpcSpRollan::TalkRecept::vf_0x144(u32* index, u32 param)
{
    switch (m_Mode) {
    case MODE_FIRST:
        switch (param) {
        case 0:
            *index = !m_IsWallpaperUnknown && !m_IsFlooringUnknown ? 1 : 0;
            return RESULT_DONE;
        case 1:
            *index = m_IsWallpaperUnknown && m_IsFlooringUnknown ? 1 : 0;
            return RESULT_DONE;
        }
        break;
    case MODE_WAIT:
        switch (param) {
        case 0:
        case 1:
        case 2:
        case 3:
            *index = 1;
            return RESULT_DONE;
        }
        break;
    case MODE_UNKNOWN_2:
        switch (param) {
        case 0:
            *index = 1;
            return RESULT_DONE;
        case 1:
            *index = 0;
            return RESULT_DONE;
        case 2:
        case 3:
            *index = 1;
            return RESULT_DONE;
        }
        break;
    case MODE_TOO_FAR:
        switch (param) {
        case 0:
            *index = 1;
            return RESULT_DONE;
        case 1:
        case 2:
            *index = 0;
            return RESULT_DONE;
        case 3:
            *index = 1;
            return RESULT_DONE;
        }
        break;
    case MODE_IDLE:
        switch (param) {
        case 0:
            *index = 0;
            return RESULT_DONE;
        case 3:
            *index = 1;
            return RESULT_DONE;
        }
        break;
    case MODE_TIMEOUT:
        switch (param) {
        case 0:
        case 1:
        case 2:
            *index = 1;
            return RESULT_DONE;
        case 3:
            *index = 0;
            return RESULT_DONE;
        }
        break;
    case MODE_HOUSE:
        switch (param) {
        case 1:
            *index = !m_IsWallpaperUnknown && !m_IsFlooringUnknown ? 1 : 0;
            return RESULT_DONE;
        case 2:
            *index = m_IsWallpaperUnknown && m_IsFlooringUnknown ? 1 : 0;
            return RESULT_DONE;
        }
        break;
    case MODE_REDECORATE:
        switch (param) {
        case 0:
            *index = m_IsWallpaperUnknown && m_IsFlooringUnknown ? 0 : 1;
            return RESULT_DONE;
        case 1:
            *index = Func2FC0D0()[FLAG_REDECORATE] ? 0 : 1;
            return RESULT_DONE;
        }
        break;
    }
    return RESULT_NONE;
}

// 0x002100CC
void AcNpcSpRollan::TalkRecept::Redecorate()
{
    SvRoom* room = static_cast<SvRoom*>(Func3180E4(PlayerGetOwnHouse(), 0));
    if (!Func30F704(room->GetWallpaper())) {
        // the old wallpaper goes into the pocket
        SetPocketItemAndNotify(room->GetWallpaper(), 0);
        m_ItemCtrl.m_Item = *room->GetWallpaper();
        m_ItemCtrl.m_Wrap = 0;
    }
    if (!Func30F704(room->GetFlooring())) {
        SetPocketItemAndNotify(room->GetFlooring(), 0);
        m_ItemCtrl.m_Item = *room->GetFlooring();
        m_ItemCtrl.m_Wrap = 0;
    }
    // the chance of her own wallpaper and carpet (GROUP_SAHARAH) in percent
    s32 chance = (hha::GetFengShuiCounts(netgame::PLAYER_NO_MY_NO)->counts[1] +
                  hha::GetFengShuiCounts(netgame::PLAYER_NO_MY_NO)->counts[2]) / 10 + 30;
    // (IsTownState with one test of the conditions)
    const bool hasTownState = netgame::GetNetgameType() != netgame::TYPE_DREAM && g_PlayerWork.own.pPlayer != NULL;
    if (hasTownState && g_Unk954F88 == 6) {
        chance += 50;
    } else if (hasTownState && g_Unk954F88 == 7) {
        chance -= 20;
    } else {
        chance += 10;
    }
    // by the shares of the town groups, or the group of Saharah
    u32 wallpaperGroup = SvFgNameSet::PICK_BY_SHARE;
    u32 flooringGroup = SvFgNameSet::PICK_BY_SHARE;
    if (static_cast<s32>(GetRandom(100)) < chance) {
        wallpaperGroup = item::GROUP_SAHARAH;
    }
    if (static_cast<s32>(GetRandom(100)) < chance) {
        flooringGroup = item::GROUP_SAHARAH;
    }
    {
        // a wallpaper of the group that no room of the house has
        SvFgName item;
        SvFgNameSet set;
        set.AddOfKind(item::KIND_DUMMY_WALL, wallpaperGroup, false);
        for (u8 i = 0; i < 6; i++) {
            const SvRoom* other = static_cast<const SvRoom*>(Func3180E4(PlayerGetOwnHouse(), i));
            if (other->flags.roomSize >= 2 && !other->GetWallpaper()->IsEmpty()) {
                RemoveFgName(&set, other->GetWallpaper());
            }
        }
        Func30031C(&item, 1, &set);
        room->SetWallpaper(item);
    }
    {
        // the same for the carpet
        SvFgName item;
        SvFgNameSet set;
        set.AddOfKind(item::KIND_CARPET, flooringGroup, false);
        for (u8 i = 0; i < 6; i++) {
            const SvRoom* other = static_cast<const SvRoom*>(Func3180E4(PlayerGetOwnHouse(), i));
            if (other->flags.roomSize >= 2 && !other->GetFlooring()->IsEmpty()) {
                RemoveFgName(&set, other->GetFlooring());
            }
        }
        Func30031C(&item, 1, &set);
        room->SetFlooring(item);
    }
}

// 0x002103CC
void AcNpcSpRollan::TalkRecept::vf_0x108(const Event* event)
{
    NpcTalkRecept::vf_0x108(event);
    if ((event->arg & 0xFF0000) == 0x10000) {
        // the target 1: the 3,000 bells
        m_ItemCtrl.m_Item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_3_000_BELLS));
        m_ItemCtrl.m_Wrap = 0;
    }
}

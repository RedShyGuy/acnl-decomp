#pragma once

#include "decomp.h"
#include "Other/dDemoActor.h"
#include "Audio/dAudioObj1.h"
#include "Audio/dAudioObjPlayer.h"
#include "Bs/dBsFtrMgr.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "fgobj/dPlace.h"
#include "collision/dCylinder.h"
#include "field/dFieldTypes.h"
#include "g3d/modelEffect/dModelEffectHandle.h"
#include "isfactory/dTourType.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBitFlag3.h"
#include "Other/dBitFlag50.h"
#include "Other/dBitFlag96.h"
#include "Other/dEmoticonActionEx.h"
#include "Other/dEmoticonId.h"
#include "Other/dFootMark.h"
#include "Other/dObjcBody.h"
#include "Other/dObjcBody_Functor.h"
#include "Other/dSeadParticleHandle.h"
#include "Other/dToolBankExtern.h"
#include "Player/dPlayerAction.h"
#include "Player/dPlayerAnnouncement.h"
#include "Player/dPlayerModel.h"
#include "Player/dPlayerState.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvApi.h"
#include "Player/dPlayerSimpleMessage.h"
#include "Ac/dAcInsectCatcher.h"
#include "Utl/dUtlBase.h"

// RTTI 8AcPlayer @ 0x008CD434
// vtable 0x008F96D8 (vptr 0x008F96E0), offset_to_top 0, 36 entries
// vtable 0x008F9770 (vptr 0x008F9778), offset_to_top -104, 63 entries
// the entry of a player action in the table 0x00843C20 (235 entries of 10 bytes; names are ours)
struct PlayerActionInfo
{
    // the bits of cameraFlags
    enum CameraFlag
    {
        CAMERA_FLAG_UNKNOWN_0 = 1 << 0, // AcPlayer::Func64E4AC leaves the brightness of the model
        CAMERA_FLAG_UNKNOWN_1 = 1 << 1, // Func5C2A38 gives unknown4
        CAMERA_FLAG_UNKNOWN_2 = 1 << 2, // Func5C4E5C
        CAMERA_FLAG_REVERT_UPWARD_TILT = 1 << 3, // the camera tilts back (camera::RevertUpwardTilt)
        CAMERA_FLAG_UPWARD_TILT = 1 << 4,        // the camera may tilt upwards
        CAMERA_FLAG_UNKNOWN_5 = 1 << 5, // Func5C33F0
        CAMERA_FLAG_UNKNOWN_6 = 1 << 6, // PlayerEndDemoAction leaves the action
        CAMERA_FLAG_UNKNOWN_7 = 1 << 7, // a remote player moves to its state with MoveTo, else with WalkTo
    };

    // 0x0 (PrepareDoAction, for the talk poses 1..5) AcPlayer::m_NextAction (>= PLAYER_ACTION_NUM: HIDE; name is ours)
    u8 nextAction;
    u8 interruptAction; // 0x1 PlayerAction::Name that AcPlayer::InterruptAction starts (0 or >= PLAYER_ACTION_NUM: none)
    s8 unknown2;    // 0x2 the target of AcPlayer::m_Unknown848 in percent (AcPlayer::UpdateUnknown848)
    s8 unknown3;    // 0x3 its step in percent (0: ToolBank::s_FloatShadowStep)
    u8 unknown4;    // 0x4 (Func5C2A38; 0xFF: none)
    u8 unknown5;    // 0x5 (low four bits 0..4: the kind of AcPlayer::ApplyMove in Calc; high four bits: TalkPose)
    u8 unknown6;    // 0x6 (bits 0..1: PushKind; bits 2..3: RemoteMove; 3 counts as 0 in both)
    // the low two bits of unknown6: how the collision pushes the player (AcPlayer::ApplyPush, UpdatePushBody; names are
    // ours)
    enum PushKind
    {
        PUSH_KIND_DEFAULT = 0, // pushed when it is the own player
        PUSH_KIND_NONE = 1,    // never pushed
        PUSH_KIND_ALWAYS = 2,  // pushed also as a remote player; UpdatePushBody leaves the body
    };
    // bits 2..3 of unknown6: how a remote player follows its state (AcPlayer::UpdateRemoteMove; names are ours)
    enum RemoteMove
    {
        REMOTE_MOVE_STOP = 0, // stops (and levels its x rotation)
        REMOTE_MOVE_WALK = 1, // walks to the position of the state
        REMOTE_MOVE_NONE = 2, // nothing
    };
    // the high four bits of unknown5: the pose of the action for a talk (PlayerCanStartPoseTalk starts the talk action
    // of the pose; 1..5: Func64EA60 continues the action 18 or calls UpdateArrival; names are ours, after the actions)
    enum TalkPose
    {
        TALK_POSE_NONE = 0,      // (most other actions)
        TALK_POSE_UNKNOWN_1 = 1, // DIVE, IN_HOLE, FTR_HOLD_WAIT, ROD_WAIT, AUTOCAMP_HONK
        TALK_POSE_STAND = 2,     // IDLE, WALK, NET_IDLE, SLEEP, DISAPPEAR ... (TALK)
        TALK_POSE_SIT = 3,       // FTR_CHAIR_SITTING, FG_SITTING, BOAT_SITTING ... (SIT_TALK)
        TALK_POSE_LIE = 4,       // FTR_BED_SLEEP (LIE_TALK)
        TALK_POSE_SWIM = 5,      // SWIM_SLOW, SWIM_FAST, SWIM_SLEEP (SWIM_TALK)
        TALK_POSE_UNKNOWN_6 = 6, // the talks, doors, transactions, ROD_CATCH ...
    };
    // the values of cameraPosition: where AcPlayer::GetCameraPosition puts AcPlayer::s_CameraPosition
    enum CameraPosition
    {
        CAMERA_POSITION_DEFAULT = 0, // the position, raised by AcPlayer::m_Unknown1538 (also for 3)
        CAMERA_POSITION_MAP = 1,     // m_MapPositionF
        CAMERA_POSITION_KEEP = 2,    // unchanged
    };
    u8 canTurnHead : 1;     // 0x7 bit 0: AcPlayer::SetHeadTarget turns the head
    // bit 1: for the controlled player, m_PrevRotation (the direction of the movement) follows m_Rotation; without
    // it the player moves on in the old direction (jumping, picking up, digging ...; a remote player always takes
    // the rotation; name is ours)
    u8 prevRotationFollows : 1;
    u8 unknown7_2 : 1;
    // bit 3: AcPlayer::UpdateOwnState does not take the position, the rotation and the movement into the state (the
    // actions at a unit: picking up, digging, the axe, the chair standing up ...; name is ours)
    u8 isStateHeld : 1;
    u8 cameraPosition : 2;  //     bits 4..5: CameraPosition
    u8 toolVisibility : 2;  //     bits 6..7: ToolVisibility (PrepareDoAction, the own player)
    // the values of toolVisibility: the tool in the hand at the begin of the action (names are ours)
    enum ToolVisibility
    {
        TOOL_VISIBILITY_KEEP = 0,              // unchanged
        TOOL_VISIBILITY_HIDE = 1,              // hidden (AcPlayer::SetToolScale 0)
        TOOL_VISIBILITY_SHOW = 2,              // shown, unless the talk pose is TALK_POSE_UNKNOWN_6
        TOOL_VISIBILITY_HIDE_IN_DIALOG = 3,    // hidden with PlayerState::FLAG2_DIALOG, else shown
    };
    u8 cameraFlags; // 0x8 CameraFlag (name is ours)
    // the bits of flags (names are ours)
    enum Flag
    {
        FLAG_UNKNOWN_5 = 1 << 5, // AcPlayer::CalcAction: m_Unknown1538 follows the chair distance of the state
        FLAG_UNKNOWN_7 = 1 << 7, // PlayerMakeStartState: a player of another console in the same stage gets the state
    };
    u8 flags; // 0x9 Flag (bit 6: see BsMenuMgr::CanOpenMenuThink)
};
ASSERT_SIZE(PlayerActionInfo, 10);

// the number of player actions (entries of the table)
const u32 PLAYER_ACTION_NUM = 235;

// the table of the actions (dAcPlayerActionInfo.cpp; name is ours)
extern const PlayerActionInfo s_PlayerActionInfos[PLAYER_ACTION_NUM];
// the table entry of an action (NULL for an invalid action; name is ours; called in the original)
DECOMP_NOINLINE const PlayerActionInfo* GetPlayerActionInfo(u8 action); // 0x0064FE68

// (constants of the player code in .rodata; name after the address while the meaning is unknown)
extern const f32 PLAYER_CONST_887A84; // 5.0 (UpdateEatItem: the highest offset of the eaten item)
extern const s32 PLAYER_CONST_887B64; // 54 (RequestShobon)
extern const f32 PLAYER_CONST_887CE4; // 0.375 (Func65234C)
extern const f32 PLAYER_CONST_887A54; // 13.0 (Func65234C)
extern const f32 PLAYER_CONST_887884; // 3.2 (UpdateWalk: the animation speed after Func65E580)
extern const u16 PLAYER_CONST_8878B0; // 2200 (UpdateWalk: half the step of the turn)
extern const u32 PLAYER_CONST_887924; // 14 (BeginJump: twice the frames before the jump from a stand)
extern const u32 PLAYER_CONST_887928; // 12 (BeginJump: twice the blend frames from a stand)
extern const u32 PLAYER_CONST_88792C; // 6 (BeginJump: twice the blend frames from a run)
extern const f32 PLAYER_CONST_887930; // -0.45 (UpdateJump: half the gravity)
extern const u32 PLAYER_CONST_887934; // 30 (UpdateJump: twice the frames of the jump)
extern const u32 PLAYER_CONST_887938; // 42 (UpdateJump: twice the frames of the long jump)
extern const f32 PLAYER_CONST_88793C; // 0.15 (UpdateJump: the slowing in the water)
extern const f32 PLAYER_CONST_887940; // 0.08 (UpdateSwimFast: the height of the water surface)
extern const f32 PLAYER_CONST_88794C; // 0.13 (DriftWithCurrent: the speed of the current, times 5)
extern const f32 PLAYER_CONST_887950; // 22.0 (TryStartJellySting: the radius around the point)
extern const f32 PLAYER_CONST_887958; // 0.42 (UpdateSwimFast: half the speed of a stroke)
extern const u32 PLAYER_CONST_887964; // 50 (UpdateSwimFast)
extern const u32 PLAYER_CONST_887968; // 26 (UpdateSwimFast)
extern const u32 PLAYER_CONST_88796C; // 46 (UpdateSwimFast)
extern const s32 PLAYER_CONST_8879B8; // 700 (UpdateSwimFast, UpdateDiveBegin: twice the step of the turn)
extern const u32 PLAYER_CONST_8879AC; // 30 (UpdateDiveBegin: the frames before the end of the dive animation)
extern const u32 PLAYER_CONST_887A40; // 13 (UpdateDiveBegin: the frame of the splash)
extern const f32 PLAYER_CONST_887A44; // 12.0 (UpdateDiveBegin: the distance of the splash in front of the player)
extern const u32 PLAYER_CONST_887A48; // 36 (UpdateDiveRiseEffects: the frames before the end of SWIM_UP_1 with the splash)
extern const u32 PLAYER_CONST_8879B0; // 30 (BeginDiveEnd: m_UnknownB2E)
extern const u32 PLAYER_CONST_887920; // 12 (BeginGoSwim: twice the blend frames of SWIM_INTO_1)
extern const u32 PLAYER_CONST_88791C; // 2 (BeginGoSwimFail: twice the blend frames of SWIM_FAIL_INTO_1)
extern const u32 PLAYER_CONST_887CB4; // 12 (PlayerStartShockedAfterShot: the delay of the emoticon)
extern const u32 PLAYER_CONST_887ABC; // 12 (PlayerRequestAnnouncement & co.: PlayerAnnouncement::waitFrames)
extern const f32 PLAYER_CONST_887AC0; // 0.26 (STAR_PRAY: the scale of ChaseRotationY)
extern const u32 PLAYER_CONST_887AC4; // 6 (PlayerStartShockedAtHoneycomb: the delay of the emoticon)
extern const u32 PLAYER_CONST_887AC8; // 5 (PlayerStartShockedAtHoneycomb: its duration)
extern const u32 PLAYER_CONST_887ACC; // 5 (CRACKER_SETOFF: the frames after the shot until ACTION_FLAG_UNKNOWN_16)
extern const f32 PLAYER_CONST_887AB8; // 28.0 (UpdateMegaphoneFail: the frame of StartIdleOrRetrieveTool)
extern const f32 PLAYER_CONST_887AA8; // 0.35 (UpdateSlingshotShoot/End: the scale of the turn)
extern const u32 PLAYER_CONST_887944; // 86 (UpdateLeaveWater: the distance over which the player rises from the water,
                                      // with half a unit)
// (globals of another file of the player that its static initializer computes from the size of a unit; the action
// functions read them; names are ours)
// BeginExitConnectionWalk: how far the player starts behind the end of the walk on the AutoCamp stages
extern f32 g_ExitWalkDistanceAutoCamp;
// UpdateLeaveWater: closer than this to the shore the splash starts
extern f32 g_LeaveWaterSplashDistance;
extern f32 g_Unknown954F94; // (nothing reads it in code.bin)
extern const u32 PLAYER_CONST_8879BC; // 10 (UpdateGoSwim: the frame of the splash)
extern const f32 PLAYER_CONST_887A28; // 5.0 (UpdateDoorExit: the morph frames of the door animations)
extern const u32 PLAYER_CONST_8878C0; // 12 (BeginNetSlip: m_Unknown5BA[3])
extern const f32 PLAYER_CONST_8878C4; // 0.52 (UpdateNetSlip: the step of the speed)
extern const f32 PLAYER_CONST_8878C8; // 12.0 (UpdateNetSwing: the radius of the net for insects, times 0.8)
extern const f32 PLAYER_CONST_8878CC; // 75.0 (UpdateNetSwing: degrees from the front for Catch)
extern const f32 PLAYER_CONST_8878F8; // -20.0 (UpdateNetSwing: the height of the tool body below the net)
extern const f32 PLAYER_CONST_8878FC; // 15.0 (UpdateNetSwing: the height of the tool body)
extern const f32 PLAYER_CONST_887900; // 12.0 (UpdateNetSwing: the radius of the tool body)
// ENTER_CONNECTION_WALK: the frames until the stage changes on ENTER_DOWNTOWN (else 30), the frames of the fade out and
// the frames before it in a museum exhibition room and elsewhere
extern const u32 PLAYER_CONST_887D0C; // 42
extern const u32 PLAYER_CONST_887D08; // 15 (EndAnnouncement: the frames of EndFanfares)
extern const u32 PLAYER_CONST_887CD0; // 15
extern const u32 PLAYER_CONST_887CCC; // 10
// EXIT_CONNECTION_STAIR_UP/_DOWN: the frame of the animation from which the player fades in, and the frames of the fade
// DOOR_EXIT_BEGIN/_WAIT: m_Unknown1548 and m_Unknown154C
extern const f32 PLAYER_CONST_8879C4; // -4.0
// EXIT_CONNECTION_WALK: m_Unknown5BA[5] at the start; the distance behind the end of the walk where EXIT_CONNECTION_RUN
// of the own player starts; the fade in (frames of m_EatLerp, m_Unknown5BA[4]) in a museum exhibition room and elsewhere
extern const u32 PLAYER_CONST_887C44; // 0
extern const u32 PLAYER_CONST_887C40; // 32 (BeginExitConnectionRun: m_Unknown5BA[5] of the own player)
extern const f32 PLAYER_CONST_887D10; // 256.0
extern const u32 PLAYER_CONST_887CD8; // 18
extern const u32 PLAYER_CONST_887CD4; // 10
extern const u32 PLAYER_CONST_887CC8; // 18
extern const u32 PLAYER_CONST_887CC4; // 10
extern const u32 PLAYER_CONST_887CDC; // 0
extern const u32 PLAYER_CONST_887CE0; // 30
extern const u32 PLAYER_CONST_887CC0; // 15
extern const u32 PLAYER_CONST_887CBC; // 0
extern const f32 PLAYER_CONST_887D14; // 336.0 (EXIT_CONNECTION_RUN: the distance that is run in 90 frames of scale)
extern const u32 PLAYER_CONST_887D18; // 4 (UpdateTalk: the divisor of the head)
extern const u32 PLAYER_CONST_887D1C; // 3 (UpdateTalk: the return divisor of the head)
extern const f32 PLAYER_CONST_887A30; // 0 (GetHandItemOffset)
extern const f32 PLAYER_CONST_887A34; // -2
extern const f32 PLAYER_CONST_887868; // 32 (GetCampingCarHonkPosition)
extern const f32 PLAYER_CONST_88786C; // 80 (GetCampingCarHonkPosition: the range of the honk)
extern const f32 PLAYER_CONST_887A2C; // -4 (GetShowItemOffset: y)
extern const f32 PLAYER_CONST_887A38; // 6
extern const f32 PLAYER_CONST_887A3C; // 13 (FindDiveSpot: the distance to a dive spot)
// (UpdateDive: the speeds and frames of a stroke; the second of each pair with m_UnknownA92 at PLAYER_CONST_887A64 or less)
extern const f32 PLAYER_CONST_887980; // 0.4
extern const f32 PLAYER_CONST_887984; // 1.0
extern const f32 PLAYER_CONST_887988; // 1.6
extern const f32 PLAYER_CONST_88798C; // 1.6
extern const u32 PLAYER_CONST_887990; // 2
extern const u32 PLAYER_CONST_887994; // 4
extern const u32 PLAYER_CONST_887998; // 4
extern const u32 PLAYER_CONST_88799C; // 8
extern const u32 PLAYER_CONST_8879A0; // 29
extern const u32 PLAYER_CONST_8879A4; // 18
extern const f32 PLAYER_CONST_8879A8; // 0.24 (the step of SetTargetSpeed)
extern const u32 PLAYER_CONST_887A64; // 90
extern const u32 PLAYER_CONST_887A58; // 210 (BeginDive: the start of m_UnknownA92)
extern const s32 PLAYER_CONST_887A5C; // 5 (StartSwimLimitParticle: the interval at m_UnknownA92 0)
extern const s32 PLAYER_CONST_887A60; // 50 (StartSwimLimitParticle: the interval at the start)
extern const f32 PLAYER_CONST_8878BC; // -2.0 (UpdateThrowInsectfish: added to the height of the shown position the head looks at)
extern const u32 PLAYER_CONST_8879B4; // 30 (BeginDiveEnd: m_UnknownB30)
extern const u32 PLAYER_CONST_887970; // 90 (UpdateDiveEnd: twice the limit of m_UnknownB2C)
extern const f32 PLAYER_CONST_887880; // 0.97
extern const f32 PLAYER_CONST_88789C; // 0.3 (UpdateIdle: the deceleration)
extern const u32 PLAYER_CONST_887CFC; // 2 (UpdateBarberChangeAppearance: the frame where the old hair goes)
extern const f32 PLAYER_CONST_887A68; // 2.0 (BeginHammerBegin: the distance to the side of the hammer body)
extern const f32 PLAYER_CONST_887A6C; // 17.0 (BeginHammerBegin: the distance to the front of the hammer body)
extern const f32 PLAYER_CONST_887A70; // 12.0 (BeginHammerBegin: the radius of the hammer body)
extern const f32 PLAYER_CONST_887A74; // 5.0 (UpdateStruggle: the weight of the circle pad)
extern const f32 PLAYER_CONST_887A78; // 6.0 (UpdateStruggle: the weight of a button)
extern const f32 PLAYER_CONST_887A7C; // 1.2 (UpdateStruggle)
extern const f32 PLAYER_CONST_887A80; // 0.5 (UpdateStruggle: the step of the animation speed)
extern const s32 PLAYER_CONST_887B48; // 45 (BeginExitHole: the fade of FadeFieldMusicKind17)
extern const u32 PLAYER_CONST_887A50; // 10 (BeginEmoticon: m_Unknown5BA[5] for EMOTICON_SHRUNK_FUNK_SHUFFLE)
extern const f32 PLAYER_CONST_887870; // 0.4 (BeginBeans, AutoCamp: the figure velocity scale of the beans)
extern const f32 PLAYER_CONST_887874; // 0.4 (BeginBeans, AutoCamp: the directional velocity scale of the beans)
extern const f32 PLAYER_CONST_887878; // 0.25 (BeanCallbackAutoCamp: the figure velocity scale)
extern const f32 PLAYER_CONST_88787C; // 0.25 (BeanCallbackAutoCamp: the directional velocity scale)
extern const s32 PLAYER_CONST_887B68; // 0 (StartFanfareComplete: the delay)
extern const f32 PLAYER_CONST_887B6C; // 16.0 (BeanHit: the radius around an actor that a bean hits)
extern const s32 PLAYER_CONST_887B70; // 45 (FadeCoffeeMusic: the fade of the cafe music)
extern const f32 PLAYER_CONST_887B74; // 15.0 (PutToolLightEffect: x of the axe, taking out)
extern const f32 PLAYER_CONST_887B78; // -11.0 (PutToolLightEffect: y of the axe, taking out)
extern const f32 PLAYER_CONST_887B7C; // 9.0 (PutToolLightEffect: z of the axe, taking out)
extern const f32 PLAYER_CONST_887B80; // 15.0 (PutToolLightEffect: x of the axe, putting away)
extern const f32 PLAYER_CONST_887B84; // -11.0 (PutToolLightEffect: y of the axe, putting away)
extern const f32 PLAYER_CONST_887B88; // 15.0 (PutToolLightEffect: z of the axe, putting away)
extern const f32 PLAYER_CONST_887B8C; // 15.0 (PutToolLightEffect: x of the shovel, taking out)
extern const f32 PLAYER_CONST_887B90; // -11.0 (PutToolLightEffect: y of the shovel, taking out)
extern const f32 PLAYER_CONST_887B94; // 10.0 (PutToolLightEffect: z of the shovel, taking out)
extern const f32 PLAYER_CONST_887B98; // 10.0 (PutToolLightEffect: x of the shovel, putting away)
extern const f32 PLAYER_CONST_887B9C; // 8.0 (PutToolLightEffect: y of the shovel, putting away)
extern const f32 PLAYER_CONST_887BA0; // 28.0 (PutToolLightEffect: z of the shovel, putting away)
extern const f32 PLAYER_CONST_887BA4; // 15.0 (PutToolLightEffect: x of the can, taking out)
extern const f32 PLAYER_CONST_887BA8; // -10.0 (PutToolLightEffect: y of the can, taking out)
extern const f32 PLAYER_CONST_887BAC; // 4.0 (PutToolLightEffect: z of the can, taking out)
extern const f32 PLAYER_CONST_887BB0; // 0.0 (PutToolLightEffect: x of the can, putting away)
extern const f32 PLAYER_CONST_887BB4; // -15.0 (PutToolLightEffect: y of the can, putting away)
extern const f32 PLAYER_CONST_887BB8; // 15.0 (PutToolLightEffect: z of the can, putting away)
extern const f32 PLAYER_CONST_887BBC; // 15.0 (PutToolLightEffect: x of the rod, taking out)
extern const f32 PLAYER_CONST_887BC0; // -6.0 (PutToolLightEffect: y of the rod, taking out)
extern const f32 PLAYER_CONST_887BC4; // 26.0 (PutToolLightEffect: z of the rod, taking out)
extern const f32 PLAYER_CONST_887BC8; // 15.0 (PutToolLightEffect: x of the rod, putting away)
extern const f32 PLAYER_CONST_887BCC; // -7.0 (PutToolLightEffect: y of the rod, putting away)
extern const f32 PLAYER_CONST_887BD0; // 10.0 (PutToolLightEffect: z of the rod, putting away)
extern const f32 PLAYER_CONST_887BD4; // 5.0 (PutToolLightEffect: x of the net, taking out)
extern const f32 PLAYER_CONST_887BD8; // -9.0 (PutToolLightEffect: y of the net, taking out)
extern const f32 PLAYER_CONST_887BDC; // 28.0 (PutToolLightEffect: z of the net, taking out)
extern const f32 PLAYER_CONST_887BE0; // 5.0 (PutToolLightEffect: x of the net, putting away)
extern const f32 PLAYER_CONST_887BE4; // -13.0 (PutToolLightEffect: y of the net, putting away)
extern const f32 PLAYER_CONST_887BE8; // 16.0 (PutToolLightEffect: z of the net, putting away)
extern const f32 PLAYER_CONST_887BEC; // 6.0 (PutToolLightEffect: x of the slingshot, taking out)
extern const f32 PLAYER_CONST_887BF0; // -8.0 (PutToolLightEffect: y of the slingshot, taking out)
extern const f32 PLAYER_CONST_887BF4; // -10.0 (PutToolLightEffect: z of the slingshot, taking out)
extern const f32 PLAYER_CONST_887BF8; // -20.0 (PutToolLightEffect: x of the slingshot, putting away)
extern const f32 PLAYER_CONST_887BFC; // 0.0 (PutToolLightEffect: y of the slingshot, putting away)
extern const f32 PLAYER_CONST_887C00; // -15.0 (PutToolLightEffect: z of the slingshot, putting away)
extern const f32 PLAYER_CONST_887AD8; // 40.0 (PutDownEffects: the distance of the track)
extern const f32 PLAYER_CONST_887AD0; // 15.0 (UpdateTumbleTimer: the seconds at least)
extern const f32 PLAYER_CONST_887AD4; // 10.0 (UpdateTumbleTimer: the random seconds)
extern const f32 PLAYER_CONST_887ADC; // 8.0 (PutDownEffects: the distance of the effect)
extern const f32 PLAYER_CONST_887898; // 0.8
extern const f32 PLAYER_CONST_887954; // 1.3
extern const f32 PLAYER_CONST_88795C; // 0.965
extern const u32 PLAYER_CONST_887C4C; // 8
extern const f32 PLAYER_CONST_887C48; // 5.0 (GetUnitTiltAngle: the base tilt in degrees)
extern const f32 PLAYER_CONST_887A4C; // 12.0 (BeginChairSitTurn: twice the morph frames of the arms)
extern const s32 PLAYER_CONST_887C04; // 4 (UpdatePutawayHeldItemTalk: the frame the tool starts to shrink back)
extern const s32 PLAYER_CONST_887C08; // 4 (UpdatePutawayHeldItemTalk: the frames the tool grows back)
// (UpdateDigOutItem: the offset of the light of a dug up golden or silver tool from the left hand)
extern const f32 PLAYER_CONST_887C0C; // 8
extern const f32 PLAYER_CONST_887C10; // 16
extern const f32 PLAYER_CONST_887C14; // 0
extern const f32 PLAYER_CONST_887C18; // 0
extern const u32 PLAYER_CONST_887A90; // 22 (BeginFtrBedStandup)
// the interval of the swim ripple in frames at speed 0 and at the swim speed Func67C968 (PutSwimRipple)
extern const s32 SWIM_RIPPLE_INTERVAL_FAST; // 5
extern const s32 SWIM_RIPPLE_INTERVAL_SLOW; // 14
// the depth of the player below the water surface from which UpdateAnimEffects puts the swim ripple (name is ours)
extern const f32 SWIM_RIPPLE_MIN_DEPTH; // 30
// the slingshot (ShootSlingshot, GetSlingshotAim)
extern const u32 SLINGSHOT_SPEED;          // 10 (the speed of a shot)
extern const u32 SLINGSHOT_SHOT_RADIUS;    // 3 (the radius of a shot; its center lies this much lower; a target may
                                           // lie this much behind the start)
extern const u32 SLINGSHOT_FAN_DEGREES;    // 7 (the turn of the outer shots of a golden slingshot)
extern const f32 SLINGSHOT_SILVER_SPACING; // 6.0 (the distance of the two shots of a silver slingshot)
extern const f32 SLINGSHOT_RANGE;          // 240.0 (a shot stops this far from the player)
extern const f32 SLINGSHOT_TARGET_WIDTH;   // 8.0 (a target lies this close sideways)
extern const u32 SLINGSHOT_AIM_MIN_DEGREES; // 0
extern const u32 SLINGSHOT_AIM_MAX_DEGREES; // 45
const f32 SLINGSHOT_START_DISTANCE = 6.0f;
const f32 SLINGSHOT_START_HEIGHT = 28.0f;
const s32 SLINGSHOT_TARGET_NUM = 8;
// (game code, not decompiled) the position of target index of the slingshot (on stage 0 from a function of a module, on
// stage 113 from another object; NULL: none; name is ours)
const nn::math::VEC3* GetSlingshotTarget(s32 index, u8 playerNo); // 0x001F9168
// the turn of PARTICLE_CGU_INS_ZOOM in degrees (UpdateInsectZoom)
extern const f32 INSECT_ZOOM_ROTATE_X; // -130.0
extern const f32 INSECT_ZOOM_ROTATE_Y; // -125.0
extern const f32 INSECT_ZOOM_ROTATE_Z; // -100.0
// UpdateAxeHit: after this frame the player alone (not on bees) can leave the hit by input (TryInterruptByInput)
extern const f32 AXE_HIT_INTERRUPT_FRAME; // 16.0
// UpdateAxeBounce: the spark on a tree or a rock (PARTICLE_CG_SCP_SPARKSTAR) at this offset from the player, turned
// with the player, and its rotation in degrees (y added to the rotation of the player)
extern const f32 AXE_SPARK_OFFSET_X; // 0.0
extern const f32 AXE_SPARK_OFFSET_Y; // 16.0
extern const f32 AXE_SPARK_OFFSET_Z; // 24.0
extern const s32 AXE_SPARK_ROTATE_X; // 0
extern const s32 AXE_SPARK_ROTATE_Y; // 0
extern const s32 AXE_SPARK_ROTATE_Z; // 0
// UpdateScoopHit: the same for the spark of the shovel on a hard object
extern const f32 SCOOP_SPARK_OFFSET_X; // 0.0
extern const f32 SCOOP_SPARK_OFFSET_Y; // 5.0
extern const f32 SCOOP_SPARK_OFFSET_Z; // 32.0
extern const s32 SCOOP_SPARK_ROTATE_X; // 0
extern const s32 SCOOP_SPARK_ROTATE_Y; // 0
extern const s32 SCOOP_SPARK_ROTATE_Z; // 0
extern const f32 PLAYER_CONST_8878B4; // 4.0 (SHAKE_TREE_MAIN: the frame of the shake)
extern const f32 PLAYER_CONST_8439E4; // 16.0 (GetPositionAwayFromTalkNpc)
extern const f32 PLAYER_CONST_8439E8; // 15.0
extern const u32 PLAYER_CONST_887A8C; // 10 (UpdateFtrBedStandup: the frame from which the player moves off the bed)
extern const u32 PLAYER_CONST_887C50; // 6
extern const u32 PLAYER_CONST_887C54; // 30 (UpdateDiveCatch: the frame of SWIM_GET_1 that starts the camera)
extern const f32 PLAYER_CONST_887C2C; // 0.0 (UpdateChangeOutfit: the frame of the sound)
extern const f32 PLAYER_CONST_887C34; // 13.0 (IsOutsideCameraView: half the width of the box in units)
extern const f32 PLAYER_CONST_887C38; // 7.0 (IsOutsideCameraView: the far limit in z in units)
extern const f32 PLAYER_CONST_887C3C; // -20.5 (IsOutsideCameraView: the near limit in z in units)
extern const f32 PLAYER_CONST_887C30; // 9.0 (UpdateChangeOutfit: the frame of the new appearance)
extern const u32 PLAYER_CONST_887C58; // 23 (UpdateChangeOutfit: the frame of the early end)
extern const u32 PLAYER_CONST_887C5C; // 14 (UpdateChangeOutfit: the frame of EndByMode at the early end)
extern const f32 PLAYER_CONST_887CB8; // 4.0 (GetSitdownOffset: the offset outside of the auto camp and the outdoors)
extern const u32 PLAYER_CONST_887AE0; // 6 (CheckStartActions: the argument of Func4DED78)
// BOAT_SIT_DOWN: the frames / gravity of the jump onto the step of the boat, the frames of the move from the step to
// the seat, the frames of the turn and the gravity / frames of the jump onto the seat
extern const u32 PLAYER_CONST_887AE4; // 16
extern const f32 PLAYER_CONST_887AE8; // -0.4
extern const u32 PLAYER_CONST_887AEC; // 14
extern const u32 PLAYER_CONST_887AF0; // 29
extern const f32 PLAYER_CONST_887AF4; // -0.25
extern const u32 PLAYER_CONST_887AF8; // 13
// BOAT_GET_UP: the frames of the move to the step (seats 0 and 2) / of standing up (seats 1 and 3); the gravity and the
// frames of the jump out of the boat from the step (seats 0 and 2) / from the seat
extern const u32 PLAYER_CONST_887AFC; // 18
extern const u32 PLAYER_CONST_887B08; // 24
extern const f32 PLAYER_CONST_887B04; // -0.55
extern const u32 PLAYER_CONST_887B00; // 16
extern const f32 PLAYER_CONST_887B10; // -0.6
extern const u32 PLAYER_CONST_887B0C; // 14
// the step of BOAT_GET_UP (GetBoatGetUpStepPosition: x and z of the seats 0 and 2; seats 1 and 3: the seat itself)
extern const f32 PLAYER_CONST_887B24; // 6.0
extern const f32 PLAYER_CONST_887B3C; // 16.0
extern const f32 PLAYER_CONST_887B28; // 20.0
extern const f32 PLAYER_CONST_887B40; // -28.0
// the place on the boat to step on before the seat (GetBoatStepPosition: y; x and z of the seats 0 and 2; seats 1
// and 3 have none)
extern const f32 PLAYER_CONST_887B14; // 0.0
extern const f32 PLAYER_CONST_887B1C; // 8.0
extern const f32 PLAYER_CONST_887B34; // 16.0
extern const f32 PLAYER_CONST_887B20; // 20.0
extern const f32 PLAYER_CONST_887B38; // -28.0
// the offsets of the place in front of the boat for the seats 0..3 (GetBoatDockPosition)
extern const f32 PLAYER_CONST_887B18; // 76.0
extern const f32 PLAYER_CONST_887B2C; // 59.0
extern const f32 PLAYER_CONST_887B30; // 42.5
extern const f32 PLAYER_CONST_887B44; // 26.0
extern const u32 PLAYER_CONST_887D04; // 70 (RequestCoffeeMusic: the fade)
extern const u32 PLAYER_CONST_887960; // 6 (BeginSwimFast: twice the frames of the first stroke)
extern const u32 PLAYER_CONST_8878A4; // 20 (BeginSlide: twice the frames of the slide)
extern const u16 PLAYER_CONST_8878A8; // 0x0D00 (BeginSlide: half the step of the turn)
extern const f32 PLAYER_CONST_8878A0; // 0.31 (BeginSlide: the braking)
extern const f32 PLAYER_CONST_887B50; // 10.0 (TryStartJellySting: x of the point in the head bone)
extern const f32 PLAYER_CONST_887B54; // 0.0 (TryStartJellySting: y of the point)
extern const f32 PLAYER_CONST_887B58; // 0.0 (TryStartJellySting: z of the point)
extern const f32 PLAYER_CONST_887B5C; // 6.0 (UpdateTumble: the frame at which a drink is spilled)
extern const u32 PLAYER_CONST_887B60; // 90 (BeginThink: m_Unknown5BA[3])
extern const f32 PLAYER_CONST_8878AC; // 1.8 (BeginWaitNpc: the speed of GetWalkAnimSpeed)
extern const f32 PLAYER_CONST_8879C0; // 5.0 (UpdateDoorEnter: an argument of the door animation)
// the chances in percent that an egg gives a winning ticket and a grand prize ticket (the rest: candy; buried, tree
// and rock eggs, then the other eggs)
extern const u32 PLAYER_CONST_887CE8; // 5 (PlayerIsPaymentAnnouncementDone: the frames to wait)
extern const u32 PLAYER_CONST_887CEC; // 30
extern const u32 PLAYER_CONST_887CF0; // 10
extern const u32 PLAYER_CONST_887CF4; // 30
extern const u32 PLAYER_CONST_887CF8; // 10
extern const s32 PLAYER_CONST_887C60; // 3500 (UpdateSwimSlow: the lean per stick strength)
extern const s32 PLAYER_CONST_887C64; // 120 (UpdateSwimSlow: the step of the lean)
extern const s32 PLAYER_CONST_887C68; // 777 (UpdateSwimSlow: the step of the turn)
extern const f32 PLAYER_CONST_887C6C; // 0.85 (UpdateSwimSlow: the speed)
extern const f32 PLAYER_CONST_887C70; // 0.04 (UpdateSwimSlow: the acceleration during the stroke)
extern const u32 PLAYER_CONST_887C74; // 0 (UpdateSwimSlow: the first frame of the stroke)
extern const u32 PLAYER_CONST_887C78; // 12 (UpdateSwimSlow: the last frame of the stroke)
extern const f32 PLAYER_CONST_887C7C; // 0.45 (UpdateSwimSlow: the speed factor outside the stroke)
extern const f32 PLAYER_CONST_887C80; // 0.01 (UpdateSwimSlow: the acceleration outside the stroke)
extern const f32 PLAYER_CONST_887914; // 27.0 (UpdateRaiseWateringCan: the first frame of the water)
extern const f32 PLAYER_CONST_887894; // 0.4 (SetMoveTargetSpeed: the step of walking)
extern const f32 PLAYER_CONST_887890; // 0.32 (GetWalkAnimSpeed: the speed of the walking animation at rest)
extern const f32 PLAYER_CONST_887888; // 1.05 (GetWalkAnimSpeed: the factor of the speed of the walking animation)
extern const f32 PLAYER_CONST_88788C; // 0.01 (SetMoveTargetSpeed: half the least speed while the circle pad is used)
extern const f32 PLAYER_CONST_8878F4; // 0.25 (SetMoveTargetSpeed: the factor of kind 5)
extern const f32 PLAYER_CONST_887910; // 0.4 (SetMoveTargetSpeed: the factor of kind 6)
extern const f32 PLAYER_CONST_887D34; // 1.0 (SetMoveTargetSpeed: the factor of the slope)
extern const u32 PLAYER_CONST_887918; // 5 (UpdateRaiseWateringCan: the frames between the waterings)
extern const s32 PLAYER_CONST_846004; // 20 (MoveTo: the difference of the angle for the turning animations)

// (helpers of the player code; names are ours)
// the players are in the dream town (netgame::TYPE_DREAM)
bool IsDreamNetgame(); // 0x0064D0B8
// the angle around y from from to to (the difference is normalized first; ModuleIndoor imports it)
math::Angle16 CalcAngleYNormalized(const nn::math::VEC3* from, const nn::math::VEC3* to); // 0x0064D740
// position steps towards target in x and z (ssys::ma::ChaseScale of the distance with scale, at most half a unit); true
// when it reached target (then position is target)
bool ChasePositionXZ(nn::math::VEC3* position, const nn::math::VEC3* target, f32 scale); // 0x0064D79C
// the item is an umbrella or a parasol (item::PARAM_KIND_UMBRELLA; name is ours)
bool IsUmbrella(const SvFgName* item); // 0x0064D8E8
// position is below the water surface of attribute 2 of the field (GetAttribute95E93EAt) where the ground height is 0
// (name after the address)
bool Func64E7D8(const nn::math::VEC3& position); // 0x0064E7D8
// TourData::m_Unknown1D of the current tour (0 without a tour)
u8 GetTourUnknown1D(); // 0x0064E838
// the item of the unit x, z of the current field (NULL without a field)
DECOMP_NOINLINE const SvFgName* GetCurrentFieldFg(s32 x, s32 z, u8 layer); // 0x00650C18
// position lies within the limits of the field (Func6F97EC; a negative limit is none) on attribute part
// FdInfo::IsPart95E93E2, with needFlat also at the height 0
bool IsValidGroundPosition(const nn::math::VEC3* position, bool needFlat); // 0x0068DDF0
// IsValidGroundPosition for center and eight points on the circle around it
bool IsValidGroundCircle(const nn::math::VEC3* center, bool needFlat, f32 radius); // 0x0064F998
// the fg object at the unit of position on layer (NULL without a field)
const SvFgName* GetFgAtPosition(const nn::math::VEC3* position, u8 layer); // 0x00650BD0
// the structure actor at the unit of the structure (NULL when it has no position or BsStrcMgr is not ready)
Actor* FindStrcOfStructure(u32 structure); // 0x00650C4C
// the structure actor at the unit x, z (NULL when BsStrcMgr is not ready)
Actor* FindStrcAtUnit(s32 x, s32 z); // 0x00650CBC
// item goes into the pockets of player (with SvGetNetPlayer; on a tour TourResult::IsTourItem decides the last argument of
// Func2BFDE0); false without the player
bool PutIntoPockets(const SvFgName* item, netgame::PlayerNo player); // 0x0064FAF0
// the appearance of the player (NULL without one)
SvPlayerAppearance* GetNetPlayerAppearance(netgame::PlayerNo player); // 0x006520C4
// the current tour has the type and the tour (TourData::m_Tour; TourData::TOUR_ANY: any tour of the type)
DECOMP_NOINLINE bool IsCurrentTour(isfactory::TourType type, s32 tour); // 0x0064FB40
// the weather is WEATHER_CLEAR or WEATHER_LIGHT_CLOUDS
bool IsWeatherClearOrLightClouds(); // 0x0064FB94
// the weather is WEATHER_RAIN or WEATHER_HEAVY_RAIN
bool IsWeatherRain(); // 0x0064FBB4

class AcPlayer : public ::UtlBase<DemoActor>, public ::PlayerSimpleMessage
{
public:
    // a position of the action data in quarters of a world unit (Set: rounded towards zero)
    class ActionPosition : public PlayerAction::CompactXZ
    {
    public:
        // 0x005D4CCC (copy)
        DECOMP_NOINLINE void Set(const nn::math::VEC3& position); // 0x005D4C88 | libgarden [tier A] (libgarden: math::Vector<float, 3u>)
    };
    class ActionFixed;
    struct ActionSwimFast;
    struct ActionFtrBedLiedown;
    struct ActionFtrBedStandup;
    struct ActionDoorEnter;
    struct ActionPickUpMain;
    struct ActionPickUpShowOff;
    struct ActionPullMain;
    struct ActionPutAwayFail;
    struct ActionPutAway;
    struct ActionToolPutawayFull;
    struct ActionScoopWait;
    struct ActionEnterConnectionStair;
    struct ActionExitConnectionStair;
    struct ActionCeremonyTreeHold;
    struct ActionDoorExitWait;
    struct ActionSleep;
    struct ActionAnimation;
    struct ActionCeremonyTreePut;
    struct ActionAnimationLoop;
    // the steps of the credits started from a seat in FTR_CHAIR_SITTING (m_CreditsState; names are ours)
    enum CreditsState : u8
    {
        CREDITS_STATE_NONE = 0,     // the player sits; the stick stands up
        CREDITS_STATE_ORDERED = 1,  // the credits demo was ordered, waiting for it to run
        CREDITS_STATE_CAMERA = 2,   // the camera moves to the town plaza, the music stops
        CREDITS_STATE_MUSIC = 3,    // the music of the credits was started, waiting for it to play
        CREDITS_STATE_ROLL = 4,     // the credits menu is open
        CREDITS_STATE_FADE = 5,     // the music fades out (the credits ended or were cancelled)
        CREDITS_STATE_DONE = 6,     // afterwards: as CREDITS_STATE_NONE
    };
    // the steps of BOAT_SIT_DOWN (m_ActionStep; names are ours)
    enum BoatSitStep
    {
        BOAT_SIT_STEP_TURN_TO_DOCK = 0,    // the player turns to the place in front of the boat
        BOAT_SIT_STEP_WALK_TO_DOCK = 1,    // and walks there
        BOAT_SIT_STEP_TURN_TO_BOAT = 2,    // turns to the step (or the seat)
        BOAT_SIT_STEP_JUMP_TO_STEP = 3,    // jumps onto the step of the boat (BOAT_SITDOWN_B)
        BOAT_SIT_STEP_JUMPING_TO_STEP = 4,
        BOAT_SIT_STEP_ON_STEP = 5,         // landed on the step, moves to the seat
        BOAT_SIT_STEP_MOVING_TO_SEAT = 6,
        BOAT_SIT_STEP_JUMP_TO_SEAT = 7,    // jumps onto the seat at once (BOAT_SITDOWN_A)
        BOAT_SIT_STEP_JUMPING_TO_SEAT = 8,
    };
    // what the toy hammer of HAMMER_SWING hits (ActionHammerSwing::target; names are ours)
    enum HammerTarget
    {
        HAMMER_TARGET_PLAYER = 0,   // another player (targetId: netgame::PlayerNo; HumanModel::Func1ABD20)
        HAMMER_TARGET_NPC = 1,      // a body of group 2 (BsNpcMgr::PassToNpc)
        HAMMER_TARGET_PIKO_HAN = 2, // a body of group 0x400: an object of the hammer tour (BsPikoHanObjMgr::OnHit)
        HAMMER_TARGET_OTHER = 3,    // another body
        HAMMER_TARGET_UNKNOWN_4 = 4,
    };
    // the steps of PUT_AWAY_FAIL (m_ActionStep; names are ours)
    enum PutAwayFailStep
    {
        PUT_AWAY_FAIL_STEP_MESSAGE = 0,   // the message of ActionPutAwayFail::message: the choice 0 opens the menu
        PUT_AWAY_FAIL_STEP_OPEN_MENU = 1, // opens the item-change menu
        PUT_AWAY_FAIL_STEP_MENU = 2,      // waits for the menu
        PUT_AWAY_FAIL_STEP_DONE = 3,
    };
    // the steps of BOAT_GET_UP (m_ActionStep; names are ours)
    enum BoatGetUpStep
    {
        BOAT_GET_UP_STEP_STAND_UP = 0,       // stands up (BOAT_STANDUP_B onto the step, else BOAT_STANDUP_A)
        BOAT_GET_UP_STEP_MOVING_TO_STEP = 1, // moves to the step, turns to the place in front of the boat
        BOAT_GET_UP_STEP_JUMP_TO_DOCK = 2,   // jumps out of the boat
        BOAT_GET_UP_STEP_JUMPING_TO_DOCK = 3,
        BOAT_GET_UP_STEP_DONE = 4,
    };
    // the result of a test of the place to stand up to from a seat (names are ours)
    enum StandupCheck
    {
        STANDUP_CHECK_OK = 0,      // FTR_CHAIR_STANDUP_WAIT
        STANDUP_CHECK_TURN = 1,    // CHAIR_SIT_TURN (only to the sides)
        STANDUP_CHECK_BLOCKED = 2, // FTR_CHAIR_SIT_FAIL
        STANDUP_CHECK_SIDE_CLOSED = 3, // the seat has no way out to this side (ftr::CheckStandupLeft..Right)
        STANDUP_CHECK_NO_SEAT = 4,     // no furniture at the position (ftr::CheckStandupFront)
    };
    // the pose the player returns to after ANIMATION / ANIMATION_LOOP (ResumeTalk; names are ours)
    enum TalkPose : u8
    {
        TALK_POSE_STAND = 0, // TALK (the other players: PlayNmlWaitAnim)
        TALK_POSE_SWIM = 1,  // SWIM_TALK (HumanAnimName::SWIM_WAIT_1)
        TALK_POSE_SIT = 2,   // SIT_TALK (PlaySitWaitAnim)
        TALK_POSE_LIE = 3,   // LIE_TALK (HumanAnimName::BED_SLEEP_WAIT_1)
        TALK_POSE_REST = 4,  // StartRest (the other players: PlayWaitAnim)
        TALK_POSE_KEEP = 5,  // nothing changes
    };
    struct ActionScoopHit;
    struct ActionScoopDestroySnowball;
    struct ActionRodCatch;
    struct ActionDiveEnd;
    struct ActionDiveCatch;
    struct ActionNetCatch;
    struct ActionRodCaught;
    struct ActionFaint;
    struct ActionJump;
    struct ActionFallInHole;
    struct ActionFtrHoldWait;
    struct ActionEmoticon;
    struct ActionPutawayHeldItemTalk;
    struct ActionPutawayHeldItem;
    struct ActionUmbrellaOpen;
    struct ActionGoSwim;
    struct ActionChairSitTurn;
    struct ActionFtrChairStandupWait;
    struct ActionBoatSitDown;
    struct ActionBoatGetUp;
    struct ActionHammerSwing;
    struct ActionHammerFail;
    struct ActionSlingshotShootEnd;
    struct ActionTransaction;
    struct ActionBarberChangeAppearance;
    struct ActionChangeEquipSantaBag;
    struct ActionUseMedicine;
    struct ActionTransactionPutaway;
    struct ActionTransactionReceive;
    struct ActionHalloweenChange;
    struct ActionBarberRestoreOutfit;
    struct ActionTransactionReceive2;
    struct ActionChangeOutfitIndoorThink;
    struct ActionRodFail;
    struct ActionFgStandupWait;
    struct ActionFtrChairSitdownAsk;
    struct ActionMessage;
    typedef PlayerAnnouncement ActionAnnouncement;
    struct ActionFtrChairSitFail;
    struct ActionFtrChairSitdown;
    struct ActionFtrChairStandup;
    struct ActionChangeOutfit;
    struct ActionChangeOutfitItem;
    struct ActionDrink;
    struct ActionLeaveWater;
    struct ActionFgSitdown;
    struct ActionFgStandup;
    struct ActionEnterConnectionWalk;
    struct ActionMegaphoneFail;
    struct ActionExitConnectionWalk;
    struct ActionDigHole;
    struct ActionDigOutItem;
    struct ActionFtrBedFail;
    struct ActionFtrBedPrepare;
    struct ActionDoorExit;
    struct ActionMoveFtr;
    struct ActionThrowInsectfish;
    struct ActionNetCatchPutaway;
    struct ActionApproachDoor;
    struct ActionWaitNpc;
    struct ActionPostOpen;
    struct ActionRodFishShow;
    struct ActionRaiseWateringCan;
    struct ActionChestOpen;
    struct ActionUnknown227;
    struct ActionDoorKnock;
    struct ActionFtrTurn;
    struct ActionTrainWalkBegin;
    struct ActionPostClose;
    struct ActionScoopFillHole;
    struct ActionShakeTree;
    struct ActionFtrSwitchHigh;
    struct ActionAxeBounce;
    struct ActionAxeHit;
    struct ActionChangeTool;
    struct ActionRodOut;
    struct ActionByte;
    struct ActionFortuneSeiza1;
    struct ActionFortuneSeiza2;
    struct ActionRodBegin;
    struct ActionAxeBreak;
    struct ActionAxeWait;
    struct ActionFillHoleMain;
    struct ActionFillHoleWait;
    struct ActionCrackerSetoff;
    struct ActionFireSetoff;
    struct ActionSignboardWait;
    struct ActionAutocampDance;
    struct ActionAutocampHonk;
    struct ActionTrainWalkPause;
    struct ActionChestWait;
    struct ActionTalk;
    struct ActionAxeDestroySnowball;
    AcPlayer(); // 0x0068EC58
    virtual ~AcPlayer(); // 0x0068F210 slot 0x00 | slot vf_0x00 of oml::framework::Process
    virtual void HandleInitializationResult(oml::framework::Result); // 0x001170A5 slot 0x10 | slot vf_0x10 of oml::framework::Process
    virtual bool CanCalc() const; // 0x0064D6FC slot 0x20 | slot vf_0x20 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x0068DB7C slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x0068D44C slot 0x30 | slot vf_0x30 of oml::framework::Process
    // (the own beans: in g_PlayerWork.stage.beanLandList for 10 frames)
    void OnThrownBeanLand(const nn::math::VEC3* position) override; // 0x00650CFC slot 0x40
    virtual void* vf_0x5C(); // 0x007631D4 slot 0x5C | virtual slot, introduced by DemoActor
    bool StartInitialize() override; // 0x0064DD30 slot 0x78
    oml::framework::Result UpdateInitialize() override; // 0x001170B9 slot 0x7C
    bool EndInitialize() override; // 0x0064D0D0 slot 0x80
    bool StartFinalize() override; // 0x00117175 slot 0x84
    oml::framework::Result UpdateFinalize() override; // 0x0011715D slot 0x88
    bool EndFinalize() override; // 0x00117125 slot 0x8C
    // the player starts the action (the end function of the old action gets a copy of the state, which state replaces if
    // it is not NULL; the begin function of the new one gets state)
    bool DoAction(PlayerAction::Name name, const PlayerState* state = NULL, bool unknown = false); // 0x0064DB90 | libgarden [tier A]
    // a copy of the state of the player without the data of the action (static storage)
    PlayerState* GetScratchState() const; // 0x006576F8 | libgarden [tier A]

    // (names are ours) the camera follows the own player (each frame from 0x0064E4AC)
    void UpdateCamera(); // 0x0064D9A8
    // the own player is stung by a bee when one of the checks of the player API holds and it does not swim (ModuleOutdoor
    // imports it)
    static bool StingByBee(); // 0x0064DB14

    // the scale of the tool of the model; below 1 the tool is to be retrieved (ACTION_FLAG_NEED_RETRIEVE_TOOL, for the
    // controlled player also PlayerState::FLAG_RETRIEVE_TOOL; name is ours)
    DECOMP_NOINLINE void SetToolScale(f32 scale); // 0x0064ED40
    // the speed of the steps at which the step sound is loudest (AudioObjPlayer::m_MaxSpeed; name is ours)
    DECOMP_NOINLINE static f32 GetStepSoundMaxSpeed(); // 0x00651E74
    // speeds from PLAYER_CONST_887880 (Trample compares the speed with them; names after the addresses)
    DECOMP_NOINLINE static f32 Func6508A4(); // 0x006508A4
    DECOMP_NOINLINE static f32 Func651E94(); // 0x00651E94
    // nop entries that fall into the speeds above (0x00651E54 into the copy 0x00651E58 of GetStepSoundMaxSpeed; the run
    // speed of NpcAction and Follower), the walk speed Func651E94 and Func6508A4 (names after the targets)
    static f32 GetStepSoundMaxSpeedEntry(); // 0x00651E54
    static f32 Func651E94Entry(); // 0x00651E90
    static f32 Func6508A4Entry(); // 0x006508A0
    // Func651E94 times PLAYER_CONST_8878F4 (the factor of kind 5; called by game code at 0x006B1D74)
    static f32 Func669A9C(); // 0x00669A9C
    // m_Item88C is placed at the left hand or the tool (an ObjectOther; a fish, insect, feather, snowflake, amulet or
    // SMP item is shown in the hand by BsShowMgr) and cleared
    DECOMP_NOINLINE void PlaceItem88C(); // 0x0064E014
    // (the own player, every 900 frames outside of action 0) sets bit 1 of SvPlayerFlags +0xB under conditions of the
    // tool and outfit items, the weather and the date (meaning unknown; name after the address)
    DECOMP_NOINLINE void Func64E264(); // 0x0064E264
    // a step of the update: trampling, the unit, the brightness, the held item, the camera and the counters
    bool Func64E4AC(); // 0x0064E4AC
    // HumanAnimName::NML_WAIT_1 with the blend frames (name is ours)
    void PlayNmlWaitAnim(f32 frame); // 0x0064E760
    // m_Model.PlayToolBankAnim (name is ours, after the function it falls into)
    bool PlayToolBankAnim(u16 id, s32 playMode, f32 frame, f32 speed, f32 morphFrames); // 0x001CF470
    // walks towards target (and turns to angle when it is not NULL): far away (more than 8 units) the player is put
    // there at once (true); below s_ArriveDistance it stops there (with turnOnArrival it turns at most 6144 per frame and
    // gives false, else it turns in place and gives true once it faces angle); else it walks (false; slower within 0.7
    // units); with playAnim the walking or turning animation
    bool MoveTo(const nn::math::VEC3* target, const math::Angle16* angle, bool turnOnArrival, bool playAnim); // 0x0064EDAC
    // walks towards target like MoveTo (true when it is there or was put there; far away, more than 16 units, at once);
    // with WALK_FLAG_SLIDE the player slides there without turning, else it walks with the speed of the WalkKind and the
    // animation of its speed
    // the kinds of WalkTo: its MoveSpeed (names are ours)
    enum WalkKind
    {
        WALK_KIND_DEFAULT = 0,     // MOVE_SPEED_WALK_SLOW
        WALK_KIND_SLOW = 1,        // MOVE_SPEED_WALK_SLOW_HALF
        WALK_KIND_RUN = 2,         // MOVE_SPEED_RUN farther than 1.5 units, else MOVE_SPEED_WALK
        WALK_KIND_RUN_FAST = 3,    // MOVE_SPEED_RUN_FAST farther than 1.5 units, else MOVE_SPEED_WALK
        WALK_KIND_UNKNOWN_4 = 4,   // MOVE_SPEED_UNKNOWN_6
    };
    enum WalkFlag
    {
        WALK_FLAG_UNKNOWN_0 = 1 << 0, // without it (or with IsMovingAnim of the animation) Func67AF44 for the animation
        WALK_FLAG_SLIDE = 1 << 1,
    };
    bool WalkTo(const nn::math::VEC3* target, const math::Angle16* angle, s32 kind, f32 speed, u32 flags); // 0x0064F27C
    // m_Rotation.y chases target (ssys::ma::ChaseDivide); true when it is there
    DECOMP_NOINLINE bool TurnTo(s16 target, s32 divisor, s16 maxStep, s16 minStep); // 0x006552BC
    // the animation 203 with the frame (name after the address)
    DECOMP_NOINLINE void PlaySwimWaitAnim(f32 frame); // 0x00652088
    // m_Speed chases m_TargetSpeed (name after the address)
    void UpdateSpeed(); // 0x0064FBD0 (once per frame: ACTION_FLAG_SPEED_UPDATED)
    // values from the constants of the player (names after the addresses)
    DECOMP_NOINLINE static f32 Func658210(); // 0x00658210
    DECOMP_NOINLINE static f32 Func65E080(); // 0x0065E080
    DECOMP_NOINLINE static f32 Func67C940(); // 0x0067C940
    DECOMP_NOINLINE static f32 Func67C954(); // 0x0067C954
    DECOMP_NOINLINE static f32 Func67C968(); // 0x0067C968
    DECOMP_NOINLINE static f32 Func67C984(); // 0x0067C984 (the same as Func67C954)
    // (inline) stops turning: the turn starts again from the current angle
    void ResetTurn()
    {
        m_ActionFlags.Clear(ACTION_FLAG_TURNING);
        m_TargetRotationY = m_Rotation.y.value;
        m_RotationYStep = 0;
    }
    // m_Rotation.x turns to target by step (UpdateRotationX; true when it is already there)
    bool RotateXTo(math::Angle16 target, s16 step); // 0x00654BB0
    // m_Rotation.y turns to target by step (UpdateRotationY; true when it is already there; name is ours)
    bool TurnYTo(math::Angle16 target, s16 step); // 0x00654BFC
    // (inline; the copy 0x0064FE40 is called) stops walking
    void StopMove() // 0x0064FE40
    {
        m_ActionFlags.Clear(ACTION_FLAG_MOVING);
        m_TargetSpeed = 0.0f;
        m_SpeedStep = 0.0f;
        m_Speed = 0.0f;
    }
    // (the own player) the fanfare for an item that was got (PlayerSimpleMessage::FANFARE_GET_1), once per message;
    // with fadeHornet the music of the hornets fades out first
    void StartFanfareGet(bool fadeHornet); // 0x0064E850
    // (the own player) the shobon loop of the music (PlayerSimpleMessage::FANFARE_SHOBON), once per message; with
    // fadeHornet the music of the hornets fades out first
    void StartFanfareShobon(bool fadeHornet); // 0x00650D0C
    // (the own player) the fanfare PlayerSimpleMessage::FANFARE_GET_2, once per message; with fadeHornet the music of
    // the hornets fades out first (name is ours)
    DECOMP_NOINLINE void StartFanfareGet2(bool fadeHornet); // 0x0065A380
    // m_Rotation.x turns to m_TargetRotationX (once per frame)
    void UpdateRotationX(); // 0x00650D80
    // m_Rotation.y turns to m_TargetRotationY (once per frame)
    void UpdateRotationY(); // 0x00650DE8
    // the item becomes unlocked for this player (SvPlayerUnlockedItems::Unlock, always)
    bool UnlockItem(const SvFgName* item); // 0x00650E54
    // starts eating item (EAT_EVENT_ITEM for a fortune cookie, Redd's fortune cookie or an egg, which give a fortune,
    // a ticket or candy into result; else EAT_ITEM)
    bool StartEatItem(const SvFgName* item, SvFgName* result, u8 unknown); // 0x00650E88
    // m_Position (x, z) moves to target in m_Unknown5AC[2] steps (true when it is there)
    bool StepTo(const nn::math::VEC3* target); // 0x006511EC
    // the item placed at position (PlaceItem88C)
    void SetItem88C(const SvFgName& item, const nn::math::VEC3* position, u8 unknown8B8, f32 scale); // 0x006512C0
    // the item placed at the left hand plus offset (PlaceItem88C, ITEM_FROM_HAND)
    void SetItem88CAtHand(const SvFgName& item, const nn::math::VEC3* offset, u8 unknown8B8, f32 scale); // 0x00670E80
    // the item placed at the tool plus offset (PlaceItem88C, ITEM_FROM_TOOL; m_Unknown8B8 1)
    void SetItem88CAtTool(const SvFgName& item, f32 scale, const nn::math::VEC3* offset); // 0x0065F24C
    // the model effect "t_scoop" of digging and burying in m_ModelEffect190 at position (anim: s_ScoopEffectAnims;
    // the grass texture of the outdoor view manager, the colors of the ground and the alpha of the field)
    void CreateScoopEffect(const nn::math::VEC3* position, math::Angle16 angle, u32 anim); // 0x0065EE78
    // the model, the two materials and the texture of CreateScoopEffect (names are ours)
    static const char* s_ScoopEffectNames[4];
    // the animations of CreateScoopEffect: dig, dig and get, dig a stump, bury (names are ours)
    static const char* s_ScoopEffectAnims[4];
    // the frames of MoveItemToHand (names are ours)
    struct ItemMoveFrames
    {
        u8 moveBegin;  // 0x0 the item moves from its position to the hand from here
        u8 moveEnd;    // 0x1 ... until here
        // the scale (and the blend of the offsets) goes from 0.0 at frame scaleFrom to 1.0 at frame scaleTo (CalcClampedRatio)
        u8 scaleTo;    // 0x2
        u8 scaleFrom;  // 0x3
    };
    // the item (m_Item88C) moves from position to the left hand plus the offset between fromOffset and toOffset (rotated
    // with the player; outside of the moving frames it is held at the hand); gives the scale
    f32 MoveItemToHand(nn::math::VEC3* position, const SvFgName& item, const ItemMoveFrames* frames, f32 frame,
                       const nn::math::VEC3* fromOffset, const nn::math::VEC3* toOffset, u8 unknown8B8); // 0x00653D30
    // (the own player) state 3 of the game camera (ACTION_FLAG_CAMERA_CHANGED)
    void StartCameraState3(); // 0x00655354
    // starts PUT_AWAY with the item (name is ours; the arguments are the fields of ActionPutAway)
    DECOMP_NOINLINE bool StartPutAway(const SvFgName* item, u8 isPutIntoPockets, u8 next, u16 anim, u8 mode,
                      const nn::math::VEC3* position); // 0x0068B4F4
    // the angle y from the eye of the current camera to its target (0 without BsCamera)
    static math::Angle16 GetCameraAngleY(); // 0x00655214
    // (the own player) FieldMusic::RequestKind17 (name after the address)
    void Func64E8C4(); // 0x0064E8C4
    // the sound for picking up the item at the unit x, z (pulling out a plant or weeds, else the common one)
    void PlayPickUpSound(s32 x, s32 z, u8 layer, bool isWeed); // 0x0064E8E8
    // a step of the update: clears flags of the frame, the counters, the tool and the footsteps of the shoes (name
    // after the address)
    bool Func64EA60(); // 0x0064EA60
    // the sound of the player (not while it finalizes); with isUnknown the flags 17 and 18
    DECOMP_NOINLINE DECOMP_NOIPA void PlaySe(u32 se, bool isUnknown); // 0x0068E6EC
    // starts the action EMOTICON with the emoticon (false: no emoticon (1..64) or a running simple message blocks it;
    // angle NULL: the current rotation; the other values go to ActionEmoticon; names are ours)
    bool DoEmoticonAction(EmoticonId emoticon, u32 endKind, u32 delay, u32 duration, u32 isCameraSet,
                          const math::Angle16* angle, u32 npcNotify, u32 isLoop); // 0x00674490
    // CEREMONY_TREE_HOLD: the player steps from where it stands (or to position, unless NULL) and turns by angle
    bool StartCeremonyTreeHold(const math::Angle16* angle, const nn::math::VEC3* position); // 0x00674670 (name is ours)
    // (names are ours) ENTER_CONNECTION_STAIR to target, SHAKE_TREE_WAIT at the unit of the tree
    bool StartEnterConnectionStair(const nn::math::VEC3* target, const math::Angle16* angle, u8 isUp); // 0x0067459C
    bool StartShakeTreeWait(s32 x, s32 z, u8 hasBees); // 0x00674634
    // CEREMONY_TREE_PUT: the player steps from where it stands (or to position, unless NULL) and keeps its rotation
    // (or turns to angle, unless NULL)
    bool StartCeremonyTreePut(const nn::math::VEC3* position, const math::Angle16* angle,
                              u8 isNoTalk); // 0x00678DD8 (name is ours)
    // (names after the addresses) the action 42 with the first 24 bytes of data and m_Unknown146C = unknown / a step
    // after an action (with isUnknown) / (the
    // inline copy) whether the player may leave the door: with BsStrcMgr ready the structure there decides (*result 1
    // or 2 when not)
    bool Func67FAF8(const PlayerAnnouncement* data, u32 value); // 0x0067FAF8
    // the action m_NextAction starts (an umbrella or tool in the hand of an IDLE player is opened / put away first; a
    // waiting announcement goes first; without a next action IDLE; false: IDLE did not start; name after the address)
    bool Func6741B4(bool isUnknown); // 0x006741B4
    // (the player wakes up; name is ours) on a Fossil Finder's Tour TourResult::ScoreMarkedHut scores the hut of the stage
    void UpdateFossilDigTourScore(); // 0x0067C848
    bool Func76573C(const nn::math::VEC3* position, u8* result); // 0x0076573C
    // (Calc, the own player in a talk pose of the action) the first time after entering the stage: the player counts
    // as arrived (ACTION_FLAG_IS_ARRIVED, PlayerSetArrivalType 0) and faints (ACTION_FLAG_UNKNOWN_56) or completes the
    // ceremony (ACTION_FLAG_UNKNOWN_57); afterwards once demo::EndOrder0Or3; false: not the own player (name is ours)
    bool UpdateArrival(); // 0x00674D98
    // (Calc) the input of the frame into m_Stamps[2] (the stamps shift like a history; with ACTION_FLAG_UNKNOWN_59, cleared
    // here, the input of the last frame stays): the buttons pressed and held (Stamp::Input), the circle pad (x, y and
    // the magnitude up to 1 in z), its angle in the world (relative to the camera) and, above 0.4, the quarter of it
    // relative to the player (unknown10[0]: 1 ahead, 2/4 the sides, 3 behind; unknown10[1] the same, behind the side of
    // the turn); unknown10[3] marks the input as read. No input (false) with Func5C7704 or in DISAPPEAR (the stamps shift
    // once more), with ACTION_FLAG_UNKNOWN_7 or before ACTION_FLAG_IS_ARRIVED and ACTION_FLAG_UNKNOWN_49 (name is ours)
    bool UpdateInput(); // 0x0068DEE8
    // a large fg object (a tree) about 20 ahead of the walking player sways, once per unit (SetUnknown870Kind1); standing
    // or slow, the remembered unit m_Unknown48C/490 is reset
    void SwingLargeFgAhead(); // 0x0064FC54
    // the position of the fg object at the unit (its object position) or the centre of the unit on the ground
    void GetFgPosition(nn::math::VEC3* out, s32 x, s32 z, u8 layer); // 0x0064FD70
    // puts the item into the pockets of this player (PutIntoPockets)
    bool PutIntoOwnPockets(const SvFgName* item); // 0x0064FDEC
    // AddMixOnce(audio::bgm::TrackMixer::MIX_UNKNOWN_41) (falls into it)
    void AddMix41(); // 0x0064FE84
    // (the own player) switches the mix of the BGM on once (m_AddedMixes)
    DECOMP_NOINLINE void AddMixOnce(u32 mix); // 0x0064FE8C
    // (the own player) switches the mix of the BGM off that AddMixOnce switched on (a copy in the collected area)
    DECOMP_NOINLINE void RemoveMixOnce(u32 mix); // 0x00316A44
    // (the own player) ends the running demo order 5 (name is ours)
    DECOMP_NOINLINE void EndOwnDemoOrder5(); // 0x00764494
    // (the own player) ftr::Touch starts turning the touched furniture to the left / right; false for another player
    bool StartRotateTouchedFtrLeft(); // 0x007644AC
    bool StartRotateTouchedFtrRight(); // 0x007644CC
    // the shadow of the dive (model effect cg_ply_diveshadow) is made at the player when there is none, with scale 0 on
    // the ground (16 lower on attribute 1; name is ours)
    void CreateDiveShadow(); // 0x00661924
    // m_DiveShadow fades out (name is ours)
    void FadeDiveShadow(); // 0x00665690
    // the struggle starts again (m_StruggleLeft 300; the controlled player: the action data 1.0; name is ours)
    DECOMP_NOINLINE void ResetStruggle(); // 0x0065E0AC
    // the effects of the emotion fade out (EndEmoticon; name is ours)
    DECOMP_NOINLINE void FadeEmoticonEffects(); // 0x0065E2C4
    // plays the animation index of a table of ModuleIndoor (index 3 and more: the first; only ModuleIndoor calls it;
    // name is ours)
    void PlayModuleIndoorAnim(u32 index); // 0x0065E2E4
    // m_Unknown848 follows m_Unknown858 when it is set, else it chases the value of the action
    // (PlayerActionInfo::unknown2; 0 for ACTION_FLAG_WALK_DONE or sitting while moving furniture)
    DECOMP_NOINLINE void UpdateUnknown848(); // 0x0064FF00
    // ChasePositionXZ to target, or to the position of m_State when it is NULL
    void ChasePosition(const nn::math::VEC3* target, f32 scale); // 0x0064FFE0
    // m_Position.y moves to y in m_Unknown5AC[3] steps (true when it is there)
    bool MoveHeightTo(f32 y); // 0x00650090
    // the movement of the frame (m_BackupPosition to m_Position) through the collision test of kind (0..4; 3 and
    // ACTION_FLAG_UNKNOWN_56: none); a controlled player that ends on bad ground goes back to m_Unknown1558, the last
    // good position, and a swimming one stays within the bounds of the field (always true)
    bool ApplyMove(u32 kind); // 0x006500E8
    // (a player of another console) walks to the position and the rotation of m_State (PlayerActionInfo::unknown6;
    // otherwise it stops and levels m_Rotation.x) and holds the float of the fishing rod in the right hand
    void UpdateRemoteMove(); // 0x006508C0
    // (by kind) the player is lowered by half a unit for the movement test
    static const u8 s_IsLoweredForMoveTest[5];
    // StartTumble: the angles of the three probes of 95E93E (name is ours)
    static const u16 s_TumbleCheckAngles[3];
    // (by ActionFtrChairSitdown::Side) the animations of FTR_CHAIR_SITDOWN (SIDE_LEFT plays the _R one and SIDE_RIGHT
    // the _L one, as in the original data)
    static const u16 s_SitdownAnimIds[3];
    // (by ActionFtrChairSitdown::Side) the animations of FTR_CHAIR_STANDUP (SIDE_LEFT plays the _R one and SIDE_RIGHT
    // the _L one, as in the original data)
    static const u16 s_StandupAnimIds[3];
    // (Calc, the controlled player; not on screen stages) the position, the rotation and FLAG_MOVING of m_State
    // (unless the action has isStateHeld); the own player sends the state (PlayerSetState; name is ours)
    void UpdateOwnState(); // 0x00673E88
    // the body animation anim with the tool (PlayerModel::PlayAnimWithTool; morphType and flags swapped there);
    // a remote player leaves an animation with HumanAnimInfo::FLAG2_NO_MORPH_REMOTE without morphing, and a new
    // one with FLAG2_SWAY_FG_AT_START sways the fg at m_MapPositionF when it starts one time from frame 0 (name
    // is ours)
    bool PlayAnim(u32 anim, u32 playMode, u8 morphType, f32 frame, f32 speed, f32 duration, f32 toolDuration,
                  f32 toolMorphFrames, u8 flags); // 0x0068E5F4

    // (the player code that is not decompiled yet; names after the addresses)
    // (remote players) follow the state from the network: with state, the player jumps to its position and rotation
    // (all bone positions and the map position too), takes it as m_State without the action data and starts its
    // action; without state, the current state of the player (PlayerGetState): in another stage HIDE (unless in
    // HIDE, UNKNOWN_2 or SIT_BOAT); in this stage, if the counter is m_Unknown888 (already followed), only m_State is
    // refreshed (starting the action from HIDE), otherwise the action of the state starts (not with skipHeldStart
    // while the current action has PlayerActionInfo::FLAG_UNKNOWN_7); the result of DoAction, else false (unused is
    // not read; names are ours)
    bool SyncWithState(const PlayerState* state, bool skipHeldStart, bool unused); // 0x00687B54
    // (UpdateDoorEnter) the structure nearest to position (BsStrcMgr::FindNearestStrc; once it is no longer
    // STATE_CREATED) gets AcStrc slot 0x7C with 1 and the player number (the NPCs pass 4; true when it was called;
    // inline copy in the shared code; name is ours)
    DECOMP_NOINLINE bool NotifyNearestStrc(const nn::math::VEC3* position); // 0x00765068
    // the animations of DOOR_ENTER by the kind of the door (ActionDoorEnter::unknown0)
    static const u16 s_DoorEnterAnims[7];
    // the animations of the TRANSACTION_* actions (names after row 0; name is ours)
    struct TransactionAnims
    {
        u16 pass1;       // 0x0
        u16 pass2;       // 0x2 (HumanAnimName::COUNT: none)
        u16 pass3;       // 0x4
        u16 passWait;    // 0x6
        u16 receive1;    // 0x8
        u16 receive2;    // 0xA
        u16 receiveWait; // 0xC
        u16 putaway;     // 0xE
    };
    // by ActionTransaction::kind (2: the MAIL_* animations)
    static const TransactionAnims s_TransactionAnims[4];
    // the shadow of the dive follows the player on the ground with the scale (name is ours)
    void UpdateDiveShadow(f32 scale); // 0x006656EC
    // the splash where the player jumps into the water (PARTICLE_CG_PLY_DIVESPLASH and the model effect
    // RESOURCE_PLY_DIVEWATER on the surface; not with ACTION_FLAG_UNKNOWN_23 or on land) (name is ours)
    void StartDiveSplash(); // 0x00666038
    // the model effect of the water follows the player on the surface (name is ours)
    void UpdateDiveWater(); // 0x0066ADA0
    // the position is in the water: GetAttribute95E93EAt is 2 and it is below the surface (name is ours)
    DECOMP_NOINLINE static bool IsUnderWater(const nn::math::VEC3* position); // 0x0068DB3C
    // the place of the player beside a bed: the bed at bed with angle, then to the side (right: +90 degrees, else
    // -90 degrees); out on the ground, outAngle the angle of that side (name is ours)
    static void GetBedSidePosition(nn::math::VEC3* out, math::Angle16* outAngle, const nn::math::VEC3* bed,
                                   math::Angle16 angle, bool isRightSide); // 0x0067055C
    // the place request at the unit of position: fgobj::RequestPitfall, without a handle fgobj::RequestUnknown1E;
    // returns the handle (name is ours)
    // the place request fgobj::RequestUnknown1D on the unit at position (name is ours)
    DECOMP_NOINLINE s32 RequestUnknown1DAt(const nn::math::VEC3* position); // 0x007660C8
    DECOMP_NOINLINE s32 RequestPitfallOrUnknown1EAt(const nn::math::VEC3* position); // 0x007660F0
    // ftr::RequestSeat with position (name is ours)
    DECOMP_NOINLINE void RequestSeat(const nn::math::VEC3* position); // 0x00765624
    // HumanAnimName::MENU_THINK_1/2 (by PlayerState::FLAG_THINK_2) with the blend frames (name is ours)
    void PlayMenuThinkAnim(f32 frame); // 0x0065201C
    // (the own player) the pinwheel of the held tool turns in the wind of the movement (with its sound when it turns
    // fast enough)
    void UpdateWindmillTool(); // 0x00651CC8
    // a foot mark at position (foot 0: left, 1: right, with the kind of the shoes; else a right one of kind 2)
    bool PutFootMark(const nn::math::VEC3* position, math::Angle16 angleY, u32 foot); // 0x00651DC0
    // m_Speed chases speed by step (MoveTo; true when it is already there)
    DECOMP_NOINLINE bool SetTargetSpeed(f32 speed, f32 step); // 0x00651EB0
    // the wait animation: swimming, sitting (PlaySitWaitAnim) or HumanAnimName::NML_WAIT_1
    void PlayWaitAnim(f32 frame); // 0x00651EF4
    // how an action ends (EndByMode; names are ours)
    enum EndMode : u8 {
        END_MODE_THINK = 0, // THINK
        END_MODE_TALK = 1,  // NML_WAIT_1 and TALK
        END_MODE_REST = 2,  // StartRest
    };
    // (the own player) END_MODE_THINK: THINK, END_MODE_TALK: NML_WAIT_1 and TALK, else StartRest; (another player)
    // END_MODE_THINK: the think animation, else the wait animation (name is ours)
    void EndByMode(u32 mode, f32 frame); // 0x00651F5C
    // (the own player) the fanfares and the music of the hornets that this player requested end (stopWait below 0: 15)
    void EndFanfares(s32 stopWait); // 0x006520D8
    // the frames of MoveItemToHand for MENU_SHOW_OFF
    static const ItemMoveFrames s_ShowOffFrames;
    // the frames of MoveItemToHand for NET_CATCH (name is ours)
    static const ItemMoveFrames s_NetCatchFrames;
    // the frames of MoveItemToHand for PICK_UP_SHOW_OFF (name is ours)
    static const ItemMoveFrames s_PickUpShowOffFrames;
    // (UpdatePickUpMain) the frames of the picked up item by ActionPickUpMain::layer
    static const ItemMoveFrames s_PickUpFrames[2];
    // (BeginEatItem) the animation by PlayerActionEatItem::kind (name is ours)
    static const u16 s_EatAnims[3];
    // (the pick-up actions, once) the action at the unit of ActionPickUpMain/ActionPickUpShowOff starts (SetUnknown870
    // kind 7 and fgobj::StartPlaceActionAtEntry), when ACTION_FLAG_NEED_PROCESS is set (it is cleared; name is ours)
    void ProcessPickUpPlace(); // 0x00673E24
    // (MENU_SHOW_OFF and the other show-off actions) the offset of the shown item from the hand: a function-local static
    // set to {0, PLAYER_CONST_887A2C, 0} on each call (name is ours)
    static const nn::math::VEC3* GetShowItemOffset(); // 0x00681CEC
    // the running ripple of swimming moves to the head on the water surface, its interval follows the speed (name is ours)
    void UpdateSwimRipple(); // 0x006657D0
    // the fish at the float of the rod is hooked (AcFishFieldBase::Hook: it bites): UpdateRodWait starts ROD_FALL
    // instead of ROD_OUT (name is ours)
    bool TryHookFish(); // 0x00665600
    // the two halves of StartFanfareComplete as functions of their own (names are ours)
    void RequestFanfareComplete(bool fadeHornet); // 0x006658C0
    void SetFanfareCompleteDelay(); // 0x00665928
    // (the own player) state 13 of the game camera (ACTION_FLAG_CAMERA_CHANGED; name is ours)
    void StartCameraState13(); // 0x00665958
    // the ripple of swimming starts at the head on the water surface when it does not run (its interval goes from
    // SWIM_RIPPLE_INTERVAL_SLOW to SWIM_RIPPLE_INTERVAL_FAST frames with the speed; name is ours)
    void PutSwimRipple(); // 0x00661F58
    // the shots of the slingshot leave (one, two side by side with a silver slingshot, three in a fan with a golden one;
    // name is ours)
    void ShootSlingshot(); // 0x00661C18
    // where the shots of the slingshot start (6 in front, 28 up) and the angle up to the nearest target in front (0 when
    // it is not within 0..45 degrees; inline copy in the shared code; name is ours)
    DECOMP_NOINLINE inline math::Angle16 GetSlingshotAim(nn::math::VEC3* start) const; // 0x0076623C
    // (the own player) the effect PARTICLE_CGU_INS_ZOOM at the left hand for the tiny insects (ant, mosquito, flea, fly),
    // else it is let go (name is ours)
    void UpdateInsectZoom(const SvFgName* item); // 0x00661A5C
    // the price of the item / 4 (0 if not positive; the value of the messages of NET_CATCH; inline copy in the shared
    // code; name is ours)
    DECOMP_NOINLINE static s32 GetQuarterPrice(const SvFgName* item); // 0x00769754
    // (a caught bug) the bell count of the time window, on the tour 64 also TourResult::ChangeScore (name after the
    // address)
    void Func68894C(const SvFgName* item); // 0x0068894C
    // (a caught fish) the same with BsTimeBelWindow::AddCount2 and the fishing tours; outside the tours only for items
    // without Func769060 (name after the address)
    void Func685ED4(const SvFgName* item); // 0x00685ED4
    // SwayFgAt the unit of position; with isMarked the unit is also marked in two tables of 112 x 112 bits (meaning
    // unknown; name is ours)
    DECOMP_NOINLINE static void SwayFgAtPosition(const nn::math::VEC3* position, bool isMarked); // 0x0065A14C
    // a large fg object (a tree) at the unit of position / x, z swings (fgobj::SwingFgAt, SetUnknown870Kind1); false: none
    // there (the bool is not used; names are ours)
    bool SwingLargeFgAtPosition(const nn::math::VEC3* position, bool unused); // 0x0066073C
    DECOMP_NOINLINE bool SwingLargeFgAt(s32 x, s32 z, bool unused); // 0x00660798
    // (the own player swimming, not ACTION_FLAG_UNKNOWN_53) a jellyfish of BsFishFieldMgr within PLAYER_CONST_887950 of
    // the point PLAYER_CONST_887B50.. ahead of the head bone (flattened, at the height of the field) stings: it is
    // hidden and JELLY_STING_BEGIN starts (true; name is ours)
    bool TryStartJellySting(); // 0x0068D690
    // (swimming; with needButton only on the button of Func7636DC) LEAVE_WATER to the first free shore position
    // (CanLeaveWaterAt) ahead at 2, 2.35 units or PLAYER_CONST_887944, then in the directions of at most 45 degrees
    // from the player (name is ours)
    DECOMP_NOIPA bool TryStartLeaveWater(u32 needButton); // 0x0067F718
    // the shore around target (radius, y of the player) is free: FdInfo::IsShorePosition, no other player within a
    // unit, no NPC within its radius + 16 (name is ours)
    bool CanLeaveWaterAt(const nn::math::VEC3* target, f32 radius) const; // 0x007638F0
    // (swimming) by the input of the frame (m_Stamps[2] unknownE): bit 6 starts SWIM_FAST (StartSwimFast(!unknown, 1)),
    // bit 5 DIVE_BEGIN; true when one started (name is ours)
    DECOMP_NOINLINE bool TryStartSwimFastOrDive(bool unknown); // 0x0068BFA8
    // on a water part of attribute 1 (GetAttribute95E93EAt) with a current (GetAttribute95E83FAt, 8 directions) the player
    // drifts by PLAYER_CONST_88794C * 5 in its direction; false: no current (name is ours)
    DECOMP_NOINLINE bool DriftWithCurrent(); // 0x0067F414
    // starts PlayerAction::DIVE_BEGIN (name is ours)
    DECOMP_NOINLINE void StartDiveBegin(); // 0x00665988
    // ROOM_EDIT_END (name is ours)
    bool StartRoomEditEnd(); // 0x00665C08
    // PUTAWAY_HELD_ITEM_TALK / UMBRELLA_OPEN with their data (true when it already runs; names are ours)
    DECOMP_NOINLINE bool StartPutawayHeldItemTalk(u8 isTalk, u8 isToolLight, u8 emoticon); // 0x00665E58
    DECOMP_NOINLINE bool StartUmbrellaOpen(u8 emoticon); // 0x00678E54
    // PUTAWAY_HELD_ITEM / UMBRELLA_PUTAWAY with next (ActionPutawayHeldItem::Next) at position (NULL: VEC3_ZERO)
    // and angle (names are ours)
    DECOMP_NOINLINE bool StartPutawayHeldItem(u8 next, const nn::math::VEC3* position, math::Angle16 angle); // 0x00665F84
    DECOMP_NOINLINE bool StartUmbrellaPutaway(u8 next, const nn::math::VEC3* position, math::Angle16 angle); // 0x00678E98
    // the action is one with the raised net (NET_IDLE, NET_WALK, NET_SLIP; name is ours)
    static bool IsNetAction(u8 action); // 0x0065EB70
    // (the tool is a net, see GetItemParamKind) the player holds the net raised by the input of this frame or Func7636DC
    // (another stamp on the auto camp stages; name after the address)
    // (an inline function of the original whose copy lies in the shared code)
    DECOMP_NOINLINE bool Func763D54() const; // 0x00763D54
    bool Func7636DC() const; // 0x007636DC
    // m_Rotation.x leans forward with the speed above Func651E94 (name is ours)
    void LeanBySpeed(f32 speed); // 0x00661148
    // (UpdateWalk outdoors) FG_SITDOWN_PREPARE on a seat (a field object of SvFgName::Func769DE0) of the eight units
    // around the player that it walks against with the stick for 10 frames: near enough and less than 0x1800 off
    // its direction; true when it started (name is ours)
    bool TryStartFgSitdown(); // 0x0066C3BC
    // (UpdateWalk; names after the addresses)
    // the own player with the King Tut Mask (or in the town state 9) stumbles after a random time (15 to 25 seconds)
    // while the animation allows it (IsDashAnim): true when Func665998 started it (name is ours)
    bool UpdateTumbleTimer(); // 0x00655940
    // (UpdateTumbleTimer) the own player stumbles (TUMBLE) where the ground ahead is even: no attribute and a flat
    // normal along the line of probes (IsUnevenAhead), no part of 95E93E three quarters of a unit ahead and not on
    // the unit of the railroad crossing arms (false: m_Unknown1552 is set or a test fails; name is ours)
    bool StartTumble(); // 0x00665998
    // (inline) whether the ground at distance ahead (turned by angle) has an attribute (GetAttribute95E740At) or a
    // normal steeper than 0.9 (name is ours)
    DECOMP_NOINLINE inline bool IsUnevenAhead(f32 distance, s32 angle); // 0x00763718
    // shows the name of item at the unit (x, z) over the player (BsBalloonChat): a usual item or one of Func769190, not
    // buried, no mushroom; not while a name is shown (true: shown)
    // the struggle out of a hole or of a sting (UpdateInHole, UpdateJellySting): the circle pad and the buttons speed
    // up the animation and use up m_StruggleLeft (true: free; name is ours)
    bool UpdateStruggle(); // 0x00653F80
    // the footstep at position with the ground of the field there (the second argument is not used; name is ours)
    void PlayStepSound(const nn::math::VEC3* position, bool unknown); // 0x00654D08
    // the emoticon with the tool animation of the outfit (names are ours)
    void StartEmoticon(u8 emoticon); // 0x00654C48
    // the wait animation from frame; a player of another console ended its action (ACTION_FLAG_UNKNOWN_3)
    void EndRemoteAction(f32 frame); // 0x00654CEC
    // the sounds of a jump and of a landing: attribute FIELD_ATTRIBUTE_NUM takes the ground at the position of the
    // player, else the walk sound of the attribute
    void PlayJumpSoundAt(u8 attribute); // 0x00654DB4
    DECOMP_NOINLINE void PlayJumpSound(u32 walkSound, u32 groundValue); // 0x00654E7C
    void PlayLandSoundAt(u8 attribute); // 0x00654EC8
    DECOMP_NOINLINE void PlayLandSound(u32 walkSound, u32 groundValue); // 0x00654F90
    // the hair, eyes, bee sting and outfit are taken from the saved appearance of the player into the model
    // (name is ours; Create embeds the same code)
    void UpdateAppearance(); // 0x0068B2E4
    // (a distance from the bed: half a unit and 15; set by the static initializer; name after the address)
    static f32 s_Unknown94EF14;
    // the names of the files of AnnouncementFile (name is ours)
    static const char* s_AnnouncementFiles[3];
    // a player actor of playerNo as a child of BsPlayerMgr (NULL without it; name is ours)
    static oml::framework::Process* Create(netgame::PlayerNo playerNo, const nn::math::VEC3_* position,
                                           const math::Angle16Vec3* rotation, u32 arg, u8 unknown1); // 0x006541FC
    // (names are ours)
    static SvPlayerInitiative* GetInitiativeOf(netgame::PlayerNo playerNo); // 0x00654254
    void StopShobon(); // 0x0065426C
    // the music of a complete collection (fadeHornet: the music of the hornets fades first)
    void StartFanfareComplete(bool withDelay, bool fadeHornet); // 0x00654290
    // the item becomes unlocked for the catalog of the player
    void UnlockItem(const SvFgName& item); // 0x0065432C
    bool StartFtrBedLiedown(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown5,
                            u8 unknown6); // 0x00654360
    // turns towards angle (NULL: the rotation of the state)
    bool TurnToward(const s16* angle); // 0x006543B8
    void ResetUnknown84C(); // 0x00654414
    // m_Body4FC into the world of this frame (not for actions whose info has 2 in the bits 0..1 of unknown6)
    void UpdatePushBody(); // 0x00654434
    // the update of the current action and what follows it (Calc; false: Calc stops)
    bool CalcAction(); // 0x00654540
    // (CalcAction, the own player) starts an action from the buttons, an interaction, a seat or a pitfall; true when
    // one started (name is ours)
    bool CheckStartActions(); // 0x0065A3F4
    // (CheckStartActions, sitting; the own controlled player with input this frame) on the button of Func7636DC the
    // actions of the held item (watering can, drink, umbrella (TryStartUmbrellaRotate), beans, ice cream, sparkler),
    // with it or Func4DED78 the blowing tools (bubble wand, dandelion puffs, pinwheel, tweeter); true when one started
    // (name is ours)
    bool TryStartSitToolAction(); // 0x00682B58
    // the actions of the button (not sitting or swimming): a blowing tool in the hand (with Func4DED78), the fall into a
    // hole under the player on the outdoor field (with the input of this frame), then TryStartFillHole, TryStartReleaseAction (not in
    // SIGNBOARD_WAIT) and TryStartPressAction (name is ours)
    DECOMP_NOINLINE bool CheckStartButtonActions(bool isCheckOnly); // 0x006787F4
    // (CheckStartButtonActions; not decompiled yet, names after the addresses)
    // (with the input of this frame and bit 5 of the stamp) outdoors a hole or a pattern (a pattern only with a valid
    // own save) in front of the player is filled (fgobj::RequestUnknown07, StartFillHoleWait); else TryStartPickUp (name is
    // ours)
    bool TryStartFillHole(bool isCheckOnly); // 0x0067CC90
    // in a private room the furniture in front (PICK_UP_FTR) or an item on the ground there (RequestPickUpAt) is picked
    // up, unless the room has company (a message), the pockets are full or PlayerStageWork::unk_0x18 is set (its first
    // slot); on the outdoor field RequestPickUpAt (name is ours)
    bool TryStartPickUp(bool isCheckOnly); // 0x00678AB0
    // (the button released this frame: bit 6 of Stamp::unknownF in the previous and not in the current stamp, one stamp
    // earlier on the AutoCamp; only outdoors; name is ours) GO_SWIM_FAIL when TryStartGoSwim finds the water blocked,
    // NET_SWING with a net in the hand
    bool TryStartReleaseAction(bool isCheckOnly); // 0x00683E9C
    // (names are ours) with the wet suit on, not swimming yet and the ground 1 unit ahead valid: the water 2.3 units ahead
    // is a quarter unit below the player or more (a jump, the water there must take a circle of 14.5) or the ground
    // 2.7 and 3 units ahead takes it (walking in); then (isStart, not isCheckOnly) the tool is put away (umbrella or
    // tool, PUTAWAY_HELD_ITEM / UMBRELLA_PUTAWAY with NEXT_JUMP or NEXT_GO_SWIM) or JUMP / GO_SWIM starts; *isNotBlocked is 0
    // when the way into the water is blocked (or g_Byte0x951155; the caller starts GO_SWIM_FAIL), else 1 (may be NULL)
    DECOMP_NOINLINE bool TryStartGoSwim(u8* isNotBlocked, bool isStart, bool isCheckOnly); // 0x0067CDBC
    // (the button pressed this frame (Func7636DC); name is ours) outdoors (not in SIGNBOARD_WAIT): without a left-arm
    // tool TryStartStrcAction and TryStartShakeTree (0: false), then by the tool: STAR_PRAY (no tool, the camera tilted
    // up and a shooting star) or StartRodCast, then TryStartGoSwim, TryStartShakeTree again (no tool), StartUseItem
    // and GO_SWIM_FAIL at blocked water (not with a net); indoors TryStartMoveFtr, FTR_SWITCH_HIGH (the own player)
    // and TryStartResetCenterVoice
    DECOMP_NOINLINE bool TryStartPressAction(bool isCheckOnly); // 0x0067C998
    // (the inline copy; name is ours) the furniture of Func150458 on the unit 1 ahead, when the player faces it (its
    // rotation within 0x2800 of the angle from it to the player): its unit, the center of the unit of the player (at
    // the height of the player) and the angle from there to the furniture
    DECOMP_NOINLINE bool FindFtrSwitchHigh(s32* x, s32* z, nn::math::VEC3* position, math::Angle16* angle); // 0x007663A8
    // FTR_SWITCH_HIGH at the unit of the furniture (name is ours)
    DECOMP_NOINLINE bool StartFtrSwitchHigh(s32 x, s32 z, const nn::math::VEC3* position, const math::Angle16* angle); // 0x0067F968
    // (Reset Surveillance Center, g_ModuleReMoCntA9F8 and not m_Unknown5AC[1]; name is ours) the player stands on the
    // unit below (7, 2) within 1.6 units of its center, facing north (within 0x2000 of 0x8000), i.e. in front of the
    // voice-recognition machine (Nookipedia: saying "scramble" into the microphone sends Resetti out):
    // RESET_CENTER_VOICE_RECOGNITION_INIT
    DECOMP_NOINLINE bool TryStartResetCenterVoice(bool isCheckOnly); // 0x00688080
    // (A button; name is ours) the structure in front of the player (20 ahead; the structure must also be 20 ahead of
    // a point 0.7 units to the left or right): ROD_FISH_SHOW when AcStrc::vf_0x88, a face cutout (AcStrc::vf_0x90) with
    // SIGNBOARD_WAIT when the player stands on the floor unit below it (the face goes round 0..4), on the AutoCamp the
    // fire pit (structure 201, Func1502F0): with a player of a town outside Japan or by day (6:00..18:59) the warming
    // animation NPC_WARMING_2/_1 towards the fire (not with a party popper), at night AUTOCAMP_DANCE (also with
    // isCheckOnly in the original); false: nothing to do
    DECOMP_NOINLINE bool TryStartStrcAction(bool isCheckOnly); // 0x0068A854
    // (A button; name is ours) a grown tree of size 2 at the unit 26 ahead (not in Main Street with other players; the
    // ground there at most one unit above the player and the unit reachable, Func614B90): requests the shaking
    // (fgobj::UNIT_ACTION_SHAKE, handle in m_Unknown844) and starts SHAKE_TREE_WAIT; 2: started (or isCheckOnly),
    // 0: the request failed, 1: no tree to shake
    DECOMP_NOINLINE u32 TryStartShakeTree(bool isCheckOnly); // 0x0068434C
    // (the inline copy) the point 26 in front of the player with its height (GetPositionTo; name is ours)
    DECOMP_NOINLINE inline void GetShakeTreePoint(nn::math::VEC3* out) const; // 0x00763DE4
    // (CheckStartActions; the own player with input this frame) in Club LOL the buttons of s_StartActionBits start
    // UNKNOWN_227; outdoors bit 2 / 1 of the input take the next / previous tool from the pockets (g_PlayerWork.
    // pocketSlot), with withPutAway bit 3 puts the tool away (with full pockets Func30F704 drops it, Func30BB68 starts
    // TOOL_PUTAWAY_FULL); true when one started (name is ours)
    DECOMP_NOINLINE bool TryStartToolSwap(bool withPutAway); // 0x00683FF8
    // BEGIN_FALL_IN_HOLE at the unit (ActionFallInHole without unknown2; name is ours)
    DECOMP_NOINLINE bool StartBeginFallInHole(s32 x, s32 z); // 0x0066BD1C
    // RECOVER onto a free unit around the player: walkable (attribute flag 0x01), no field object with a model whose
    // byte 2 is set, reachable (Func614B8C) and, with checkPlayers, not the unit of another player; without such a
    // unit it tries again without checkPlayers (false: none; name is ours)
    bool RecoverToNearbyUnit(bool checkPlayers); // 0x0067FD74
    // the bits of Stamp::unknownE that CheckStartActions tests, in order (meaning of the second byte unknown)
    struct StartActionBit
    {
        u8 bit;
        u8 unknown1;
    };
    static const StartActionBit s_StartActionBits[4];
    // (end of CalcAction) the speed and the rotations x/y are updated (unless done in this frame), m_PrevRotation
    // takes the rotation (PlayerActionInfo::prevRotationFollows) and the position moves by m_Speed in the
    // direction m_PrevRotation.y (name is ours)
    void MoveForward(); // 0x0068E484
    // after the action of the frame: a fainted player is lifted onto higher ground behind him (ACTION_FLAG_UNKNOWN_40),
    // the tools are updated, then the model, the emoticon, the audio position and m_Body4FC; always true
    bool UpdateAfterAction(); // 0x00655B48
    // (the slingshot is held) the shots fly on until they hit a body or leave SLINGSHOT_RANGE, the flying sound
    // follows the first shot, the models of the slingshot follow the shots (name is ours)
    void UpdateSlingshotShots(); // 0x0066741C
    // (TUMBLE, after the tools) the spilled drink and the down effects move in xz with the player (m_Position minus
    // m_BackupPosition), turned to its rotation y (name is ours)
    void MoveTumbleEffects(); // 0x00688450
    // after UpdateModel: the effects and sounds of the animation of the frame: the effects of swimming (hands, feet,
    // ripple) or of diving, the step sounds, foot marks and run smoke of walking, the steps of the door animations,
    // and the foot marks where the player starts to walk (name is ours)
    void UpdateAnimEffects(); // 0x00666134
    // the effects of the feet while swimming start at the feet when they do not run / follow the feet (names are
    // ours)
    void StartSwimFootEffects(); // 0x00678FB4
    void UpdateSwimFootEffects(); // 0x0067C880
    // (Calc, the controlled player) the exit of the unit in front of the feet (attribute 95E740, not held back by the
    // TransitionMgr): in Village, a held item that cannot stay (CanKeepHeldItemAt Downtown) is put away first;
    // otherwise (without isForced only while Func5C67C4 and demo::MakeOrderWarp allow it, and when
    // UpdateFossilDigTour does) the player starts the action of the entrance type towards the exit point and
    // keeps the exit in m_ExitIndex; true: started (name is ours)
    DECOMP_NOIPA bool TryStartExit(bool isForced); // 0x0068E730
    // (the position of BsShowMgr::GetShownPosition) m_Unknown870 kind 9 at position and the bits of the 3x3 units
    // around it in g_PlayerWork.stage.unitMarks[0] (name is ours)
    void MarkShownPosition(const nn::math::VEC3* position); // 0x00673F74
    bool ShowItemName(const SvFgName* item, s32 x, s32 z); // 0x0066551C
    // hides the name of ShowItemName (true: it was shown)
    bool HideItemName(); // 0x0066AB4C
    // the item under the player is looked up again after 15 frames, the name is hidden (name is ours)
    DECOMP_NOINLINE void ResetItemNameLookup(); // 0x0067F3D8
    // m_Unknown870 gets kind 5 / 2, the unit of the player and the center of the unit x, z (two copies of an inline
    // function in the original; names are ours)
    DECOMP_NOINLINE void SetUnknown870Kind5(s32 x, s32 z); // 0x0065A108
    DECOMP_NOINLINE void SetUnknown870Kind2(s32 x, s32 z); // 0x006611FC
    void SetUnknown870Kind3(s32 x, s32 z); // 0x006611B8 (name is ours)
    DECOMP_NOINLINE void SetUnknown870Kind6(s32 x, s32 z); // 0x0066AD5C (name is ours)
    DECOMP_NOINLINE void SetUnknown870Kind7(s32 x, s32 z); // 0x0066AC64 (name is ours)
    DECOMP_ALWAYS_INLINE void ProcessScoopHit();
    // an item at x, z was pulled out (PULL_MAIN): SetUnknown870 kind 8; for a weed the own player also counts it for the
    // Garden Grooming initiative and the census (name is ours)
    void OnPullOut(s32 x, s32 z, SvFgName item); // 0x0066ACA8
    // (the own player) a feather of the Festivale day (Func309C6C 9) counts in the census (name is ours)
    DECOMP_NOINLINE void AddFestivaleFeatherCaught(); // 0x00661240
    // a bean lands: SE_OBJ_MAME_LAND once per actor (Actor::m_Unk bit 0), with isSway the grass at the position sways
    // (name is ours)
    static void OnBeanLand(Actor* actor, const nn::math::VEC3* position, const void* owner, bool isSway); // 0x00661288
    // the grass sways at the center of the unit of position (fgobj::SwayFgAtPosition), isMarked as SwayFgAtPosition
    // (name is ours)
    static void SwayFgAtUnitOf(const nn::math::VEC3* position, bool isMarked); // 0x006612E0
    // ... at the unit x, z (name is ours)
    static void SwayFgAtUnit(s32 x, s32 z, bool isMarked); // 0x006613B0
    // the item of the unit x, z (negative: the unit in front of the player) on layer is picked up (PICK_UP_WAIT; with
    // isTest only whether it can be; false: nothing to pick up, a flower on attribute 172; name is ours)
    bool RequestPickUpAt(s32 x, s32 z, u8 layer, u8 unknown8, bool isTest); // 0x00661524
    // starts PlayerAction::PICK_UP_WAIT (data ActionPickUpMain; the item is converted with fgobj::ConvertLuckyClover;
    // name is ours)
    DECOMP_NOINLINE bool StartPickUpWait(const SvFgName* item, s32 x, s32 z, u8 layer, u8 placeType, const nn::math::VEC3* position,
                         u8 unknown8); // 0x00661850
    // starts PlayerAction::FTR_BED_LIEDOWN_PREPARE (name is ours)
    bool StartFtrBedLiedownPrepare(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown5); // 0x00661770
    // starts PlayerAction::COFFEE_SERVE_2 / CHANGE_TOOL / CHEST_CLOSE / ROD_OUT (names are ours)
    bool StartCoffeeServe2(u8 unknown0); // 0x006617C0
    bool StartChangeTool(const SvFgName* item, u8 unknown4); // 0x006617EC
    bool StartChestClose(u8 unknown0); // 0x00661824
    bool StartRodOut(const nn::math::VEC3* position, u8 next); // 0x006618E0
    // by the unlocked items of the player: item is the last one of kind (item::Kind) that is missing (not all of the
    // kind are unlocked, item is not, and one fewer than ItemNameRange::count are; false without the player;
    // BeginDiveEnd: no scallop talk then; name is ours)
    bool IsLastMissingOfKind(u32 kind, const SvFgName* item); // 0x006889DC
    // the unit in front of the player: one unit ahead (two with isFar); when that is still the unit of the player, half as
    // far again (then true). center: the center of the unit with the height of the player, position: the point ahead with
    // the height of the ground (names are ours)
    DECOMP_NOINLINE bool GetFrontUnit(nn::math::VEC3* center, s32* x, s32* z, nn::math::VEC3* position,
                                      bool isFar); // 0x0076379C
    // the point at the reach s_Unknown94EF14 from the center of the unit x, z towards position; isInReach: position is
    // within that reach (name is ours)
    DECOMP_NOINLINE nn::math::VEC3 GetUnitApproachPosition(const nn::math::VEC3* position, s32 x, s32 z,
                                                           bool* isInReach) const; // 0x00764B1C
    // the tilt (angle x) of the player at position over the unit x, z: PLAYER_CONST_887C48 degrees and 5/6 of the
    // slope towards the center of the unit in the curved world (name is ours)
    DECOMP_NOINLINE math::Angle16 GetUnitTiltAngle(const nn::math::VEC3* position, s32 x, s32 z) const; // 0x007657D4
    // the highest ground around the center of the unit x, z and around the point halfway to the player, relative to base
    // (a quarter of a unit in the four directions; isOther: FdInfo::Func6C8C4C instead of GetHeight; name is ours)
    DECOMP_NOINLINE f32 GetHighestGroundAround(s32 x, s32 z, bool isOther, f32 base) const; // 0x00765E4C
    // (the body of StartRodOut, which ARMCC inlines into UpdateRodWait; name is ours)
    DECOMP_ALWAYS_INLINE bool StartRodOutImpl(const nn::math::VEC3* position, u8 next);
    // starts PlayerAction::FAINT with the kind (ActionFaint::Kind) at the position of GetFaintPosition (with flag 24 or in
    // the exhibition StartIdleOrRetrieveTool instead; name is ours)
    bool StartFaint(u8 kind); // 0x00665C8C
    // starts PlayerAction::FTR_HOLD_WAIT at position with angle (from the modules; name is ours)
    bool StartFtrHoldWait(const nn::math::VEC3* position, const math::Angle16* angle); // 0x00665D40
    // starts the jump into the sea (PlayerAction::JUMP) to target; a long jump when the water lies more than two
    // units below the player (name is ours)
    bool StartJump(const nn::math::VEC3* target, math::Angle16 angle); // 0x00665D8C
    // starts PlayerAction::FALL_IN_HOLE into the hole of the unit x, z (ActionFallInHole; name is ours)
    bool StartFallInHole(s32 x, s32 z, bool unknown); // 0x00665E1C
    // the position where the fainted player wakes up: in the village in front of its house (GetHouseFrontPosition), in
    // the downtown (1024, 0, 528) once the town hall structure is placed, in the AutoCamp stages GetExitAreaFrontPosition
    // of exit 0, else GetFaintFallbackPosition (inline copy in the shared code; name is ours)
    DECOMP_NOINLINE nn::math::VEC3 GetFaintPosition() const; // 0x00765C00
    // its own position, or a unit in front (z) of the town hall structure in the village, of STRUCTURE_ISLAND_HUT on
    // the island, or of the NPC with the model "ttl" on a tour (on the field height; inline copy in the shared code;
    // name is ours)
    DECOMP_NOINLINE nn::math::VEC3 GetFaintFallbackPosition() const; // 0x00766BAC
    // the center of the units with FdInfo::Get95E740 == index (the exit index of TryStartExit) at the height of the
    // player (a function-local static; NULL without a field or such units; inline copy in the shared code; name is ours)
    DECOMP_NOINLINE const nn::math::VEC3* GetExitAreaCenter(s8 index) const; // 0x00763EB4
    // a unit (z) from GetExitAreaCenter against the direction of the exit point of TransitionMgr (a function-local
    // static; NULL if either is missing; inline copy in the shared code; name is ours)
    DECOMP_NOINLINE const nn::math::VEC3* GetExitAreaFrontPosition(u32 index) const; // 0x007643B4
    // the position 12 in front of the player on the ground (inline copy in the shared code; name is ours)
    DECOMP_NOINLINE inline void GetFrontPosition(nn::math::VEC3* out) const; // 0x007645E0
    // (the own player) FieldMusic::FadeKind17 (name is ours)
    void FadeFieldMusicKind17(s32 time); // 0x00661468
    // m_Unknown870 gets kind 4, the unit of the player and x, z of position (name is ours)
    void SetUnknown870Kind4(const nn::math::VEC3* position); // 0x006656BC
    // the effect effectId at position with the rotation y of the player (into handle, the one before is released
    // first; NULL: a temporary handle); the rotation is written to outRotate (when not NULL); nothing with
    // ACTION_FLAG_UNKNOWN_23 (inline copy in the shared code; name is ours)
    DECOMP_NOINLINE void StartEffect(SeadParticleHandle* handle, math::Angle16Vec3* outRotate, u32 effectId,
                                     const nn::math::VEC3* position); // 0x007658D4
    // (UpdateDigHole) the particle of digging at the unit x, z (SwayFgAtPosition first): PARTICLE_CG_SCP_DIG(_SAND),
    // isGet (the dug item) PARTICLE_CG_SCP_DIGGET_SOIL / _SAND (sand: FIELD_ATTRIBUTE_SAND_16 at the part; name is
    // ours)
    DECOMP_NOINLINE void StartDigEffect(s32 x, s32 z, bool isGet); // 0x00763AD4
    // the same for a stump: PARTICLE_CGU_FG_DIGSTUMP_SOIL / _SAND (name is ours)
    DECOMP_NOINLINE void StartDigStumpEffect(s32 x, s32 z); // 0x00764708
    // the follower of the player (BsNpcMgr::PassToGuardOwner) follows to the door (0: none; name is ours)
    static s32 SetGuardFollowGoal(const nn::math::VEC3* goal, u32 doorKind); // 0x0067862C
    // the own player shakes the tree at the unit (fgobj::SwingTreeAt) (inline copy in the shared code; name is ours)
    DECOMP_NOINLINE inline void SwingTreeAt(s32 x, s32 z); // 0x00765BA8
    // (SHAKE_TREE_WAIT / SHAKE_TREE_MAIN) the distance of the player from the center of the tree (a function-local
    // static of both updates; name is ours)
    static f32 GetShakeTreeDistance();
    // (UpdateBuryHole) the particle of burying at the unit: PARTICLE_CG_SCP_BURY(_SAND) (sand: FIELD_ATTRIBUTE_SAND_16
    // at the part; name is ours)
    DECOMP_NOINLINE void StartBuryEffect(s32 x, s32 z); // 0x00763E08
    // the effects of patting the filled hole at the unit by EffectGround (s_PatEffects) into handle1 / handle2 (both
    // are released first); an effect with a callback gets the transform again and its particle callback (name is
    // ours)
    DECOMP_NOINLINE void StartPatEffects(SeadParticleHandle* handle1, SeadParticleHandle* handle2, s32 x,
                                         s32 z); // 0x007659BC
    // the model effect of digging and burying at position: "t_scoop_sand" in m_ScoopSandEffect on sand
    // (FIELD_ATTRIBUTE_SAND_16 at the part), else CreateScoopEffect (kind: s_ScoopEffectAnims; name is ours)
    void StartScoopEffect(const nn::math::VEC3* position, math::Angle16 angle, u32 kind); // 0x00670A8C
    // with ACTION_FLAG_NEED_PROCESS: clears it, SetUnknown870Kind5 and StartPlaceActionAtEntry at the unit x, z of the
    // action data (ActionDigHole, ActionDigOutItem; item is not used; false: the flag was not set; name is ours)
    bool ProcessScoopAtUnit(const SvFgName* item); // 0x0067C770
    // (inline parts of UpdateNetSwing; names are ours)
    DECOMP_ALWAYS_INLINE void StartNetSplash(const nn::math::VEC3* position, f32 height, f32 radius);
    DECOMP_ALWAYS_INLINE void StartNetCatch(const SvFgName* item);
    DECOMP_ALWAYS_INLINE void SetUnknown870(u8 kind, s32 x, s32 z);
    // starts PlayerAction::PICK_UP_SHOW_OFF with the picked up form of item (inline part of UpdatePickUpWait; name is
    // ours)
    DECOMP_ALWAYS_INLINE void StartPickUpShowOff(const SvFgName* item, s32 x, s32 z, u8 placeType,
                                                 const nn::math::VEC3* position);
    // the inventory of a player (NULL: none; name is ours)
    DECOMP_NOINLINE static SvPlayerInventory* GetInventoryOf(netgame::PlayerNo player); // 0x0065A210
    // m_Rotation.y chases target by scale of the difference, at most maxStep and at least minStep a frame; true when
    // it is there (name is ours)
    DECOMP_NOINLINE bool ChaseRotationY(s16 target, f32 scale, s16 maxStep, s16 minStep); // 0x0065A228
    // (the own player; ModuleCafe) the music of the cafe is requested with the fade PLAYER_CONST_887D04 / started once
    // (ACTION_FLAG_COFFEE_MUSIC; names are ours)
    void RequestCoffeeMusic(); // 0x0065A308
    void StartCoffeeMusic(); // 0x0065A344
    // the float of the rod is held at the right hand (false: no tool bank; name is ours)
    bool HoldRodFloat(); // 0x00661640
    bool Func65E580(nn::math::VEC3* position, math::Angle16* angleY, f32* speed); // 0x0065E580
    // (the controlled player) the shobon of the music (FieldMusic::RequestShobon with PLAYER_CONST_887B64)
    void RequestShobon(); // 0x00652244
    // the push of m_Body4FC moves the player (by PlayerActionInfo::unknown6 bits 0..1: 2 always, 1 never, else only the
    // controlled player); PlayerState::FLAG_PUSHED_BY_COLLISION while it is pushed
    void ApplyPush(); // 0x00652274
    // m_Unknown84C/m_Unknown850 from the distance (x, z) of the right hand to the target of vf_0x5C (name after the
    // address)
    void Func65234C(); // 0x0065234C
    // starts MENU_SHOW_OFF with the item (shown towards the camera)
    bool StartMenuShowOff(const SvFgName* item); // 0x006523B0
    // starts SWIM_FAST (name is ours)
    bool StartSwimFast(u8 unknown0, u32 frame); // 0x00652400
    // starts IDLE with the frame (true when the player is already idle)
    bool StartIdle(f32 frame); // 0x00652444
    // m_Rotation.x / m_Rotation.y moves to target in m_Unknown5AC[4] / m_Unknown5AC[5] steps (true when it is there)
    bool StepRotationXTo(math::Angle16 target); // 0x006524A0
    bool StepRotationYTo(math::Angle16 target); // 0x00652540
    // the kind of the ground at position for the effects of running and sliding (0: none; only with
    // ACTION_FLAG_IS_OUTDOOR): 1 stone, 2 soil, 3 bare soil, 4 snow, 5 sand, 9 water; in the rain 6 sand, 7 bare soil,
    // else 8 (names are ours)
    enum EffectGround
    {
        EFFECT_GROUND_NONE = 0,
        EFFECT_GROUND_STONE = 1,
        EFFECT_GROUND_SOIL = 2,
        EFFECT_GROUND_BARE_SOIL = 3,
        EFFECT_GROUND_SNOW = 4,
        EFFECT_GROUND_SAND = 5,
        EFFECT_GROUND_WET_SAND = 6,
        EFFECT_GROUND_WET_BARE_SOIL = 7,
        EFFECT_GROUND_WET = 8,
        EFFECT_GROUND_WATER = 9,
        EFFECT_GROUND_NUM = 10,
    };
    // (an inline function of the original whose copy lies in the shared code)
    DECOMP_NOINLINE u32 GetEffectGround(const nn::math::VEC3* position) const; // 0x007642B4
    // the smoke of the running steps at position (not while it hits a wall or walks slower than Func651E94; with
    // isFull the full size, else 0.75)
    void PutRunSmoke(const nn::math::VEC3* position, const math::Angle16* angleY, bool isFull); // 0x006525E0
    // the effect of sliding into handle (the one before is released)
    void PutSlideEffect(SeadParticleHandle* handle, const nn::math::VEC3* position, const math::Angle16* angleY); // 0x00652710
    // the effects of PutRunSmoke by EffectGround
    static const s32 s_RunSmokeEffects[EFFECT_GROUND_NUM];
    // an effect by EffectGround with the callback of its particles (s_SlideEffects, s_DownEffects)
    struct GroundEffect
    {
        s32 effectId;
        sead::ptcl::PtclCallback callback;
    };
    // the effects of PutSlideEffect
    static const GroundEffect s_SlideEffects[EFFECT_GROUND_NUM];
    // the effects of PutChangeEffect
    static const GroundEffect s_ChangeEffects[EFFECT_GROUND_NUM];
    // the two effects of StartPatEffects by EffectGround (effect id < 0: none)
    struct PatEffect
    {
        GroundEffect first;
        GroundEffect second;
    };
    static const PatEffect s_PatEffects[EFFECT_GROUND_NUM];
    // the effect of the ground at the root bone when the outfit changes (not with ACTION_FLAG_UNKNOWN_23/24; the one
    // before is released; name is ours)
    void PutChangeEffect(); // 0x0067D2AC
    // the outfit was changed: SV_ACTIVITY_OUTFIT_CHANGED and (not in a dream) the initiative LuckyItem when the player
    // meets its checks (only for the own player and not with isUncounted; name is ours)
    void OnOutfitChanged(bool isUncounted); // 0x0066ABCC
    // the sips taken from a drink (item::PARAM_KIND_DRINK; 0 for other items; name is ours)
    DECOMP_NOINLINE static u32 GetDrinkSips(const SvFgName* item); // 0x0076C968
    // another player, or the own player in a demo (name is ours)
    DECOMP_NOINLINE bool IsRemoteOrInDemo() const; // 0x00763658
    // the effects of PutDownEffects in front of the player (PARTICLE_CGU_PLY_DOWN_*)
    static const GroundEffect s_DownEffects[EFFECT_GROUND_NUM];
    // the particle callback of PARTICLE_CGU_PLY_DOWN_RAIN (SeadParticle::LandCallback: PARTICLE_CGU_LANDWATER on the
    // ground, PARTICLE_CG_WATER in the water)
    static void DownRainLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl); // 0x0068A844
    // the effects of a fall in front of the player: PARTICLE_CGU_PLY_DOWN_TRACK on snow and sand (not far below the
    // player), then (not with ACTION_FLAG_UNKNOWN_23) the effect of s_DownEffects (names are ours)
    void PutDownEffects(); // 0x00655748
    // the positions of a swing (each may be NULL; without vf_0x5C all are the position): front 39 in front of the
    // head, side1/side2 13 to the sides (+90/-90 degrees) of the point 5 behind it, at the height of the field (name
    // is ours)
    void GetSwingPositions(nn::math::VEC3* front, nn::math::VEC3* side1, nn::math::VEC3* side2); // 0x0076346C
    // a swing that passed frame sways the field objects in front of the player, at frame + 1 at side1, at frame + 2
    // at side2; a large one (IsLargeFgAt) swings (name is ours)
    void UpdateSwing(f32 frame); // 0x006555B4
    // the particle callbacks of the slide effects (SeadParticle::LandCallback: wet ground and water / sand: the splash
    // PARTICLE_CG_WATERS in the water; snow: PARTICLE_CG_SNOW on the ground and PARTICLE_CG_WATER in the water)
    // the soap bubble of the bubble blower (PARTICLE_CGU_ITM_SOAPBUBBLE) bursts at a player (in the radius
    // FdInfo::UNIT_WORLD_SIZE_HALF_XF around it and at most 42 above it), else it lands like the other effects
    // (name is ours)
    static void SoapBubbleLandCallback(sead::ptcl::EmitterInstance* emitter,
                                       sead::ptcl::PtclInstance* ptcl); // 0x00687EE8
    static void SlideWaterLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl); // 0x00683E5C
    // the particle callbacks of the thrown beans (PARTICLE_CGU_ITM_BEAN_THROW, also of the NPCs; the user data is the
    // thrower): BeanHit with the velocity scales 1.0, or 0.25 in the AutoCamp stages (names are ours)
    static void BeanCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl); // 0x00683E48
    static void BeanCallbackAutoCamp(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl); // 0x0068C530
    // a bean particle lands: at a player or an NPC (not the thrower; in the radius PLAYER_CONST_887B6C and at most
    // 42 above it) it bounces off (PARTICLE_CGU_ITM_BEAN_BOUND, an NPC gets the beans by slot 0xE8), in the water it
    // splashes (PARTICLE_CG_WATER), on the ground it bounces (the thrower gets the position by slot 0x40) unless it
    // is in a hole; below the ground nothing happens (the particle is not removed) (name is ours)
    DECOMP_NOINLINE static void BeanHit(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl, f32 figureVelocityScale,
                        f32 directionalVelocityScale); // 0x00685F6C
    static void SlideSandLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl); // 0x00683E68
    static void SlideSnowLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl); // 0x00683E74
    // HumanAnimName::CHAIR_SITDOWN_WAIT_1 (from the frame of CHAIR_SLEEP_WAIT_1 when that plays) (name is ours)
    void PlaySitWaitAnim(f32 morphFrames); // 0x00657934
    // HumanAnimName::PUTAWAY_WAIT_1, swimming first SWIM_GET_WAIT_1 (name is ours)
    void PlayPutAwayAnim(); // 0x00657814
    // (inline in UpdateModel; the copy has no caller in code.bin) the positions of the bones after the model update
    // (name is ours)
    DECOMP_EMIT_COPY inline void UpdateBonePositions(); // 0x00657DBC
    // the dive effects follow the head and the feet (name is ours)
    void UpdateDiveEffects(); // 0x00657E9C
    // coming up from a dive: bubbles at the left or right hand (frames 1 and 25), the splash and the water model at the
    // head and SE_ACT_SEA_SUBMERGE_UP before the end of SWIM_UP_1 (name is ours)
    void UpdateDiveRiseEffects(bool isLeftHand); // 0x00657F9C
    // the held item of the player is cleared when it is a drink (item::PARAM_KIND_DRINK; it was spilled) (name is ours)
    DECOMP_NOINLINE static void ClearSpilledDrink(netgame::PlayerNo player); // 0x006581D0
    // on a tour stage TourResult::IsTourItem of the item (name is ours)
    // the player drops the balloon of the player (an outfit with a held tool of kind item::PARAM_KIND_BALLOON)
    DECOMP_NOINLINE static void ClearHeldBalloon(netgame::PlayerNo player); // 0x0065EB30
    // starts the place action of the field objects at the unit of position (inline copy)
    DECOMP_NOINLINE void StartPlaceActionAtPosition(const nn::math::VEC3* position) const; // 0x00764610
    static bool IsTourItemOnTourStage(const SvFgName* item); // 0x00658220
    // TourData::Func76F828 of the item (false without a tour) (name after the address)
    DECOMP_NOINLINE static bool Func658244(const SvFgName* item); // 0x00658244
    // (the own player) s_CameraPosition becomes position (name is ours)
    DECOMP_NOINLINE void SetCameraPosition(const nn::math::VEC3* position); // 0x00658268
    // (the own player) the camera starts the boat ride / camera::StartState2; ACTION_FLAG_CAMERA_CHANGED (names are ours)
    DECOMP_NOINLINE void StartBoatCamera(); // 0x0065829C
    DECOMP_NOINLINE void StartCameraState2(); // 0x006582CC
    // (the own player) the camera ends its state / starts state 12 / 6 (ACTION_FLAG_CAMERA_CHANGED; names are ours)
    DECOMP_NOINLINE void EndCameraState(); // 0x00661494
    DECOMP_NOINLINE void StartCameraState12(); // 0x006614C4
    // (the own player) camera::EndState12 (ACTION_FLAG_CAMERA_CHANGED; name is ours)
    DECOMP_NOINLINE void EndCameraState12(); // 0x0067063C
    DECOMP_NOINLINE void StartCameraState6(); // 0x006614F4
    // (inline) the state is no longer sleeping or sitting, and swimming after isSwimming (name is ours)
    void SetRestStateFlags(bool isSwimming)
    {
        m_State.flags2.Set(PlayerState::FLAG2_SLEEPING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_STRC, false);
        m_State.flags2.Set(PlayerState::FLAG2_SITTING_OTHER, false);
        m_State.flags.Set(PlayerState::FLAG_SITTING_BOAT, false);
        m_State.chairDist = 0;
        m_State.flags.Set(PlayerState::FLAG_SWIMMING, isSwimming);
    }
    // the NPCs are told that the player fell into a pitfall (BsNpcMgr::OnFallToPitfall; name is ours)
    DECOMP_NOINLINE static void NotifyFallToPitfall(); // 0x00685F50
    // m_SwimLimitEffect and m_SwimLimitRippleEffect are released (only EndDive calls it; name is ours)
    void ReleaseDiveParticles(); // 0x006702D4
    // starts PARTICLE_CG_PLY_SWIMLIMIT in front of the diving player (not when it runs); it is emitted more often the
    // further m_UnknownA92 has counted down (name is ours)
    void StartSwimLimitParticle(); // 0x0066BF40
    // the brightness of the model after the position unless the action keeps it (CAMERA_FLAG_UNKNOWN_0); false then
    // (name is ours)
    DECOMP_NOINLINE bool UpdateBrightness(); // 0x00658330
    // the actions DIVE_END, DOOR_EXIT, MOVE_FTR and THROW_INSECTFISH with their data (names are ours)
    bool StartDiveEnd(const SvFgName& item, f32 unknown4, u8 unknown8); // 0x00658370
    bool StartDoorExit(u8 unknown0, u8 unknown1); // 0x00658400
    bool StartMoveFtr(const nn::math::VEC3* position, const math::Angle16* angle); // 0x00658434
    DECOMP_NOINLINE bool StartThrowInsectfish(const SvFgName* item, const nn::math::VEC3* position, u8 unknown9,
                                              u8 unknown10); // 0x00658480
    // (inline copy) the pockets of the player are full (no empty slot; false without the player) (name is ours)
    DECOMP_NOINLINE bool IsPocketsFull() const; // 0x007631EC
    // (the own player) the camera looks at a face-cutout board from 32 units in front of position (a structure there
    // may move it); sets ACTION_FLAG_CAMERA_CHANGED (name is ours)
    void StartFaceCutoutCamera(const nn::math::VEC3* position, math::Angle16 angle); // 0x0066AE70
    // the matrix of Kapp'n's boat (false without the boat) (name is ours)
    DECOMP_NOINLINE static bool GetBoatMatrix(nn::math::MTX34* out); // 0x0067F4C0
    // the position of the seat on the boat, relative to its matrix (VEC3_ZERO without the boat) (name is ours)
    static nn::math::VEC3 GetBoatSeatOffset(u32 seat); // 0x00688004
    // the angle of the boat (0x2000 without it) (name is ours)
    DECOMP_NOINLINE static math::Angle16 GetBoatAngleY(); // 0x0066AE24
    // (inline copy) the seat of the player on the boat (by Func5C1DA0, else the player number) (name is ours)
    DECOMP_NOINLINE u8 GetBoatSeat() const; // 0x00766580
    // (inline copy) the position of the boat (the player's own without it) (name is ours)
    DECOMP_NOINLINE nn::math::VEC3 GetBoatPosition() const; // 0x00764D9C
    // (inline copy) the world position of the player's seat on the boat (the boat's position without its matrix) (name
    // is ours)
    DECOMP_NOINLINE nn::math::VEC3 GetBoatSeatPosition() const; // 0x007666D4
    // (inline copies) the place on the boat the player steps on before the seat (VEC3_ZERO: none; seats 1 and 3) /
    // the place in front of the boat where the player boards (from GetDockBasePosition) / the base of it (beside the
    // structure STRUCTURE_ISLAND_STORAGE_BIN, else the player's position) / the player landed in the boat (the boat
    // rocks) (names are ours)
    nn::math::VEC3 GetBoatStepPosition() const; // 0x00766840
    // (inline copy) the place on the boat the player steps on when getting up from the seats 0 and 2 (the seat itself
    // for the seats 1 and 3; VEC3_ZERO without the boat) (name is ours)
    nn::math::VEC3 GetBoatGetUpStepPosition() const; // 0x00766954
    nn::math::VEC3 GetBoatDockPosition() const; // 0x00766D70
    nn::math::VEC3 GetDockBasePosition() const; // 0x0076567C
    DECOMP_NOINLINE static void RockBoat(); // 0x00764D50
    // (inline copy) the item is unlocked for the player (in the encyclopedia or catalog; false without the player) (name
    // is ours)
    DECOMP_NOINLINE bool IsItemUnlocked(const SvFgName& item) const; // 0x00763340
    // (inline copy) the player has all insects (BeginNetCatch: ActionNetCatch::isAllBugsCaught; false without the
    // player) (name is ours)
    DECOMP_NOINLINE bool HasCaughtAllInsects() const; // 0x00766534
    // all fish are in the encyclopedia of this player (a copy of a header inline function; name is ours)
    DECOMP_NOINLINE bool HasCaughtAllFish() const; // 0x00766098
    // all sea creatures (KIND_DIVE_FISH) are unlocked (name is ours)
    DECOMP_NOINLINE bool HasCaughtAllSeaCreatures() const; // 0x00766650
    // an item of the kind is in the pockets of the player (name is ours)
    DECOMP_NOINLINE bool HasItemKindInPockets(item::Kind kind) const; // 0x0076437C
    // (the own player, not in a dream or on a diving tour) unlocks the sea creature and counts it in the activity, the
    // badge, the size record, the initiatives and the census (name is ours; the counterpart of OnCatchFish)
    DECOMP_NOINLINE void OnCatchSeaCreature(const SvFgName& item); // 0x00674030
    // a caught sea creature counts for the timer window and on a diving tour for the score (isPocketsFull is unused;
    // name is ours)
    void CountSeaCreatureCatch(const SvFgName& item, bool isPocketsFull); // 0x0068BEDC
    // (BeginExitHole) BsNpcMgr::OnMoveOutPitfall, if the NPC manager exists (name is ours)
    DECOMP_NOINLINE void NotifyMoveOutPitfall(); // 0x00683C58
    // (the own player, the end of EMOTICON) by ActionEmoticon::endKind: 1 StartRest, 2 THINK, 3 Func6741B4(true), else
    // EMOTE_DONE and StartTalkAction (false: the action is not EMOTICON or the player is not controlled; name is ours)
    bool EndEmoticonAction(); // 0x00686748
    // the head turns to target while the action allows it (PlayerActionInfo::canTurnHead; name is ours)
    bool SetHeadTarget(const nn::math::VEC3* target, u32 frames, s16 divisor, s16 returnDivisor); // 0x0067C7CC
    // starts ROOM_EDIT_BEGIN (name is ours)
    bool StartRoomEditBegin(); // 0x00670898
    // starts CRACKER_SETOFF (ActionCrackerSetoff; name is ours)
    DECOMP_NOINLINE bool StartCrackerSetoff(u8 isTalk); // 0x0067086C
    // starts FIRE_SETOFF with the sparkler or roman candle tool (ActionFireSetoff; name is ours)
    DECOMP_NOINLINE bool StartFireSetoff(const SvFgName* tool); // 0x0067456C
    // the action of using item (by item::ParamKind; mostly StartToolAction: the held tool must be of the same kind);
    // isCheckOnly: only whether it would start (names are ours)
    DECOMP_NOINLINE bool StartUseItem(const SvFgName* item, bool isCheckOnly); // 0x0066B1A0
    DECOMP_NOINLINE bool StartToolAction(PlayerAction::Name action, item::ParamKind kind, bool isCheckOnly); // 0x00682D74
    // (StartUseItem, TryStartSitToolAction) with an umbrella in the hand, unless its TF_UMB_ROTATE_1 still plays:
    // UMBRELLA_ROTATE (name is ours)
    DECOMP_NOINLINE bool TryStartUmbrellaRotate(bool isCheckOnly); // 0x0068425C
    // GO_SWIM / LEAVE_WATER to target (names are ours)
    bool StartGoSwim(const nn::math::VEC3& target, math::Angle16 angle); // 0x0066BC8C
    DECOMP_NOINLINE bool StartLeaveWater(const nn::math::VEC3& target, math::Angle16 angle); // 0x0066BCD4
    // ENTER_CONNECTION_WALK, with isWalk2 ENTER_CONNECTION_WALK_2 or (with isAutocamp) ENTER_AUTOCAMP
    // (ActionEnterConnectionWalk; name is ours)
    DECOMP_NOINLINE bool StartEnterConnectionWalk(const nn::math::VEC3& position, const nn::math::VEC3& remotePosition,
                                                  const math::Angle16* angle, u8 unknown9, bool isWalk2,
                                                  bool isAutocamp); // 0x0066BD58
    // ENTER_DOWNTOWN (ActionEnterConnectionWalk without remotePosition; name is ours)
    DECOMP_NOINLINE bool StartEnterDowntown(const nn::math::VEC3& position, const math::Angle16* angle,
                                            u8 unknown9); // 0x0068A368
    // (StartUseItem) with the toy hammer: in a multiplayer session HAMMER_SWING at another player in reach of the
    // hammer body (GetHammerBody: its radius + 16 around, between its bottom - 42 and its top), at an obstacle ahead
    // (IsHammerBlocked) HAMMER_SWING with target 4, else HAMMER_BEGIN (name is ours)
    DECOMP_NOINLINE bool TryStartHammer(bool isCheckOnly); // 0x0068A184
    // the collision body of the toy hammer: in front of the player a bit to the side, from 0.35 units above the
    // player up to a unit (BeginHammerBegin embeds it; names are ours)
    DECOMP_NOINLINE void GetHammerBody(nn::math::VEC3* center, f32* radius, f32* height) const; // 0x00766740
    void GetHammerBodyInline(nn::math::VEC3* center, f32* radius, f32* height) const;
    // ahead of the player: the edge between stone/wood (FIELD_ATTRIBUTE_STONE_17/WOOD_18) and other ground on a field
    // item of kind 2, or ground more than half a unit higher (also a bit to the side) (name is ours)
    DECOMP_NOINLINE bool IsHammerBlocked() const; // 0x007651B8
    // sets ACTION_FLAG_UNKNOWN_31 while the player is controlled (false otherwise; name after the address)
    bool Func65E5BC(); // 0x0065E5BC
    // the talk action of the player's posture: SIT_TALK when sitting, SWIM_TALK when swimming, else TALK (name is ours)
    void StartTalkAction(); // 0x0066B554
    // BsNpcMgr::OnPlayerStartEmoticon / OnPlayerEndEmoticon, if the NPC manager exists (names are ours)
    DECOMP_NOINLINE void NotifyStartEmoticon(u8 emoticon, s32 npcNotify); // 0x00689BB4
    DECOMP_NOINLINE void NotifyEndEmoticon(u32 emoticon, s32 npcNotify); // 0x00687E50
    // UpdateDigOutItem on the Item-Matching and the Fossil Finder's tours: a pair scores a point, the item goes to the
    // result (the other arguments are not used; name is ours)
    void NotifyTourDigOut(s32 x, s32 z, const SvFgName* item, bool isPocketsFull, bool isPair); // 0x00687E6C
    // the own player confirms the pending place request (fgobj::FinishPendingRequest: the dug item goes back; name is
    // ours)
    DECOMP_NOINLINE void FinishPendingPlaceRequest(); // 0x00765B90
    DECOMP_NOINLINE void CancelPendingPlaceRequest(); // 0x00764774
    // (the own player, not in the Dream Suite) a snowflake was caught: the initiative Snag a Snowflake and the census
    // count it (name is ours)
    void OnCatchSnowflake(const SvFgName& item); // 0x0067415C
    // the four points of the tool at the hand (ToolBank::GetToolPoints; a copy of a header inline function in the
    // original; name is ours)
    DECOMP_NOINLINE bool GetToolPoints(nn::math::VEC3* point0, nn::math::VEC3* point1, nn::math::VEC3* point2,
                                       nn::math::VEC3* point3); // 0x007632E4
    // FdInfo::IsPart95E93ENonZero holds at position and at eight points at radius around it, whose surface lies
    // within 1 of the one at position (a copy of a header inline function in the original; name is ours)
    bool IsPart95E93EAround(const nn::math::VEC3* position, f32 radius) const; // 0x007650E0
    // (inline copy) the held item of the player (SvFgName::s_Empty without the player) (name is ours)
    DECOMP_NOINLINE const SvFgName* GetHeldItem() const; // 0x0076338C
    // (inline copy) the item is one of the six silver tools (axe, net, rod, shovel, can, slingshot; name is ours)
    DECOMP_NOINLINE static bool IsSilverTool(const SvFgName* item); // 0x00769704
    // a golden tool (name is ours; a copy of a header inline function in the original)
    DECOMP_NOINLINE static bool IsGoldenTool(const SvFgName* item); // 0x007690BC
    // the held item may stay held when the player enters stage: it is a tool (item::CLOTHES_PART_TOOL in its
    // item::OutfitParam) and stage is KIND_OUTDOOR (TryStartExit; name is ours; a copy of a header
    // inline function in the original)
    DECOMP_NOINLINE static bool CanKeepHeldItemAt(const SvFgName* item, stage::Name stage); // 0x007691A8
    // the sparkle effects of the flowers watered at the unit x, z (the area by the can held by the player)
    DECOMP_NOINLINE void StartWaterEffectsAt(s32 x, s32 z); // 0x0076478C
    // the controlled player waters the flowers at the unit x, z (the area by the can held by the player)
    DECOMP_NOINLINE void WaterAt(s32 x, s32 z); // 0x00765B14
    // (UpdateRaiseWateringCan; names are ours) where the water of the can hits: the height at target nearer to the
    // player (the ground or the background) that lies below the right hand; above the player on the line from the
    // nozzle (1.5 times the way down to the height of the player), 6 or more below it 1.05 units in front of the player
    DECOMP_NOINLINE inline void GetWaterHitPosition(nn::math::VEC3* out, s16 angle, const nn::math::VEC3* target,
                                                    const nn::math::VEC3* nozzle); // 0x00764054
    // the effect where the water from the bone "eff" of the can hits (target: in front of the player): ripples on
    // water (attribute of the part not 0), else the wet mark on the ground unless a body is hit around it
    void PutWaterHitEffect(const nn::math::VEC3* target, s16 angle); // 0x00670B38
    // the watering area of the can held by the player (fgobj::WaterArea; name is ours)
    DECOMP_ALWAYS_INLINE s32 GetHeldCanArea() const;
    // the message files of PlayerAction::ANNOUNCEMENT (the table 0x0094EFA4; names are ours)
    enum AnnouncementFile : u8
    {
        ANNOUNCEMENT_FILE_SYS_PLAYER = 0,    // SysPlayerLabel
        ANNOUNCEMENT_FILE_SYS_ERROR = 1,     // SysErrorLabel
        ANNOUNCEMENT_FILE_SYS_GET_BADGE = 2, // SYS_Get_Badge
    };
    // start MESSAGE (message of file; the player looks at target, NULL: VEC3_ZERO) / HAMMER_SWING / ROD_FAIL (the
    // float lands at floatPosition, the player looks at position) (names are ours)
    bool StartMessage(u8 message, u8 file, const nn::math::VEC3* target); // 0x0067FBA0
    // (UpdateHammerBegin embeds it, TryStartHammer calls it)
    DECOMP_NOINLINE bool StartHammerSwing(u8 target, u32 targetId, const nn::math::VEC3* position,
                                          math::Angle16 angle); // 0x0067FC8C
    bool StartHammerSwingInline(u8 target, u32 targetId, const nn::math::VEC3* position, math::Angle16 angle);
    // CHANGE_EQUIP_SANTA_BAG with isEquip; putting the bag away needs it in the hand or in the pockets of the
    // player (name is ours)
    bool StartChangeEquipSantaBag(u8 isEquip); // 0x00684530
    bool StartSlingshotShootEnd(u8 isTurn); // 0x006845DC (name is ours)
    // TRANSACTION_PASS with the kind (row of s_TransactionAnims) and the item (name is ours)
    bool StartTransactionPass(u8 kind, const SvFgName* item); // 0x00684608
    // (names are ours) USE_MEDICINE and TRANSACTION_PUTAWAY
    bool StartUseMedicine(u8 isCured); // 0x00688A8C
    bool StartTransactionPutaway(u8 kind, u8 isTalkAfter); // 0x00688B24
    // the tool / the umbrella is put away, then FTR_BED_LIEDOWN follows (names are ours)
    bool StartPutawayHeldItemToBed(const nn::math::VEC3* position, math::Angle16 angle, u8 isRightSide,
                                   u8 unknown7); // 0x00682E08
    bool StartUmbrellaPutawayToBed(const nn::math::VEC3* position, math::Angle16 angle, u8 isRightSide,
                                   u8 unknown7); // 0x00688C1C
    // (name is ours) TRANSACTION_RECEIVE_1: the player walks to target (NULL: stays) and faces it
    bool StartTransactionReceive(u8 kind, const nn::math::VEC3* target); // 0x00688B58
    bool StartRodFail(const nn::math::VEC3* position, const nn::math::VEC3* floatPosition); // 0x0067FCE0
    // (StartRodCast) the point 94 in front of the player on the ground (out may be NULL); whether the float can land
    // there: not above the player and in something of the field (Func6F9D80; name is ours)
    DECOMP_NOINLINE inline bool GetRodCastPoint(nn::math::VEC3* out); // 0x00764B98
    // casts the held fishing rod (ROD_BEGIN when the float can land, else ROD_FAIL; the float starts at the float
    // of the tool bank or the player); isCheckOnly: only whether the tool is a fishing rod (name is ours)
    bool StartRodCast(bool isCheckOnly); // 0x0067066C
    // (names are ours) AUTOCAMP_DANCE at position (called from ModuleAutoCamp), CHEST_WAIT (only called from a
    // module), FILL_HOLE_WAIT at the unit, SIGNBOARD_WAIT at position with the face 1..4
    DECOMP_NOINLINE bool StartAutocampDance(const nn::math::VEC3& position, const math::Angle16* angle); // 0x00670770
    bool StartChestWait(u8 unknown0); // 0x006707BC
    DECOMP_NOINLINE bool StartFillHoleWait(s32 x, s32 z); // 0x006707E8
    DECOMP_NOINLINE bool StartSignboardWait(const nn::math::VEC3& position, math::Angle16 angle, u8 face); // 0x0067081C
    // starts PlayerAction::ANNOUNCEMENT: the player says the message of file with the animation (one line, see
    // PlayerAnnouncement; value goes to m_Unknown146C; name is ours)
    bool StartAnnouncement(u8 file, u8 message, u16 anim, u32 isLoop, const SvFgName* item, u32 extraFrames,
                           u32 isTurnToCamera, u32 cameraState, u32 waitFrames, u32 value); // 0x0067F9C0
    // (inline copies; they call the game code 0x004E4614 / 0x004E4A94 with a temporary object of 16 bytes, which calls
    // AcFtrBed::CheckGetOut) the test of the side of the bed at position (behind the sleeping player) for the input
    // 2 / 4 of FTR_BED_SLEEP: AcFtrBed::GetOutResult (right / left: ftr::CheckBedGetOutRight / Left; names are ours)
    s32 CheckBedSideRight(const nn::math::VEC3* position, math::Angle16 angle); // 0x0076638C
    s32 CheckBedSideLeft(const nn::math::VEC3* position, math::Angle16 angle); // 0x00766564
    // (inline copies) the test of the place to the left / right of the seat at position (StandupCheck; the player
    // sits on a structure: at the seat itself; names are ours)
    s32 CheckStandupLeft(const nn::math::VEC3* position, math::Angle16 angle);  // 0x00766AC8
    s32 CheckStandupRight(const nn::math::VEC3* position, math::Angle16 angle); // 0x00766D08
    // starts FTR_CHAIR_SITDOWN on the seat at position (ActionFtrChairSitdown; on IsTownState(7) at random with
    // ActionFtrChairSitdown::unknown7; name is ours)
    bool StartFtrChairSitdown(const nn::math::VEC3* position, math::Angle16 angle, u8 side, u8 isStrc); // 0x0066B598
    // FTR_CHAIR_SITDOWN_PREPARE with the data of FTR_CHAIR_SITDOWN (name is ours)
    // starts HALLOWEEN_CHANGE: item is put on as slot (SLOT_NUM and above: nothing), then the player rests or talks
    // (names are ours)
    bool StartHalloweenChange(const SvFgName* item, u8 slot, u8 isRest); // 0x00689BF8
    // starts CHANGE_OUTFIT_INDOOR_THINK with the outfit of mannequin (name is ours)
    bool StartChangeOutfitIndoorThink(u8 mannequin, u8 unknown1); // 0x00689C38
    // starts TRANSACTION_RECEIVE_2 (kind: the row of s_TransactionAnims; name is ours)
    bool StartTransactionReceive2(u8 kind); // 0x00689C6C
    bool StartFtrChairSitdownPrepare(const nn::math::VEC3* position, math::Angle16 angle, u8 side,
                                     u8 isStrc); // 0x0067F910
    // BARBER_CHANGE_APPEARANCE (out of range: unchanged); a Mii mask copies its Mii into the save of the player and
    // sends it (PlayerSendMii; name is ours)
    bool StartBarberChangeAppearance(s8 hairStyle, s8 hairColor, s8 eyeColor, const SvFgName* item,
                                     u8 unknown7); // 0x00684480
    // starts CHANGE_OUTFIT with up to three items (more are ignored; ActionChangeOutfit::isCameraAngle is set); a Mii
    // mask as the hat loads its Mii into the Mii of the player (name is ours)
    bool StartChangeOutfit(const ActionChangeOutfitItem* items, u32 itemNum, u8 isUncounted, u8 isAnimated,
                           u8 isQuick); // 0x0066B764
    // starts CHANGE_OUTFIT with the parts of outfit that differ from the saved outfit of the player (the accessory
    // first, then the hat, tops, under tops, bottoms, socks and shoes; at most three; name is ours)
    bool StartChangeOutfitTo(const SvPlayerOutfit* outfit, u8 isUncounted, u8 isAnimated, u8 isQuick); // 0x0066B890
    // starts CHANGE_OUTFIT without items (only when the player has a net entry; name is ours)
    bool StartChangeOutfitWithoutItems(u8 isCameraAngle, u8 isAnimated, u8 isQuick, u8 isCounted); // 0x0066BC14
    // starts FTR_CHAIR_STANDUP from the seat at position (ActionFtrChairStandup; name is ours)
    DECOMP_NOINLINE DECOMP_NOIPA bool StartFtrChairStandup(const nn::math::VEC3* position, math::Angle16 angle, u8 side,
                                                        u8 unknown6, u8 next); // 0x0066B6F8
    // stands up from the seat in the direction of the stick (m_Stamps[2].unknown10[1]: 1 front, 2 / 4 the sides):
    // true if FTR_CHAIR_STANDUP_WAIT was started; else a turn (CHAIR_SIT_TURN) or FTR_CHAIR_SIT_FAIL unless
    // isStandupOnly (name is ours)
    bool StartFtrChairStandupByStick(u8 waitFrames, bool isStandupOnly); // 0x0066C0AC
    // (inline in StartFtrChairStandupByStick; names are ours)
    DECOMP_ALWAYS_INLINE void StartFtrChairStandupWait(u8 side, const nn::math::VEC3* position, math::Angle16 angle,
                                                       u8 waitFrames);
    DECOMP_ALWAYS_INLINE void StartChairSitTurn(const nn::math::VEC3* position, math::Angle16 angle, u8 isLeft);
    DECOMP_ALWAYS_INLINE void StartFtrChairSitFail(u8 waitFrames);
    // the stick ends the credits (CREDITS_STATE_FADE) if the player can stand up in its direction (name is ours)
    void CancelCreditsByStick(); // 0x0068D94C
    // (inline copy) the furniture in front of the seat can be moved (MOVE_FTR; name is ours)
    bool CanMoveFtrFromSeat(); // 0x0076551C
    // (inline copy) the player sits on a seat that starts the credits (the field items 0x2070..0x2072 of the town;
    // name is ours)
    DECOMP_NOINLINE bool IsOnCreditsSeat(); // 0x00765DE4
    // (inline in UpdateFtrBedSleep) FTR_BED_TURN_PREPARE / FTR_BED_STANDUP_PREPARE / FTR_BED_FAIL with their data
    // (names are ours)
    DECOMP_ALWAYS_INLINE bool StartFtrBedPrepare(PlayerAction::Name action, const nn::math::VEC3* position,
                                                 math::Angle16 angle, u8 unknown5);
    DECOMP_ALWAYS_INLINE bool StartFtrBedFail(u8 unknown0);
    // (the own player) a fish / junk was caught: the census, the catalog, the Meow Coupon initiatives (names are ours)
    void OnCatchJunk(const SvFgName& item); // 0x006579B4
    DECOMP_NOINLINE void OnCatchFish(const SvFgName& fish); // 0x00657A4C
    DECOMP_NOINLINE void OnCatchInsect(const SvFgName& insect); // 0x0065E5E4
    // a frame of the emoticon (m_Unknown1556 counts up, m_Unknown5BA[0] down; when the arm animation changes, the
    // tool animation of the outfit is played again); true: canEnd and the frames of the emoticon are over (kind is
    // not read; name is ours)
    bool UpdateEmoticonFrame(u32 kind, bool canEnd); // 0x0065E918
    // the action is interrupted: the interrupt action of its PlayerActionInfo starts (IDLE: StartIdle), if there is
    // one; always true (name is ours)
    bool InterruptAction(); // 0x0065EB90
    // the blend frames of the idle animation after an interruption (name is ours)
    DECOMP_NOINLINE static f32 GetInterruptIdleFrame(); // 0x0067AF50
    // requests of an action with its action data (names are ours)
    bool StartChestOpen(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown); // 0x0065EC18
    DECOMP_NOINLINE bool StartUnknown227(u8 unknown); // 0x0065EC68
    bool StartDoorKnock(const nn::math::VEC3* position, const math::Angle16* angle, u32 isTalk, s32 sound,
                        u32 enterUnknown1); // 0x0065EC94
    bool StartFtrTurn(u8 unknown); // 0x0065ED10
    bool StartTrainWalkBegin(u8 unknown); // 0x0065ED3C
    // (no caller in code.bin or in the import tables of the modules found)
    bool StartTrainWalkPause(u8 unknown); // 0x00682DDC
    bool StartPostClose(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown); // 0x0065ED68
    // BURY_ITEM if isBury, else SCOOP_FILL_HOLE
    bool StartScoopFillHole(s8 x, s8 z, u8 unknown3, bool isBury, u8 unknown8); // 0x0065EDB8
    bool StartFortuneSeiza1(const nn::math::VEC3* position, math::Angle16 angle); // 0x0065EE30
    // (UpdateEmoticon passes the actor the bean particles of BeginBeans belong to) a bean that falls into the water:
    // SE_OBJ_MAME_WATER once per actor (bit 1 of Actor::m_Unk), the unit is marked (name is ours)
    static void OnBeanFallIntoWater(Actor* actor, const nn::math::VEC3* position, const void* owner); // 0x0065EA28
    // the resting action: SWIM_SLOW while swimming, BOAT_SITTING / FG_SITTING / FTR_CHAIR_SITTING while sitting (from
    // frame), else StartIdleOrRetrieveTool (name is ours)
    bool StartRest(f32 frame); // 0x0065A6E0
    // (names are ours; the arguments go into the action data unchanged)
    DECOMP_NOINLINE bool StartNetCatchPutaway(const SvFgName* item, u8 unknown4, u8 unknown5, const nn::math::VEC3* position); // 0x0065A7EC
    bool StartApproachDoor(const nn::math::VEC3* position, const math::Angle16* angle, u8 next, f32 frame,
                           u8 walkKind); // 0x0065A874
    bool StartWaitNpc(const math::Angle16* angle, u8 unknown3, u8 turnDivisor, u8 unknown4); // 0x0065A90C
    bool StartThink(f32 frame); // 0x0065A964
    // (names are ours) the sleep actions SLEEP, CHAIR_SLEEP_WAIT, CHAIR_SLEEP_2 and SWIM_SLEEP from frame
    bool StartSleep(f32 frame); // 0x00665FF8
    bool StartChairSleepWait(f32 frame); // 0x00684640
    bool StartChairSleep2(f32 frame); // 0x00684680
    bool StartSwimSleep(f32 frame); // 0x00678F74
    bool StartPostOpen(const nn::math::VEC3* position, math::Angle16 angle); // 0x0065A9A4
    // (name is ours) ROD_FISH_SHOW at the structure on the unit (x, z), facing angle
    DECOMP_NOINLINE bool StartRodFishShow(const math::Angle16* angle, s32 x, s32 z); // 0x00686854
    // (name is ours) a second copy of StartPostOpen with POST_OPEN_2
    bool StartPostOpen2(const nn::math::VEC3* position, math::Angle16 angle); // 0x00686898
    // FORTUNE_SEIZA_2 with the byte of its data (name is ours)
    bool StartFortuneSeiza2(u8 unknown0); // 0x006868E0
    // POST_CLOSE_2 with the data of ActionPostClose (name is ours)
    bool StartPostClose2(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown); // 0x00688214
    // (inline; name is ours) the body of UpdatePostOpen, also in UpdatePostOpen2
    DECOMP_ALWAYS_INLINE void UpdatePostOpenCommon();
    // the bodies of BeginPostClose/BeginPostClose2 and EndDigOutItem/EndDigItemEnd (ARMCC has a copy for each; names
    // are ours)
    DECOMP_ALWAYS_INLINE void BeginPostCloseCommon();
    DECOMP_ALWAYS_INLINE void EndDigOutItemCommon();
    bool StartRodBegin(const nn::math::VEC3* position, const nn::math::VEC3* target); // 0x0065A9EC
    // the model of the frame: the end of a one-time animation, the update of the model (a player of another console
    // with ACTION_FLAG_UNKNOWN_23 evaluates it every other frame), the positions of the bones (name is ours)
    void UpdateModel(); // 0x00654FDC
    // (UpdateModel) the model at the position raised by m_Unknown1538 and moved ahead by m_Unknown1548, turned to the
    // rotation, scaled by m_Unknown1524: m_Unknown1538 goes to the chair offset of m_Unknown1544 (over the frames of a
    // chair sit down/stand up animation less 10, else 20 frames), m_Unknown1548 to m_Unknown154C by 0.8 (unused is not
    // read; name is ours)
    void UpdateModelTransform(bool unused); // 0x0068DC8C
    // the position 12 in front of from in direction angle, at the height of the field (name is ours)
    static void GetPositionInFront(nn::math::VEC3* out, const nn::math::VEC3* from, math::Angle16 angle); // 0x00655204
    // the state of g_pUnknown976400 is 2 or 3 (name is ours)
    static bool IsUnknown976400Busy(); // 0x0065524C
    // (the own player in an AutoCamp stage) ends the camera state 26 once (name is ours)
    void EndAutoCampCamera(); // 0x006866F0
    // the outfit of the save data of a player (NULL: none; name is ours)
    DECOMP_NOINLINE static SvPlayerOutfit* GetOutfitOf(netgame::PlayerNo player); // 0x006552A8
    // the own player: ends the music of the cafe that ACTION_FLAG_COFFEE_MUSIC marks (name is ours)
    void FadeCoffeeMusic(); // 0x0065530C
    // DoAction unless name is the current action (true then; name is ours)
    bool ChangeAction(PlayerAction::Name name, const PlayerState* state = NULL, bool unknown = false); // 0x00655384
    // the actions FTR_BED_STANDUP and DOOR_ENTER with their data (names are ours)
    bool StartFtrBedStandup(const nn::math::VEC3* position, math::Angle16 angle, u8 unknown5, u8 unknown6,
                            u8 unknown7); // 0x0065539C
    bool StartDoorEnter(u8 unknown0, const nn::math::VEC3_* position, const math::Angle16* angle, u8 unknown1,
                        u8 unknown8); // 0x006553FC
    // the effects of a dive (PARTICLE_CG_PLY_DIVEBUBBLE at the head, PARTICLE_CG_PLY_DIVEFOOT at the feet) that do
    // not run yet (name is ours)
    void StartDiveEffects(); // 0x00655474
    DECOMP_NOINLINE void SetUnknown870Kind0(s32 x, s32 z); // 0x0065E890
    DECOMP_NOINLINE void SetUnknown870Kind1(s32 x, s32 z); // 0x0065E8D4
    // the kinds of SetMoveTargetSpeed: the rows of its table of {speed, step} (the speeds in PLAYER_CONST_887880;
    // names are ours, after the speeds and their callers)
    enum MoveSpeed
    {
        MOVE_SPEED_WALK = 0,           // 4.0 (UpdateWalk without the run buttons)
        MOVE_SPEED_WALK_SLOW_HALF = 1, // 1.6
        MOVE_SPEED_WALK_SLOW = 2,      // 3.2
        MOVE_SPEED_RUN = 3,            // 5.4 (UpdateWalk with B, L or R)
        MOVE_SPEED_RUN_FAST = 4,       // 6.48
        MOVE_SPEED_UNKNOWN_5 = 5,      // 3.2 * PLAYER_CONST_8878F4 (UpdateWalk while Func763D54)
        MOVE_SPEED_UNKNOWN_6 = 6,      // 3.2 * PLAYER_CONST_887910
        MOVE_SPEED_CUSTOM = 7,         // customSpeed
    };
    // the target speed of the movement by MoveSpeed (customSpeed above 0.01: MOVE_SPEED_CUSTOM with it) for
    // the circle pad strength and factor (at least twice PLAYER_CONST_88788C while the pad is used; slower when blocked;
    // with checkSlope faster downhill and slower uphill); the step to it is the one of the kind when it is faster than
    // speed, else the deceleration; gives the target speed (name is ours)
    f32 SetMoveTargetSpeed(u32 kind, u32 isBlocked, u32 checkSlope, f32 speed, f32 strength, f32 factor,
                           f32 customSpeed); // 0x0065E334
    // (6.0; a literal of the function, not a constant of .rodata)
    DECOMP_NOINLINE static f32 Func67AF44(); // 0x0067AF44
    // m_Body4FC: a cylinder of radius 16 and height 42 at m_BasePosition (ACTION_FLAG_UNKNOWN_85: at
    // vf_0x5C) in group 1 (name is ours)
    void SetupPushBody(); // 0x00653BCC
    // m_Body55C: the cylinder at center in group 16 with the functor of the tool (name is ours)
    void SetupToolBody(const nn::math::VEC3* center, f32 radius, f32 height); // 0x00653CA8
    // the center of the tool body becomes center (unless NULL), then the body is updated (falls into ObjcBody::Update)
    void UpdateToolBody(const nn::math::VEC3* center); // 0x006AD3FC (name is ours)
    // (the offset (0, -2, 6) of the held item for SetItem88CAtHand, unless it is an insect or a fish; the static is
    // set at every call)
    static const nn::math::VEC3* GetHandItemOffset(); // 0x00681D6C (name is ours)
    // (UpdateDive) moves PARTICLE_CG_PLY_SWIMLIMIT in front of the player (its interval by m_UnknownA92), starts the
    // ripples at m_UnknownA92 = PLAYER_CONST_887A64 and moves them below it, and holds SE_ACT_SEA_SWIM_BUBBLE (name
    // is ours)
    void UpdateSwimLimitEffects(); // 0x0067032C
    // (the own controlled player with input this frame) ends the current action with StartRest: on a stick input
    // (m_Stamps[2] position z), with withButtons on the buttons of bits 1..3 of unknownE, or when a button action
    // could start (CheckStartButtonActions; then ACTION_FLAG_UNKNOWN_59 is set); false: none (name is ours)
    bool TryInterruptByInput(bool withButtons); // 0x0067F618
    // the light effect of a golden or silver tool (PARTICLE_CGU_ITM_GLDLIGHT/SLVLIGHT) at a point of its model (an
    // offset from a bone of the axe/watering can/rod/net/slingshot, from the model of the shovel); isPutaway: 0 when
    // the tool is taken out, 1 when it is put away; nothing while ACTION_FLAG_UNKNOWN_23 is set (name is ours)
    void PutToolLightEffect(const SvFgName* tool, u32 isPutaway); // 0x006746D8
    // the sound se held by m_Audio (not while UTL_FLAG_FINALIZING); with setFlags ACTION_FLAG_UNKNOWN_17 and
    // ACTION_FLAG_UNKNOWN_18 are set (name is ours)
    void HoldSoundUnlessFinalizing(u32 se, bool setFlags); // 0x0068DC48
    // the index of the dive spot (a sea creature in the water) near position (out: its position), or less than 0
    // (name is ours)
    static s32 FindDiveSpot(const nn::math::VEC3_* position, nn::math::VEC3* out); // 0x0067F518
    // DIVE_END; with isAtSpot the sea creature of the dive spot at the player is caught (BsFishFieldMgr ends it) (name is
    // ours)
    void StartDiveEndAtSpot(bool isAtSpot, bool unknown8, f32 unknown4); // 0x0066AF58
    // (the own player, ACTION_FLAG_IS_INDOOR) MOVE_FTR at the furniture of the entry of ftr::g_Touch (isCheckOnly:
    // only whether it would start; called on the A button from TryStartPressAction); while m_Unknown5AC[1] runs (the
    // first frames of the wait) OnPressFtr instead (name is ours)
    bool TryStartMoveFtr(bool isCheckOnly); // 0x0066B02C
    // (inline functions of the original with copies in the shared code; names are ours) the own player has an entry in
    // ftr::g_Touch; A was pressed at the furniture of it: ftr::Touch::Switch switches the furniture in front (AcFtr::Switch,
    // m_IsOn) and returns it; switching the Magic Lamp (NAME_MAGIC_LAMP) tells Wisp (the NPC "gst"), who then appears
    // (ModuleIndoor; the lamp is AcFtr::FTR_KIND_YUTARO_LAMP by Item.bin; ModuleIndoor imports OnPressFtr as well)
    DECOMP_EMIT_COPY inline bool IsMovingFtr() const; // 0x00764804
    DECOMP_EMIT_COPY inline void OnPressFtr(); // 0x00763E78
    DECOMP_NOINLINE inline void OnPressMagicLamp(void* ftr); // 0x007664C4
    // (the own player, the end of the message of a caught insect, fish or sea creature) once no message runs: with
    // free pockets PUT_AWAY into the pockets (NEXT_SWIM while swimming, else NEXT_WAIT); with full pockets and isNoRoom
    // THROW_INSECTFISH; with full pockets after the choice of the message (m_Choice, -1: none yet) PUT_AWAY to
    // NEXT_FAIL (choice 0) or THROW_INSECTFISH, then the choice is reset. The animation by the kind: NET_PUTAWAY_1
    // (insects, feathers, snowflakes; mode 2), SWIM_PUTAWAY_1 (sea creatures; mode 3), else POLE_PUTAWAY_1 (mode 3)
    // (name is ours)
    void FinishCatchMessage(const SvFgName* item, bool isPocketsFull, bool isNoRoom,
                            const nn::math::VEC3* position); // 0x0068D11C
    // the position of the player, moved out of the circle around the talk actor of the demo when that is an NPC of
    // BsNpcMgr (radius PLAYER_CONST_8439E4 * 2 + 5, on the field height; returned in memory by ARMCC; inline copy in
    // the shared code; name is ours)
    DECOMP_NOINLINE nn::math::VEC3 GetPositionAwayFromTalkNpc() const; // 0x00764E24
    // the field objects an axe swing aims at: a grown tree of size 1 or more or a rock (FindFgInFront)
    static bool IsAxeTarget(const SvFgName* fg); // 0x0017D834 (name is ours)
    // the filter of FindFgInFront for TryStartFillHole: a hole or a pattern (name is ours)
    static bool IsHoleOrPattern(const SvFgName* fg); // 0x0018116C
    // the filter of FindFgInFront for the watering can: a flower or a wilted flower (a nop entry that falls into
    // SvFgName::IsFlowerOrWilted; name is ours)
    static bool IsWateringTarget(const SvFgName* fg); // 0x0076A934
    // the seat height of a furniture item (0: no seat; byte 3 of the room parameters, 16 when it is not positive)
    static s32 GetSeatHeight(const SvFgName* item); // 0x00769D04
    // sets PlayerState::chairDist from the seat at position (a rock, else the seats of layer 0 and, indoors, layer 1;
    // 16 without a seat) and m_Unknown1544 from it while sitting
    DECOMP_NOINLINE void SetChairDistAt(const nn::math::VEC3* position); // 0x00683C74
    // the first of the units at distance in front of the player (the direction and the direction +- spread) whose
    // field object passes filter and that Func614B90 allows; outPosition gets the last tested position
    bool FindFgInFront(s32* outX, s32* outZ, nn::math::VEC3* outPosition, f32 distance,
                       bool (*filter)(const SvFgName* fg), s32 spread); // 0x00763BF8 (name is ours)
    // starts PlayerAction::AXE_BOUNCE at the unit x, z with the axe item (the meaning of the flags is unknown)
    DECOMP_NOINLINE bool StartAxeBounce(u8 x, u8 z, bool isHard, SvFgName item, bool isAxeWorn, bool isBreakRock,
                        bool isPlaceAction); // 0x006616E8 (name is ours)
    // the processing of AXE_HIT once (ACTION_FLAG_NEED_PROCESS): SetUnknown870Kind3 and StartPlaceActionAtEntry at the
    // tree, a worn axe becomes the held item (EndAxeHit falls into it; name is ours)
    DECOMP_NOINLINE void ProcessAxeHit(); // 0x006826EC
    // the processing of AXE_BOUNCE once (ACTION_FLAG_NEED_PROCESS): a worn axe becomes the held item, SetUnknown870Kind2,
    // the axe goes into the net copy of the player, StartPlaceActionAtEntry for isPlaceAction (EndAxeBounce falls into
    // it; name is ours)
    DECOMP_NOINLINE void ProcessAxeBounce(); // 0x00682790
    // the own player with a tool to retrieve (ACTION_FLAG_NEED_RETRIEVE_TOOL, a kept tool in its save, a tool on the
    // model): an umbrella opens again (UMBRELLA_OPEN, not with Func5C2244), another tool comes back with
    // PUTAWAY_HELD_ITEM_TALK (isToolLight, emoticon; not with FLAG0_UNKNOWN_6 of g_PlayerWork.flags, Func5C2834 or
    // Func5C2244); FLAG0_UNKNOWN_6 is cleared; else StartIdle(frame); always true (name is ours)
    bool StartIdleOrRetrieveTool(f32 frame, bool emoticon); // 0x0067D14C
    // (EndInitialize, EndFinalize) the own player on an outdoor stage sets PlayerWork::UNK_FLAG_2 (not on a stage of
    // KIND_SCREEN; in the village not during DOOR_EXIT_WAIT; name is ours)
    void SetUnkFlag2IfOutdoor(); // 0x0068AED4
    // (inline functions of the original with copies in the shared code)
    bool Func7665AC(const nn::math::VEC3* position); // 0x007665AC
    // the player is outside of the box around the target of the camera (only on an outdoor stage; true without a
    // camera or with UnknownAAEAD4::FLAG1_UNKNOWN_0); stationRatio (m_Unknown1524) moves the near limit in z from
    // PLAYER_CONST_887C3C to -16 units (name is ours)
    DECOMP_NOINLINE bool IsOutsideCameraView(f32 stationRatio); // 0x00763090
    // the walking animation for the speed: NML_DASH_1(_G) above PLAYER_CONST_887880 * 4, NML_RUN_1 above
    // PLAYER_CONST_887880 * 3.2, else NML_WALK_1; with isNet NET_POSE_WALK_1 (_G after PlayerModel::Func70F240;
    // inline copy in the shared code; name is ours)
    DECOMP_NOINLINE u32 GetWalkAnim(f32 speed, bool isNet); // 0x00764638
    // the height of to after a step from from (true when it changed): the field height (GetHeightDefault while
    // sitting in the boat, else GetHeightOrBgHeight); the controlled player only stays above it; another player takes
    // it in the connection actions ENTER_CONNECTION_WALK_2..EXIT_AUTOCAMP (not EXIT_CONNECTION_WALK), else it
    // chases it by 0.7 unless from was below it and it is not above the ground at the position of m_State (inline
    // copy in the shared code; name is ours)
    DECOMP_NOINLINE bool AdjustStepHeight(nn::math::VEC3* to, const nn::math::VEC3* from); // 0x007648F4
    // the speed of that animation: from PLAYER_CONST_887890 (half of it with isNet) at a speed below twice
    // PLAYER_CONST_88788C up to 1 at PLAYER_CONST_887880 * 5.4, times PLAYER_CONST_887888 (inline copy in the shared
    // code; name is ours)
    DECOMP_NOINLINE f32 GetWalkAnimSpeed(f32 speed, bool isNet); // 0x00764A8C
    // (StartInitialize) the flags of the player and of the stage in m_ActionFlags (name is ours)
    void InitializeActionFlags(); // 0x0066BE04
    // (StartInitialize, the own player without other players) on a part of attribute 1 or 3 (GetAttribute95E93EAt) the
    // player moves to the center of the first free unit around it (x 0, -1, 1 .. -5, 5; z 0, -1, 1 .. -3, 3): with
    // attribute flag 0x01 and without a field object whose model has byte 2 set (name is ours)
    void RelocateFromBlockedUnit(); // 0x006708A8
    // (StartInitialize) the own player: the start actions UNKNOWN_7..UNKNOWN_11 become IDLE (with
    // ACTION_FLAG_UNKNOWN_12; UNKNOWN_7 also gives the players a party popper, PlayerReplaceHeldItemsEntry, 8 sets
    // ACTION_FLAG_UNKNOWN_55, 9 ACTION_FLAG_UNKNOWN_57, 11 UnknownAAEAD4::FLAG0_UNKNOWN_3) and BOAT_GET_UP_PREPARE becomes
    // BOAT_SITTING (also with FLAG0_UNKNOWN_3); then m_State gets the stage, the position, the rotation, the start action,
    // FLAG_MOVING and the flags2 of PlayerOwnWork::unk_0x1A (name is ours)
    void InitializeOwnState(); // 0x00688264
    // (DoAction, before the begin function; name is ours) the flags 0..3 of the action; the own player starts or ends
    // the demo order 5 when the action needs it (interrupted, TALK_POSE_UNKNOWN_6, or no talk pose while a demo order
    // runs) and takes PlayerActionInfo::nextAction for a talk pose; the tool in the hand is shown or hidden
    // (PlayerActionInfo::toolVisibility; hidden without a kept tool, while Func5C2834 (not for an umbrella) or
    // Func5C2244); another player shows the tool of its save (not in PUTAWAY_HELD_ITEM(_TALK)/UMBRELLA_OPEN/_PUTAWAY)
    // and in IDLE takes it into its outfit
    void PrepareDoAction(u8 previous, u8 next); // 0x0067B7D0
    // (DoAction, after the begin function) the own player: the state for the other machines (counter, stage, action,
    // position, rotation; sent at once for an action with isStateHeld); another player: m_Unknown888; then the flags
    // 22/23 of the model and ACTION_FLAG_UNKNOWN_8 when the action changed in its update (name is ours)
    void FinishDoAction(u8 previous, u8 next); // 0x0067741C

    // the player number and a value of the next player actor (the arguments of its creation; reset by StartInitialize;
    // names are ours)
    struct CreateArg
    {
        u8 playerNo; // 0x0 netgame::PlayerNo
        u8 unknown1; // 0x1 (AcPlayer::m_Unknown1B0)
    };
    static CreateArg s_CreateArg;
    // the position of the own player when it was initialized (name is ours)
    // the position the camera follows (GetCameraPosition, SetCameraPosition; name is ours)
    static nn::math::VEC3 s_CameraPosition;
    // (the float of the fishing rod of this player landed at position) m_Unknown870 gets kind 10, the unit of the
    // player and x, z of position (name is ours)
    void SetUnknown870Kind10(const nn::math::VEC3* position); // 0x0067867C
    // (TryStartExit) on a Fossil Finder's Tour TourResult::MarkHutIfFtrSame; true (name is ours)
    DECOMP_NOINLINE bool UpdateFossilDigTour(); // 0x00678648
    // (the packet handlers 0x00185F20..) the state of player in stage: a player in the current stage starts the
    // action of the state (SyncWithState first when the counter of the state is newer; not in UNKNOWN_2/SIT_BOAT);
    // otherwise ApplySvState (names are ours)
    static void ReceiveState(netgame::PlayerNo player, u8 stage, const PlayerState* state); // 0x006786AC
    // the applySv function of the action of the state, for an action with isStateHeld
    // (ReceiveState falls into it)
    DECOMP_NOINLINE static void ApplySvState(netgame::PlayerNo player, const PlayerState* state); // 0x00678798
    // the functions of an action (names are ours): Begin when the action starts (with the state it was started with,
    // NULL for none), Update every frame, End when the next one starts (with the next action and a copy of the state),
    // ApplySv puts the effect of a received action into the save data of a player who has no actor
    struct ActionFuncs
    {
        void (AcPlayer::*begin)(const PlayerState* state);           // 0x00
        void (AcPlayer::*update)();                                  // 0x08
        void (AcPlayer::*end)(PlayerAction::Name next, PlayerState* state); // 0x10
        void (*applySv)(netgame::PlayerNo player, const PlayerState* state); // 0x18
    };
    // (written by the import table of static.crs for the actions of the modules)
    static ActionFuncs s_ActionFuncs[PlayerAction::COUNT];

    // the functions of the actions (by PlayerAction::Name)
    // HIDE (0)
    void BeginHide(const PlayerState* state); // 0x001D2270
    void UpdateHide(); // 0x00652810
    void EndHide(PlayerAction::Name next, PlayerState* state); // 0x006548CC
    static void ApplySvHide(netgame::PlayerNo player, const PlayerState* state); // 0x006866D8
    // INTERRUPTION (1)
    void BeginInterruption(const PlayerState* state); // 0x0066FC90
    void UpdateInterruption(); // 0x0065F80C
    void EndInterruption(PlayerAction::Name next, PlayerState* state); // 0x00664AE0
    static void ApplySvInterruption(netgame::PlayerNo player, const PlayerState* state); // 0x0068A81C
    // UNKNOWN_2 (2)
    void BeginUnknown2(const PlayerState* state); // 0x006837E4
    void UpdateUnknown2(); // 0x00679D8C
    void EndUnknown2(PlayerAction::Name next, PlayerState* state); // 0x0067E9FC
    static void ApplySvUnknown2(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCE0
    // SIT_BOAT (3)
    void BeginSitBoat(const PlayerState* state); // 0x0068D398
    void UpdateSitBoat(); // 0x0068CD44
    void EndSitBoat(PlayerAction::Name next, PlayerState* state); // 0x0068CD9C
    static void ApplySvSitBoat(netgame::PlayerNo player, const PlayerState* state); // 0x0068DB34
    // UNKNOWN_4 (4)
    void BeginUnknown4(const PlayerState* state); // 0x0065E220
    void UpdateUnknown4(); // 0x006548C8
    void EndUnknown4(PlayerAction::Name next, PlayerState* state); // 0x006576DC
    static void ApplySvUnknown4(netgame::PlayerNo player, const PlayerState* state); // 0x00688000
    // UNKNOWN_5 (5)
    void BeginUnknown5(const PlayerState* state); // 0x006871F0
    void UpdateUnknown5(); // 0x00680340
    void EndUnknown5(PlayerAction::Name next, PlayerState* state); // 0x00682E70
    static void ApplySvUnknown5(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD50
    // IDLE (6)
    void BeginIdle(const PlayerState* state); // 0x00659F70
    DECOMP_NOINLINE void UpdateIdle(); // 0x0065370C
    void EndIdle(PlayerAction::Name next, PlayerState* state); // 0x00654B7C
    static void ApplySvIdle(netgame::PlayerNo player, const PlayerState* state); // 0x006866EC
    // UNKNOWN_7 (7)
    void BeginUnknown7(const PlayerState* state); // 0x00685ED0
    void UpdateUnknown7(); // 0x0067E97C
    void EndUnknown7(PlayerAction::Name next, PlayerState* state); // 0x00681CB8
    static void ApplySvUnknown7(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD40
    // UNKNOWN_8 (8)
    void BeginUnknown8(const PlayerState* state); // 0x0068CB20
    void UpdateUnknown8(); // 0x0068BBB0
    void EndUnknown8(PlayerAction::Name next, PlayerState* state); // 0x0068C4F8
    static void ApplySvUnknown8(netgame::PlayerNo player, const PlayerState* state); // 0x0068DB20
    // UNKNOWN_9 (9)
    void BeginUnknown9(const PlayerState* state); // 0x0068D798
    void UpdateUnknown9(); // 0x0068CEFC
    void EndUnknown9(PlayerAction::Name next, PlayerState* state); // 0x0068D2C0
    static void ApplySvUnknown9(netgame::PlayerNo player, const PlayerState* state); // 0x0068DB38
    // SIT_STUMP (10)
    void BeginSitStump(const PlayerState* state); // 0x0067F3D4
    void UpdateSitStump(); // 0x00672264
    void EndSitStump(PlayerAction::Name next, PlayerState* state); // 0x00677014
    static void ApplySvSitStump(netgame::PlayerNo player, const PlayerState* state); // 0x0068C900
    // UNKNOWN_11 (11)
    void BeginUnknown11(const PlayerState* state); // 0x00683C34
    void UpdateUnknown11(); // 0x0067ABFC
    void EndUnknown11(PlayerAction::Name next, PlayerState* state); // 0x0067EBC4
    static void ApplySvUnknown11(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCF4
    // UNKNOWN_12 (12)
    void BeginUnknown12(const PlayerState* state); // 0x0068C824
    void UpdateUnknown12(); // 0x0068AF98
    void EndUnknown12(PlayerAction::Name next, PlayerState* state); // 0x0068BC4C
    static void ApplySvUnknown12(netgame::PlayerNo player, const PlayerState* state); // 0x0068DAB8
    // WALK (13)
    void BeginWalk(const PlayerState* state); // 0x006599B0
    void UpdateWalk(); // 0x00652818
    DECOMP_NOINLINE void EndWalk(PlayerAction::Name next, PlayerState* state); // 0x006549FC
    static void ApplySvWalk(netgame::PlayerNo player, const PlayerState* state); // 0x006866DC
    // SLIDE (14)
    void BeginSlide(const PlayerState* state); // 0x00659D94
    void UpdateSlide(); // 0x0065360C
    void EndSlide(PlayerAction::Name next, PlayerState* state); // 0x00654B20
    static void ApplySvSlide(netgame::PlayerNo player, const PlayerState* state); // 0x006866E8
    // TALK (15)
    void BeginTalk(const PlayerState* state); // 0x00669F0C
    void UpdateTalk(); // 0x0065B6C8
    void EndTalk(PlayerAction::Name next, PlayerState* state); // 0x006608C0
    static void ApplySvTalk(netgame::PlayerNo player, const PlayerState* state); // 0x0068A148
    // SIT_TALK (16)
    void BeginSitTalk(const PlayerState* state); // 0x0067ECD0
    void UpdateSitTalk(); // 0x006710CC
    void EndSitTalk(PlayerAction::Name next, PlayerState* state); // 0x00676E0C
    static void ApplySvSitTalk(netgame::PlayerNo player, const PlayerState* state); // 0x0068C8AC
    // LIE_TALK (17)
    void BeginLieTalk(const PlayerState* state); // 0x00677604
    void UpdateLieTalk(); // 0x00667D98
    void EndLieTalk(PlayerAction::Name next, PlayerState* state); // 0x0066F83C
    static void ApplySvLieTalk(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF68
    // SWIM_TALK (18)
    void BeginSwimTalk(const PlayerState* state); // 0x0067BBD0
    void UpdateSwimTalk(); // 0x0065B6C4
    void EndSwimTalk(PlayerAction::Name next, PlayerState* state); // 0x00672810
    static void ApplySvSwimTalk(netgame::PlayerNo player, const PlayerState* state); // 0x0068C668
    // WAIT (19)
    void BeginWait(const PlayerState* state); // 0x0066A0A8
    void UpdateWait(); // 0x0065B9C4
    void EndWait(PlayerAction::Name next, PlayerState* state); // 0x00660900
    static void ApplySvWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068A150
    // APPROACH_DOOR (20)
    void BeginApproachDoor(const PlayerState* state); // 0x00669E88
    void UpdateApproachDoor(); // 0x0065B4DC
    void EndApproachDoor(PlayerAction::Name next, PlayerState* state); // 0x00660884
    static void ApplySvApproachDoor(netgame::PlayerNo player, const PlayerState* state); // 0x0068A144
    // WAIT_NPC (21)
    void BeginWaitNpc(const PlayerState* state); // 0x00669FD0
    void UpdateWaitNpc(); // 0x0065B924
    void EndWaitNpc(PlayerAction::Name next, PlayerState* state); // 0x006608E0
    static void ApplySvWaitNpc(netgame::PlayerNo player, const PlayerState* state); // 0x0068A14C
    // THINK (22)
    void BeginThink(const PlayerState* state); // 0x0066A2A4
    void UpdateThink(); // 0x0065C0C4
    void EndThink(PlayerAction::Name next, PlayerState* state); // 0x00660960
    static void ApplySvThink(netgame::PlayerNo player, const PlayerState* state); // 0x0068A164
    // ROOM_EDIT_BEGIN (23)
    void BeginRoomEditBegin(const PlayerState* state); // (in ModuleIndoor +0x053B60, the table gets it from the import table of static.crs)
    void UpdateRoomEditBegin(); // (in ModuleIndoor +0x0531F4, the table gets it from the import table of static.crs)
    void EndRoomEditBegin(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x053418, the table gets it from the import table of static.crs)
    static void ApplySvRoomEditBegin(netgame::PlayerNo player, const PlayerState* state); // 0x0068C8FC
    // ROOM_EDIT (24)
    void BeginRoomEdit(const PlayerState* state); // (in ModuleIndoor +0x052A50, the table gets it from the import table of static.crs)
    void UpdateRoomEdit(); // (in ModuleIndoor +0x0518AC, the table gets it from the import table of static.crs)
    void EndRoomEdit(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x051E70, the table gets it from the import table of static.crs)
    static void ApplySvRoomEdit(netgame::PlayerNo player, const PlayerState* state); // 0x0068A158
    // ROOM_EDIT_END (25)
    void BeginRoomEditEnd(const PlayerState* state); // (in ModuleIndoor +0x0534A8, the table gets it from the import table of static.crs)
    void UpdateRoomEditEnd(); // (in ModuleIndoor +0x052294, the table gets it from the import table of static.crs)
    void EndRoomEditEnd(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x052E24, the table gets it from the import table of static.crs)
    static void ApplySvRoomEditEnd(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF70
    // UNKNOWN_26 (26)
    void BeginUnknown26(const PlayerState* state); // (in ModuleIndoor +0x05340C, the table gets it from the import table of static.crs)
    void UpdateUnknown26(); // (in ModuleIndoor +0x051ED8, the table gets it from the import table of static.crs)
    void EndUnknown26(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x0528F8, the table gets it from the import table of static.crs)
    static void ApplySvUnknown26(netgame::PlayerNo player, const PlayerState* state); // 0x0068B468
    // TOOL_PUTAWAY_FULL (27)
    void BeginToolPutawayFull(const PlayerState* state); // 0x0068CBF0
    void UpdateToolPutawayFull(); // 0x0068BFF4
    void EndToolPutawayFull(PlayerAction::Name next, PlayerState* state); // 0x0068C730
    static void ApplySvToolPutawayFull(netgame::PlayerNo player, const PlayerState* state); // 0x0068DB24
    // JUMP (28)
    void BeginJump(const PlayerState* state); // 0x006779B8
    void UpdateJump(); // 0x006680C0
    void EndJump(PlayerAction::Name next, PlayerState* state); // 0x0066F894
    static void ApplySvJump(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF80
    // GO_SWIM (29)
    void BeginGoSwim(const PlayerState* state); // 0x0067BC3C
    void UpdateGoSwim(); // 0x0066D738
    void EndGoSwim(PlayerAction::Name next, PlayerState* state); // 0x00672830
    static void ApplySvGoSwim(netgame::PlayerNo player, const PlayerState* state); // 0x0068C66C
    // GO_SWIM_FAIL (30)
    void BeginGoSwimFail(const PlayerState* state); // 0x006832EC
    void UpdateGoSwimFail(); // 0x006792C4
    void EndGoSwimFail(PlayerAction::Name next, PlayerState* state); // 0x0067E9B0
    static void ApplySvGoSwimFail(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCC4
    // SWIM_SLOW (31)
    void BeginSwimSlow(const PlayerState* state); // 0x0066A81C
    void UpdateSwimSlow(); // 0x0065D54C
    void EndSwimSlow(PlayerAction::Name next, PlayerState* state); // 0x006609F8
    static void ApplySvSwimSlow(netgame::PlayerNo player, const PlayerState* state); // 0x0068A17C
    // SWIM_FAST (32)
    void BeginSwimFast(const PlayerState* state); // 0x00659C60
    void UpdateSwimFast(); // 0x006530D0
    void EndSwimFast(PlayerAction::Name next, PlayerState* state); // 0x00654AE4
    static void ApplySvSwimFast(netgame::PlayerNo player, const PlayerState* state); // 0x006866E4
    // DIVE_BEGIN (33)
    void BeginDiveBegin(const PlayerState* state); // 0x00660C08
    void UpdateDiveBegin(); // 0x0065634C
    void EndDiveBegin(PlayerAction::Name next, PlayerState* state); // 0x00659810
    static void ApplySvDiveBegin(netgame::PlayerNo player, const PlayerState* state); // 0x006889CC
    // DIVE (34)
    void BeginDive(const PlayerState* state); // 0x0066A0E0
    void UpdateDive(); // 0x0065B9C8
    void EndDive(PlayerAction::Name next, PlayerState* state); // 0x00660904
    static void ApplySvDive(netgame::PlayerNo player, const PlayerState* state); // 0x0068A154
    // DIVE_END (35)
    void BeginDiveEnd(const PlayerState* state); // 0x00664D48
    void UpdateDiveEnd(); // 0x00658794
    void EndDiveEnd(PlayerAction::Name next, PlayerState* state); // 0x0065DE8C
    static void ApplySvDiveEnd(netgame::PlayerNo player, const PlayerState* state); // 0x00689BD4
    // DIVE_CATCH (36)
    void BeginDiveCatch(const PlayerState* state); // 0x00682008
    void UpdateDiveCatch(); // 0x00675238
    void EndDiveCatch(PlayerAction::Name next, PlayerState* state); // 0x0067AE1C
    static void ApplySvDiveCatch(netgame::PlayerNo player, const PlayerState* state); // 0x0068CB28
    // LEAVE_WATER (37)
    void BeginLeaveWater(const PlayerState* state); // 0x0067BF84
    void UpdateLeaveWater(); // 0x0066DD48
    void EndLeaveWater(PlayerAction::Name next, PlayerState* state); // 0x00672904
    static void ApplySvLeaveWater(netgame::PlayerNo player, const PlayerState* state); // 0x0068C700
    // JELLY_STING_BEGIN (38)
    void BeginJellyStingBegin(const PlayerState* state); // 0x0068221C
    void UpdateJellyStingBegin(); // 0x00675BE0
    void EndJellyStingBegin(PlayerAction::Name next, PlayerState* state); // 0x0067AE54
    static void ApplySvJellyStingBegin(netgame::PlayerNo player, const PlayerState* state); // 0x0068CB2C
    // JELLY_STING (39)
    void BeginJellySting(const PlayerState* state); // 0x00687564
    void UpdateJellySting(); // 0x006809C0
    void EndJellySting(PlayerAction::Name next, PlayerState* state); // 0x00682FB8
    static void ApplySvJellySting(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD64
    // JELLY_STING_END (40)
    void BeginJellyStingEnd(const PlayerState* state); // 0x0067BF28
    void UpdateJellyStingEnd(); // 0x0066DC60
    void EndJellyStingEnd(PlayerAction::Name next, PlayerState* state); // 0x00672900
    static void ApplySvJellyStingEnd(netgame::PlayerNo player, const PlayerState* state); // 0x0068C6FC
    // MESSAGE (41)
    void BeginMessage(const PlayerState* state); // 0x006874AC
    void UpdateMessage(); // 0x006808C8
    void EndMessage(PlayerAction::Name next, PlayerState* state); // 0x00682FB4
    static void ApplySvMessage(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD60
    // ANNOUNCEMENT (42)
    void BeginAnnouncement(const PlayerState* state); // 0x00687270
    void UpdateAnnouncement(); // 0x00680370
    void EndAnnouncement(PlayerAction::Name next, PlayerState* state); // 0x00682F20
    static void ApplySvAnnouncement(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD5C
    // ENTER_CONNECTION_WALK (43)
    void BeginEnterConnectionWalk(const PlayerState* state); // 0x0067C5B0
    // the current stage is a room of the museum other than the entrance and the showrooms (name is ours)
    static bool IsMuseumExhibitionRoom(); // 0x0068CEB0
    // the position is in the front part of the Island Shack (stage::NAME_TOUR_DESK, z up to 300), which counts as
    // outdoor (name is ours)
    DECOMP_NOINLINE static bool IsTourDeskFront(u32 stage, const nn::math::VEC3_* position); // 0x00670614
    // clears ACTION_FLAG_AUTO_CAMP_CAMERA_ENDED (name is ours)
    DECOMP_NOINLINE void ClearAutoCampCameraEnded(); // 0x00683E84
    // after ANIMATION / ANIMATION_LOOP: the own player starts the talk action of the pose (TalkPose), the other
    // players play its wait animation (name is ours)
    void ResumeTalk(u8 pose); // 0x0068690C
    // BsShootingStarMgr::StartBigStar (false without the manager; name is ours)
    DECOMP_NOINLINE static bool WishOnShootingStar(); // 0x00682890
    void UpdateEnterConnectionWalk(); // 0x0066F2DC
    void EndEnterConnectionWalk(PlayerAction::Name next, PlayerState* state); // 0x00672D04
    static void ApplySvEnterConnectionWalk(netgame::PlayerNo player, const PlayerState* state); // 0x0068C728
    // ENTER_CONNECTION_WALK_2 (44)
    void BeginEnterConnectionWalk2(const PlayerState* state); // 0x0067C5AC
    void UpdateEnterConnectionWalk2(); // 0x0066F2D8
    void EndEnterConnectionWalk2(PlayerAction::Name next, PlayerState* state); // 0x00686E8C
    static void ApplySvEnterConnectionWalk2(netgame::PlayerNo player, const PlayerState* state); // 0x0068D118
    // ENTER_DOWNTOWN (45)
    void BeginEnterDowntown(const PlayerState* state); // 0x0068C52C
    void UpdateEnterDowntown(); // 0x0068A3BC
    void EndEnterDowntown(PlayerAction::Name next, PlayerState* state); // 0x0068AFDC
    static void ApplySvEnterDowntown(netgame::PlayerNo player, const PlayerState* state); // 0x0068DA3C
    // ENTER_AUTOCAMP (46)
    void BeginEnterAutocamp(const PlayerState* state); // 0x0068B2E0
    void UpdateEnterAutocamp(); // 0x006892D0
    void EndEnterAutocamp(PlayerAction::Name next, PlayerState* state); // 0x00689F40
    static void ApplySvEnterAutocamp(netgame::PlayerNo player, const PlayerState* state); // 0x0068D7E4
    // EXIT_CONNECTION_WALK (47)
    void BeginExitConnectionWalk(const PlayerState* state); // 0x00678280
    void UpdateExitConnectionWalk(); // 0x00669300
    void EndExitConnectionWalk(PlayerAction::Name next, PlayerState* state); // 0x0066FB30
    static void ApplySvExitConnectionWalk(netgame::PlayerNo player, const PlayerState* state); // 0x0068BFA4
    // EXIT_CONNECTION_WALK_SLOW (48)
    void BeginExitConnectionWalkSlow(const PlayerState* state); // 0x0067827C
    void UpdateExitConnectionWalkSlow(); // 0x006692FC
    void EndExitConnectionWalkSlow(PlayerAction::Name next, PlayerState* state); // 0x00685660
    static void ApplySvExitConnectionWalkSlow(netgame::PlayerNo player, const PlayerState* state); // 0x0068CEAC
    // EXIT_CONNECTION_RUN (49)
    void BeginExitConnectionRun(const PlayerState* state); // 0x0068BEAC
    void UpdateExitConnectionRun(); // 0x00689E60
    void EndExitConnectionRun(PlayerAction::Name next, PlayerState* state); // 0x0068A54C
    static void ApplySvExitConnectionRun(netgame::PlayerNo player, const PlayerState* state); // 0x0068D948
    // EXIT_AUTOCAMP (50)
    void BeginExitAutocamp(const PlayerState* state); // 0x0068BEA8
    void UpdateExitAutocamp(); // 0x00689E5C
    void EndExitAutocamp(PlayerAction::Name next, PlayerState* state); // 0x0068A508
    static void ApplySvExitAutocamp(netgame::PlayerNo player, const PlayerState* state); // 0x0068D944
    // ENTER_CONNECTION_STAIR (51)
    void BeginEnterConnectionStair(const PlayerState* state); // 0x00682530
    void UpdateEnterConnectionStair(); // 0x00676860
    void EndEnterConnectionStair(PlayerAction::Name next, PlayerState* state); // 0x0067AF28
    static void ApplySvEnterConnectionStair(netgame::PlayerNo player, const PlayerState* state); // 0x0068CB64
    // EXIT_CONNECTION_STAIR_UP (52)
    void BeginExitConnectionStairUp(const PlayerState* state); // 0x00683994
    void UpdateExitConnectionStairUp(); // 0x0067A9F0
    void EndExitConnectionStairUp(PlayerAction::Name next, PlayerState* state); // 0x0067EB40
    static void ApplySvExitConnectionStairUp(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCE8
    // EXIT_CONNECTION_STAIR_DOWN (53)
    void BeginExitConnectionStairDown(const PlayerState* state); // 0x00683990
    void UpdateExitConnectionStairDown(); // 0x0067A9EC
    void EndExitConnectionStairDown(PlayerAction::Name next, PlayerState* state); // 0x00683098
    static void ApplySvExitConnectionStairDown(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD74
    // CHANGE_OUTFIT (54)
    void BeginChangeOutfit(const PlayerState* state); // 0x0067B5E0
    void UpdateChangeOutfit(); // 0x0066D44C
    void EndChangeOutfit(PlayerAction::Name next, PlayerState* state); // 0x006726E4
    static void ApplySvChangeOutfit(netgame::PlayerNo player, const PlayerState* state); // 0x0068C55C
    // CHANGE_OUTFIT_INDOOR_THINK (55)
    void BeginChangeOutfitIndoorThink(const PlayerState* state); // (in ModuleIndoor +0x05477C, the table gets it from the import table of static.crs)
    void UpdateChangeOutfitIndoorThink(); // (in ModuleIndoor +0x054270, the table gets it from the import table of static.crs)
    void EndChangeOutfitIndoorThink(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x054568, the table gets it from the import table of static.crs)
    static void ApplySvChangeOutfitIndoorThink(netgame::PlayerNo player, const PlayerState* state); // 0x0068D8E4
    // CHANGE_TOOL (56)
    void BeginChangeTool(const PlayerState* state); // 0x00672FB8
    void UpdateChangeTool(); // 0x00662A4C
    void EndChangeTool(PlayerAction::Name next, PlayerState* state); // 0x00669734
    static void ApplySvChangeTool(netgame::PlayerNo player, const PlayerState* state); // 0x0068B424
    // CHANGE_EQUIP_SANTA_BAG (57)
    void BeginChangeEquipSantaBag(const PlayerState* state); // 0x00689438
    void UpdateChangeEquipSantaBag(); // 0x006849CC
    void EndChangeEquipSantaBag(PlayerAction::Name next, PlayerState* state); // 0x00686D14
    static void ApplySvChangeEquipSantaBag(netgame::PlayerNo player, const PlayerState* state); // 0x0068CFBC
    // PUTAWAY_HELD_ITEM (58)
    void BeginPutawayHeldItem(const PlayerState* state); // 0x00677E74
    void UpdatePutawayHeldItem(); // 0x00668BC4
    void EndPutawayHeldItem(PlayerAction::Name next, PlayerState* state); // 0x0066FA98
    static void ApplySvPutawayHeldItem(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF90
    // PUTAWAY_HELD_ITEM_TALK (59)
    void BeginPutawayHeldItemTalk(const PlayerState* state); // 0x00677D54
    void UpdatePutawayHeldItemTalk(); // 0x00668940
    void EndPutawayHeldItemTalk(PlayerAction::Name next, PlayerState* state); // 0x0066FA7C
    static void ApplySvPutawayHeldItemTalk(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF8C
    // PICK_UP_WAIT (60)
    void BeginPickUpWait(const PlayerState* state); // 0x006732E4
    void UpdatePickUpWait(); // 0x0066311C
    void EndPickUpWait(PlayerAction::Name next, PlayerState* state); // 0x00669910
    static void ApplySvPickUpWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068B494
    // PICK_UP_MAIN (61)
    void BeginPickUpMain(const PlayerState* state); // 0x00660E50
    void UpdatePickUpMain(); // 0x006569C0
    void EndPickUpMain(PlayerAction::Name next, PlayerState* state); // 0x006598C4
    static void ApplySvPickUpMain(netgame::PlayerNo player, const PlayerState* state); // 0x006889D4
    // PUT_AWAY (62)
    void BeginPutAway(const PlayerState* state); // 0x0068C9A4
    void UpdatePutAway(); // 0x0068B6B0
    void EndPutAway(PlayerAction::Name next, PlayerState* state); // 0x0068C468
    static void ApplySvPutAway(netgame::PlayerNo player, const PlayerState* state); // 0x0068DAC0
    // PUT_AWAY_FAIL (63)
    void BeginPutAwayFail(const PlayerState* state); // 0x006898D0
    void UpdatePutAwayFail(); // 0x006853B8
    void EndPutAwayFail(PlayerAction::Name next, PlayerState* state); // 0x00686E5C
    static void ApplySvPutAwayFail(netgame::PlayerNo player, const PlayerState* state); // 0x0068D10C
    // PULL_MAIN (64)
    void BeginPullMain(const PlayerState* state); // 0x0067C1D4
    void UpdatePullMain(); // 0x0066E7AC
    void EndPullMain(PlayerAction::Name next, PlayerState* state); // 0x00672A8C
    static void ApplySvPullMain(netgame::PlayerNo player, const PlayerState* state); // 0x0068C714
    // PICK_UP_SHOW_OFF (65)
    void BeginPickUpShowOff(const PlayerState* state); // 0x0067F0F8
    void UpdatePickUpShowOff(); // 0x00671B10
    void EndPickUpShowOff(PlayerAction::Name next, PlayerState* state); // 0x00676F6C
    static void ApplySvPickUpShowOff(netgame::PlayerNo player, const PlayerState* state); // 0x0068C8E8
    // PICK_UP_SHOW_OFF_2 (66)
    void BeginPickUpShowOff2(const PlayerState* state); // 0x0068A71C
    void UpdatePickUpShowOff2(); // 0x00688764
    void EndPickUpShowOff2(PlayerAction::Name next, PlayerState* state); // 0x006892F4
    static void ApplySvPickUpShowOff2(netgame::PlayerNo player, const PlayerState* state); // 0x0068D68C
    // PICK_UP_FTR (67)
    void BeginPickUpFtr(const PlayerState* state); // (in ModuleIndoor +0x052F08, the table gets it from the import table of static.crs)
    void UpdatePickUpFtr(); // (in ModuleIndoor +0x051A0C, the table gets it from the import table of static.crs)
    void EndPickUpFtr(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x051EE0, the table gets it from the import table of static.crs)
    static void ApplySvPickUpFtr(netgame::PlayerNo player, const PlayerState* state); // 0x0068A820
    // DOOR_ENTER (68)
    void BeginDoorEnter(const PlayerState* state); // 0x00660CD8
    void UpdateDoorEnter(); // 0x00656678
    void EndDoorEnter(PlayerAction::Name next, PlayerState* state); // 0x0065981C
    static void ApplySvDoorEnter(netgame::PlayerNo player, const PlayerState* state); // 0x006889D0
    // DOOR_KNOCK (69)
    void BeginDoorKnock(const PlayerState* state); // 0x0066FBFC
    void UpdateDoorKnock(); // 0x0065F664
    void EndDoorKnock(PlayerAction::Name next, PlayerState* state); // 0x00664ADC
    static void ApplySvDoorKnock(netgame::PlayerNo player, const PlayerState* state); // 0x0068A818
    // DOOR_EXIT_WAIT (70)
    void BeginDoorExitWait(const PlayerState* state); // 0x00677670
    void UpdateDoorExitWait(); // 0x00667DDC
    void EndDoorExitWait(PlayerAction::Name next, PlayerState* state); // 0x0066F85C
    static void ApplySvDoorExitWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF6C
    // DOOR_EXIT_BEGIN (71)
    void BeginDoorExitBegin(const PlayerState* state); // 0x0067766C
    void UpdateDoorExitBegin(); // 0x00680350
    void EndDoorExitBegin(PlayerAction::Name next, PlayerState* state); // 0x00682EF0
    static void ApplySvDoorExitBegin(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD54
    // DOOR_EXIT (72)
    void BeginDoorExit(const PlayerState* state); // 0x00665034
    void UpdateDoorExit(); // 0x00658B04
    void EndDoorExit(PlayerAction::Name next, PlayerState* state); // 0x0065DEB8
    static void ApplySvDoorExit(netgame::PlayerNo player, const PlayerState* state); // 0x00689BD8
    // SCOOP_READY (73)
    void BeginScoopReady(const PlayerState* state); // 0x00673B58
    void UpdateScoopReady(); // 0x00664370
    void EndScoopReady(PlayerAction::Name next, PlayerState* state); // 0x00669A74
    static void ApplySvScoopReady(netgame::PlayerNo player, const PlayerState* state); // 0x0068B4EC
    // SCOOP_WAIT (74)
    void BeginScoopWait(const PlayerState* state); // 0x006823C4
    void UpdateScoopWait(); // 0x00676018
    void EndScoopWait(PlayerAction::Name next, PlayerState* state); // 0x0067AE8C
    static void ApplySvScoopWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068CB38
    // SCOOP_MISS (75)
    void BeginScoopMiss(const PlayerState* state); // 0x0066A68C
    void UpdateScoopMiss(); // 0x0065D074
    void EndScoopMiss(PlayerAction::Name next, PlayerState* state); // 0x006609B8
    static void ApplySvScoopMiss(netgame::PlayerNo player, const PlayerState* state); // 0x0068A174
    // SCOOP_HIT (76)
    void BeginScoopHit(const PlayerState* state); // 0x0067C22C
    void UpdateScoopHit(); // 0x0066E960
    void EndScoopHit(PlayerAction::Name next, PlayerState* state); // 0x00672B00
    static void ApplySvScoopHit(netgame::PlayerNo player, const PlayerState* state); // 0x0068C718
    // SCOOP_DESTROY_SNOWBALL (77)
    void BeginScoopDestroySnowball(const PlayerState* state); // 0x0067F308
    void UpdateScoopDestroySnowball(); // 0x006720C4
    void EndScoopDestroySnowball(PlayerAction::Name next, PlayerState* state); // 0x00677010
    static void ApplySvScoopDestroySnowball(netgame::PlayerNo player, const PlayerState* state); // 0x0068C8F4
    // SCOOP_CANCEL (78)
    void BeginScoopCancel(const PlayerState* state); // 0x00677FD8
    void UpdateScoopCancel(); // 0x00668FA4
    void EndScoopCancel(PlayerAction::Name next, PlayerState* state); // 0x0066FAA8
    static void ApplySvScoopCancel(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF98
    // DIG_HOLE (79)
    void BeginDigHole(const PlayerState* state); // 0x0066A6E8
    void UpdateDigHole(); // 0x0065D184
    void EndDigHole(PlayerAction::Name next, PlayerState* state); // 0x006609BC
    static void ApplySvDigHole(netgame::PlayerNo player, const PlayerState* state); // 0x0068A178
    // DIG_OUT_ITEM (80)
    // starts PlayerAction::DIG_OUT_ITEM at the unit with the item and the kind (ActionDigOutItem::Kind; name is ours)
    DECOMP_NOINLINE void StartDigOutItem(s8 x, s8 z, const nn::math::VEC3_* position, const SvFgName* item, u8 kind); // 0x00678F0C
    void BeginDigOutItem(const PlayerState* state); // 0x006837EC
    void UpdateDigOutItem(); // 0x00679D94
    void EndDigOutItem(PlayerAction::Name next, PlayerState* state); // 0x0067EA30
    static void ApplySvDigOutItem(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCE4
    // DIG_ITEM_END (81)
    void BeginDigItemEnd(const PlayerState* state); // 0x006837E8
    void UpdateDigItemEnd(); // 0x00679D90
    void EndDigItemEnd(PlayerAction::Name next, PlayerState* state); // 0x0068A3F8
    static void ApplySvDigItemEnd(netgame::PlayerNo player, const PlayerState* state); // 0x0068D940
    // SCOOP_FILL_HOLE (82)
    void BeginScoopFillHole(const PlayerState* state); // 0x006700DC
    void UpdateScoopFillHole(); // 0x00660108
    void EndScoopFillHole(PlayerAction::Name next, PlayerState* state); // 0x00664B58
    static void ApplySvScoopFillHole(netgame::PlayerNo player, const PlayerState* state); // 0x0068A838
    // BURY_ITEM (83)
    void BeginBuryItem(const PlayerState* state); // 0x006700D8
    void UpdateBuryItem(); // 0x00660104
    void EndBuryItem(PlayerAction::Name next, PlayerState* state); // 0x00676FB4
    static void ApplySvBuryItem(netgame::PlayerNo player, const PlayerState* state); // 0x0068C8F0
    // BURY_ASK (84)
    void BeginBuryAsk(const PlayerState* state); // 0x0068CDB4
    void UpdateBuryAsk(); // 0x0068CB70
    void EndBuryAsk(PlayerAction::Name next, PlayerState* state); // 0x0068CD00
    static void ApplySvBuryAsk(netgame::PlayerNo player, const PlayerState* state); // 0x0068DB2C
    // AXE_READY (85)
    void BeginAxeReady(const PlayerState* state); // 0x00669B24
    void UpdateAxeReady(); // 0x0065AD14
    void EndAxeReady(PlayerAction::Name next, PlayerState* state); // 0x0066083C
    static void ApplySvAxeReady(netgame::PlayerNo player, const PlayerState* state); // 0x0068A038
    // AXE_WAIT (86)
    void BeginAxeWait(const PlayerState* state); // 0x0067AF5C
    void UpdateAxeWait(); // 0x0066C640
    void EndAxeWait(PlayerAction::Name next, PlayerState* state); // 0x00672268
    static void ApplySvAxeWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068C54C
    // AXE_MISS (87)
    void BeginAxeMiss(const PlayerState* state); // 0x00660AE4
    void UpdateAxeMiss(); // 0x00655E90
    void EndAxeMiss(PlayerAction::Name next, PlayerState* state); // 0x00654410
    static void ApplySvAxeMiss(netgame::PlayerNo player, const PlayerState* state); // 0x006889C4
    // AXE_BOUNCE (88)
    void BeginAxeBounce(const PlayerState* state); // 0x00672D8C
    void UpdateAxeBounce(); // 0x006623EC
    void EndAxeBounce(PlayerAction::Name next, PlayerState* state); // 0x0068278C
    static void ApplySvAxeBounce(netgame::PlayerNo player, const PlayerState* state); // 0x0068B3C4
    // AXE_DESTROY_SNOWBALL (89)
    void BeginAxeDestroySnowball(const PlayerState* state); // 0x00677048
    void UpdateAxeDestroySnowball(); // 0x00667718
    void EndAxeDestroySnowball(PlayerAction::Name next, PlayerState* state); // 0x0066F710
    static void ApplySvAxeDestroySnowball(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF58
    // AXE_HIT (90)
    void BeginAxeHit(const PlayerState* state); // 0x00672D50
    void UpdateAxeHit(); // 0x00662088
    void EndAxeHit(PlayerAction::Name next, PlayerState* state); // 0x006826E8
    static void ApplySvAxeHit(netgame::PlayerNo player, const PlayerState* state); // 0x0068B388
    // AXE_BREAK (91)
    void BeginAxeBreak(const PlayerState* state); // 0x00669ACC
    void UpdateAxeBreak(); // 0x0065AA80
    void EndAxeBreak(PlayerAction::Name next, PlayerState* state); // 0x006607E0
    static void ApplySvAxeBreak(netgame::PlayerNo player, const PlayerState* state); // 0x0068A010
    // FILL_HOLE_WAIT (92)
    void BeginFillHoleWait(const PlayerState* state); // 0x0067EE00
    void UpdateFillHoleWait(); // 0x0067122C
    void EndFillHoleWait(PlayerAction::Name next, PlayerState* state); // 0x00676E48
    static void ApplySvFillHoleWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068C8B0
    // FILL_HOLE_MAIN (93)
    void BeginFillHoleMain(const PlayerState* state); // 0x0066A130
    void UpdateFillHoleMain(); // 0x0065BD98
    void EndFillHoleMain(PlayerAction::Name next, PlayerState* state); // 0x00660928
    static void ApplySvFillHoleMain(netgame::PlayerNo player, const PlayerState* state); // 0x0068A15C
    // BEGIN_FALL_IN_HOLE (94)
    void BeginBeginFallInHole(const PlayerState* state); // 0x0067C1D0
    void UpdateBeginFallInHole(); // 0x0066E6D0
    void EndBeginFallInHole(PlayerAction::Name next, PlayerState* state); // 0x00672A88
    static void ApplySvBeginFallInHole(netgame::PlayerNo player, const PlayerState* state); // 0x0068C710
    // FALL_IN_HOLE (95)
    void BeginFallInHole(const PlayerState* state); // 0x00677B20
    void UpdateFallInHole(); // 0x00668670
    void EndFallInHole(PlayerAction::Name next, PlayerState* state); // 0x0066FA3C
    static void ApplySvFallInHole(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF88
    // IN_HOLE (96)
    void BeginInHole(const PlayerState* state); // 0x00683414
    void UpdateInHole(); // 0x006794CC
    void EndInHole(PlayerAction::Name next, PlayerState* state); // 0x0067E9B8
    static void ApplySvInHole(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCCC
    // EXIT_HOLE (97)
    void BeginExitHole(const PlayerState* state); // 0x006733BC
    void UpdateExitHole(); // 0x006634BC
    void EndExitHole(PlayerAction::Name next, PlayerState* state); // 0x00669914
    static void ApplySvExitHole(netgame::PlayerNo player, const PlayerState* state); // 0x0068B498
    // MOVE_FTR (98)
    void BeginMoveFtr(const PlayerState* state); // (in ModuleIndoor +0x051F10, the table gets it from the import table of static.crs)
    void UpdateMoveFtr(); // (in ModuleIndoor +0x051354, the table gets it from the import table of static.crs)
    void EndMoveFtr(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x0518B0, the table gets it from the import table of static.crs)
    static void ApplySvMoveFtr(netgame::PlayerNo player, const PlayerState* state); // 0x00689BDC
    // FTR_HOLD_WAIT (99)
    void BeginFtrHoldWait(const PlayerState* state); // (in ModuleIndoor +0x053534, the table gets it from the import table of static.crs)
    void UpdateFtrHoldWait(); // (in ModuleIndoor +0x052410, the table gets it from the import table of static.crs)
    void EndFtrHoldWait(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x052E28, the table gets it from the import table of static.crs)
    static void ApplySvFtrHoldWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF78
    // FTR_PULL_BEGIN (100)
    void BeginFtrPullBegin(const PlayerState* state); // (in ModuleIndoor +0x0537B8, the table gets it from the import table of static.crs)
    void UpdateFtrPullBegin(); // (in ModuleIndoor +0x052B20, the table gets it from the import table of static.crs)
    void EndFtrPullBegin(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x0532A4, the table gets it from the import table of static.crs)
    static void ApplySvFtrPullBegin(netgame::PlayerNo player, const PlayerState* state); // 0x0068C670
    // FTR_PULL (101)
    void BeginFtrPull(const PlayerState* state); // (in ModuleIndoor +0x052088, the table gets it from the import table of static.crs)
    void UpdateFtrPull(); // (in ModuleIndoor +0x051608, the table gets it from the import table of static.crs)
    void EndFtrPull(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x0518C8, the table gets it from the import table of static.crs)
    static void ApplySvFtrPull(netgame::PlayerNo player, const PlayerState* state); // 0x00689BE0
    // FTR_PUSH_BEGIN (102)
    void BeginFtrPushBegin(const PlayerState* state); // (in ModuleIndoor +0x05386C, the table gets it from the import table of static.crs)
    void UpdateFtrPushBegin(); // (in ModuleIndoor +0x052C78, the table gets it from the import table of static.crs)
    void EndFtrPushBegin(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x0532A8, the table gets it from the import table of static.crs)
    static void ApplySvFtrPushBegin(netgame::PlayerNo player, const PlayerState* state); // 0x0068C674
    // FTR_PUSH (103)
    void BeginFtrPush(const PlayerState* state); // (in ModuleIndoor +0x052190, the table gets it from the import table of static.crs)
    void UpdateFtrPush(); // (in ModuleIndoor +0x051698, the table gets it from the import table of static.crs)
    void EndFtrPush(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x051910, the table gets it from the import table of static.crs)
    static void ApplySvFtrPush(netgame::PlayerNo player, const PlayerState* state); // 0x00689BE4
    // FTR_TURN (104)
    void BeginFtrTurn(const PlayerState* state); // (in ModuleIndoor +0x053028, the table gets it from the import table of static.crs)
    void UpdateFtrTurn(); // (in ModuleIndoor +0x051C04, the table gets it from the import table of static.crs)
    void EndFtrTurn(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x051EE4, the table gets it from the import table of static.crs)
    static void ApplySvFtrTurn(netgame::PlayerNo player, const PlayerState* state); // 0x0068A824
    // FTR_SWITCH_HIGH (105)
    void BeginFtrSwitchHigh(const PlayerState* state); // (in ModuleIndoor +0x0540F0, the table gets it from the import table of static.crs)
    void UpdateFtrSwitchHigh(); // (in ModuleIndoor +0x053C84, the table gets it from the import table of static.crs)
    void EndFtrSwitchHigh(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x053E3C, the table gets it from the import table of static.crs)
    static void ApplySvFtrSwitchHigh(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD58
    // SHAKE_TREE_WAIT (106)
    void BeginShakeTreeWait(const PlayerState* state); // 0x0068262C
    void UpdateShakeTreeWait(); // 0x00676A60
    void EndShakeTreeWait(PlayerAction::Name next, PlayerState* state); // 0x0067AF3C
    static void ApplySvShakeTreeWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068CB68
    // SHAKE_TREE_MAIN (107)
    void BeginShakeTreeMain(const PlayerState* state); // 0x00670278
    void UpdateShakeTreeMain(); // 0x006604B8
    void EndShakeTreeMain(PlayerAction::Name next, PlayerState* state); // 0x00664BB4
    static void ApplySvShakeTreeMain(netgame::PlayerNo player, const PlayerState* state); // 0x0068A840
    // RAISE_WATERING_CAN (108)
    void BeginRaiseWateringCan(const PlayerState* state); // 0x0066A94C
    void UpdateRaiseWateringCan(); // 0x0065D930
    void EndRaiseWateringCan(PlayerAction::Name next, PlayerState* state); // 0x00660A40
    static void ApplySvRaiseWateringCan(netgame::PlayerNo player, const PlayerState* state); // 0x0068A180
    // NET_IDLE (109)
    void BeginNetIdle(const PlayerState* state); // 0x00659F28
    void UpdateNetIdle(); // 0x00653708
    void EndNetIdle(PlayerAction::Name next, PlayerState* state); // 0x0065DF94
    static void ApplySvNetIdle(netgame::PlayerNo player, const PlayerState* state); // 0x00689BEC
    // NET_WALK (110)
    void BeginNetWalk(const PlayerState* state); // 0x00659968
    void UpdateNetWalk(); // 0x00652814
    void EndNetWalk(PlayerAction::Name next, PlayerState* state); // 0x0065E008
    static void ApplySvNetWalk(netgame::PlayerNo player, const PlayerState* state); // 0x00689BF0
    // NET_SLIP (111)
    void BeginNetSlip(const PlayerState* state); // 0x006651D0
    void UpdateNetSlip(); // 0x006590EC
    void EndNetSlip(PlayerAction::Name next, PlayerState* state); // 0x0065DF2C
    static void ApplySvNetSlip(netgame::PlayerNo player, const PlayerState* state); // 0x00689BE8
    // NET_SWING (112)
    void BeginNetSwing(const PlayerState* state); // 0x0066A320
    void UpdateNetSwing(); // 0x0065C228
    void EndNetSwing(PlayerAction::Name next, PlayerState* state); // 0x0066098C
    static void ApplySvNetSwing(netgame::PlayerNo player, const PlayerState* state); // 0x0068A168
    // NET_CATCH (113)
    void BeginNetCatch(const PlayerState* state); // 0x0066FC94
    void UpdateNetCatch(); // 0x0065F810
    void EndNetCatch(PlayerAction::Name next, PlayerState* state); // 0x00664B14
    static void ApplySvNetCatch(netgame::PlayerNo player, const PlayerState* state); // 0x0068A828
    // NET_CATCH_PUTAWAY (114)
    void BeginNetCatchPutaway(const PlayerState* state); // 0x00669C64
    void UpdateNetCatchPutaway(); // 0x0065B380
    void EndNetCatchPutaway(PlayerAction::Name next, PlayerState* state); // 0x00660840
    static void ApplySvNetCatchPutaway(netgame::PlayerNo player, const PlayerState* state); // 0x0068A140
    // THROW_INSECTFISH (115)
    void BeginThrowInsectfish(const PlayerState* state); // 0x006652FC
    void UpdateThrowInsectfish(); // 0x00659338
    void EndThrowInsectfish(PlayerAction::Name next, PlayerState* state); // 0x0065E04C
    static void ApplySvThrowInsectfish(netgame::PlayerNo player, const PlayerState* state); // 0x00689BF4
    // TRANSACTION_PASS (116)
    void BeginTransactionPass(const PlayerState* state); // 0x00689838
    void UpdateTransactionPass(); // 0x00685090
    void EndTransactionPass(PlayerAction::Name next, PlayerState* state); // 0x00686E44
    static void ApplySvTransactionPass(netgame::PlayerNo player, const PlayerState* state); // 0x0068D108
    // TRANSACTION_RECEIVE_1 (117)
    void BeginTransactionReceive1(const PlayerState* state); // 0x0068B2AC
    void UpdateTransactionReceive1(); // 0x00689100
    void EndTransactionReceive1(PlayerAction::Name next, PlayerState* state); // 0x00689F28
    static void ApplySvTransactionReceive1(netgame::PlayerNo player, const PlayerState* state); // 0x0068D7E0
    // TRANSACTION_RECEIVE_2 (118)
    void BeginTransactionReceive2(const PlayerState* state); // 0x0068BE2C
    void UpdateTransactionReceive2(); // 0x00689D58
    void EndTransactionReceive2(PlayerAction::Name next, PlayerState* state); // 0x0068A3F4
    static void ApplySvTransactionReceive2(netgame::PlayerNo player, const PlayerState* state); // 0x0068D93C
    // TRANSACTION_PUTAWAY (119)
    void BeginTransactionPutaway(const PlayerState* state); // 0x0068B1E0
    void UpdateTransactionPutaway(); // 0x00689008
    void EndTransactionPutaway(PlayerAction::Name next, PlayerState* state); // 0x00689F24
    static void ApplySvTransactionPutaway(netgame::PlayerNo player, const PlayerState* state); // 0x0068D7DC
    // TRANSACTION_MAIL (120)
    void BeginTransactionMail(const PlayerState* state); // 0x00677F70
    void UpdateTransactionMail(); // 0x00668F18
    void EndTransactionMail(PlayerAction::Name next, PlayerState* state); // 0x0066FAA4
    static void ApplySvTransactionMail(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF94
    // FTR_CHAIR_SITDOWN_PREPARE (121)
    void BeginFtrChairSitdownPrepare(const PlayerState* state); // 0x00686ED4
    void UpdateFtrChairSitdownPrepare(); // 0x0067FF08
    void EndFtrChairSitdownPrepare(PlayerAction::Name next, PlayerState* state); // 0x00682E68
    static void ApplySvFtrChairSitdownPrepare(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD48
    // FTR_CHAIR_SITDOWN_ASK (122)
    void BeginFtrChairSitdownAsk(const PlayerState* state); // 0x0068C904
    void UpdateFtrChairSitdownAsk(); // 0x0068B588
    void EndFtrChairSitdownAsk(PlayerAction::Name next, PlayerState* state); // 0x0068C43C
    static void ApplySvFtrChairSitdownAsk(netgame::PlayerNo player, const PlayerState* state); // 0x0068DABC
    // FTR_CHAIR_SITDOWN (123)
    void BeginFtrChairSitdown(const PlayerState* state); // 0x0067B078
    void UpdateFtrChairSitdown(); // 0x0066CAFC
    void EndFtrChairSitdown(PlayerAction::Name next, PlayerState* state); // 0x00672290
    static void ApplySvFtrChairSitdown(netgame::PlayerNo player, const PlayerState* state); // 0x0068C554
    // FTR_CHAIR_SITTING (124)
    void BeginFtrChairSitting(const PlayerState* state); // 0x006857B4
    void UpdateFtrChairSitting(); // 0x0067D480
    void EndFtrChairSitting(PlayerAction::Name next, PlayerState* state); // 0x00681B7C
    static void ApplySvFtrChairSitting(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD08
    // FTR_CHAIR_STANDUP_WAIT (125)
    void BeginFtrChairStandupWait(const PlayerState* state); // 0x00686F60
    void UpdateFtrChairStandupWait(); // 0x0068010C
    void EndFtrChairStandupWait(PlayerAction::Name next, PlayerState* state); // 0x00682E6C
    static void ApplySvFtrChairStandupWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD4C
    // FTR_CHAIR_STANDUP (126)
    void BeginFtrChairStandup(const PlayerState* state); // 0x0067B240
    void UpdateFtrChairStandup(); // 0x0066CDA0
    void EndFtrChairStandup(PlayerAction::Name next, PlayerState* state); // 0x006723EC
    static void ApplySvFtrChairStandup(netgame::PlayerNo player, const PlayerState* state); // 0x0068C558
    // FTR_CHAIR_SIT_FAIL (127)
    void BeginFtrChairSitFail(const PlayerState* state); // 0x006859C8
    void UpdateFtrChairSitFail(); // 0x0067D928
    void EndFtrChairSitFail(PlayerAction::Name next, PlayerState* state); // 0x00681BF4
    static void ApplySvFtrChairSitFail(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD0C
    // FTR_BED_LIEDOWN_PREPARE (128)
    void BeginFtrBedLiedownPrepare(const PlayerState* state); // 0x00672E58
    void UpdateFtrBedLiedownPrepare(); // 0x00662860
    void EndFtrBedLiedownPrepare(PlayerAction::Name next, PlayerState* state); // 0x0066972C
    static void ApplySvFtrBedLiedownPrepare(netgame::PlayerNo player, const PlayerState* state); // 0x0068B418
    // FTR_BED_LIEDOWN (129)
    void BeginFtrBedLiedown(const PlayerState* state); // 0x0065E0F4
    void UpdateFtrBedLiedown(); // 0x00654718
    void EndFtrBedLiedown(PlayerAction::Name next, PlayerState* state); // 0x006575A0
    static void ApplySvFtrBedLiedown(netgame::PlayerNo player, const PlayerState* state); // 0x00687FFC
    // FTR_BED_SLEEP (130)
    void BeginFtrBedSleep(const PlayerState* state); // 0x00664C08
    void UpdateFtrBedSleep(); // 0x00658500
    void EndFtrBedSleep(PlayerAction::Name next, PlayerState* state); // 0x0065DE88
    static void ApplySvFtrBedSleep(netgame::PlayerNo player, const PlayerState* state); // 0x00689BD0
    // FTR_BED_TURN_PREPARE (131)
    void BeginFtrBedTurnPrepare(const PlayerState* state); // 0x006856A4
    void UpdateFtrBedTurnPrepare(); // 0x0067D398
    void EndFtrBedTurnPrepare(PlayerAction::Name next, PlayerState* state); // 0x00681B78
    static void ApplySvFtrBedTurnPrepare(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD04
    // FTR_BED_TURN (132)
    void BeginFtrBedTurn(const PlayerState* state); // 0x00677278
    void UpdateFtrBedTurn(); // 0x00667A48
    void EndFtrBedTurn(PlayerAction::Name next, PlayerState* state); // 0x0066F718
    static void ApplySvFtrBedTurn(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF60
    // FTR_BED_FAIL (133)
    void BeginFtrBedFail(const PlayerState* state); // 0x0068311C
    void UpdateFtrBedFail(); // 0x0067909C
    void EndFtrBedFail(PlayerAction::Name next, PlayerState* state); // 0x0067E980
    static void ApplySvFtrBedFail(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCBC
    // FTR_BED_STANDUP_PREPARE (134)
    void BeginFtrBedStandupPrepare(const PlayerState* state); // 0x00677114
    void UpdateFtrBedStandupPrepare(); // 0x006678B8
    void EndFtrBedStandupPrepare(PlayerAction::Name next, PlayerState* state); // 0x0066F714
    static void ApplySvFtrBedStandupPrepare(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF5C
    // FTR_BED_STANDUP (135)
    void BeginFtrBedStandup(const PlayerState* state); // 0x00660B30
    void UpdateFtrBedStandup(); // 0x00655F9C
    void EndFtrBedStandup(PlayerAction::Name next, PlayerState* state); // 0x00659640
    static void ApplySvFtrBedStandup(netgame::PlayerNo player, const PlayerState* state); // 0x006889C8
    // UMBRELLA_OPEN (136)
    void BeginUmbrellaOpen(const PlayerState* state); // 0x006835B8
    void UpdateUmbrellaOpen(); // 0x00679924
    void EndUmbrellaOpen(PlayerAction::Name next, PlayerState* state); // 0x0067E9D4
    static void ApplySvUmbrellaOpen(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCD8
    // UMBRELLA_PUTAWAY (137)
    void BeginUmbrellaPutaway(const PlayerState* state); // 0x006836D8
    void UpdateUmbrellaPutaway(); // 0x00679A6C
    void EndUmbrellaPutaway(PlayerAction::Name next, PlayerState* state); // 0x0067E9F0
    static void ApplySvUmbrellaPutaway(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCDC
    // UMBRELLA_ROTATE (138)
    void BeginUmbrellaRotate(const PlayerState* state); // 0x00682324
    void UpdateUmbrellaRotate(); // 0x00675DA8
    void EndUmbrellaRotate(PlayerAction::Name next, PlayerState* state); // 0x0067AE5C
    static void ApplySvUmbrellaRotate(netgame::PlayerNo player, const PlayerState* state); // 0x0068CB34
    // POST_OPEN (139)
    void BeginPostOpen(const PlayerState* state); // 0x0066A3A0
    void UpdatePostOpen(); // 0x0065CDE4
    void EndPostOpen(PlayerAction::Name next, PlayerState* state); // 0x006609B0
    static void ApplySvPostOpen(netgame::PlayerNo player, const PlayerState* state); // 0x0068A16C
    // POST_CLOSE (140)
    void BeginPostClose(const PlayerState* state); // 0x00670020
    void UpdatePostClose(); // 0x00660008
    void EndPostClose(PlayerAction::Name next, PlayerState* state); // 0x00664B54
    static void ApplySvPostClose(netgame::PlayerNo player, const PlayerState* state); // 0x0068A834
    // CRACKER_SETOFF (141)
    void BeginCrackerSetoff(const PlayerState* state); // 0x0067EF54
    void UpdateCrackerSetoff(); // 0x006715C8
    void EndCrackerSetoff(PlayerAction::Name next, PlayerState* state); // 0x00676E64
    static void ApplySvCrackerSetoff(netgame::PlayerNo player, const PlayerState* state); // 0x0068C8B8
    // FIRE_SETOFF (142)
    void BeginFireSetoff(const PlayerState* state); // 0x0068245C
    void UpdateFireSetoff(); // 0x00676554
    void EndFireSetoff(PlayerAction::Name next, PlayerState* state); // 0x0067AE90
    static void ApplySvFireSetoff(netgame::PlayerNo player, const PlayerState* state); // 0x0068CB3C
    // BLOW_BUBBLE (143)
    void BeginBlowBubble(const PlayerState* state); // 0x0067737C
    void UpdateBlowBubble(); // 0x00667B90
    void EndBlowBubble(PlayerAction::Name next, PlayerState* state); // 0x0066F810
    static void ApplySvBlowBubble(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF64
    // BLOW_DANDELION_1 (144)
    void BeginBlowDandelion1(const PlayerState* state); // 0x0067EBFC
    void UpdateBlowDandelion1(); // 0x00670EE0
    void EndBlowDandelion1(PlayerAction::Name next, PlayerState* state); // 0x00676DA8
    static void ApplySvBlowDandelion1(netgame::PlayerNo player, const PlayerState* state); // 0x0068C87C
    // BLOW_DANDELION_2 (145)
    void BeginBlowDandelion2(const PlayerState* state); // 0x0067AFD8
    void UpdateBlowDandelion2(); // 0x0066C988
    void EndBlowDandelion2(PlayerAction::Name next, PlayerState* state); // 0x0067226C
    static void ApplySvBlowDandelion2(netgame::PlayerNo player, const PlayerState* state); // 0x0068C550
    // MENU_SHOW_OFF (146)
    void BeginMenuShowOff(const PlayerState* state); // 0x00659B20
    void UpdateMenuShowOff(); // 0x00652F10
    void EndMenuShowOff(PlayerAction::Name next, PlayerState* state); // 0x00662064
    static void ApplySvMenuShowOff(netgame::PlayerNo player, const PlayerState* state); // 0x006866E0
    // EAT_ITEM (147)
    void BeginEatItem(const PlayerState* state); // 0x00657784
    void UpdateEatItem(); // 0x00651320
    void EndEatItem(PlayerAction::Name next, PlayerState* state); // 0x002E68EC
    static void ApplySvEatItem(netgame::PlayerNo player, const PlayerState* state); // 0x00683E58
    // EAT_EVENT_ITEM (148)
    void BeginEatEventItem(const PlayerState* state); // 0x006731B4
    void UpdateEatEventItem(); // 0x0065131C
    void EndEatEventItem(PlayerAction::Name next, PlayerState* state); // 0x00669850
    static void ApplySvEatEventItem(netgame::PlayerNo player, const PlayerState* state); // 0x0068B464
    // CHEST_OPEN (149)
    void BeginChestOpen(const PlayerState* state); // (in ModuleIndoor +0x052E40, the table gets it from the import table of static.crs)
    void UpdateChestOpen(); // (in ModuleIndoor +0x051958, the table gets it from the import table of static.crs)
    void EndChestOpen(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x051EDC, the table gets it from the import table of static.crs)
    static void ApplySvChestOpen(netgame::PlayerNo player, const PlayerState* state); // 0x0068A810
    // CHEST_WAIT (150)
    void BeginChestWait(const PlayerState* state); // (in ModuleIndoor +0x053A6C, the table gets it from the import table of static.crs)
    void UpdateChestWait(); // (in ModuleIndoor +0x0531B0, the table gets it from the import table of static.crs)
    void EndChestWait(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x053410, the table gets it from the import table of static.crs)
    static void ApplySvChestWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068C8A8
    // CHEST_CLOSE (151)
    void BeginChestClose(const PlayerState* state); // (in ModuleIndoor +0x0532D0, the table gets it from the import table of static.crs)
    void UpdateChestClose(); // (in ModuleIndoor +0x051E74, the table gets it from the import table of static.crs)
    void EndChestClose(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x0528F4, the table gets it from the import table of static.crs)
    static void ApplySvChestClose(netgame::PlayerNo player, const PlayerState* state); // 0x0068B460
    // USE_MEGAPHONE (152)
    void BeginUseMegaphone(const PlayerState* state); // 0x00682280
    void UpdateUseMegaphone(); // 0x00675CC8
    void EndUseMegaphone(PlayerAction::Name next, PlayerState* state); // 0x0067AE58
    static void ApplySvUseMegaphone(netgame::PlayerNo player, const PlayerState* state); // 0x0068CB30
    // MEGAPHONE_FAIL (153)
    void BeginMegaphoneFail(const PlayerState* state); // 0x0067BFAC
    void UpdateMegaphoneFail(); // 0x0066E15C
    void EndMegaphoneFail(PlayerAction::Name next, PlayerState* state); // 0x00672A18
    static void ApplySvMegaphoneFail(netgame::PlayerNo player, const PlayerState* state); // 0x0068C704
    // HAMMER_BEGIN (154)
    void BeginHammerBegin(const PlayerState* state); // 0x006895FC
    void UpdateHammerBegin(); // 0x00684D3C
    void EndHammerBegin(PlayerAction::Name next, PlayerState* state); // 0x00686E38
    static void ApplySvHammerBegin(netgame::PlayerNo player, const PlayerState* state); // 0x0068D0FC
    // HAMMER_FAIL (155)
    void BeginHammerFail(const PlayerState* state); // 0x00689720
    void UpdateHammerFail(); // 0x00684F7C
    void EndHammerFail(PlayerAction::Name next, PlayerState* state); // 0x00686E3C
    static void ApplySvHammerFail(netgame::PlayerNo player, const PlayerState* state); // 0x0068D100
    // HAMMER_SWING (156)
    void BeginHammerSwing(const PlayerState* state); // 0x00687694
    void UpdateHammerSwing(); // 0x006811F8
    void EndHammerSwing(PlayerAction::Name next, PlayerState* state); // 0x00683070
    static void ApplySvHammerSwing(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD6C
    // FAINT (157)
    void BeginFaint(const PlayerState* state); // 0x0067778C
    void UpdateFaint(); // 0x00667DFC
    void EndFaint(PlayerAction::Name next, PlayerState* state); // 0x0066F88C
    static void ApplySvFaint(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF74
    // FAINT_WAKE (158)
    void BeginFaintWake(const PlayerState* state); // 0x006831CC
    void UpdateFaintWake(); // 0x006791F8
    void EndFaintWake(PlayerAction::Name next, PlayerState* state); // 0x0067E984
    static void ApplySvFaintWake(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCC0
    // TUMBLE (159)
    void BeginTumble(const PlayerState* state); // 0x0066105C
    void UpdateTumble(); // 0x00656EFC
    void EndTumble(PlayerAction::Name next, PlayerState* state); // 0x006598E0
    static void ApplySvTumble(netgame::PlayerNo player, const PlayerState* state); // 0x0065EB18
    // SLINGSHOT_BEGIN (160)
    void BeginSlingshotBegin(const PlayerState* state); // 0x0067F088
    void UpdateSlingshotBegin(); // 0x00671A2C
    void EndSlingshotBegin(PlayerAction::Name next, PlayerState* state); // 0x00676F68
    static void ApplySvSlingshotBegin(netgame::PlayerNo player, const PlayerState* state); // 0x0068C8E4
    // SLINGSHOT_SHOOT (161)
    void BeginSlingshotShoot(const PlayerState* state); // 0x0067C188
    void UpdateSlingshotShoot(); // 0x0066E648
    void EndSlingshotShoot(PlayerAction::Name next, PlayerState* state); // 0x00672A6C
    static void ApplySvSlingshotShoot(netgame::PlayerNo player, const PlayerState* state); // 0x0068C70C
    // SLINGSHOT_END (162)
    void BeginSlingshotEnd(const PlayerState* state); // 0x0067C104
    void UpdateSlingshotEnd(); // 0x0066E534
    void EndSlingshotEnd(PlayerAction::Name next, PlayerState* state); // 0x00672A68
    static void ApplySvSlingshotEnd(netgame::PlayerNo player, const PlayerState* state); // 0x0068C708
    // SLINGSHOT_SHOOT_WAIT (163)
    void BeginSlingshotShootWait(const PlayerState* state); // 0x0068957C
    void UpdateSlingshotShootWait(); // 0x00684C14
    void EndSlingshotShootWait(PlayerAction::Name next, PlayerState* state); // 0x00686DD8
    static void ApplySvSlingshotShootWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068D0F4
    // SLINGSHOT_SHOOT_END (164)
    void BeginSlingshotShootEnd(const PlayerState* state); // 0x006895C4
    void UpdateSlingshotShootEnd(); // 0x00684CDC
    void EndSlingshotShootEnd(PlayerAction::Name next, PlayerState* state); // 0x00686E08
    static void ApplySvSlingshotShootEnd(netgame::PlayerNo player, const PlayerState* state); // 0x0068D0F8
    // STING_BEE (165)
    void BeginStingBee(const PlayerState* state); // 0x0066FB74
    void UpdateStingBee(); // 0x0065F2AC
    void EndStingBee(PlayerAction::Name next, PlayerState* state); // 0x00664A40
    static void ApplySvStingBee(netgame::PlayerNo player, const PlayerState* state); // 0x0068A808
    // STING_MOSQUITO (166)
    void BeginStingMosquito(const PlayerState* state); // 0x0067F00C
    void UpdateStingMosquito(); // 0x00671890
    void EndStingMosquito(PlayerAction::Name next, PlayerState* state); // 0x00676F34
    static void ApplySvStingMosquito(netgame::PlayerNo player, const PlayerState* state); // 0x0068C8E0
    // USE_MEDICINE (167)
    void BeginUseMedicine(const PlayerState* state); // 0x0068B024
    void UpdateUseMedicine(); // 0x00688C7C
    void EndUseMedicine(PlayerAction::Name next, PlayerState* state); // 0x00689EFC
    static void ApplySvUseMedicine(netgame::PlayerNo player, const PlayerState* state); // 0x0068D79C
    // FG_SITDOWN_PREPARE (168)
    void BeginFgSitdownPrepare(const PlayerState* state); // 0x006878C8
    void UpdateFgSitdownPrepare(); // 0x00681678
    void EndFgSitdownPrepare(PlayerAction::Name next, PlayerState* state); // 0x006830CC
    static void ApplySvFgSitdownPrepare(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD78
    // FG_SITDOWN (169)
    void BeginFgSitdown(const PlayerState* state); // 0x0067C30C
    void UpdateFgSitdown(); // 0x0066ED9C
    void EndFgSitdown(PlayerAction::Name next, PlayerState* state); // 0x00672B74
    static void ApplySvFgSitdown(netgame::PlayerNo player, const PlayerState* state); // 0x0068C720
    // FG_SITTING (170)
    void BeginFgSitting(const PlayerState* state); // 0x00685C90
    void UpdateFgSitting(); // 0x0067E734
    void EndFgSitting(PlayerAction::Name next, PlayerState* state); // 0x00681C88
    static void ApplySvFgSitting(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD38
    // FG_STANDUP_WAIT (171)
    void BeginFgStandupWait(const PlayerState* state); // 0x00687928
    void UpdateFgStandupWait(); // 0x0068174C
    void EndFgStandupWait(PlayerAction::Name next, PlayerState* state); // 0x006830D0
    static void ApplySvFgStandupWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD7C
    // FG_STANDUP (172)
    void BeginFgStandup(const PlayerState* state); // 0x0067C498
    void UpdateFgStandup(); // 0x0066EF50
    void EndFgStandup(PlayerAction::Name next, PlayerState* state); // 0x00672BD4
    static void ApplySvFgStandup(netgame::PlayerNo player, const PlayerState* state); // 0x0068C724
    // FG_STANDUP_FAIL (173)
    void BeginFgStandupFail(const PlayerState* state); // 0x00685E5C
    void UpdateFgStandupFail(); // 0x0067E8E8
    void EndFgStandupFail(PlayerAction::Name next, PlayerState* state); // 0x00681CA0
    static void ApplySvFgStandupFail(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD3C
    // CHAIR_SIT_TURN (174)
    void BeginChairSitTurn(const PlayerState* state); // 0x00678024
    void UpdateChairSitTurn(); // 0x00669064
    void EndChairSitTurn(PlayerAction::Name next, PlayerState* state); // 0x0066FAAC
    static void ApplySvChairSitTurn(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF9C
    // EMOTICON (175)
    void BeginEmoticon(const PlayerState* state); // 0x00681DF8
    void UpdateEmoticon(); // 0x00674E40
    void EndEmoticon(PlayerAction::Name next, PlayerState* state); // 0x0067AD9C
    static void ApplySvEmoticon(netgame::PlayerNo player, const PlayerState* state); // 0x0068CB24
    // ROD_BEGIN (176)
    void BeginRodBegin(const PlayerState* state); // 0x0066A4E0
    void UpdateRodBegin(); // 0x0065CEAC
    void EndRodBegin(PlayerAction::Name next, PlayerState* state); // 0x006609B4
    static void ApplySvRodBegin(netgame::PlayerNo player, const PlayerState* state); // 0x0068A170
    // ROD_FAIL (177)
    void BeginRodFail(const PlayerState* state); // 0x0068774C
    void UpdateRodFail(); // 0x006814C0
    void EndRodFail(PlayerAction::Name next, PlayerState* state); // 0x0065E224
    static void ApplySvRodFail(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD70
    // ROD_WAIT (178)
    void BeginRodWait(const PlayerState* state); // 0x00673A28
    void UpdateRodWait(); // 0x00664080
    void EndRodWait(PlayerAction::Name next, PlayerState* state); // 0x00669A50
    static void ApplySvRodWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068B4E8
    // ROD_FALL (179; the fight with a hooked fish, see UpdateRodFall)
    void BeginRodFall(const PlayerState* state); // 0x00660F38
    void UpdateRodFall(); // 0x00656C4C
    void EndRodFall(PlayerAction::Name next, PlayerState* state); // 0x006598DC
    static void ApplySvRodFall(netgame::PlayerNo player, const PlayerState* state); // 0x006889D8
    // ROD_CATCH (180)
    void BeginRodCatch(const PlayerState* state); // 0x0067F1D4
    void UpdateRodCatch(); // 0x00671FA4
    void EndRodCatch(PlayerAction::Name next, PlayerState* state); // 0x00676F84
    static void ApplySvRodCatch(netgame::PlayerNo player, const PlayerState* state); // 0x0068C8EC
    // ROD_CATCH_FALL (181)
    void BeginRodCatchFall(const PlayerState* state); // 0x006737C8
    void UpdateRodCatchFall(); // 0x00663DCC
    void EndRodCatchFall(PlayerAction::Name next, PlayerState* state); // 0x006699EC
    static void ApplySvRodCatchFall(netgame::PlayerNo player, const PlayerState* state); // 0x0068B4E0
    // ROD_OUT (182)
    void BeginRodOut(const PlayerState* state); // 0x006738EC
    void UpdateRodOut(); // 0x00663F08
    void EndRodOut(PlayerAction::Name next, PlayerState* state); // 0x00669A34
    static void ApplySvRodOut(netgame::PlayerNo player, const PlayerState* state); // 0x0068B4E4
    // ROD_CAUGHT (183)
    void BeginRodCaught(const PlayerState* state); // 0x00673520
    void UpdateRodCaught(); // 0x0066365C
    void EndRodCaught(PlayerAction::Name next, PlayerState* state); // 0x006699B4
    static void ApplySvRodCaught(netgame::PlayerNo player, const PlayerState* state); // 0x0068B4DC
    // ROD_FISH_SHOW (184)
    void BeginRodFishShow(const PlayerState* state); // 0x00689F88
    void UpdateRodFishShow(); // 0x00686A88
    void EndRodFishShow(PlayerAction::Name next, PlayerState* state); // 0x0068890C
    static void ApplySvRodFishShow(netgame::PlayerNo player, const PlayerState* state); // 0x0068D43C
    // BARBER_CHANGE_APPEARANCE (185)
    void BeginBarberChangeAppearance(const PlayerState* state); // 0x0068932C
    void UpdateBarberChangeAppearance(); // 0x006846C0
    void EndBarberChangeAppearance(PlayerAction::Name next, PlayerState* state); // 0x00686C40
    static void ApplySvBarberChangeAppearance(netgame::PlayerNo player, const PlayerState* state); // 0x0068CF00
    // BARBER_RESTORE_OUTFIT (186)
    // starts it with the hat and the accessory (name is ours)
    bool StartBarberRestoreOutfit(const SvFgName* hat, const SvFgName* accessory); // 0x0068AE98
    void BeginBarberRestoreOutfit(const PlayerState* state); // 0x0068C740
    void UpdateBarberRestoreOutfit(); // 0x0068AF64
    void EndBarberRestoreOutfit(PlayerAction::Name next, PlayerState* state); // 0x0068BBB4
    static void ApplySvBarberRestoreOutfit(netgame::PlayerNo player, const PlayerState* state); // 0x0068DA40
    // BOAT_SIT_PREPARE (187)
    void BeginBoatSitPrepare(const PlayerState* state); // 0x0068A648
    void UpdateBoatSitPrepare(); // 0x006885FC
    void EndBoatSitPrepare(PlayerAction::Name next, PlayerState* state); // 0x006892D8
    static void ApplySvBoatSitPrepare(netgame::PlayerNo player, const PlayerState* state); // 0x0068D684
    // BOAT_SIT_DOWN (188)
    void BeginBoatSitDown(const PlayerState* state); // 0x00685A6C
    void UpdateBoatSitDown(); // 0x0067DA78
    void EndBoatSitDown(PlayerAction::Name next, PlayerState* state); // 0x00681C0C
    static void ApplySvBoatSitDown(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD10
    // BOAT_SITTING (189)
    void BeginBoatSitting(const PlayerState* state); // 0x0068A678
    void UpdateBoatSitting(); // 0x00688684
    void EndBoatSitting(PlayerAction::Name next, PlayerState* state); // 0x006892DC
    static void ApplySvBoatSitting(netgame::PlayerNo player, const PlayerState* state); // 0x0068D688
    // BOAT_GET_UP_PREPARE (190)
    void BeginBoatGetUpPrepare(const PlayerState* state); // 0x0068D2F4
    void UpdateBoatGetUpPrepare(); // 0x00688680
    void EndBoatGetUpPrepare(PlayerAction::Name next, PlayerState* state); // 0x0068CD84
    static void ApplySvBoatGetUpPrepare(netgame::PlayerNo player, const PlayerState* state); // 0x0068DB30
    // BOAT_GET_UP (191)
    void BeginBoatGetUp(const PlayerState* state); // 0x006875B4
    void UpdateBoatGetUp(); // 0x00680AFC
    void EndBoatGetUp(PlayerAction::Name next, PlayerState* state); // 0x00682FC4
    static void ApplySvBoatGetUp(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD68
    // HALLOWEEN_CHANGE (192)
    void BeginHalloweenChange(const PlayerState* state); // 0x0068BC50
    void UpdateHalloweenChange(); // 0x00689C98
    void EndHalloweenChange(PlayerAction::Name next, PlayerState* state); // 0x0068A3C0
    static void ApplySvHalloweenChange(netgame::PlayerNo player, const PlayerState* state); // 0x0068D7E8
    // SIGNBOARD_WAIT (193)
    void BeginSignboardWait(const PlayerState* state); // 0x0067EE70
    void UpdateSignboardWait(); // 0x00671380
    void EndSignboardWait(PlayerAction::Name next, PlayerState* state); // 0x00676E4C
    static void ApplySvSignboardWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068C8B4
    // BIRTHDAY_BLOWOUT (194)
    void BeginBirthdayBlowout(const PlayerState* state); // 0x00672F5C
    void UpdateBirthdayBlowout(); // 0x006629A0
    void EndBirthdayBlowout(PlayerAction::Name next, PlayerState* state); // 0x00669730
    static void ApplySvBirthdayBlowout(netgame::PlayerNo player, const PlayerState* state); // 0x0068B420
    // DRINK (195)
    void BeginDrink(const PlayerState* state); // 0x0067BD28
    void UpdateDrink(); // 0x0066DA04
    void EndDrink(PlayerAction::Name next, PlayerState* state); // 0x006728D8
    static void ApplySvDrink(netgame::PlayerNo player, const PlayerState* state); // 0x0068C678
    // ANIMATION (196)
    // ANIMATION with the data of ActionAnimation (angle NULL: the rotation of the player; name is ours)
    bool StartAnimation(u16 anim, u8 pose, const math::Angle16* angle, f32 seFrame, u8 isCancelable, s16 frames,
                        s32 se); // 0x00678D50
    void BeginAnimation(const PlayerState* state); // 0x00683360
    void UpdateAnimation(); // 0x0067934C
    void EndAnimation(PlayerAction::Name next, PlayerState* state); // 0x0067E9B4
    static void ApplySvAnimation(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCC8
    // ANIMATION_LOOP (197)
    // ANIMATION_LOOP with the data of ActionAnimationLoop (angle NULL: the rotation of the player; name is ours)
    DECOMP_NOINLINE bool StartAnimationLoop(u16 anim, u16 loopAnim, u8 pose, u8 loopCount, const math::Angle16* angle,
                            u8 isCancelable); // 0x00688AB8
    void BeginAnimationLoop(const PlayerState* state); // 0x0068B178
    void UpdateAnimationLoop(); // 0x00688DF0
    void EndAnimationLoop(PlayerAction::Name next, PlayerState* state); // 0x00689F20
    static void ApplySvAnimationLoop(netgame::PlayerNo player, const PlayerState* state); // 0x0068D7D8
    // STAR_PRAY (198)
    void BeginStarPray(const PlayerState* state); // 0x0067C6C0
    void UpdateStarPray(); // 0x0066F5E8
    void EndStarPray(PlayerAction::Name next, PlayerState* state); // 0x00672D4C
    static void ApplySvStarPray(netgame::PlayerNo player, const PlayerState* state); // 0x0068C72C
    // SLEEP (199)
    void BeginSleep(const PlayerState* state); // 0x00678168
    void UpdateSleep(); // 0x00669218
    void EndSleep(PlayerAction::Name next, PlayerState* state); // 0x0066FB24
    static void ApplySvSleep(netgame::PlayerNo player, const PlayerState* state); // 0x0068BFA0
    // CHAIR_SLEEP_WAIT (200)
    void BeginChairSleepWait(const PlayerState* state); // 0x006899B4
    void UpdateChairSleepWait(); // 0x00685658
    void EndChairSleepWait(PlayerAction::Name next, PlayerState* state); // 0x00686E74
    static void ApplySvChairSleepWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068D110
    // CHAIR_SLEEP_2 (201)
    void BeginChairSleep2(const PlayerState* state); // 0x00689AB0
    void UpdateChairSleep2(); // 0x0068565C
    void EndChairSleep2(PlayerAction::Name next, PlayerState* state); // 0x00686E80
    static void ApplySvChairSleep2(netgame::PlayerNo player, const PlayerState* state); // 0x0068D114
    // SWIM_SLEEP (202)
    void BeginSwimSleep(const PlayerState* state); // 0x00683AE4
    void UpdateSwimSleep(); // 0x00669214
    void EndSwimSleep(PlayerAction::Name next, PlayerState* state); // 0x0067EB74
    static void ApplySvSwimSleep(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCEC
    // JANKEN_POSE (203)
    void BeginJankenPose(const PlayerState* state); // 0x00677978
    void UpdateJankenPose(); // 0x0066800C
    void EndJankenPose(PlayerAction::Name next, PlayerState* state); // 0x0066F890
    static void ApplySvJankenPose(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF7C
    // JANKEN_HOI (204)
    void BeginJankenHoi(const PlayerState* state); // 0x0066FFC0
    void UpdateJankenHoi(); // 0x0065FF5C
    void EndJankenHoi(PlayerAction::Name next, PlayerState* state); // 0x00664B50
    static void ApplySvJankenHoi(netgame::PlayerNo player, const PlayerState* state); // 0x0068A830
    // ATCH_POSE (205)
    void BeginAtchPose(const PlayerState* state); // 0x0066A264
    void UpdateAtchPose(); // 0x0065C010
    void EndAtchPose(PlayerAction::Name next, PlayerState* state); // 0x0066095C
    static void ApplySvAtchPose(netgame::PlayerNo player, const PlayerState* state); // 0x0068A160
    // BEANS (206)
    void BeginBeans(const PlayerState* state); // 0x00673C5C
    void UpdateBeans(); // 0x00664970
    void EndBeans(PlayerAction::Name next, PlayerState* state); // 0x00669A78
    static void ApplySvBeans(netgame::PlayerNo player, const PlayerState* state); // 0x0068B4F0
    // HANDTOOL_EAT (207)
    void BeginHandtoolEat(const PlayerState* state); // 0x00673244
    void UpdateHandtoolEat(); // 0x00662E10
    void EndHandtoolEat(PlayerAction::Name next, PlayerState* state); // 0x00669898
    static void ApplySvHandtoolEat(netgame::PlayerNo player, const PlayerState* state); // 0x0068B46C
    // HANDTOOL_BLOW (208)
    void BeginHandtoolBlow(const PlayerState* state); // 0x00685BF0
    void UpdateHandtoolBlow(); // 0x0067E668
    void EndHandtoolBlow(PlayerAction::Name next, PlayerState* state); // 0x00681C64
    static void ApplySvHandtoolBlow(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD30
    // TRAIN_WALK_BEGIN (209)
    void BeginTrainWalkBegin(const PlayerState* state); // (in ModuleIndoor +0x05311C, the table gets it from the import table of static.crs)
    void UpdateTrainWalkBegin(); // (in ModuleIndoor +0x051CB0, the table gets it from the import table of static.crs)
    void EndTrainWalkBegin(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x051EE8, the table gets it from the import table of static.crs)
    static void ApplySvTrainWalkBegin(netgame::PlayerNo player, const PlayerState* state); // 0x0068A82C
    // TRAIN_WALK_PAUSE (210)
    void BeginTrainWalkPause(const PlayerState* state); // (in ModuleIndoor +0x0541D4, the table gets it from the import table of static.crs)
    void UpdateTrainWalkPause(); // (in ModuleIndoor +0x053DAC, the table gets it from the import table of static.crs)
    void EndTrainWalkPause(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x053E7C, the table gets it from the import table of static.crs)
    static void ApplySvTrainWalkPause(netgame::PlayerNo player, const PlayerState* state); // 0x0068CEA4
    // TRAIN_WALK_CONTINUE (211)
    void BeginTrainWalkContinue(const PlayerState* state); // (in ModuleIndoor +0x053920, the table gets it from the import table of static.crs)
    void UpdateTrainWalkContinue(); // (in ModuleIndoor +0x052DA4, the table gets it from the import table of static.crs)
    void EndTrainWalkContinue(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x0532AC, the table gets it from the import table of static.crs)
    static void ApplySvTrainWalkContinue(netgame::PlayerNo player, const PlayerState* state); // 0x0068C71C
    // COFFEE_SERVE_1 (212)
    void BeginCoffeeServe1(const PlayerState* state); // (in ModuleCafe +0x00A324, the table gets it from the import table of static.crs)
    void UpdateCoffeeServe1(); // (in ModuleCafe +0x00A0E0, the table gets it from the import table of static.crs)
    void EndCoffeeServe1(PlayerAction::Name next, PlayerState* state); // (in ModuleCafe +0x00A31C, the table gets it from the import table of static.crs)
    static void ApplySvCoffeeServe1(netgame::PlayerNo player, const PlayerState* state); // 0x0068A80C
    // COFFEE_SERVE_2 (213)
    void BeginCoffeeServe2(const PlayerState* state); // (in ModuleCafe +0x00A390, the table gets it from the import table of static.crs)
    void UpdateCoffeeServe2(); // (in ModuleCafe +0x00A210, the table gets it from the import table of static.crs)
    void EndCoffeeServe2(PlayerAction::Name next, PlayerState* state); // (in ModuleCafe +0x00A320, the table gets it from the import table of static.crs)
    static void ApplySvCoffeeServe2(netgame::PlayerNo player, const PlayerState* state); // 0x0068B41C
    // SUPER_MUSHROOM (214)
    void BeginSuperMushroom(const PlayerState* state); // 0x00687B0C
    void UpdateSuperMushroom(); // 0x006818B4
    // (BeginInHole, the own player) tells the NPCs that the player struggles in a pitfall (BsNpcMgr::OnStrugglePitfall;
    // name is ours)
    DECOMP_NOINLINE static void NotifyNpcsStrugglePitfall(); // 0x00689FF4
    // (inline; name is ours) a player of another console stands at the position and the angle of m_State
    DECOMP_ALWAYS_INLINE void MoveToStatePosition();
    // the item-change menus of PUT_AWAY_FAIL (copies of header inline functions in the original; names are ours)
    DECOMP_NOINLINE bool OpenItemChangeThrowSwap(const SvFgName* item); // 0x0076562C
    DECOMP_NOINLINE bool OpenItemChangePending(const SvFgName* item); // 0x0076615C
    DECOMP_NOINLINE bool OpenItemChangeThrow(const SvFgName* item); // 0x00766138
    DECOMP_NOINLINE bool OpenItemChangeThrow2(const SvFgName* item, const nn::math::VEC3* position); // 0x00765650
    // BsMenuMgr::s_Result is 0
    DECOMP_NOINLINE bool IsMenuResultZero(); // 0x007645C4
    // the scale of the player for each 6 frames of SUPER_MUSHROOM / the emoticons at its end (names are ours)
    static const f32 s_SuperMushroomScales[11];
    static const u8 s_SuperMushroomEmoticons[3];
    void EndSuperMushroom(PlayerAction::Name next, PlayerState* state); // 0x006830D4
    static void ApplySvSuperMushroom(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD80
    // RESET_CENTER_VOICE_RECOGNITION_INIT (215)
    void BeginResetCenterVoiceRecognitionInit(const PlayerState* state); // (in ModuleIndoor +0x053ED4, the table gets it from the import table of static.crs)
    void UpdateResetCenterVoiceRecognitionInit(); // (in ModuleIndoor +0x053944, the table gets it from the import table of static.crs)
    void EndResetCenterVoiceRecognitionInit(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x053DA8, the table gets it from the import table of static.crs)
    static void ApplySvResetCenterVoiceRecognitionInit(netgame::PlayerNo player, const PlayerState* state); // 0x0068CD34
    // RESET_CENTER_VOICE_RECOGNITION (216)
    void BeginResetCenterVoiceRecognition(const PlayerState* state); // (in ModuleIndoor +0x054488, the table gets it from the import table of static.crs)
    void UpdateResetCenterVoiceRecognition(); // (in ModuleIndoor +0x054034, the table gets it from the import table of static.crs)
    void EndResetCenterVoiceRecognition(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x0541A8, the table gets it from the import table of static.crs)
    static void ApplySvResetCenterVoiceRecognition(netgame::PlayerNo player, const PlayerState* state); // 0x0068D448
    // FORTUNE_SEIZA_1 (217)
    void BeginFortuneSeiza1(const PlayerState* state); // (in ModuleIndoor +0x053140, the table gets it from the import table of static.crs)
    void UpdateFortuneSeiza1(); // (in ModuleIndoor +0x051D9C, the table gets it from the import table of static.crs)
    void EndFortuneSeiza1(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x051F0C, the table gets it from the import table of static.crs)
    static void ApplySvFortuneSeiza1(netgame::PlayerNo player, const PlayerState* state); // 0x0068A83C
    // FORTUNE_SEIZA_WAIT (218)
    void BeginFortuneSeizaWait(const PlayerState* state); // (in ModuleIndoor +0x053B20, the table gets it from the import table of static.crs)
    void UpdateFortuneSeizaWait(); // (in ModuleIndoor +0x0531F0, the table gets it from the import table of static.crs)
    void EndFortuneSeizaWait(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x053414, the table gets it from the import table of static.crs)
    static void ApplySvFortuneSeizaWait(netgame::PlayerNo player, const PlayerState* state); // 0x0068C8F8
    // FORTUNE_SEIZA_2 (219)
    void BeginFortuneSeiza2(const PlayerState* state); // (in ModuleIndoor +0x05442C, the table gets it from the import table of static.crs)
    void UpdateFortuneSeiza2(); // (in ModuleIndoor +0x053FA0, the table gets it from the import table of static.crs)
    void EndFortuneSeiza2(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x0541A4, the table gets it from the import table of static.crs)
    static void ApplySvFortuneSeiza2(netgame::PlayerNo player, const PlayerState* state); // 0x0068D444
    // COOK (220)
    void BeginCook(const PlayerState* state); // 0x00683574
    void UpdateCook(); // 0x006798CC
    void EndCook(PlayerAction::Name next, PlayerState* state); // 0x0067E9D0
    static void ApplySvCook(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCD4
    // COOK_2 (221)
    void BeginCook2(const PlayerState* state); // 0x006897F4
    void UpdateCook2(); // 0x00685070
    void EndCook2(PlayerAction::Name next, PlayerState* state); // 0x00686E40
    static void ApplySvCook2(netgame::PlayerNo player, const PlayerState* state); // 0x0068D104
    // POST_OPEN_2 (222)
    void BeginPostOpen2(const PlayerState* state); // 0x0066A39C
    void UpdatePostOpen2(); // 0x00686B78
    void EndPostOpen2(PlayerAction::Name next, PlayerState* state); // 0x00688948
    static void ApplySvPostOpen2(netgame::PlayerNo player, const PlayerState* state); // 0x0068D440
    // POST_CLOSE_2 (223)
    void BeginPostClose2(const PlayerState* state); // 0x0068A590
    void UpdatePostClose2(); // 0x00660004
    void EndPostClose2(PlayerAction::Name next, PlayerState* state); // 0x006892D4
    static void ApplySvPostClose2(netgame::PlayerNo player, const PlayerState* state); // 0x0068D680
    // CEREMONY_COMPLETE (224)
    void BeginCeremonyComplete(const PlayerState* state); // 0x0068CC10
    void UpdateCeremonyComplete(); // 0x0068C3DC
    void EndCeremonyComplete(PlayerAction::Name next, PlayerState* state); // 0x0068C73C
    static void ApplySvCeremonyComplete(netgame::PlayerNo player, const PlayerState* state); // 0x0068DB28
    // CEREMONY_TREE_HOLD (225)
    void BeginCeremonyTreeHold(const PlayerState* state); // 0x00682640
    void UpdateCeremonyTreeHold(); // 0x00676CA0
    void EndCeremonyTreeHold(PlayerAction::Name next, PlayerState* state); // 0x0067AF40
    static void ApplySvCeremonyTreeHold(netgame::PlayerNo player, const PlayerState* state); // 0x0068CB6C
    // CEREMONY_TREE_PUT (226)
    void BeginCeremonyTreePut(const PlayerState* state); // 0x00683508
    void UpdateCeremonyTreePut(); // 0x0067967C
    void EndCeremonyTreePut(PlayerAction::Name next, PlayerState* state); // 0x0067E9C4
    static void ApplySvCeremonyTreePut(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCD0
    // UNKNOWN_227 (227)
    void BeginUnknown227(const PlayerState* state); // (in ModuleClub +0x010BF4, the table gets it from the import table of static.crs)
    void UpdateUnknown227(); // (in ModuleClub +0x010B58, the table gets it from the import table of static.crs)
    void EndUnknown227(PlayerAction::Name next, PlayerState* state); // (in ModuleClub +0x010BF0, the table gets it from the import table of static.crs)
    static void ApplySvUnknown227(netgame::PlayerNo player, const PlayerState* state); // 0x0068A814
    // UNKNOWN_228 (228)
    void BeginUnknown228(const PlayerState* state); // 0x00677B1C
    void UpdateUnknown228(); // 0x0066866C
    void EndUnknown228(PlayerAction::Name next, PlayerState* state); // 0x0066FA38
    static void ApplySvUnknown228(netgame::PlayerNo player, const PlayerState* state); // 0x0068BF84
    // RECOVER (229)
    void BeginRecover(const PlayerState* state); // 0x00683BE0
    void UpdateRecover(); // 0x0067AB90
    void EndRecover(PlayerAction::Name next, PlayerState* state); // 0x0067EB80
    static void ApplySvRecover(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCF0
    // GREET (230)
    void BeginGreet(const PlayerState* state); // (in ModuleIndoor +0x053E40, the table gets it from the import table of static.crs)
    void UpdateGreet(); // (in ModuleIndoor +0x053674, the table gets it from the import table of static.crs)
    void EndGreet(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x053A68, the table gets it from the import table of static.crs)
    static void ApplySvGreet(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCF8
    // GREET_2 (231)
    void BeginGreet2(const PlayerState* state); // 0x00683C38
    void UpdateGreet2(); // 0x0067AC00
    void EndGreet2(PlayerAction::Name next, PlayerState* state); // 0x0067EBF8
    static void ApplySvGreet2(netgame::PlayerNo player, const PlayerState* state); // 0x0068CCFC
    // AUTOCAMP_HONK (232)
    void BeginAutocampHonk(const PlayerState* state); // (in ModuleIndoor +0x052910, the table gets it from the import table of static.crs)
    void UpdateAutocampHonk(); // (in ModuleIndoor +0x051724, the table gets it from the import table of static.crs)
    void EndAutocampHonk(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x051E14, the table gets it from the import table of static.crs)
    static void ApplySvAutocampHonk(netgame::PlayerNo player, const PlayerState* state); // 0x0068A03C
    // (ApplySvAutocampHonk) the position of the honk of the camping car of structure (STRUCTURE_CAMPING_CAR_1/2): a
    // function-local static PLAYER_CONST_887868 to the west and south of another one, a unit west and half a unit south
    // of the camping car; range: PLAYER_CONST_88786C, the distance within which the own player is shocked; NULL: no
    // camping car (name is ours)
    static const nn::math::VEC3* GetCampingCarHonkPosition(u32 structure, f32* range); // 0x006829D8
    // AUTOCAMP_DANCE (233)
    void BeginAutocampDance(const PlayerState* state); // (in ModuleAutoCamp +0x00B0D8, the table gets it from the import table of static.crs)
    void UpdateAutocampDance(); // (in ModuleAutoCamp +0x00AAB4, the table gets it from the import table of static.crs)
    void EndAutocampDance(PlayerAction::Name next, PlayerState* state); // (in ModuleAutoCamp +0x00B0D4, the table gets it from the import table of static.crs)
    static void ApplySvAutocampDance(netgame::PlayerNo player, const PlayerState* state); // 0x0068C8A4
    // DISAPPEAR (234)
    void BeginDisappear(const PlayerState* state); // (in ModuleIndoor +0x054250, the table gets it from the import table of static.crs)
    void UpdateDisappear(); // (in ModuleIndoor +0x053DF4, the table gets it from the import table of static.crs)
    void EndDisappear(PlayerAction::Name next, PlayerState* state); // (in ModuleIndoor +0x053EA0, the table gets it from the import table of static.crs)
    static void ApplySvDisappear(netgame::PlayerNo player, const PlayerState* state); // 0x0068CEA8

    // the table entry of the current action (name is ours)
    DECOMP_NOINLINE DECOMP_NOIPA inline const PlayerActionInfo* GetActionInfo() const; // 0x00764834
    // s_CameraPosition after PlayerActionInfo::cameraPosition of the action (inline copy; name is ours)
    DECOMP_NOINLINE inline nn::math::VEC3 GetCameraPosition() const; // 0x007644EC
    // the save number of the player is a valid one (inline copy; name is ours)
    DECOMP_NOINLINE bool IsSaveValid() const; // (defined in dPlayerApi.cpp)
    // the position one unit in front of the house of the player (structure = its save number) on the ground; NULL
    // without a valid save or a placed house (inline copy; name is ours)
    DECOMP_NOINLINE const nn::math::VEC3* GetHouseFrontPosition() const; // (defined in dPlayerApi.cpp)
    // a player of another console whose action ended (ACTION_FLAG_UNKNOWN_3; the updates of the actions return then)
    DECOMP_NOINLINE inline bool IsRemoteActionDone() const; // 0x0076484C
    // the offset of the player on a chair for chairDist (chairDist - 16, 0 when it is not positive; name is ours)
    DECOMP_NOINLINE inline f32 CalcChairOffset(s32 chairDist) const; // 0x00764C38
    // the tool in the hand (none while ACTION_FLAG_NEED_RETRIEVE_TOOL; most callers have the body inline) (name is ours)
    DECOMP_NOINLINE inline const SvFgName* GetHeldTool(); // 0x00766E20
    // the tool of the outfit of a player in the save data (SvPlayerOutfit::GetHeldItem; SvFgName::s_Empty without the
    // player; embedded by the original)
    static inline const SvFgName* GetNetPlayerTool(u8 playerNo);
    // the player sleeps (SLEEP, CHAIR_SLEEP_WAIT, CHAIR_SLEEP_2 or SWIM_SLEEP; name is ours)
    DECOMP_NOINLINE inline bool IsSleeping() const; // 0x0076459C
    // ACTION_FLAG_UNKNOWN_17 or ACTION_FLAG_UNKNOWN_18 is set (meaning unknown; name after the address)
    DECOMP_NOINLINE inline bool Func7636B4() const; // 0x007636B4
    // (inline functions of the original with a copy in the shared code; names are ours) an object is at the float of the
    // rod (ToolBank::m_FloatHandle; also without tool bank the handle is read)
    DECOMP_NOINLINE inline bool IsFloatHooked(); // 0x007633F4
    // the float is at the tip of the rod (ToolBank::FLOAT_STATE_HOLD; also without tool bank the state is read)
    DECOMP_NOINLINE inline bool IsFloatHeld(); // 0x00764878
    // the position of the object at the float, without one the position of the player
    DECOMP_NOINLINE inline nn::math::VEC3 GetFloatTargetPosition(); // 0x00764FCC
    // the fish at the float is landed (AcFishFieldBase::Land; true without tool bank; name is ours)
    DECOMP_NOINLINE inline bool TryLandFish(); // 0x00766B30
    // the position of the effect bone of the tool (isFound: there is one; without the position of the right hand)
    DECOMP_NOINLINE inline nn::math::VEC3 GetToolEffectPosition(bool* isFound); // 0x00763218
    // gives the model the outfit, hair and eyes of the appearance again (name is ours)
    void ApplyAppearance(); // 0x0067C728
    // the sound and the effect of the costume change of HALLOWEEN_CHANGE at the changed part of the body (name is ours)
    void PutHalloweenChangeEffect(); // 0x00674BB0
    // the particle callback of the spilled drink of UpdateTumble (SeadParticle::LandCallback: PARTICLE_CGU_ITM_COFFEE_MARK
    // on the ground, PARTICLE_CG_WATER on water) (name is ours)
    static void SpillLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl); // 0x007CB774
    // the particle callback of the splash when the player goes into or leaves the water (SeadParticle::LandCallback:
    // nothing on the ground, PARTICLE_CG_WATER on water) (name is ours)
    static void SplashLandCallback(sead::ptcl::EmitterInstance* emitter, sead::ptcl::PtclInstance* ptcl); // 0x007CB784

    // the bits of the player state in m_ActionFlags (the names after libgarden, the others by their bit)
    enum ActionFlag : u8
    {
        ACTION_FLAG_NEED_PROCESS = 0,
        ACTION_FLAG_UNKNOWN_1 = 1, // UpdateDoorEnter: the animation is not started yet (cleared when it starts)
        ACTION_FLAG_UNKNOWN_2 = 2, // UpdateNetCatch: the complete fanfare at SYS_GET_INSECT_ALL_BUGS_CAUGHT_1 (once);
                                   // DIG_ITEM_END: the dug item is put back once the message ends
        ACTION_FLAG_UNKNOWN_3 = 3, // (a player of another console) the action ended with animation 12 (IsRemoteActionDone)
        // (Initialize) the gender of the player is male (SvPlayerId::gender 0; UpdateInitialize loads the model with it)
        ACTION_FLAG_IS_MALE = 4,
        ACTION_FLAG_IS_CONTROLLED = 5,
        // ApplyMove runs the movement test of kind 0 and 1 (Initialize: bit 0 of m_Unknown1B0 is clear)
        ACTION_FLAG_UNKNOWN_6 = 6,
        ACTION_FLAG_UNKNOWN_7 = 7, // set by InterruptAction
        ACTION_FLAG_UNKNOWN_8 = 8, // UpdateModel does not test the end of the animation (cleared there)
        ACTION_FLAG_NEED_RETRIEVE_TOOL = 9,
        ACTION_FLAG_UPDATING_ACTION = 10, // CalcAction runs the update of the action (name is ours)
        ACTION_FLAG_WALK_DONE = 11,
        ACTION_FLAG_UNKNOWN_13 = 13, // EndHide of a player of another console
        ACTION_FLAG_UNKNOWN_12 = 12, // EndInitialize does not test the held item
        ACTION_FLAG_EMOTE_DONE = 14,
        ACTION_FLAG_UNKNOWN_15 = 15, // cleared by BeginWalk
        ACTION_FLAG_UNKNOWN_17 = 17, // set by Func64E4AC with PlayerState::FLAG_UNKNOWN_10
        ACTION_FLAG_UNKNOWN_18 = 18, // cleared by DoAction
        ACTION_FLAG_UNKNOWN_16 = 16, // UpdateCrackerSetoff: 5 frames after the shot (cleared by BeginCrackerSetoff)
        ACTION_FLAG_UPDATE_SHOES_FOOTSTEP = 19, // Func64EA60 takes the footsteps of the shoes again
        // (Initialize) the stage is Club LOL Night Disco: UpdateModel updates the frame of the rhythm head
        ACTION_FLAG_IS_CLUB_DJKK = 20,
        ACTION_FLAG_UNKNOWN_22 = 22, // UpdateModel updates the model
        ACTION_FLAG_UNKNOWN_23 = 23, // a player of another console evaluates the model every other frame
        // (Initialize) the stage is indoor (stage::KIND_INDOOR; e.g. PlayPickUpSound always plays the common sound)
        ACTION_FLAG_IS_INDOOR = 24,
        ACTION_FLAG_UNKNOWN_21 = 21,
        // (Initialize) the stage is outdoor (stage::KIND_OUTDOOR; e.g. the own player updates g_PlayerWork.unk_0x2AA04/
        // unk208)
        ACTION_FLAG_IS_OUTDOOR = 25,
        ACTION_FLAG_IS_VILLAGE = 26,   // (Initialize) stage::KIND_VILLAGE
        ACTION_FLAG_IS_AUTO_CAMP = 27, // (Initialize) stage::KIND_AUTO_CAMP
        ACTION_FLAG_UNKNOWN_29 = 29, // UpdateModel evaluated the model
        ACTION_FLAG_UNKNOWN_28 = 28, // Func64E4AC sets the brightness of the model (with HumanModel::s_Mode)
        ACTION_FLAG_UNKNOWN_30 = 30, // cleared by DoAction; UpdateMegaphoneFail: the voice is heard in this frame
        ACTION_FLAG_UNKNOWN_31 = 31, // StartFinalize clears the sit flags of the state
        ACTION_FLAG_UNKNOWN_32 = 32, // UpdateSlide: the last foot mark moves with the right foot
        ACTION_FLAG_JUMP_IN_WATER = 33, // UpdateJump: the jump into the sea reached the water (cleared by BeginJump)
        ACTION_FLAG_UNKNOWN_34 = 34, // cleared by BeginDiveBegin
        // the stick input of a seat is ignored until it is released (StartFtrChairStandupByStick; cleared by
        // EndFtrChairSitting)
        ACTION_FLAG_UNKNOWN_35 = 35,
        // UpdateRodWait: the rod was pulled out with a hooked float (cleared each frame of ROD_WAIT and by EndNetSlip)
        ACTION_FLAG_UNKNOWN_36 = 36,
        ACTION_FLAG_TUMBLE_BALLOON_RELEASED = 37, // UpdateTumble released the balloon (the player looks after it)
        ACTION_FLAG_IS_TOOL_LIGHT_PUT = 38, // UpdateChangeTool: PutToolLightEffect was called for the new tool (once)
        ACTION_FLAG_SANTA_SACK_EQUIPPED = 39, // UpdateChangeTool: TS_SANTA_BAG_EQUIP_1 was started for the Santa sack
        ACTION_FLAG_UNKNOWN_50 = 50, // UpdateBoatSitting: the own player does not get up from the boat
        ACTION_FLAG_UNKNOWN_51 = 51, // UpdateChangeTool: the own player passed frame 15 (the net copy has the tool)
        ACTION_FLAG_MSG_1 = 46,
        ACTION_FLAG_UNKNOWN_45 = 45, // the camera does not tilt upwards
        ACTION_FLAG_IS_ARRIVED = 48, // UpdateArrival: the own player arrived (Func5C68C8: ready for the BGM)
        ACTION_FLAG_UNKNOWN_49 = 49, // UpdateArrival called demo::EndOrder0Or3 (once)
        ACTION_FLAG_AUTO_CAMP_CAMERA_ENDED = 43, // EndAutoCampCamera ended the camera state 26 (once)
        ACTION_FLAG_MSG_2 = 47,
        ACTION_FLAG_IS_GRASS_SOUND = 52,
        // BeginDiveEnd: the player came up with a scallop that leads to the next talk (cleared at each dive end)
        ACTION_FLAG_UNKNOWN_53 = 53,
        ACTION_FLAG_COFFEE_MUSIC = 54, // StartCoffeeMusic started the music of the cafe (FadeCoffeeMusic fades it)
        ACTION_FLAG_UNKNOWN_55 = 55,
        ACTION_FLAG_UNKNOWN_41 = 41, // UpdateDoorExit: Func76573C let the player leave the door
        ACTION_FLAG_NET_HIT_WATER = 42, // UpdateNetSwing: the net hit the water (its sound and splash once)
        ACTION_FLAG_UNKNOWN_40 = 40, // UpdateAfterAction: the fainted player lies on higher ground (its height follows the animation)
        ACTION_FLAG_UNKNOWN_56 = 56, // EndInitialize: the player went to IDLE (UpdateArrival: StartFaint)
        ACTION_FLAG_UNKNOWN_57 = 57, // UpdateArrival: PlayerAction::CEREMONY_COMPLETE (the setter is not written yet)
        ACTION_FLAG_UNKNOWN_58 = 58, // Func6741B4 started the next action (unless its isUnknown)
        ACTION_FLAG_UNKNOWN_59 = 59, // CheckStartActions started PlayerAction::UNKNOWN_228 (UpdateInput keeps the input)
        ACTION_FLAG_MEGAPHONE_VOICE = 61, // UpdateMegaphoneFail heard a voice (cleared by BeginMegaphoneFail)
        ACTION_FLAG_UNKNOWN_62 = 62, // the camera tilts back; cleared by Func64EA60
        ACTION_FLAG_CAMERA_CHANGED = 63,
        ACTION_FLAG_SIGNBOARD_FACE_SET = 92, // UpdateSignboardWait: the face of the face-cutout board was set (once)
        ACTION_FLAG_UNKNOWN_64 = 64,
        ACTION_FLAG_UNKNOWN_65 = 65, // UpdateDoorEnter: a player of another console walks to the door (WalkTo)
        ACTION_FLAG_HORNET_FADED = 66,         // StartFanfareGet faded the music of the hornets
        ACTION_FLAG_FANFARE_GET_REQUESTED = 67, // StartFanfareGet requested the fanfare
        ACTION_FLAG_FANFARE_GET_2_REQUESTED = 68, // StartFanfareGet2 requested the fanfare (EndFanfares:
                                                  // FieldMusic::FadeFanfareGetWait)
        ACTION_FLAG_COMPLETE_REQUESTED = 69,    // StartFanfareComplete requested the music (EndFanfares: FadeComplete)
        ACTION_FLAG_SHOBON_REQUESTED = 70,      // StartFanfareShobon requested the shobon loop
        ACTION_FLAG_SPEED_UPDATED = 71, // UpdateSpeed ran in this frame (cleared by Func64EA60)
        // (72, 73, 84..87: cleared by Func64EA60)
        ACTION_FLAG_ROTATION_X_UPDATED = 72,
        ACTION_FLAG_ROTATION_Y_UPDATED = 73,
        ACTION_FLAG_MOVING = 74,  // m_Speed chases m_TargetSpeed (MoveTo)
        ACTION_FLAG_ROTATING_X = 75, // m_Rotation.x turns to m_TargetRotationX (RotateXTo)
        ACTION_FLAG_TURNING = 76, // cleared by ResetTurn
        ACTION_FLAG_UNKNOWN_82 = 82, // PlayerStartPoseTalk / PlayerCanStartPoseTalk go by the state flags, not by
                                     // PlayerActionInfo::unknown5
        ACTION_FLAG_UNKNOWN_83 = 83, // ApplyMove: no movement test of kind 0 and 1
        ACTION_FLAG_UNKNOWN_84 = 84, // ApplyMove moves from m_MapPositionF
        ACTION_FLAG_UNKNOWN_85 = 85, // ApplyMove moves from m_HeadPosition
        ACTION_FLAG_UNKNOWN_86 = 86, // ApplyMove keeps z
        ACTION_FLAG_UNKNOWN_87 = 87, // ApplyMove keeps x
        ACTION_FLAG_UNKNOWN_88 = 88, // ApplyMove does not lower the player for the test
        ACTION_FLAG_UNKNOWN_89 = 89, // TRANSACTION_PASS: the pass animations are done (cleared at its begin and end)
        ACTION_FLAG_UNKNOWN_90 = 90, // TRANSACTION_PASS: set at the end of the animation before TransactionAnims::pass3
        ACTION_FLAG_ENABLE_INDOOR_SE = 77,
        ACTION_FLAG_FIRST_STAR_WISH = 93, // STAR_PRAY: the wish was the first while SvPlayerFlags::unk_0x18_3 was clear
                                          // (counted in the census; name is ours)
        ACTION_FLAG_UNKNOWN_91 = 91, // HAMMER_SWING: set at the swing for m_Stamps[2] (cleared at its begin and end)
        ACTION_FLAG_ENABLE_WARP = 95,
    };

    // a unit position without constructors (unlike Vector2i, the constructor of the player builds nothing here; names
    // are ours)
    struct MapPosition
    {
        s32 x;
        s32 z;
    };

    // a value that goes from `from` to `to` in a number of frames (names are ours)
    struct FrameLerp
    {
        FrameLerp(); // 0x0033200C
        void Set(u16 frames, f32 from, f32 to); // 0x00331FF8
        // (inline copy in the shared code)
        DECOMP_NOINLINE inline f32 GetValue() const; // 0x0072623C
        void Step()
        {
            if (remaining != 0) {
                remaining = remaining >= 1 ? remaining - 1 : 0;
            }
        }

        u16 remaining; // 0x0 the frames left
        f32 from;      // 0x4
        f32 to;        // 0x8
        u16 total;     // 0xC the frames of Set
    };

    // (0x870; the constructor of the player clears it; names are ours)
    struct Unknown870
    {
        void Clear(); // 0x005C1D78
        // the position unknownC / unknown10 on the ground of the current field (copies in the shared area; InsectFear)
        nn::math::VEC3 GetPosition() const; // 0x00758B50
        // its unit
        void GetUnit(s32& x, s32& z) const; // 0x00758B88

        u8 unknown0;   // 0x0 (11 when clear)
        u32 unknown4;  // 0x4
        u32 unknown8;  // 0x8
        f32 unknownC;  // 0xC
        f32 unknown10; // 0x10
    };

    // a position with three values (names are ours)
    struct Stamp
    {
        // the bits of unknownE (pressed in the frame) and unknownF (held), from the Controller (UpdateInput; the
        // d-pad only without Func5C2834, Func5C2244 and outside an Item-Matching Tour; names are ours)
        enum Input
        {
            INPUT_B_L_R = 0,      // Controller::B, L or R
            INPUT_DPAD_LEFT = 1,  // Controller::DPAD_LEFT
            INPUT_DPAD_RIGHT = 2, // Controller::DPAD_RIGHT
            INPUT_DPAD_DOWN = 3,  // Controller::DPAD_DOWN
            INPUT_DPAD_UP = 4,    // Controller::DPAD_UP
            INPUT_Y = 5,          // Controller::Y
            INPUT_A = 6,          // Controller::A
        };

        Stamp() : unknownC(), unknownE(), unknownF() {}

        nn::math::VEC3 position; // 0x0
        math::Angle16 unknownC;  // 0xC (passed by value as a word)
        BitFlag7 unknownE;       // 0xE Input pressed in the frame (bits 1..4: CheckStartActions starts
                                 //     PlayerAction::UNKNOWN_228)
        BitFlag7 unknownF;       // 0xF Input held
    };
    // (0x8E4: three of them, the constructor shifts them like a history; names are ours)
    struct StampEntry
    {
        Stamp stamp;     // 0x0
        u8 unknown10[4]; // 0x10
    };

    // a shot of the slingshot: a collision body with a trail (0x1124: three of them, ShootSlingshot; names are ours)
    struct SlingshotShot
    {
        SlingshotShot(); // 0x0064D098
        // (the destructor is a copy at 0x006F8F74)

        collision::Cylinder cylinder; // 0x00
        ObjcBody body;                // 0x1C
        nn::math::VEC3 velocity;      // 0x5C
        nn::math::VEC3 position;      // 0x68
        SeadParticleHandle trail;     // 0x74 PARTICLE_CGU_ITM_SLING_TAIL
    };
    // the shots of a golden slingshot
    static const u32 SLINGSHOT_SHOT_MAX = 3;

    // the functor over the bodies the tool of the player hits: the first hit group and its value (names are ours)
    // RTTI N8AcPlayer11ToolFunctorE @ 0x008D3FB8
    // vtable 0x0090BF44 (vptr 0x0090BF4C), offset_to_top 0, 3 entries
    // the state of an axe swing (BeginAxeReady / UpdateAxeReady; names are ours)
    struct AxeWork
    {
        u8 x;                    // 0x00 the unit the swing aims at
        u8 z;                    // 0x01
        bool isAxeWorn;          // 0x02 the swing wore the axe (SvFgName::UseBreakableAxe changed GetAxeDamage)
        bool isHitGroup1000;     // 0x03 the tool body hit a body of the group 0x1000 (AXE_BOUNCE)
        nn::math::VEC3 position; // 0x04 the position the swing aims at
        u8 nextAction;           // 0x10 PlayerAction::Name after the swing
        u8 unknown11;            // 0x11
        SvFgName axe;            // 0x12 the held axe (worn by BeginAxeReady)
        u8 hitKind;              // 0x16 by the hit group of the tool body: 1 -> 1, 2 -> 2, 0x40 -> 3, else 0
        u8 unknown17;            // 0x17
        u32 hitValue;            // 0x18 ToolFunctor::m_HitValue
    };

    // the state of a shovel swing (BeginScoopReady / UpdateScoopReady; names are ours)
    struct ScoopWork
    {
        u8 x;                 // 0x0 the unit the swing aims at
        u8 z;                 // 0x1
        u8 nextAction;        // 0x2 PlayerAction::Name after the swing (PlayerAction::COUNT: not decided yet)
        u8 hitKind;           // 0x3 by the hit group of the tool body (as AxeWork::hitKind)
        u32 hitValue;         // 0x4 ToolFunctor::m_HitValue
        u8 unknown8[0xC];     // 0x8
    };

    class ToolFunctor : public ::ObjcBody::Functor
    {
    public:
        // the group bits of a hit body (meaning unknown)
        static const u32 GROUP_1 = 1;
        static const u32 GROUP_2 = 2;
        static const u32 GROUP_40 = 0x40;
        static const u32 GROUP_400 = 0x400;
        static const u32 GROUP_1000 = 0x1000; // the swing bounces off (AXE_BOUNCE, SCOOP_HIT)

        ToolFunctor() : m_HitGroup(0), m_HitValue(0) {}
        ~ToolFunctor() override; // 0x0064D9A4 slot 0x00
        // 0x0064D9A0 (deleting dtor)
        void Invoke(ObjcBody* body) override; // 0x0064D900 slot 0x08

        u8 m_PlayerNo;   // 0x4 (bodies of group 1 with this value do not count)
        u32 m_HitGroup;  // 0x8 (0: no hit yet)
        u32 m_HitValue;  // 0xC (ObjcBody::m_Unknown34 of the hit body)
    };

    // (the layout from the constructor 0x0068EC58 and the destructor 0x0068F210; ARMCC puts the first member into the
    // tail padding of PlayerSimpleMessage, so it starts at 0x171; unknown members are named after their offsets)
    BitFlag96 m_ActionFlags;                           // 0x171 ActionFlag (name after libgarden)
    BitFlag50 m_AddedMixes;                            // 0x17D the BGM mixes AddMixOnce switched on (name is ours)
    // (UpdateStruggle; names are ours)
    u16 m_StruggleLeft;                                // 0x184 the struggle left until the player is free (300)
    u16 m_StruggleCooldown;                            // 0x186 the frames until the input counts again
    f32 m_StruggleSpeed;                               // 0x188 the speed of the animation the input asks for
    u8 m_Unknown18C[4];                                // 0x18C
    g3d::modelEffect::ModelEffectHandle m_ModelEffect190; // 0x190
    g3d::modelEffect::ModelEffectHandle m_ScoopSandEffect; // 0x19C "t_scoop_sand" (StartScoopEffect)
    u8 m_Unknown1A8;                                   // 0x1A8
    u8 m_CurrentAction;                                // 0x1A9 PlayerAction::Name (name after libgarden)
    u8 m_PreviousAction;                               // 0x1AA (name after libgarden)
    u8 m_NextAction;                                   // 0x1AB (6; name after libgarden)
    u8 m_PlayerNo;                                     // 0x1AC netgame::PlayerNo (name after libgarden)
    u8 m_Unknown1AD[3];                                // 0x1AD
    u32 m_Unknown1B0;                                  // 0x1B0
    PlayerModel m_Model;                               // 0x1B4
    nn::math::VEC3 m_MapPositionF;                     // 0x424 (name after libgarden)
    // (the positions of bones, StartInitialize sets them to the position)
    nn::math::VEC3 m_LeftFootPosition;                 // 0x430 (HumanModel::BONE_L_FOOT_3; the dive effects)
    nn::math::VEC3 m_RightFootPosition;                // 0x43C (HumanModel::BONE_R_FOOT_3; the foot mark of a slide, the
                                                       // dive effects)
    nn::math::VEC3 m_LeftHandPosition;                 // 0x448 (HumanModel::BONE_L_HAND; the held item)
    nn::math::VEC3 m_RightHandPosition;                // 0x454 (HumanModel::BONE_R_HAND; UpdateModel)
    nn::math::VEC3 m_BasePosition;                     // 0x460 (HumanModel::BONE_BASE; UpdateModel)
    nn::math::VEC3 m_HeadPosition;                     // 0x46C (vf_0x5C; UpdateModel)
    // the distance in XZ the bone BONE_BASE moved in the frame (0 below 0.01; PlayStepSound: the speed while
    // m_Speed is 0)
    f32 m_BaseMoveDistance;                            // 0x478
    MapPosition m_MapPosition;                         // 0x47C (name after libgarden)
    MapPosition m_MapPosition2;                        // 0x484 (name after libgarden)
    s32 m_Unknown48C;                                  // 0x48C (-1 after StartInitialize)
    s32 m_Unknown490;                                  // 0x490 (-1 after StartInitialize)
    bgcheck::MoveTest m_MoveTest;                      // 0x494
    collision::Cylinder m_Cylinder4E0;                 // 0x4E0
    ObjcBody m_Body4FC;                                // 0x4FC
    ActionPosition m_Unknown53C;                       // 0x53C (WalkTo: 0)
    collision::Cylinder m_Cylinder540;                 // 0x540
    ObjcBody m_Body55C;                                // 0x55C
    ToolFunctor m_ToolFunctor;                         // 0x59C
    u16 m_Unknown5AC[6];                               // 0x5AC
    u16 m_Unknown5B8;                                  // 0x5B8 (300)
    u16 m_Unknown5BA[6];                               // 0x5BA ([3]: UpdateTumble, the frames to look after the
                                                       // released balloon at least)
    FrameLerp m_EatLerp;                               // 0x5C8 (UpdateEatItem: the scale of the result)
    u16 m_Unknown5D8[3];                               // 0x5D8
    u16 m_ItemNameTimer;                               // 0x5DE frames until the item under the player is looked up again
    u16 m_Unknown5E0;                                  // 0x5E0 (900 after StartInitialize)
    u16 m_FrameStartAnimId;                            // 0x5E2 the animation of slot 0 when the frame started (COUNT: none)
    u32 m_Unknown5E4;                                  // 0x5E4
    s8 m_ExitIndex;                                    // 0x5E8 the exit the player leaves by (TryStartExit; -1: none)
    AudioObjPlayer m_Audio;                            // 0x5EC
    FootMark m_FootMark;                               // 0x6B4
    s32 m_Unknown844;                                  // 0x844 (-1)
    f32 m_Unknown848;                                  // 0x848 (1.0)
    f32 m_Unknown84C;                                  // 0x84C (0.0)
    f32 m_Unknown850;                                  // 0x850 (1.0)
    f32 m_Brightness;                                  // 0x854 the brightness of the model (1.0; PlayerSetBrightness)
    f32 m_Unknown858;                                  // 0x858 (0.0 after Func64EA60; SUPER_MUSHROOM: the scale)
    f32 m_Unknown85C;                                  // 0x85C (-1.0 after StartInitialize)
    nn::math::VEC3_ m_Unknown860;                      // 0x860 (the position of the frame before the last)
    u16 m_Unknown86C;                                  // 0x86C (the rotation around y after Actor::CanCalc)
    Unknown870 m_Unknown870;                           // 0x870 (SetUnknown870: 5, m_MapPosition and the target)
    InsectCatcher m_InsectCatcher;                     // 0x884 the insect in the net
    s16 m_Unknown888;                                  // 0x888 (-1; another player: the counter of the state when
                                                       // an action without isStateHeld started, FinishDoAction;
                                                       // the previous counter in ReceiveState)
    u8 m_Unknown88A[2];                                // 0x88A
    SvFgName m_Item88C;                                // 0x88C
    // (PlaceItem88C; names are ours)
    static const u8 ITEM_FROM_HAND = 1 << 0; // m_ItemPosition is the left hand plus m_ItemHandOffset
    static const u8 ITEM_FROM_TOOL = 1 << 1; // m_ItemPosition is at the tool (m_ItemToolOffset)
    nn::math::VEC3 m_ItemPosition;                     // 0x890 where m_Item88C is placed
    f32 m_ItemScale;                                   // 0x89C the scale of m_Item88C (1.0 after it was placed)
    nn::math::VEC3 m_ItemToolOffset;                   // 0x8A0 (zero: GetToolEffectPosition)
    nn::math::VEC3 m_ItemHandOffset;                   // 0x8AC
    u8 m_Unknown8B8;                                   // 0x8B8 (1: always an ObjectOther)
    u8 m_ItemFlags;                                    // 0x8B9 ITEM_FROM_*
    u8 m_Unknown8BA[2];                                // 0x8BA
    PlayerState m_State;                               // 0x8BC the state of the current action (DoAction)
    u8 m_Unknown8E2[2];                                // 0x8E2
    StampEntry m_Stamps[3];                            // 0x8E4
    SvPlayerOutfit m_Outfit;                           // 0x920
    u8 m_Unknown941;                                   // 0x941
    u8 m_HairStyle;                                    // 0x942 (GetValidHairStyle of the appearance)
    u32 m_HairColor;                                   // 0x944 (of the appearance)
    u32 m_EyeColor;                                    // 0x948 (of the appearance)
    bool m_HasBeeSting;                                // 0x94C (SvPlayerFlags::hasBeeSting)
    u8 m_Unknown94D[3];                                // 0x94D
    f32 m_TargetSpeed;                                 // 0x950 (MoveTo)
    f32 m_SpeedStep;                                   // 0x954 the step of m_Speed towards m_TargetSpeed
    s16 m_TargetRotationX;                             // 0x958 (RotateXTo; name is ours)
    s16 m_RotationXStep;                               // 0x95A (RotateXTo; name is ours)
    s16 m_TargetRotationY;                             // 0x95C (TurnTo, UpdateRotationY; name is ours)
    s16 m_RotationYStep;                               // 0x95E (UpdateRotationY; name is ours)
    SeadParticleHandle m_Particle960;                  // 0x960
    u8 m_Unknown978;                                   // 0x978 (UpdateWalk: 0 when the net is raised)
    u8 m_Unknown979;                                   // 0x979
    // (TryStartFgSitdown; names are ours) the frames the player still walks against the seat at the unit before
    // sitting down on it
    u16 m_FgSitdownTimer;                              // 0x97A
    u8 m_FgSitdownUnitX;                               // 0x97C
    u8 m_FgSitdownUnitZ;                               // 0x97D
    u8 m_Unknown97E[2];                                // 0x97E
    // (ShowItemName, HideItemName, UpdateIdle; names are ours)
    s16 m_ItemNameUnitX;                               // 0x980 the unit of the shown item (-1: none)
    s16 m_ItemNameUnitZ;                               // 0x982
    u8 m_IsItemNameShown;                              // 0x984 the name of the item under the player is shown
    u8 m_Unknown985[3];                                // 0x985
    nn::math::VEC3_ m_ItemNamePosition;                // 0x988 the position of the last lookup
    SvFgName m_ItemNameItem;                           // 0x994 the shown item
    u8 m_PickUpRetries;                                // 0x998 (UpdatePickUpWait) how often a failed pick-up request is
                                                       // sent again (BeginPickUpWait: 1 for ore on the Ore-Hunter
                                                       // Tour, else 0; name is ours)
    u8 m_Unknown999[3];                                // 0x999
    nn::math::VEC3 m_PickUpItemPosition;               // 0x99C (UpdatePickUpMain: the start of the picked up item)
    s16 m_Unknown9A8;                                  // 0x9A8 (UpdatePickUpMain: the angle to turn to)
    u8 m_Unknown9AA[2];                                // 0x9AA
    f32 m_JumpSpeedY;                                  // 0x9AC (UpdateJump: the vertical speed of the jump into the sea)
    u16 m_JumpAngle;                                   // 0x9B0 (BeginJump/UpdateJump: the direction of the jump)
    u8 m_Unknown9B2[2];                                // 0x9B2
    f32 m_JumpSpeedXZ;                                 // 0x9B4 (UpdateJump: the horizontal speed of the jump)
    u8 m_Unknown9B8[4];                                // 0x9B8
    SeadParticleHandle m_Particle9BC;                  // 0x9BC
    g3d::modelEffect::ModelEffectHandle m_ModelEffect9D4; // 0x9D4
    u16 m_GoSwimAngle;                                 // 0x9E0 (BeginGoSwim: the direction to the water)
    u8 m_Unknown9E2[2];                                // 0x9E2
    f32 m_GoSwimSpeed;                                 // 0x9E4 (BeginGoSwim: a unit in 68 frames; UpdateGoSwim
                                                       // slows it down, SWIM_SLOW starts with it)
    SeadParticleHandle m_SplashEffect;                 // 0x9E8 PARTICLE_CG_PLY_SWIM_IN (GO_SWIM, LEAVE_WATER)
    u16 m_UnknownA00;                                  // 0xA00 (UpdateSwimFast: the frames of the stroke)
    u8 m_UnknownA02[2];                                // 0xA02
    SeadParticleHandle m_SwimRippleEffect;             // 0xA04 PARTICLE_CG_PLY_SWIMRIPPLE
    SeadParticleHandle m_SwimLeftHandEffect;           // 0xA1C PARTICLE_CG_PLY_SWIMHAND (UpdateAnimEffects)
    SeadParticleHandle m_SwimRightHandEffect;          // 0xA34 PARTICLE_CG_PLY_SWIMHAND
    SeadParticleHandle m_SwimLeftFootEffect;           // 0xA4C PARTICLE_CG_PLY_SWIMFOOT (StartSwimFootEffects)
    SeadParticleHandle m_SwimRightFootEffect;          // 0xA64 PARTICLE_CG_PLY_SWIMFOOT
    g3d::modelEffect::ModelEffectHandle m_DiveShadow; // 0xA7C cg_ply_diveshadow
    u8 m_UnknownA88[4];                                // 0xA88
    // (UpdateDive; names are ours)
    s32 m_DiveSpotIndex;                               // 0xA8C the spot of FindDiveSpot the player was told about
                                                       // (SE_ACT_SEA_NOTICE; -1: none)
    u16 m_DiveStrokeFrame;                             // 0xA90 the frame of the stroke (with m_IsDiveStroke)
    u16 m_UnknownA92;                                  // 0xA92 (counts down; UpdateDive: the second set of stroke values at 90 or less)
    bool m_IsDiveStroke;                               // 0xA94 a stroke (the speed rises and falls again)
    u8 m_UnknownA95[3];                                // 0xA95
    SeadParticleHandle m_SwimLimitEffect;              // 0xA98 PARTICLE_CG_PLY_SWIMLIMIT (StartSwimLimitParticle)
    SeadParticleHandle m_SwimLimitRippleEffect;        // 0xAB0 PARTICLE_CG_PLY_SWIMLIMITRIPPLE (UpdateSwimLimitEffects)
    SeadParticleHandle m_ParticleAC8;                  // 0xAC8
    // the effects of a dive (StartDiveEffects): the bubbles at the head, the effects at the feet
    SeadParticleHandle m_DiveBubbleEffect;             // 0xAE0
    SeadParticleHandle m_DiveLeftFootEffect;           // 0xAF8
    SeadParticleHandle m_DiveRightFootEffect;          // 0xB10
    f32 m_UnknownB28;                                  // 0xB28 (UpdateDiveBegin: subtracted from m_Speed each frame)
    s16 m_UnknownB2C;                                  // 0xB2C (UpdateDiveEnd: counts up to PLAYER_CONST_887970 / 2 while
                                                       // SWIM_UP_1 plays; at the limit the player may swim on fast)
    u16 m_UnknownB2E;                                  // 0xB2E (BeginDiveEnd: PLAYER_CONST_8879B0 or 1; counts down;
                                                       // scales the argument of UpdateDiveShadow)
    u16 m_UnknownB30;                                  // 0xB30 (BeginDiveEnd: PLAYER_CONST_8879B4 or 0; counts down; SWIM_UP_1
                                                       // starts at 0)
    u8 m_UnknownB32[2];                                // 0xB32
    SeadParticleHandle m_ParticleB34;                  // 0xB34
    nn::math::VEC3 m_DiveReleasePosition;              // 0xB4C (UpdateDiveCatch: the water in front of the player where the
                                                       // caught item is let go)
    SeadParticleHandle m_UmbrellaEffect;               // 0xB58 PARTICLE_CGU_ITM_UMBRELLASPLASH (UpdateUmbrellaRotate, in rain)
    u8 m_UnknownB70[4];                                // 0xB70
    u16 m_UnknownB74;                                  // 0xB74
    u8 m_UnknownB76[0xB7C - 0xB76];                    // 0xB76
    SeadParticleHandle m_LeaveWaterSplash;             // 0xB7C PARTICLE_CG_PLY_SWIM_OUT (UpdateLeaveWater)
    u8 m_UnknownB94[0xBA0 - 0xB94];                    // 0xB94
    // (TryStartPickUp: BsFtrMgr::SearchFtrOfPlayer in a private room; names are ours)
    s32 m_FtrSearchIndex;                              // 0xBA0 the furniture actor (-2/-3: an item on the ground)
    BsFtrMgr::SearchResult m_FtrSearch;                // 0xBA4
    AxeWork m_AxeWork;                                 // 0xBC0 (BeginAxeReady / UpdateAxeReady; name is ours)
    ScoopWork m_ScoopWork;                             // 0xBDC (BeginScoopReady / UpdateScoopReady; name is ours)
    // (the actions of the shovel: DIG_HOLE, SCOOP_FILL_HOLE, DIG_OUT_ITEM; their Begin sets them, the Update steps to
    // them; names are ours)
    nn::math::VEC3 m_ScoopPosition;                    // 0xBF0
    math::Angle16 m_ScoopAngleX;                       // 0xBFC
    math::Angle16 m_ScoopAngleY;                       // 0xBFE
    SeadParticleHandle m_ParticleC00;                  // 0xC00
    SeadParticleHandle m_ParticleC18;                  // 0xC18
    u8 m_UnknownC30;                                   // 0xC30
    // (NET_CATCH) the pockets are full and nothing can be put around the player (name is ours)
    bool m_IsNetCatchNoRoom;                           // 0xC31
    u8 m_UnknownC32[2];                                // 0xC32
    SeadParticleHandle m_ParticleC34;                  // 0xC34
    SeadParticleHandle m_ParticleC4C;                  // 0xC4C
    MapPosition m_WateringTarget;                      // 0xC64 the unit the watering can aims at (-1: none; name is ours)
    SeadParticleHandle m_WaterMarkEffect;              // 0xC6C PARTICLE_CG_JORO_ATO (PutWaterHitEffect: on the ground)
    SeadParticleHandle m_WaterRippleEffect;            // 0xC84 PARTICLE_CG_JORO_HAMON (PutWaterHitEffect: on water)
    u16 m_SitdownAnimId;                               // 0xC9C the animation of FTR_CHAIR_SITDOWN (name is ours)
    u8 m_UnknownC9E[2];                                // 0xC9E
    u8 m_CreditsStandupSide;                           // 0xCA0 ActionFtrChairSitdown::Side after the credits
                                                       //       (SIDE_NUM: stay seated; name is ours)
    u8 m_UnknownCA1[3];                                // 0xCA1
    SeadParticleHandle m_ParticleCA4;                  // 0xCA4
    u16 m_StandupAnimId;                               // 0xCBC the animation of FTR_CHAIR_STANDUP (name is ours)
    u16 m_UnknownCBE;                                  // 0xCBE (UpdateFtrBedLiedown: an animation of g_HumanAnimTable)
    u16 m_UnknownCC0;                                  // 0xCC0 (UpdateFtrBedStandup: an animation of g_HumanAnimTable)
    u16 m_UnknownCC2;                                  // 0xCC2 (BeginFtrBedTurn: an animation of g_HumanAnimTable)
    SeadParticleHandle m_ChangeEffect;                 // 0xCC4 (PutChangeEffect; name is ours)
    nn::math::VEC2 m_EatOffset;                        // 0xCDC the offset of the eaten item from the hand (x, height)
    SeadParticleHandle m_ParticleCE4;                  // 0xCE4
    EmoticonActionEx<AudioObjPlayer> m_Emoticon;       // 0xCFC (its audio is m_Audio)
    bool m_IsRodCaughtNoRoom;                          // 0x1108 (UpdateRodCaught: nothing can be put down or swapped)
    u8 m_Unknown1109[3];                               // 0x1109
    SeadParticleHandle m_Particle110C;                 // 0x110C
    SlingshotShot m_SlingshotShots[SLINGSHOT_SHOT_MAX]; // 0x1124
    BitFlag3 m_SlingshotShotFlags;                     // 0x12C8 the shots that fly
    u8 m_Unknown12C9[3];                               // 0x12C9
    nn::math::VEC3 m_SlingshotPosition;                // 0x12CC where the shots start
    u8 m_IsSlingshotSoundOn;                           // 0x12D8 the flying sound of the shots plays (ShootSlingshot)
    u8 m_Unknown12D9[3];                               // 0x12D9
    AudioObj1 m_SlingshotAudio;                        // 0x12DC
    nn::math::VEC3 m_SpillPosition;                    // 0x133C UpdateTumble: the position of the spilled drink
    SeadParticleHandle m_SpillEffect;                  // 0x1348 UpdateTumble: the spilled drink
    nn::math::VEC3 m_DownTrackPosition;                // 0x1360 (PutDownEffects)
    SeadParticleHandle m_DownTrackEffect;              // 0x136C (PARTICLE_CGU_PLY_DOWN_TRACK)
    nn::math::VEC3 m_DownEffectPosition;               // 0x1384 (PutDownEffects)
    SeadParticleHandle m_DownEffect;                   // 0x1390 (s_DownEffects)
    SeadParticleHandle m_Particle13A8;                 // 0x13A8
    SeadParticleHandle m_BlowEffect;                   // 0x13C0 PARTICLE_CGU_ITM_SOAPBUBBLE (BLOW_BUBBLE) or
                                                       //        PARTICLE_CGU_ITM_DANDELION (BLOW_DANDELION_1) or
                                                       //        PARTICLE_CGU_ITM_HANDFIREWORKS00/01 (FIRE_SETOFF;
                                                       //        name is ours)
    SeadParticleHandle m_MegaphoneVoice;               // 0x13D8 PARTICLE_CGU_ITM_MEGAPHONEVOICE (UpdateMegaphoneFail)
    u8 m_FaceCutoutFace;                               // 0x13F0 the next face in a face cutout (TryStartStrcAction, % 5)
    u8 m_Unknown13F1[0x13F4 - 0x13F1];                 // 0x13F1
    nn::math::VEC3 m_BoatSitStartPosition;             // 0x13F4 (BOAT_SIT_DOWN: the position at the start; name is ours)
    u16 m_BoatSitStartAngle;                           // 0x1400 (BOAT_SIT_DOWN: m_Rotation.y at the start; name is ours)
    u8 m_Unknown1402[2];                               // 0x1402
    f32 m_BoatJumpSpeedY;                              // 0x1404 (BOAT_SIT_DOWN: the vertical speed; name is ours)
    u16 m_BoatJumpAngle;                               // 0x1408 (BOAT_SIT_DOWN: the direction of the move; name is ours)
    u8 m_Unknown140A[2];                               // 0x140A
    f32 m_BoatJumpSpeedXZ;                             // 0x140C (BOAT_SIT_DOWN: the horizontal speed; name is ours)
    nn::math::VEC3 m_BoatJumpTarget;                   // 0x1410 (BOAT_SIT_DOWN: the target of the move; name is ours)
    f32 m_BoatJumpGravity;                             // 0x141C (BOAT_SIT_DOWN; name is ours)
    u32 m_BoatJumpFrames;                              // 0x1420 (BOAT_SIT_DOWN: the frames of the move; name is ours)
    SeadParticleHandle m_SleepEffect;                  // 0x1424 the sleeping effect (PARTICLE_CG_NPC_SLEEP)
    SeadParticleHandle m_Particle143C;                 // 0x143C
    SeadParticleHandle m_InsectZoomEffect;             // 0x1454 PARTICLE_CGU_INS_ZOOM
    u32 m_Unknown146C;                                 // 0x146C (value of the announcement; name is ours)
    u16 m_SuperMushroomFrame;                          // 0x1470 SUPER_MUSHROOM: the frames since its begin (name is ours)
    u8 m_Unknown1472[0x1474 - 0x1472];                 // 0x1472
    SeadParticleHandle m_SuperMushroomUpEffect;        // 0x1474 PARTICLE_CGU_ITM_SUPERMUSH_UP (name is ours)
    SeadParticleHandle m_SuperMushroomDownEffect;      // 0x148C PARTICLE_CGU_ITM_SUPERMUSH_DW (name is ours)
    SeadParticleHandle m_BeanEffect;                   // 0x14A4 (BeginBeans) the thrown beans (name is ours)
    SeadParticleHandle m_Particle14BC;                 // 0x14BC
    u8 m_AnimationLoops;                               // 0x14D4 ANIMATION_LOOP: the loops played (name is ours)
    u8 m_Unknown14D5[0x14F0 - 0x14D5];                 // 0x14D5
    u16 m_Unknown14F0;                                 // 0x14F0
    u8 m_Unknown14F2[0x14FC - 0x14F2];                 // 0x14F2
    SeadParticleHandle m_Particle14FC;                 // 0x14FC
    u16 m_Unknown1514;                                 // 0x1514
    u16 m_Unknown1516;                                 // 0x1516 (UpdateSlide: the frames left)
    u16 m_Unknown1518;                                 // 0x1518
    u8 m_Unknown151A[0x151C - 0x151A];                 // 0x151A
    // the step of the current action (BoatSitStep, BoatGetUpStep, PutAwayFailStep; name is ours)
    u32 m_ActionStep;                                  // 0x151C
    u8 m_CreditsState;                                 // 0x1520 CreditsState (name is ours)
    u8 m_Unknown1521[0x1524 - 0x1521];                 // 0x1521
    f32 m_Unknown1524;                                 // 0x1524 (Func1ABA38 of the position for ACTION_FLAG_IS_OUTDOOR)
    nn::math::VEC3_ m_Unknown1528;                     // 0x1528 (CalcAction: the target of ftr::g_Touch)
    math::Angle16 m_Unknown1534;                       // 0x1534 (CalcAction: the angle of ftr::g_Touch)
    f32 m_Unknown1538;                                 // 0x1538 (CalcAction: the chair distance less 16)
    u32 m_ActionFrames;                                // 0x153C the frames the current action was updated (name is ours)
    u32 m_Unknown1540;                                 // 0x1540 (0x2A30)
    s32 m_Unknown1544;                                 // 0x1544 (CalcAction: PlayerState::chairDist while sitting)
    f32 m_Unknown1548;                                 // 0x1548
    f32 m_Unknown154C;                                 // 0x154C
    u16 m_TumbleTimer;                                 // 0x1550 (UpdateTumbleTimer: the frames to the stumble)
    u16 m_Unknown1552;                                 // 0x1552
    u8 m_Unknown1554;                                  // 0x1554 (StartEmoticon: the emoticon)
    u16 m_Unknown1556;                                 // 0x1556
    nn::math::VEC3 m_Unknown1558;                      // 0x1558
};
ASSERT_OFFSET(AcPlayer, m_ActionFlags, 0x171);
ASSERT_OFFSET(AcPlayer, m_CurrentAction, 0x1A9);
ASSERT_OFFSET(AcPlayer, m_PlayerNo, 0x1AC);
ASSERT_OFFSET(AcPlayer, m_Model, 0x1B4);
ASSERT_OFFSET(AcPlayer, m_MapPosition, 0x47C);
ASSERT_OFFSET(AcPlayer, m_MoveTest, 0x494);
ASSERT_OFFSET(AcPlayer, m_ToolFunctor, 0x59C);
ASSERT_OFFSET(AcPlayer, m_EatLerp, 0x5C8);
ASSERT_OFFSET(AcPlayer, m_Audio, 0x5EC);
ASSERT_OFFSET(AcPlayer, m_FootMark, 0x6B4);
ASSERT_OFFSET(AcPlayer, m_Unknown870, 0x870);
ASSERT_OFFSET(AcPlayer, m_Item88C, 0x88C);
ASSERT_OFFSET(AcPlayer, m_Unknown860, 0x860);
ASSERT_OFFSET(AcPlayer, m_State, 0x8BC);
ASSERT_OFFSET(AcPlayer, m_Stamps, 0x8E4);
ASSERT_OFFSET(AcPlayer, m_Outfit, 0x920);
ASSERT_OFFSET(AcPlayer, m_Particle960, 0x960);
ASSERT_OFFSET(AcPlayer, m_ItemNameItem, 0x994);
ASSERT_OFFSET(AcPlayer, m_SwimRippleEffect, 0xA04);
ASSERT_OFFSET(AcPlayer, m_DiveRightFootEffect, 0xB10);
ASSERT_OFFSET(AcPlayer, m_AxeWork, 0xBC0);
ASSERT_SIZE(AcPlayer::AxeWork, 0x1C);
ASSERT_OFFSET(AcPlayer, m_ParticleCE4, 0xCE4);
ASSERT_OFFSET(AcPlayer, m_Emoticon, 0xCFC);
ASSERT_OFFSET(AcPlayer, m_SlingshotShots, 0x1124);
ASSERT_OFFSET(AcPlayer, m_SlingshotAudio, 0x12DC);
ASSERT_OFFSET(AcPlayer, m_SlingshotAudio, 0x12DC);
ASSERT_OFFSET(AcPlayer, m_Particle14FC, 0x14FC);
ASSERT_OFFSET(AcPlayer, m_Unknown1558, 0x1558);
ASSERT_SIZE(AcPlayer, 0x1564);
ASSERT_SIZE(AcPlayer::SlingshotShot, 0x8C);
ASSERT_SIZE(AcPlayer::StampEntry, 0x14);

DECOMP_NOIPA inline bool AcPlayer::IsSleeping() const
{
    return m_CurrentAction == PlayerAction::SLEEP || m_CurrentAction == PlayerAction::CHAIR_SLEEP_WAIT ||
           m_CurrentAction == PlayerAction::CHAIR_SLEEP_2 || m_CurrentAction == PlayerAction::SWIM_SLEEP;
}

DECOMP_NOIPA inline bool AcPlayer::Func7636B4() const
{
    return m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_17) || m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_18);
}

inline void AcPlayer::GetShakeTreePoint(nn::math::VEC3* out) const
{
    GetPositionTo(*out, m_Rotation.y.value, 26.0f, true);
}

inline const SvFgName* AcPlayer::GetNetPlayerTool(u8 playerNo)
{
    SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(playerNo));
    return player != NULL ? player->playerAppearance.playerOutfit.GetHeldItem() : &SvFgName::s_Empty;
}

inline const SvFgName* AcPlayer::GetHeldTool()
{
    return m_ActionFlags.Test(ACTION_FLAG_NEED_RETRIEVE_TOOL) ? &SvFgName::s_Empty : m_Model.GetToolItem();
}

inline math::Angle16 AcPlayer::GetSlingshotAim(nn::math::VEC3* start) const
{
    GetPositionTo(*start, m_Rotation.y.value, SLINGSHOT_START_DISTANCE, true);
    start->y = m_Position.y + SLINGSHOT_START_HEIGHT;
    s16 best = 0x7FFF;
    for (s32 i = 0; i < SLINGSHOT_TARGET_NUM; i++) {
        const nn::math::VEC3* target = GetSlingshotTarget(i, m_PlayerNo);
        if (target == NULL) {
            continue;
        }
        if (!(SLINGSHOT_TARGET_WIDTH > __builtin_fabsf(target->x - start->x))) {
            continue;
        }
        if (target->z > start->z + SLINGSHOT_SHOT_RADIUS) {
            continue;
        }
        const s16 angle = static_cast<s16>(
            0x10000 - math::Angle16::Atan2(target->z - start->z, target->y - start->y).value);
        if (best > angle) {
            best = angle;
        }
    }
    math::Angle16 aim = {0};
    if (best >= static_cast<s16>(SLINGSHOT_AIM_MIN_DEGREES * 0x10000 / 360) &&
        static_cast<s16>(SLINGSHOT_AIM_MAX_DEGREES * 0x10000 / 360) >= best) {
        aim.value = best;
    }
    return aim;
}

inline f32 AcPlayer::CalcChairOffset(s32 chairDist) const
{
    return chairDist > 0 ? static_cast<f32>(chairDist) - 16.0f : 0.0f;
}

inline void AcPlayer::GetFrontPosition(nn::math::VEC3* out) const
{
    Func64F96C(out, &static_cast<const nn::math::VEC3&>(m_Position), m_Rotation.y, 12.0f, true);
}

inline void AcPlayer::SwingTreeAt(s32 x, s32 z)
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        fgobj::SwingTreeAt(x, z);
    }
}

inline bool AcPlayer::IsRemoteActionDone() const
{
    if (m_ActionFlags.Test(ACTION_FLAG_IS_CONTROLLED)) {
        return false;
    }
    return m_ActionFlags.Test(ACTION_FLAG_UNKNOWN_3);
}

inline f32 AcPlayer::FrameLerp::GetValue() const
{
    if (remaining == 0) {
        return to;
    }
    if (total <= remaining) {
        return from;
    }
    return from + static_cast<f32>(static_cast<s32>(total - remaining)) / static_cast<f32>(total) * (to - from);
}

inline const PlayerActionInfo* AcPlayer::GetActionInfo() const
{
    if (m_CurrentAction >= PLAYER_ACTION_NUM) {
        return NULL;
    }
    return GetPlayerActionInfo(m_CurrentAction);
}

inline nn::math::VEC3 AcPlayer::GetCameraPosition() const
{
    const PlayerActionInfo* info = GetActionInfo();
    if (info != NULL) {
        switch (info->cameraPosition) {
        case PlayerActionInfo::CAMERA_POSITION_MAP:
            s_CameraPosition = m_MapPositionF;
            break;
        case PlayerActionInfo::CAMERA_POSITION_KEEP:
            break;
        default:
            s_CameraPosition = static_cast<const nn::math::VEC3&>(m_Position);
            s_CameraPosition.y += m_Unknown1538;
            break;
        }
    }
    return s_CameraPosition;
}

// AcPlayer::m_Unknown870 of the player (NULL without an actor or while it is clear; in dPlayerApi.cpp)
AcPlayer::Unknown870* PlayerGetUnknown870(u8 player); // 0x005C378C

#pragma once

#include "decomp.h"
#include "Ac/dAcNpcHandle.h"
#include "Camera/dCameraBase.h"
#include "nn/math/math_Vector2.h"
#include "nn/math/math_Vector3.h"

class ICameraUpdater;

namespace nw {
namespace math {
class Frustum;
} // namespace math
} // namespace nw

// The camera of the game (made by BsCamera; libgarden: CameraGame with s_pInstance). It works in states (a begin and an
// update function per state, s_States): the camera follows the player, looks at a point between the player and a
// target, holds a setting of the table of settings (camera::GetSetting) at a position, follows an object, flies over
// the town on the title screen and so on. A change of the placement (position, offset, rotation, distance) is eased
// over the frames of a transition (camera::GetTransition) from m_From to m_To. In rooms the walls between the camera
// and the player fade out (WallFader) and the player can turn and zoom the camera in steps of 30 degrees and three
// distances (UpdateManual). Function and member names are ours.
// RTTI 10CameraGame @ 0x008CB034
// vtable 0x008EC140 (vptr 0x008EC148), offset_to_top 0, 6 entries
class CameraGame : public ::CameraBase
{
public:
    // the states (s_States; the names say what a state does where it is clear)
    enum State : u8
    {
        STATE_DEFAULT = 0,          // follows the player with the setting of the stage (zoom and turn by UpdateManual)
        STATE_FOCUS = 1,            // looks at a point between the player and m_FocusTarget (FocusOn)
        STATE_UNKNOWN_2 = 2,
        STATE_UNKNOWN_3 = 3,
        STATE_UNKNOWN_4 = 4,
        STATE_UPWARD_TILT = 5,      // camera::StartUpwardTilt / RevertUpwardTilt (libgarden names of the facade)
        STATE_UNKNOWN_6 = 6,
        STATE_UNKNOWN_7 = 7,
        STATE_UNKNOWN_8 = 8,
        STATE_MANUAL = 9,           // in rooms: the player turns and zooms
        STATE_UNKNOWN_10 = 10,
        STATE_UNKNOWN_11 = 11,
        STATE_UNKNOWN_12 = 12,
        STATE_UNKNOWN_13 = 13,
        STATE_UNKNOWN_14 = 14,
        STATE_UNKNOWN_15 = 15,
        STATE_UNKNOWN_16 = 16,
        STATE_UNKNOWN_17 = 17,
        STATE_BOAT = 18,            // follows the boat of BsStrcMgr
        STATE_FOLLOW_NPC = 19,      // follows an NPC (title screen)
        STATE_TITLE_FLIGHT = 20,    // flies from structure to structure (title screen)
        STATE_UNKNOWN_21 = 21,
        STATE_SETTING_AT = 22,      // a setting of the table at a position (SetSettingAt)
        STATE_TARGET = 23,          // the placement of an ICameraUpdater (SetTargetInterface; the demo cameras)
        STATE_TURN_TO = 24,         // turns towards a point (StartState24)
        STATE_MANUAL_OVERVIEW = 25, // the whole room, the player turns and zooms
        STATE_CAMP_PAN = 26,        // the camping ground: pans to the side when the player moves
        STATE_CAMP_SCROLL = 27,     // the camping car: scrolls with the player
        STATE_NUM = 28,
    };

    // the placement of the camera: the members of CameraBase from m_Position to m_Distance
    struct Placement
    {
        Placement() : distance(1.0f)
        {
            position.x = 0.0f;
            position.y = 0.0f;
            position.z = 0.0f;
            offset.x = 0.0f;
            offset.y = 0.0f;
            offset.z = 0.0f;
            rotation[0] = 0;
            rotation[1] = 0;
        }

        nn::math::VEC3 position;    // 0x00
        nn::math::VEC3 offset;      // 0x0C
        u16 rotation[2];            // 0x18
        f32 distance;               // 0x1C
    };

    // the easing of a transition (camera::GetTransition)
    struct Transition
    {
        f32 start;      // 0x0 frames before it moves
        f32 frames;     // 0x4 the frames of the whole transition
        f32 accel;      // 0x8
        f32 decel;      // 0xC
    };

    // the walls of a room and its ceiling, faded out when they are between the camera and the player
    struct WallFader
    {
        // a wall (0 x = min, 1 z = min (the front), 2 x = max, 3 z = max)
        struct Wall
        {
            explicit Wall(bool isShown)
                : ratio(isShown ? 1.0f : 0.0f), frame(isShown ? 10 : 0), isInView(isShown), isFacing(isShown),
                  isSideways(isShown)
            {
            }

            // the state of the wall from the view volume, the eye (toEye: from the wall to the eye), the turn of the
            // camera and the zoom (the front wall shows only at the farthest zoom)
            void Update(const nw::math::Frustum* frustum, const nn::math::VEC2* normal, const nn::math::VEC2* toEye,
                        const nn::math::VEC3* boxMin, const nn::math::VEC3* boxMax, s16 rotationY, u8 zoom); // 0x001A1E7C

            f32 ratio;          // 0x0 0 hidden .. 1 shown (GetFadeRatio(frame))
            u8 frame;           // 0x4 0..10
            bool isInView;      // 0x5 the wall is in the view volume
            bool isFacing;      // 0x6 the inside of the wall faces the eye
            bool isSideways;    // 0x7 the camera does not look at the wall (80 degrees or more away)
        };

        // the ceiling of the L-shaped room of the museum (stage 75), or the line in front of the player
        struct Ceiling
        {
            Ceiling() : lineZ(0.0f), lineX(0.0f), ratio(1.0f), frame(10), wallMask(0) {}

            // (stage 75) shows the ceiling when the player is beyond the corner of the room
    DECOMP_NOINLINE         void Update(u8 rotationIndex, u8 zoom); // 0x001A17FC

            f32 lineZ;      // 0x0 the z of the inner corner
            f32 lineX;      // 0x4 the x of the inner corner
            f32 ratio;      // 0x8
            u8 frame;       // 0xC
            u8 wallMask;    // 0xD the walls hidden behind the corner (bit per wall; IsWallMasked)
        };

        // the alpha of the walls (the ratio, 1 for a wall in view that faces the eye)
        struct Alpha
        {
            explicit Alpha(bool isShown) : value(isShown ? 1.0f : 0.0f), frame(isShown ? 10 : 0) {}

            f32 value;  // 0x0
            u8 frame;   // 0x4
        };

        WallFader()
            : m_Walls{Wall(true), Wall(false), Wall(true), Wall(true)},
              m_Alphas{Alpha(true), Alpha(false), Alpha(true), Alpha(true)}
        {
        }

        // the ratio of the wall in the direction angle (-0x4000 x = min, -0x8000 z = min, 0x4000 x = max, 0 z = max)
    DECOMP_NOINLINE     f32 GetWallRatio(s16 angle) const; // 0x001A19B0
        // all walls and the ceiling from the view volume; eye, min and max are (x, z)
        void Update(const nw::math::Frustum* frustum, const nn::math::VEC2* eye, const nn::math::VEC2* min,
                    const nn::math::VEC2* max, u8 rotationIndex, u8 zoom, s16 rotationY, f32 floorY,
                    f32 targetZ); // 0x001A19E8
        // (at the start) the walls 0 and 2 are shown when they face the eye and the camera does not look at them
        void InitSideWalls(const nn::math::VEC2* eye, const nn::math::VEC2* first, const nn::math::VEC2* second,
                           s16 rotationY); // 0x001A1D34

        Wall m_Walls[4];        // 0x00
        Ceiling m_Ceiling;      // 0x20
        Alpha m_Alphas[4];      // 0x30
    };

    // a structure the camera flies to on the title screen and the offset of the camera from it
    struct TitleFlightPoint
    {
        u8 structure;               // 0x0 (stage::StructureId)
        nn::math::VEC3 offset;      // 0x4
    };

    // the begin and update function of a state
    struct StateFuncs
    {
        void (CameraGame::*begin)();
        void (CameraGame::*update)();
    };

    CameraGame(); // 0x001A6E04
    ~CameraGame() override; // 0x001A7CEC slot 0x00
    // 0x001A7CBC (deleting dtor)
    // the projection of the stage: reset from the defaults (fovy 29 on stage 1)
    const g3d::Camera::PerspectiveParam* InitPerspectiveParam() override; // 0x0070B450 slot 0x08
    const g3d::Camera::PerspectiveParam* GetPerspectiveParam() const override; // 0x0070B488 slot 0x0C
    void Update() override; // 0x001A6BDC slot 0x10
    void Draw() override; // 0x001A6BD8 slot 0x14

    // the defaults of the projection; the fovy
    DECOMP_NOINLINE static f32 ResetPerspectiveParam(); // 0x001A17BC

    // the setting from the table, then the transition (-1: none) from the current placement
    DECOMP_NOINLINE void SetSetting(const Setting* setting, s8 transition); // 0x001A2074

    // the begin and update functions of the states (s_States)
    DECOMP_NOINLINE void BeginStateUnknown5(); // 0x001A1FB4
    DECOMP_NOINLINE void UpdateStateSettingAt(); // 0x001A20EC
    DECOMP_NOINLINE void UpdateStateUnknown3(); // 0x001A20F0
    DECOMP_NOINLINE void UpdateStateUpwardTilt(); // 0x001A2138
    // (stage 1: setting 16, else 25) the rotation about x of the upward tilt
    DECOMP_NOINLINE static s16 GetUpwardTiltRotationX(); // 0x001A21FC
    void BeginStateSettingAt(); // 0x001A2230
    DECOMP_NOINLINE void BeginStateUnknown3(); // 0x001A228C

    // (indoor) the rectangle of the room and of the field
    DECOMP_NOINLINE void SetupRoomRect(); // 0x001A2390
    // (indoor) the walls from the view volume of BsCamera
    DECOMP_NOINLINE void SetFrustum(const nw::math::Frustum* frustum); // 0x001A2620
    DECOMP_NOINLINE void RevertUpwardTilt(); // 0x001A2698
    DECOMP_NOINLINE void StartUpwardTilt(); // 0x001A26AC
    // whether the eye of setting at position lies outside the room
    DECOMP_NOINLINE bool IsOutsideRoom(const Setting* setting, const nn::math::VEC3* position); // 0x001A2740

    DECOMP_NOINLINE void UpdateStateUnknown4(); // 0x001A2880
    DECOMP_NOINLINE void UpdateStateTarget(); // 0x001A28C8
    DECOMP_NOINLINE void UpdateStateBoat(); // 0x001A28E0
    DECOMP_NOINLINE void UpdateStateUnknown2(); // 0x001A2A2C
    DECOMP_NOINLINE void UpdateStateFocus(); // 0x001A293C
    DECOMP_NOINLINE void BeginStateUnknown4(); // 0x001A2A8C
    void BeginStateTarget(); // 0x001A2ADC
    DECOMP_NOINLINE void BeginStateBoat(); // 0x001A2B68
    DECOMP_NOINLINE void BeginStateFocus(); // 0x001A2B94
    DECOMP_NOINLINE void BeginStateUnknown2(); // 0x001A2D0C
    // keeps position inside the field (the margins depend on the stage and the zoom)
    DECOMP_NOINLINE void ClampToField(nn::math::VEC3* position); // 0x001A2EA8
    // the target placement for setting (the rotation offset turns it)
    DECOMP_NOINLINE void SetTarget(const Setting* setting); // 0x001A3200
    // the setting that follows the player at p and the position of the camera
    DECOMP_NOINLINE void CalcFollowSetting(const nn::math::VEC3* p, Setting* out, nn::math::VEC3* position, const u16* rotation); // 0x001A3298
    DECOMP_NOINLINE void UpdateStateUnknown7(); // 0x001A35B0
    DECOMP_NOINLINE void UpdateStateFollowNpc(); // 0x001A3638
    // (stage 1: setting 17, else 0) the rotation about x of the default setting
    DECOMP_NOINLINE static s16 GetDefaultRotationX(); // 0x001A36D0
    // the setting of the village (camping ground: 94, else between 12 and 0); its index
    DECOMP_NOINLINE s32 CalcVillageSetting(Setting* out); // 0x001A3704
    DECOMP_NOINLINE void BeginStateUnknown7(); // 0x001A3788
    DECOMP_NOINLINE void BeginStateFollowNpc(); // 0x001A37BC
    // keeps x inside the field (by s_ClampXMargin)
    DECOMP_NOINLINE void ClampX(nn::math::VEC3* position); // 0x001A3880
    // the player turns (left/right) and zooms (up/down) in STATE_DEFAULT, STATE_MANUAL and STATE_MANUAL_OVERVIEW
    DECOMP_NOINLINE void UpdateManual(); // 0x001A390C
    // STATE_SETTING_AT with the setting index at position
    DECOMP_NOINLINE void SetSettingAt(const nn::math::VEC3* position, u8 setting, s8 transition, u8 depthFlag); // 0x001A3BC4
    // StartUpwardTilt without waiting for the transition
    DECOMP_NOINLINE void StartUpwardTiltNow(); // 0x001A3C64
    DECOMP_NOINLINE void UpdateStateManual(); // 0x001A3CA8
    DECOMP_NOINLINE void UpdateStateDefault(); // 0x001A3D20
    DECOMP_NOINLINE void BeginStateManual(); // 0x001A3E10
    DECOMP_NOINLINE void BeginStateDefault(); // 0x001A3E78
    DECOMP_NOINLINE void StartState4(u8 flag); // 0x001A3F10
    // the placement comes from updater (the demo cameras)
    DECOMP_NOINLINE void SetTargetInterface(ICameraUpdater* updater, s8 transition, u8 depthFlag); // 0x001A3F28
    // looks at position (not when it is too far from the player)
    DECOMP_NOINLINE void FocusOn(const nn::math::VEC3* position); // 0x001A3FE0
    // turns the camera back while its eye lies outside the room
    DECOMP_NOINLINE void FitInRoom(Setting* setting, nn::math::VEC3* position, const nn::math::VEC3* base, const nn::math::VEC3* p); // 0x001A4074
    DECOMP_NOINLINE void UpdateStateUnknown10(); // 0x001A4290
    DECOMP_NOINLINE void UpdateStateUnknown12(); // 0x001A4388
    DECOMP_NOINLINE void UpdateStateManualOverview(); // 0x001A44F8
    DECOMP_NOINLINE void UpdateStateUnknown6(); // 0x001A44FC
    DECOMP_NOINLINE void UpdateStateTurnTo(); // 0x001A4544
    // the turn that keeps the focus target in view from p
    DECOMP_NOINLINE s16 CalcRotationOffset(const nn::math::VEC3* p); // 0x001A4548
    // the distance of position from the player (z counts 1.5 times; 321 without a player)
    DECOMP_NOINLINE f32 GetDistanceTo(const nn::math::VEC3* position); // 0x001A46A0
    DECOMP_NOINLINE void BeginStateUnknown10(); // 0x001A4780
    DECOMP_NOINLINE void BeginStateUnknown12(); // 0x001A482C
    DECOMP_NOINLINE void BeginStateManualOverview(); // 0x001A4880
    DECOMP_NOINLINE void BeginStateUnknown6(); // 0x001A49D8
    DECOMP_NOINLINE void BeginStateTurnTo(); // 0x001A4A0C
    DECOMP_NOINLINE void EndState12(); // 0x001A4B7C
    DECOMP_NOINLINE void EndState25(); // 0x001A4B90
    // FocusOn that updates the target in STATE_FOCUS
    DECOMP_NOINLINE void FocusOnUpdate(const nn::math::VEC3* position); // 0x001A4BB8
    DECOMP_NOINLINE void UpdateStateUnknown15(); // 0x001A4D3C
    DECOMP_NOINLINE void UpdateStateUnknown8(); // 0x001A4D84
    DECOMP_NOINLINE void UpdateStateUnknown14(); // 0x001A4DF0
    DECOMP_NOINLINE void UpdateStateUnknown17(); // 0x001A4E0C
    DECOMP_NOINLINE void UpdateStateUnknown13(); // 0x001A4E10
    // the setting from the table turned by rotation (NULL: by the rotation index)
    DECOMP_NOINLINE void GetSetting(Setting* out, u8 index, const u16* rotation); // 0x001A4E58
    // the point between a and b
    DECOMP_NOINLINE nn::math::VEC3 Midpoint(const nn::math::VEC3* a, const nn::math::VEC3* b); // 0x001A4EBC
    DECOMP_NOINLINE void BeginStateUnknown15(); // 0x001A4F24
    DECOMP_NOINLINE void BeginStateUnknown8(); // 0x001A4F50
    DECOMP_NOINLINE void BeginStateUnknown14(); // 0x001A4F84
    DECOMP_NOINLINE void BeginStateUnknown17(); // 0x001A4FF0
    DECOMP_NOINLINE void BeginStateUnknown13(); // 0x001A5160
    // eases the placement towards m_To; the ratio of the transition (1 when there is none)
    DECOMP_NOINLINE f32 UpdateTransition(); // 0x001A51C4
    // keeps x and z inside the field (Downtown)
    DECOMP_NOINLINE void ClampXZ(nn::math::VEC3* position); // 0x001A5434
    DECOMP_NOINLINE void UpdateStateUnknown16(); // 0x001A552C
    // (returns 2)
    DECOMP_NOINLINE f32 GetUnknown2(); // 0x001A5530
    DECOMP_NOINLINE void BeginStateUnknown16(); // 0x001A553C
    // back to the state of m_ReturnState
    DECOMP_NOINLINE void EndState(); // 0x001A56FC
    DECOMP_NOINLINE void StartState12(); // 0x001A5774
    DECOMP_NOINLINE void StartState25(); // 0x001A5788
    DECOMP_NOINLINE void ChangeState(u8 state, s8 transition); // 0x001A57E0
    DECOMP_NOINLINE void StartState24(const nn::math::VEC3* position); // 0x001A57EC
    // (member function pointer) the direction of the room (not every direction in the museum rooms 75, 76, 78, 79)
    DECOMP_NOINLINE bool SetRoomDirection(u8 direction); // 0x001A5854
    // the line beyond which IsBeyondDepth is true: at the target of m_To
    DECOMP_NOINLINE void SetDepthLine(); // 0x001A58B8
    // FocusOn without a transition
    DECOMP_NOINLINE void FocusOnImmediate(const nn::math::VEC3* position); // 0x001A5988
    DECOMP_NOINLINE void UpdateStateCampPan(); // 0x001A5BE4
    DECOMP_NOINLINE void UpdateStateCampScroll(); // 0x001A5D0C
    DECOMP_NOINLINE void UpdateStateUnknown21(); // 0x001A5E8C
    DECOMP_NOINLINE void UpdateStateUnknown11(); // 0x001A5F08
    DECOMP_NOINLINE void UpdateStateTitleFlight(); // 0x001A5F74
    // the end of the transition at once
    DECOMP_NOINLINE void SkipTransition(); // 0x001A60E0
    DECOMP_NOINLINE void BeginStateCampPan(); // 0x001A61A4
    DECOMP_NOINLINE void BeginStateCampScroll(); // 0x001A6230
    DECOMP_NOINLINE void BeginStateUnknown21(); // 0x001A6324
    DECOMP_NOINLINE void BeginStateUnknown11(); // 0x001A6358
    DECOMP_NOINLINE void BeginStateTitleFlight(); // 0x001A638C
    // keeps x and z inside the field with wide margins (the exhibition entrance)
    DECOMP_NOINLINE void ClampWide(nn::math::VEC3* position); // 0x001A641C
    DECOMP_NOINLINE void EndState26(); // 0x001A6594
    DECOMP_NOINLINE void StartState17(); // 0x001A6510
    DECOMP_NOINLINE void StartState13(); // 0x001A6550
    // FocusOn with a second position (on the camping ground the camera looks past the player at other)
    DECOMP_NOINLINE void FocusOnWith(const nn::math::VEC3* position, const nn::math::VEC3* other); // 0x001A65B4
    DECOMP_NOINLINE void StartState16(); // 0x001A66F0
    // turns the other way round (or not at all) when the rotation offset brings the eye outside the room
    DECOMP_NOINLINE void FlipRotationOffset(); // 0x001A6724
    // m_To follows p at a distance of 16
    DECOMP_NOINLINE void Follow(const nn::math::VEC3* p); // 0x001A6764
    DECOMP_NOINLINE void SetTargetPosition(const nn::math::VEC3* position); // 0x001A6840
    // moves out by the part of value beyond the edge of the room (or clamps value)
    DECOMP_NOINLINE void PushFromRoomEdge(nn::math::VEC3* out, f32* value, bool isClamped, f32 eye, f32 max, f32 min); // 0x001A6868
    // the title flight from a random structure (isPlaced: the camera starts there)
    DECOMP_NOINLINE void StartTitleFlight(bool isPlaced); // 0x001A69A0
    // (member function pointers of UpdateManual)
    DECOMP_NOINLINE bool SetRotationIndex(u8 index); // 0x001A6AB4
    DECOMP_NOINLINE bool SetZoomIndex(u8 index); // 0x001A6AC0
    DECOMP_NOINLINE void SetSettingFixed(u8 depthFlag); // 0x001A6ACC
    // (returns 100)
    DECOMP_NOINLINE static s32 GetUnknown100(); // 0x001A6B58
    DECOMP_NOINLINE void FocusOn2(const nn::math::VEC3* position); // 0x001A6B60

    // (inline copies) whether pos lies beyond the depth line (size: of the object)
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsBeyondDepth(const nn::math::VEC3* position, f32 size) const; // 0x0070B2CC
    DECOMP_EMIT_COPY DECOMP_NOINLINE f32 GetWallAlpha(const void* unused, s16 angle) const; // 0x0070B318
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsBeyondDepthRotated(const nn::math::VEC3* position, f32 size) const; // 0x0070B350
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsWallAlphaLow(const void* unused, s16 angle) const; // 0x0070B404
    // the frames left of the transition (or of the next one)
    DECOMP_EMIT_COPY DECOMP_NOINLINE u32 GetTransitionFramesLeft() const; // 0x0070B494

    // (libgarden)
    static CameraGame* s_pInstance;
    // the NPC of the title screen (BsNpcMgr ids)
    static u32 s_TitleNpcId;

    // (the margins and so on, set up by the static initializer)
    static f32 s_DepthMargin;
    static f32 s_CeilingMargin;
    static nn::math::VEC2 s_WallNormals[4];
    static f32 s_ClampXMargin;
    static f32 s_ClampWideFront;
    static f32 s_ClampWideBack;
    static f32 s_ClampXZMarginX;
    static f32 s_ClampXZFront;
    static f32 s_ClampXZBack;
    static f32 s_FieldMarginX;
    static f32 s_FieldMarginZ;
    static f32 s_TurnAngle17;
    static f32 s_TurnAngle24;
    static StateFuncs s_States[STATE_NUM];
    static TitleFlightPoint s_TitleFlightPoints[24];
    // the offsets of the camera from the structures of the title flight (per kind of structure)
    static nn::math::VEC3 s_TitleOffsetPlaza;
    static nn::math::VEC3 s_TitleOffsetPlayerHouse;
    static nn::math::VEC3 s_TitleOffsetVillagerHouse;
    static nn::math::VEC3 s_TitleOffsetTownHall;
    static nn::math::VEC3 s_TitleOffsetStation;
    static nn::math::VEC3 s_TitleOffsetRecycleShop;
    // the margins of the three zooms in rooms (half a unit, a unit, one and a half units)
    static f32 s_ZoomDistances[3];
    // the settings of the three zooms: default, the gallery, the museum rooms 74-79 (and others), the museum rooms
    // 80-84, the overview of a room (STATE_MANUAL_OVERVIEW: small, middle, large room)
    static const u8 s_ZoomSettings[7][3];
    // the margins of the three zooms in the museum rooms 74-79
    static const f32 s_MuseumZoomDistances[3];
    // the projection (InitPerspectiveParam) and its defaults
    static g3d::Camera::PerspectiveParam s_Param;
    static const g3d::Camera::PerspectiveParam s_DefaultParam;

    // (the title flight)
    s16 m_TitleTimer;                       // 0x03C
    s16 m_TitlePoint;                       // 0x03E
    nn::math::VEC3 m_TitleTarget;           // 0x040
    f32 m_TitleSpeed;                       // 0x04C
    WallFader m_WallFader;                  // 0x050
    AcNpcHandle m_Npc;                      // 0x0A0 (STATE_FOLLOW_NPC)
    nn::math::VEC3 m_FocusTarget;           // 0x0A8
    nn::math::VEC3 m_DepthLine;             // 0x0B4
    nn::math::VEC3 m_SettingPosition;       // 0x0C0 (STATE_SETTING_AT)
    nn::math::VEC3 m_FollowBase;            // 0x0CC
    nn::math::VEC2 m_RoomMin;               // 0x0D8 (x, z)
    nn::math::VEC2 m_RoomMax;               // 0x0E0
    nn::math::VEC2 m_RoomCorner;            // 0x0E8 the inner corner of an L-shaped room (else m_RoomMin)
    u8 m_ReturnState;                       // 0x0F0
    u8 m_PrevState;                         // 0x0F1
    u8 m_State;                             // 0x0F2
    u8 m_NextState;                         // 0x0F3
    Placement m_From;                       // 0x0F4
    Placement m_To;                         // 0x114
    u8 m_SettingIndex;                      // 0x134
    s8 m_Transition;                        // 0x135 -1: none
    s8 m_NextTransition;                    // 0x136 for the next state
    ICameraUpdater* m_pTarget;              // 0x138 (STATE_TARGET)
    const u8* m_pZoomSettings;              // 0x13C the settings of the three zooms
    bool (CameraGame::*m_pSetRotation)(u8); // 0x140
    bool (CameraGame::*m_pSetZoom)(u8);     // 0x148
    const f32* m_pZoomDistances;            // 0x150
    f32 m_TransitionTime;                   // 0x154
    f32 m_FieldMinX;                        // 0x158
    f32 m_FieldMaxX;                        // 0x15C
    f32 m_FieldMinZ;                        // 0x160
    f32 m_FieldMaxZ;                        // 0x164
    f32 m_FloorY;                           // 0x168
    f32 m_Unknown16C;                       // 0x16C
    f32 m_LookUpBlend;                      // 0x170 (STATE_UNKNOWN_12)
    f32 m_FollowRadius;                     // 0x174
    f32 m_CampStartX;                       // 0x178
    f32 m_CampPlayerX;                      // 0x17C
    f32 m_CampSpeed;                        // 0x180
    f32 m_CampTargetX;                      // 0x184
    u8 m_Unknown188[32];                    // 0x188 (STATE_UNKNOWN_12 sets them to 1)
    u8 m_RotationIndex;                     // 0x1A8 0..11 (30 degrees each)
    u8 m_ZoomIndex;                         // 0x1A9 0..2
    s16 m_FocusAngle;                       // 0x1AA
    s16 m_RotationOffset;                   // 0x1AC
    s16 m_DepthRotation;                    // 0x1AE
    s16 m_FollowRotationY;                  // 0x1B0
    u8 m_MixFlags;                          // 0x1B2 bit 0 MIX_UNKNOWN_43, bit 1 MIX_UNKNOWN_39
    u8 m_FocusKind;                         // 0x1B3
    bool m_IsDepthTestOn;                   // 0x1B4
    bool m_IsState7Held;                    // 0x1B5
    u8 m_Unknown1B6;                        // 0x1B6
    u8 m_State4Flag;                        // 0x1B7
    bool m_IsFocusChanged;                  // 0x1B8
    u8 m_DepthFlag;                         // 0x1B9 the depth test of STATE_SETTING_AT and STATE_TARGET
    bool m_IsManualLocked;                  // 0x1BA
    bool m_IsSettingFixed;                  // 0x1BB
    bool m_IsFadeDown;                      // 0x1BC passed to SoundMgr::SSetFade
    bool m_IsCampRevealed;                  // 0x1BD
    bool m_IsCampStarted;                   // 0x1BE
};
ASSERT_OFFSET(CameraGame, m_WallFader, 0x50);
ASSERT_OFFSET(CameraGame, m_Npc, 0xA0);
ASSERT_OFFSET(CameraGame, m_ReturnState, 0xF0);
ASSERT_OFFSET(CameraGame, m_To, 0x114);
ASSERT_OFFSET(CameraGame, m_pSetRotation, 0x140);
ASSERT_OFFSET(CameraGame, m_TransitionTime, 0x154);
ASSERT_OFFSET(CameraGame, m_Unknown188, 0x188);
ASSERT_OFFSET(CameraGame, m_MixFlags, 0x1B2);
ASSERT_SIZE(CameraGame, 0x1C0);

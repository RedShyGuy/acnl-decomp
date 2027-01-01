#include "Camera/dCameraGame.h"
#include "Ac/dAcNpc.h"
#include "Audio/bgm/dBgmTrackMixer.h"
#include "Bs/dBsCharRoomViewMgr.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsMenuItemExtern.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsStrcMgr.h"
#include "Bs/dBsStrcMgrExtern.h"
#include "Camera/camera_Api.h"
#include "Camera/camera_Extern.h"
#include "Other/dController.h"
#include "Other/dICameraUpdater.h"
#include "Other/dTourData.h"
#include "Player/dPlayerApi.h"
#include "Sound/dSoundMgr.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvHouse.h"
#include "bg/bg_Extern.h"
#include "demo/demo_Api.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "math/dAngle16.h"
#include "netgame/dGameFunctions.h"
#include "nn/math/math_Api.h"
#include "nw/math/math_Frustum.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"

#include <math.h>
#include "field/dStrcMap.h"
#include "script/dScriptExtern.h"

// (the static initializer of the file: the margins from the size of a unit, the normals of the walls, the table of the
// states and the title flight)
// 0x00791EA8 (static initializer)

// 0x00951884
CameraGame* CameraGame::s_pInstance = NULL;
// 0x00951888
u32 CameraGame::s_TitleNpcId = 0xFFFFFFFF;
// 0x009518A4
f32 CameraGame::s_DepthMargin = -FdInfo::UNIT_WORLD_SIZE_ZF;
// 0x009518A8
f32 CameraGame::s_CeilingMargin = FdInfo::UNIT_WORLD_SIZE_ZF * 1.5f;
// 0x009518D4
nn::math::VEC2 CameraGame::s_WallNormals[4] = {
    nn::math::VEC2(-1.0f, 0.0f), nn::math::VEC2(0.0f, -1.0f), nn::math::VEC2(1.0f, 0.0f), nn::math::VEC2(0.0f, 1.0f)};
// 0x009518AC
f32 CameraGame::s_ClampXMargin = FdInfo::UNIT_WORLD_SIZE_XF * 2.0f;
// 0x009518B0
f32 CameraGame::s_ClampWideFront = FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f;
// 0x009518B4
f32 CameraGame::s_ClampWideBack = FdInfo::UNIT_WORLD_SIZE_ZF * 7.5f;
// 0x009518B8
f32 CameraGame::s_ClampXZMarginX = FdInfo::UNIT_WORLD_SIZE_XF * 3.0f;
// 0x009518BC
f32 CameraGame::s_ClampXZFront = FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f;
// 0x009518C0
f32 CameraGame::s_ClampXZBack = FdInfo::UNIT_WORLD_SIZE_ZF * 3.0f;
// 0x009994EC
f32 CameraGame::s_ZoomDistances[3] = {FdInfo::UNIT_WORLD_SIZE_XF * 0.5f, FdInfo::UNIT_WORLD_SIZE_XF,
                                      FdInfo::UNIT_WORLD_SIZE_XF * 1.5f};
// 0x009518C4
f32 CameraGame::s_FieldMarginX = FdInfo::UNIT_WORLD_SIZE_XF * 2.5f;
// 0x009518C8
f32 CameraGame::s_FieldMarginZ = FdInfo::UNIT_WORLD_SIZE_ZF;
// 0x009994F8
nn::math::VEC3 CameraGame::s_TitleOffsetPlaza(0.0f, 32.0f, -35.0f);
// 0x00999504
nn::math::VEC3 CameraGame::s_TitleOffsetPlayerHouse(0.0f, 32.0f, -30.0f);
// 0x00999510
nn::math::VEC3 CameraGame::s_TitleOffsetVillagerHouse(0.0f, 32.0f, -30.0f);
// 0x0099951C
nn::math::VEC3 CameraGame::s_TitleOffsetTownHall(0.0f, 32.0f, -10.0f);
// 0x00999528
nn::math::VEC3 CameraGame::s_TitleOffsetStation(0.0f, 32.0f, -30.0f);
// 0x00999534
nn::math::VEC3 CameraGame::s_TitleOffsetRecycleShop(30.0f, 32.0f, -25.0f);
// 0x009518F4
CameraGame::StateFuncs CameraGame::s_States[STATE_NUM] = {
    {&CameraGame::BeginStateDefault, &CameraGame::UpdateStateDefault},
    {&CameraGame::BeginStateFocus, &CameraGame::UpdateStateFocus},
    {&CameraGame::BeginStateUnknown2, &CameraGame::UpdateStateUnknown2},
    {&CameraGame::BeginStateUnknown3, &CameraGame::UpdateStateUnknown3},
    {&CameraGame::BeginStateUnknown4, &CameraGame::UpdateStateUnknown4},
    {&CameraGame::BeginStateUnknown5, &CameraGame::UpdateStateUpwardTilt},
    {&CameraGame::BeginStateUnknown6, &CameraGame::UpdateStateUnknown6},
    {&CameraGame::BeginStateUnknown7, &CameraGame::UpdateStateUnknown7},
    {&CameraGame::BeginStateUnknown8, &CameraGame::UpdateStateUnknown8},
    {&CameraGame::BeginStateManual, &CameraGame::UpdateStateManual},
    {&CameraGame::BeginStateUnknown10, &CameraGame::UpdateStateUnknown10},
    {&CameraGame::BeginStateUnknown11, &CameraGame::UpdateStateUnknown11},
    {&CameraGame::BeginStateUnknown12, &CameraGame::UpdateStateUnknown12},
    {&CameraGame::BeginStateUnknown13, &CameraGame::UpdateStateUnknown13},
    {&CameraGame::BeginStateUnknown14, &CameraGame::UpdateStateUnknown14},
    {&CameraGame::BeginStateUnknown15, &CameraGame::UpdateStateUnknown15},
    {&CameraGame::BeginStateUnknown16, &CameraGame::UpdateStateUnknown16},
    {&CameraGame::BeginStateUnknown17, &CameraGame::UpdateStateUnknown17},
    {&CameraGame::BeginStateBoat, &CameraGame::UpdateStateBoat},
    {&CameraGame::BeginStateFollowNpc, &CameraGame::UpdateStateFollowNpc},
    {&CameraGame::BeginStateTitleFlight, &CameraGame::UpdateStateTitleFlight},
    {&CameraGame::BeginStateUnknown21, &CameraGame::UpdateStateUnknown21},
    {&CameraGame::BeginStateSettingAt, &CameraGame::UpdateStateSettingAt},
    {&CameraGame::BeginStateTarget, &CameraGame::UpdateStateTarget},
    {&CameraGame::BeginStateTurnTo, &CameraGame::UpdateStateTurnTo},
    {&CameraGame::BeginStateManualOverview, &CameraGame::UpdateStateManualOverview},
    {&CameraGame::BeginStateCampPan, &CameraGame::UpdateStateCampPan},
    {&CameraGame::BeginStateCampScroll, &CameraGame::UpdateStateCampScroll},
};
// 0x00951AB4
CameraGame::TitleFlightPoint CameraGame::s_TitleFlightPoints[24] = {
    {STRUCTURE_TOWN_PLAZA, s_TitleOffsetPlaza},
    {STRUCTURE_PLAYER_1_HOUSE, s_TitleOffsetPlayerHouse},
    {STRUCTURE_PLAYER_2_HOUSE, s_TitleOffsetPlayerHouse},
    {STRUCTURE_PLAYER_3_HOUSE, s_TitleOffsetPlayerHouse},
    {STRUCTURE_PLAYER_4_HOUSE, s_TitleOffsetPlayerHouse},
    {STRUCTURE_VILLAGER_1_HOUSE, s_TitleOffsetVillagerHouse},
    {STRUCTURE_VILLAGER_2_HOUSE, s_TitleOffsetVillagerHouse},
    {STRUCTURE_VILLAGER_3_HOUSE, s_TitleOffsetVillagerHouse},
    {STRUCTURE_VILLAGER_4_HOUSE, s_TitleOffsetVillagerHouse},
    {STRUCTURE_VILLAGER_5_HOUSE, s_TitleOffsetVillagerHouse},
    {STRUCTURE_VILLAGER_6_HOUSE, s_TitleOffsetVillagerHouse},
    {STRUCTURE_VILLAGER_7_HOUSE, s_TitleOffsetVillagerHouse},
    {STRUCTURE_VILLAGER_8_HOUSE, s_TitleOffsetVillagerHouse},
    {STRUCTURE_VILLAGER_9_HOUSE, s_TitleOffsetVillagerHouse},
    {STRUCTURE_VILLAGER_10_HOUSE, s_TitleOffsetVillagerHouse},
    {STRUCTURE_TOWN_HALL_CLASSIC, s_TitleOffsetTownHall},
    {STRUCTURE_TOWN_HALL_ZEN, s_TitleOffsetTownHall},
    {STRUCTURE_TOWN_HALL_FAIRY_TALE, s_TitleOffsetTownHall},
    {STRUCTURE_TOWN_HALL_MODERN, s_TitleOffsetTownHall},
    {STRUCTURE_STATION_CLASSIC, s_TitleOffsetStation},
    {STRUCTURE_STATION_ZEN, s_TitleOffsetStation},
    {STRUCTURE_STATION_FAIRY_TALE, s_TitleOffsetStation},
    {STRUCTURE_STATION_MODERN, s_TitleOffsetStation},
    {STRUCTURE_RECYCLE_SHOP, s_TitleOffsetRecycleShop},
};
// (math::ANGLE16_TO_DEG * 5461 and * 8192: about 30 and 45 degrees)
// 0x009518CC
f32 CameraGame::s_TurnAngle17 = math::ANGLE16_TO_DEG * 5461.0f;
// 0x009518D0
f32 CameraGame::s_TurnAngle24 = math::ANGLE16_TO_DEG * 8192.0f;

// 0x008582D4
const u8 CameraGame::s_ZoomSettings[7][3] = {
    {3, 4, 5}, {93, 4, 5}, {49, 50, 51}, {78, 79, 80}, {3, 4, 99}, {3, 4, 100}, {3, 4, 101},
};
// (the member function pointers of BeginStateDefault, BeginStateManual and BeginStateCampScroll)
const CameraGame::IndexFunc CameraGame::s_IndexFuncs[5] = {
    &CameraGame::SetRotationIndex, &CameraGame::SetZoomIndex, &CameraGame::SetRoomDirection,
    &CameraGame::SetRotationIndex, &CameraGame::SetZoomIndex,
};
// 0x00858314
const f32 CameraGame::s_MuseumZoomDistances[3] = {48.0f, 32.0f, 48.0f};
// 0x00858320
const g3d::Camera::PerspectiveParam CameraGame::s_DefaultParam = {50.0f, 1750.0f, 22.0f, 5.0f / 3.0f};
// 0x00999540
g3d::Camera::PerspectiveParam CameraGame::s_Param;

namespace {
// the target of the camera at the player: 32 above its position (out stays as it is without a player)
inline void GetPlayerTarget(nn::math::VEC3_* out)
{
    if (out != NULL) {
        const nn::math::VEC3* player = PlayerGetPositionForCamera();
        if (player != NULL) {
            out->x = player->x;
            out->y = player->y;
            out->z = player->z;
            f32 y = out->y;
            out->y = y + 32.0f;
        }
    }
}

// a copy made component by component: unlike the copy constructor it goes through the VFP registers
__forceinline nn::math::VEC3 CopyVec(const nn::math::VEC3& v)
{
    f32 x = v.x;
    f32 y = v.y;
    f32 z = v.z;
    return nn::math::VEC3(x, y, z);
}

// component by component; returns the destination, as an assignment operator does (the original's register use)
__forceinline nn::math::VEC3_& AssignVec(nn::math::VEC3_& out, const nn::math::VEC3_& v)
{
    out.x = v.x;
    out.y = v.y;
    out.z = v.z;
    return out;
}

// the same for an NPC
inline void GetNpcTarget(nn::math::VEC3_* out, const AcNpc* npc)
{
    if (out != NULL && npc != NULL) {
        const nn::math::VEC3_* pos = &npc->m_Position;
        out->x = pos->x;
        out->y = pos->y;
        out->z = pos->z;
        out->y += 32.0f;
    }
}

// the angle of a rotation index (12 directions of 30 degrees)
inline u16 GetIndexAngle(u8 index)
{
    return static_cast<u16>(static_cast<s32>(static_cast<f32>(index) * 30.0f * (65536.0f / 360.0f)));
}

// FocusOn and so on only look at points this near the player (the Re-Tail shop is smaller)
inline f32 GetFocusLimit()
{
    return stage::GetCurrent() == stage::NAME_RECYCLE_SHOP ? 230.0f : 320.0f;
}

// the states in which the depth test is on (1-6, 13 and 15; 22 and 23 take m_DepthFlag)
const u32 DEPTH_TEST_STATES = (1 << CameraGame::STATE_FOCUS) | (1 << CameraGame::STATE_UNKNOWN_2) |
                              (1 << CameraGame::STATE_UNKNOWN_3) | (1 << CameraGame::STATE_UNKNOWN_4) |
                              (1 << CameraGame::STATE_UPWARD_TILT) | (1 << CameraGame::STATE_UNKNOWN_6) |
                              (1 << CameraGame::STATE_UNKNOWN_13) | (1 << CameraGame::STATE_UNKNOWN_15);

// the museum rooms of fish and insects (74-79)
inline bool IsMuseumRoom(stage::Name name)
{
    return static_cast<u32>(name - stage::NAME_MUSEUM_FISH_0) <= 5;
}

// keeps value inside [min + margin, max - margin] (the middle when the range is too small; nothing without a field)
inline void ClampAxis(f32* value, f32 min, f32 max, f32 margin)
{
    if (max > 0.0f) {
        if (max - min <= margin * 2.0f) {
            *value = (min + max) * 0.5f;
        } else if (min + margin > *value) {
            *value = min + margin;
        } else if (*value > max - margin) {
            *value = max - margin;
        }
    }
}

// the same with a front (max) and a back (min) margin
inline void ClampAxis(f32* value, f32 min, f32 max, f32 front, f32 back)
{
    if (max > 0.0f) {
        if (max - min <= front + back) {
            *value = (min + max) * 0.5f;
        } else if (min + back > *value) {
            *value = min + back;
        } else if (*value > max - front) {
            *value = max - front;
        }
    }
}

// (rooms) the margin shrinks to -5 when the player comes near a wall (player: its coordinate or NULL)
inline void ClampRoomAxis(f32* value, f32 min, f32 max, f32 margin, const f32* player)
{
    if (max > 0.0f) {
        f32 m = margin;
        if (player != NULL && (*player < min + 16.0f || *player > max - 16.0f)) {
            if (*player <= min - 14.0f) {
                m = -5.0f;
            } else if (*player < max + 14.0f) {
                f32 d = *player < min + 16.0f ? *player - (min - 14.0f) : (max + 14.0f) - *player;
                m = d * (margin + 5.0f) * (1.0f / 30.0f) - 5.0f;
            } else {
                m = -5.0f;
            }
        }
        f32 lo = min + m;
        f32 hi = max - m;
        if (lo < hi) {
            *value = *value < lo ? lo : (*value > hi ? hi : *value);
        } else {
            *value = (min + max) * 0.5f;
        }
    }
}

// the kinds of the rectangle of an outdoor field (in blocks; the first block column is the one at x = 0)
enum CameraFieldRect
{
    FIELD_RECT_NONE = 0,
    FIELD_RECT_SKIP_FIRST_COLUMN = 1, // the village with the ocean on side 1 (or the whole field, Func6FA888)
    FIELD_RECT_SKIP_LAST_COLUMN = 2,  // the village with the ocean on side 0 (or the whole field, Func6FA888)
    FIELD_RECT_SKIP_BOTH_COLUMNS = 3, // the tour field of state 1
    FIELD_RECT_ALL = 4,               // Downtown, the island and the other tour fields
    FIELD_RECT_INNER = 5,             // the exhibition: without the border blocks
};
} // namespace

// 0x001A17C0 (name is ours)
f32 CameraGame::ResetPerspectiveParam()
{
    s_Param = s_DefaultParam;
    if (stage::GetCurrent() == stage::NAME_DOWNTOWN) {
        s_Param.fovyDegree = 29.0f;
    }
    return s_Param.fovyDegree;
}

// 0x001A17FC (name is ours)
void CameraGame::WallFader::Ceiling::Update(u8 rotationIndex, u8 zoom)
{
    if (s_pInstance != NULL && s_pInstance->m_State == STATE_UNKNOWN_2) {
        ssys::ma::Chase(&frame, 0, 1);
    } else {
        const nn::math::VEC3* player = PlayerGetPositionForCamera();
        switch (zoom) {
        case 0:
            ssys::ma::Chase(&frame, 0, 1);
            wallMask = 0;
            if (player != NULL) {
                // 0x009518A0 (guard 0x0095189C)
                static f32 s_BeyondMargin = FdInfo::UNIT_WORLD_SIZE_ZF * 2.5f;
                if (rotationIndex == 0 || rotationIndex == 1) {
                    if (player->z > lineZ + s_BeyondMargin) {
                        wallMask = 13;
                    }
                } else if (rotationIndex == 2 || rotationIndex == 3) {
                    if (player->x > lineX + s_BeyondMargin) {
                        wallMask = 7;
                    }
                }
            }
            break;
        case 1:
            if (player != NULL) {
                if (rotationIndex == 0 || rotationIndex == 1) {
                    if (player->z < lineZ) {
                        ssys::ma::Chase(&frame, 0, 1);
                    } else {
                        ssys::ma::Chase(&frame, 10, 1);
                    }
                } else if (rotationIndex == 2 || rotationIndex == 3) {
                    if (player->x < lineX) {
                        ssys::ma::Chase(&frame, 0, 1);
                    } else {
                        ssys::ma::Chase(&frame, 10, 1);
                    }
                }
            }
            break;
        case 2:
            ssys::ma::Chase(&frame, 10, 1);
            break;
        }
    }
    ratio = GetFadeRatio(frame);
}

// 0x001A19B0 (name is ours)
f32 CameraGame::WallFader::GetWallRatio(s16 angle) const
{
    if (angle == -0x8000) {
        return m_Walls[1].ratio;
    }
    if (angle == -0x4000) {
        return m_Walls[0].ratio;
    }
    if (angle == 0) {
        return m_Walls[3].ratio;
    }
    if (angle != 0x4000) {
        return 1.0f;
    }
    return m_Walls[2].ratio;
}

// 0x001A19E8 (name is ours)
void CameraGame::WallFader::Update(const nw::math::Frustum* frustum, const nn::math::VEC2* eye,
                                   const nn::math::VEC2* min, const nn::math::VEC2* max, u8 rotationIndex, u8 zoom,
                                   s16 rotationY, f32 floorY, f32 targetZ)
{
    nn::math::VEC2 toEye(eye->x - min->x, eye->y - min->y);
    {
        nn::math::VEC3 boxMin(min->x, floorY, max->y);
        nn::math::VEC3 boxMax(min->x + 0.1f, floorY + 1.0f, min->y);
        m_Walls[0].Update(frustum, &s_WallNormals[0], &toEye, &boxMin, &boxMax, rotationY, zoom);
    }
    {
        nn::math::VEC3 boxMin(max->x, floorY, min->y);
        nn::math::VEC3 boxMax(min->x, floorY + 50.0f, min->y + 0.1f);
        m_Walls[1].Update(frustum, &s_WallNormals[1], &toEye, &boxMin, &boxMax, rotationY, zoom);
    }
    toEye = nn::math::VEC2(eye->x - max->x, eye->y - max->y);
    {
        nn::math::VEC3 boxMin(max->x - 0.1f, floorY, max->y);
        nn::math::VEC3 boxMax(max->x, floorY + 1.0f, min->y);
        m_Walls[2].Update(frustum, &s_WallNormals[2], &toEye, &boxMin, &boxMax, rotationY, zoom);
    }
    {
        nn::math::VEC3 boxMin(max->x, floorY, max->y - 0.1f);
        nn::math::VEC3 boxMax(min->x, floorY + 1.0f, max->y);
        m_Walls[3].Update(frustum, &s_WallNormals[3], &toEye, &boxMin, &boxMax, rotationY, zoom);
    }

    if (stage::IsKind(stage::KIND_HOUSE_OR_GALLERY, stage::GetCurrent())) {
        if (stage::GetCurrent() == stage::NAME_MUSEUM_FISH_1) {
            m_Ceiling.Update(rotationIndex, zoom);
        }
    } else {
        if (targetZ < m_Ceiling.lineZ + s_CeilingMargin) {
            ssys::ma::Chase(&m_Ceiling.frame, 0, 1);
        } else {
            ssys::ma::Chase(&m_Ceiling.frame, 10, 1);
        }
        m_Ceiling.ratio = GetFadeRatio(m_Ceiling.frame);
    }

    for (s32 i = 0; i < 4; i++) {
        m_Alphas[i].value = m_Walls[i].ratio;
        if (m_Walls[i].isFacing && m_Walls[i].isSideways) {
            m_Alphas[i].value += 1.0f;
            if (m_Alphas[i].value > 1.0f) {
                m_Alphas[i].value = 1.0f;
            }
        }
    }
}

// 0x001A1D34 (name is ours)
void CameraGame::WallFader::InitSideWalls(const nn::math::VEC2* eye, const nn::math::VEC2* first,
                                          const nn::math::VEC2* second, s16 rotationY)
{
    const nn::math::VEC2& normal0 = s_WallNormals[0];
    m_Walls[0].isFacing = normal0.x * (eye->x - first->x) + normal0.y * (eye->y - first->y) > 0.0f;
    m_Walls[0].frame = (ssys::ma::GetAngleDistance(static_cast<s16>(rotationY + 0x8000),
                                                   math::Angle16::Atan2(normal0.x, normal0.y).value) >= 0x38E4 &&
                        m_Walls[0].isFacing)
                           ? 10
                           : 0;
    m_Walls[0].ratio = GetFadeRatio(m_Walls[0].frame);

    const nn::math::VEC2& normal2 = s_WallNormals[2];
    m_Walls[2].isFacing = normal2.x * (eye->x - second->x) + normal2.y * (eye->y - second->y) > 0.0f;
    m_Walls[2].frame = (ssys::ma::GetAngleDistance(static_cast<s16>(rotationY + 0x8000),
                                                   math::Angle16::Atan2(normal2.x, normal2.y).value) >= 0x38E4 &&
                        m_Walls[2].isFacing)
                           ? 10
                           : 0;
    m_Walls[2].ratio = GetFadeRatio(m_Walls[2].frame);
}

// 0x001A1E7C (name is ours)
void CameraGame::WallFader::Wall::Update(const nw::math::Frustum* frustum, const nn::math::VEC2* normal,
                                         const nn::math::VEC2* toEye, const nn::math::VEC3* boxMin,
                                         const nn::math::VEC3* boxMax, s16 rotationY, u8 zoom)
{
    isFacing = normal->x * toEye->x + normal->y * toEye->y > 0.0f;
    nw::math::AABB box(*boxMin, *boxMax);
    isInView = frustum->IntersectAABB(box);
    if (ssys::ma::GetAngleDistance(static_cast<s16>(rotationY + 0x8000),
                                   math::Angle16::Atan2(normal->x, normal->y).value) >= 0x38E4) {
        isSideways = true;
        if (isFacing) {
            ssys::ma::Chase(&frame, 10, 1);
        } else {
            ssys::ma::Chase(&frame, 0, 1);
        }
    } else {
        isSideways = false;
        if (zoom == 2 && isInView && isFacing) {
            ssys::ma::Chase(&frame, 10, 1);
        } else {
            ssys::ma::Chase(&frame, 0, 1);
        }
    }
    ratio = GetFadeRatio(frame);
}

// 0x001A1FB4 (name is ours)
void CameraGame::BeginStateUnknown5()
{
    m_IsFadeDown = true;
    if (PlayerIsSignboardWait()) {
        SetSetting(camera::GetSetting(27), m_NextTransition);
    } else if (stage::GetCurrent() == stage::NAME_DOWNTOWN) {
        SetSetting(camera::GetSetting(84), m_NextTransition);
    } else if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        SetSetting(camera::GetSetting(96), m_NextTransition);
    } else {
        SetSetting(camera::GetSetting(9), m_NextTransition);
    }
}

// 0x001A2074 (name is ours)
void CameraGame::SetSetting(const Setting* setting, s8 transition)
{
    SetTarget(setting);
    if (transition != -1) {
        m_Transition = transition;
        m_TransitionTime = 0.0f;
        m_From.position = m_Position;
        m_From.offset = m_Offset;
        m_From.rotation[0] = m_Rotation[0];
        m_From.rotation[1] = m_Rotation[1];
        m_From.distance = m_Distance;
    }
}

// 0x001A20EC (name is ours)
void CameraGame::UpdateStateSettingAt()
{
    // empty (in the original too)
}

// 0x001A20F0 (name is ours)
void CameraGame::UpdateStateUnknown3()
{
    GetPlayerTarget(&m_To.position);
}

// 0x001A2138 (name is ours)
void CameraGame::UpdateStateUpwardTilt()
{
    nn::math::VEC3 p = CopyVec(m_To.position);
    GetPlayerTarget(&p);
    if (stage::GetCurrent() == stage::NAME_EXHIBITION_ENTRANCE) {
        ClampWide(&p);
    } else if (stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent())) {
        ClampXZ(&p);
    } else {
        ClampX(&p);
    }
    Follow(&p);
}

// 0x001A21FC (name is ours; a nop that falls into the body)
s16 CameraGame::GetUpwardTiltRotationX()
{
    return static_cast<s16>(camera::GetSetting(stage::GetCurrent() == stage::NAME_DOWNTOWN ? 16 : 25)->rotation[0]);
}

// 0x001A2230 (name is ours)
void CameraGame::BeginStateSettingAt()
{
    if (!m_IsSettingFixed) {
        u8 index = m_SettingIndex;
        if (index == 27 || index == 77) {
            m_IsFadeDown = true;
        }
        SetSetting(camera::GetSetting(m_SettingIndex), m_NextTransition);
        AssignVec(m_To.position, m_SettingPosition);
    }
}

// 0x001A228C (name is ours)
void CameraGame::BeginStateUnknown3()
{
    m_IsFadeDown = true;
    Setting setting;
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        if (PlayerIsSwimming(netgame::PLAYER_NO_MAX)) {
            setting = *camera::GetSetting(21);
        } else if (stage::GetCurrent() == stage::NAME_DOWNTOWN) {
            setting = *camera::GetSetting(92);
        } else {
            LerpCameraSetting(camera::GetSetting(19), camera::GetSetting(20), &setting, g_PlayerWork.unk_0x2AA08);
        }
    } else {
        GetSetting(&setting, 32, NULL);
    }
    SetSetting(&setting, m_NextTransition);
}

// (inline) the floor rectangle of the room as two corners. The manager is a parameter: the original reads
// s_pInstance before it computes the addresses.
static inline void GetRoomRectOf(BsCharRoomViewMgr* room, nn::math::VEC2* min, nn::math::VEC2* max)
{
    room->GetRoomRect(&min->x, &min->y, &max->x, &max->y);
}

// 0x001A2390 (name is ours)
void CameraGame::SetupRoomRect()
{
    if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_NPC_HOUSE, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_MODEL_HOUSE, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_ISLAND_HUT, stage::GetCurrent()) || stage::GetCurrent() == stage::NAME_CHIP_TUTORIAL) {
        GetRoomRectOf(BsCharRoomViewMgr::s_pInstance, &m_RoomMin, &m_RoomMax);
        m_FieldMinX = m_RoomMin.x;
        m_FieldMinZ = m_RoomMin.y;
        m_FieldMaxX = m_RoomMax.x;
        if (stage::IsKind(stage::KIND_HAS_W_OR_E_ENTRANCE, stage::GetCurrent())) {
            m_FieldMaxZ = m_RoomMax.y;
            return;
        }
        if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent()) ||
            stage::IsKind(stage::KIND_MODEL_HOUSE, stage::GetCurrent())) {
            Field* field = FdInfo::GetCurrentField();
            if (field != NULL) {
                BgInfo* bg = field->GetBg(0, 0);
                if (bg != NULL && bg->GetName() == BG_NAME_IDR_ROOM_1_T_4_S) {
                    m_FieldMaxZ = m_RoomMax.y + FdInfo::UNIT_WORLD_SIZE_ZF;
                    return;
                }
            }
            m_FieldMaxZ = m_RoomMax.y + FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f;
            return;
        }
        m_FieldMaxZ = m_RoomMax.y + FdInfo::UNIT_WORLD_SIZE_ZF;
        return;
    }

    Func285114(&m_FieldMinX, &m_FieldMinZ, &m_FieldMaxX, &m_FieldMaxZ);
    m_RoomMax.x = m_FieldMaxX;
    m_RoomMin.x = m_FieldMinX;
    m_RoomMin.y = m_FieldMinZ;
    if (stage::IsKind(stage::KIND_HAS_W_OR_E_ENTRANCE, stage::GetCurrent())) {
        m_RoomMax.y = m_FieldMaxZ;
    } else if (stage::IsKind(stage::KIND_HAS_W_OR_E_AND_N_OR_S_ENTRANCE, stage::GetCurrent())) {
        m_RoomMax.y = m_FieldMaxZ;
        m_FieldMaxZ += FdInfo::UNIT_WORLD_SIZE_ZF;
    } else {
        m_RoomMax.y = m_FieldMaxZ - FdInfo::UNIT_WORLD_SIZE_ZF;
    }

    switch (stage::GetCurrent()) {
    case stage::NAME_MUSEUM_FISH_1:
    case stage::NAME_MUSEUM_FISH_2:
    case stage::NAME_MUSEUM_INSECT_1:
    case stage::NAME_MUSEUM_INSECT_2:
        m_FieldMaxZ -= FdInfo::UNIT_WORLD_SIZE_ZF;
        break;
    case stage::NAME_TAILOR:
        m_RoomMax.x -= FdInfo::UNIT_WORLD_SIZE_XF;
        break;
    case stage::NAME_ACCESSORY_SHOP:
        m_RoomMin.x += FdInfo::UNIT_WORLD_SIZE_XF;
        break;
    default:
        break;
    }
}

// 0x001A2620 (name is ours)
void CameraGame::SetFrustum(const nw::math::Frustum* frustum)
{
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        nn::math::VEC2 eye(m_Eye.x, m_Eye.z);
        s16 rotationY = static_cast<s16>(m_Rotation[1]);
        u8 zoom = m_ZoomIndex;
        u8 rotationIndex = m_RotationIndex;
        m_WallFader.Update(frustum, &eye, &m_RoomMax, &m_RoomMin, rotationIndex, zoom, rotationY,
                           m_FloorY, m_Target.z);
    }
}

// 0x001A2698 (name is ours)
void CameraGame::RevertUpwardTilt()
{
    if (m_State == STATE_UPWARD_TILT) {
        EndState();
    }
}

// (inline) starts the music mix of a flag of m_MixFlags unless it is on
__forceinline void CameraGame::StartMix(u8 flag)
{
    if (!(m_MixFlags & flag)) {
        u8 mix = flag == 2 ? audio::bgm::TrackMixer::MIX_UNKNOWN_39 : audio::bgm::TrackMixer::MIX_UNKNOWN_43;
        audio::bgm::GetTrackMixer()->AddMix(mix);
        m_MixFlags |= flag;
    }
}

// 0x001A26AC (name is ours)
void CameraGame::StartUpwardTilt()
{
    if (m_Transition != -1 && camera::GetTransition(m_Transition)->frames * 0.5f > m_TransitionTime) {
        return;
    }
    if (m_State == STATE_UPWARD_TILT) {
        EndState();
        return;
    }
    ChangeState(STATE_UPWARD_TILT, 0);
    StartMix(1);
}

// 0x001A2740 (name is ours)
bool CameraGame::IsOutsideRoom(const Setting* setting, const nn::math::VEC3* position)
{
    f32 x = setting->offset.x;
    f32 z = setting->offset.z;
    s16 rotationY = static_cast<s16>(setting->rotation[1]);
    if (rotationY != 0) {
        f32 c = nn::math::CosIdx(static_cast<u16>(rotationY));
        f32 s = nn::math::SinIdx(static_cast<u16>(rotationY));
        f32 rx = c * x + s * z;
        z = c * z - s * x;
        x = rx;
    }
    f32 h = nn::math::CosIdx(setting->rotation[0]) * setting->distance;
    f32 eyeX = position->x + x + h * nn::math::SinIdx(setting->rotation[1]);
    f32 eyeZ = position->z + z + h * nn::math::CosIdx(setting->rotation[1]);
    if (eyeX >= m_RoomMax.x || eyeX <= m_RoomMin.x) {
        return true;
    }
    if (m_RoomCorner.x != m_RoomMin.x || m_RoomCorner.y != m_RoomMin.y) {
        const nn::math::VEC2& normal = s_WallNormals[2];
        f32 a = normal.x * (eyeX - m_RoomCorner.x) + normal.y * (eyeZ - m_RoomCorner.y);
        f32 b = normal.x * (m_Eye.x - m_RoomCorner.x) + normal.y * (m_Eye.z - m_RoomCorner.y);
        if (a * b < 0.0f) {
            return true;
        }
    }
    return false;
}

// 0x001A2880 (name is ours)
void CameraGame::UpdateStateUnknown4()
{
    GetPlayerTarget(&m_To.position);
}

// 0x001A28C8 (name is ours)
void CameraGame::UpdateStateTarget()
{
    m_pTarget->Update(&m_To);
}

// 0x001A28E0 (name is ours)
void CameraGame::UpdateStateBoat()
{
    if (BsStrcMgr::s_InitState == BsStrcMgr::INIT_STATE_READY && BsStrcMgr::s_pInstance != NULL) {
        Actor* boat = BsStrcMgr::s_pInstance->GetBoat();
        if (boat != NULL) {
            m_To.position.x = boat->m_Position.x;
            m_To.position.y = 32.0f;
            m_To.position.z = boat->m_Position.z;
        }
    }
}

// 0x001A293C (name is ours)
void CameraGame::UpdateStateFocus()
{
    nn::math::VEC3 p = CopyVec(m_To.position);
    GetPlayerTarget(&p);
    m_To.position = Midpoint(&p, &m_FocusTarget);
    Setting setting;
    CalcFollowSetting(&p, &setting, &m_To.position, NULL);
    SetTarget(&setting);
    if (m_IsFocusChanged) {
        m_IsFocusChanged = false;
        nn::math::VEC3 line = m_DepthLine;
        s16 rotation = m_DepthRotation;
        SetDepthLine();
        if (line.z <= m_DepthLine.z) {
            m_DepthLine = line;
            m_DepthRotation = rotation;
        }
    }
}

// 0x001A2A2C (name is ours)
void CameraGame::UpdateStateUnknown2()
{
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        GetPlayerTarget(&m_To.position);
    }
}

// 0x001A2A8C (name is ours)
void CameraGame::BeginStateUnknown4()
{
    SetSetting(camera::GetSetting(m_State4Flag ? 87 : 16), m_NextTransition);
}

// 0x001A2ADC (name is ours)
void CameraGame::BeginStateTarget()
{
    m_pTarget->Update(&m_To);
    if (m_NextTransition != -1) {
        m_Transition = m_NextTransition;
        m_TransitionTime = 0.0f;
        m_From.position = m_Position;
        m_From.offset = m_Offset;
        m_From.rotation[0] = m_Rotation[0];
        m_From.rotation[1] = m_Rotation[1];
        m_From.distance = m_Distance;
    }
}

// 0x001A2B68 (name is ours)
void CameraGame::BeginStateBoat()
{
    SetSetting(camera::GetSetting(29), m_NextTransition);
}

// 0x001A2B94 (name is ours)
void CameraGame::BeginStateFocus()
{
    nn::math::VEC3 p = CopyVec(m_To.position);
    GetPlayerTarget(&p);
    if (stage::GetCurrent() == stage::NAME_CAFE) {
        if (m_FocusKind == 2) {
            m_RotationOffset = 0x1555;
        } else {
            m_RotationOffset = CalcRotationOffset(&p);
            if (m_FocusAngle < 0x1555) {
                m_RotationOffset = 0x18E4;
            }
        }
    } else {
        m_RotationOffset = CalcRotationOffset(&p);
    }
    nn::math::VEC3 middle = Midpoint(&p, &m_FocusTarget);
    AssignVec(m_To.position, middle);
    Setting setting;
    CalcFollowSetting(&p, &setting, &m_To.position, NULL);
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) &&
        !stage::IsKind(stage::KIND_HOUSE_OR_GALLERY, stage::GetCurrent())) {
        FitInRoom(&setting, &m_To.position, &middle, &p);
    }
    SetSetting(&setting, m_NextTransition);
    m_IsFocusChanged = false;
}

// 0x001A2D0C (name is ours)
void CameraGame::BeginStateUnknown2()
{
    m_IsFadeDown = true;
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        u8 index;
        if (stage::GetCurrent() == stage::NAME_DOWNTOWN) {
            index = 83;
        } else if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
            index = 98;
        } else {
            index = 6;
        }
        SetSetting(camera::GetSetting(index), m_NextTransition);
    } else {
        Setting setting;
        GetSetting(&setting, 7, NULL);
        SetSetting(&setting, m_NextTransition);
        nn::math::VEC3 p = CopyVec(m_To.position);
        GetPlayerTarget(&p);
        PushFromRoomEdge(&p, &p.x, m_RotationIndex == 0 || m_RotationIndex == 6, m_Eye.x, m_RoomMax.x, m_RoomMin.x);
        PushFromRoomEdge(&p, &p.z, m_RotationIndex == 3 || m_RotationIndex == 9, m_Eye.z, m_RoomMax.y, m_RoomMin.y);
        AssignVec(m_To.position, p);
    }
}

// 0x001A2EA8 (name is ours)
void CameraGame::ClampToField(nn::math::VEC3* position)
{
    const nn::math::VEC3* player = PlayerGetPositionForCamera();
    bool isMuseumRoom = false;
    if (stage::IsKind(stage::KIND_HOUSE_OR_GALLERY, stage::GetCurrent())) {
        if (IsMuseumRoom(stage::GetCurrent())) {
            isMuseumRoom = true;
        } else {
            f32 margin = m_pZoomDistances[m_ZoomIndex];
            ClampRoomAxis(&position->x, m_FieldMinX, m_FieldMaxX, margin, player != NULL ? &player->x : NULL);
            ClampRoomAxis(&position->z, m_FieldMinZ, m_FieldMaxZ, margin, player != NULL ? &player->z : NULL);
            return;
        }
    }
    f32 marginX;
    f32 marginZ;
    if (isMuseumRoom) {
        marginX = m_pZoomDistances[m_ZoomIndex];
        marginZ = m_pZoomDistances[m_ZoomIndex];
    } else {
        marginX = s_FieldMarginX;
        marginZ = s_FieldMarginZ;
    }
    ClampAxis(&position->x, m_FieldMinX, m_FieldMaxX, marginX);
    ClampAxis(&position->z, m_FieldMinZ, m_FieldMaxZ, marginZ);
}

// 0x001A3200 (name is ours)
void CameraGame::SetTarget(const Setting* setting)
{
    m_To.offset = setting->offset;
    m_To.rotation[0] = setting->rotation[0];
    m_To.rotation[1] = setting->rotation[1];
    m_To.distance = setting->distance;
    s16 rotationY = static_cast<s16>(m_To.rotation[1]);
    if (rotationY != 0) {
        f32 c = nn::math::CosIdx(static_cast<u16>(rotationY));
        f32 s = nn::math::SinIdx(static_cast<u16>(rotationY));
        f32 x = m_To.offset.x;
        f32 z = m_To.offset.z;
        m_To.offset.x = c * x + s * z;
        m_To.offset.z = c * z - s * x;
    }
}

// 0x001A3298 (name is ours)
void CameraGame::CalcFollowSetting(const nn::math::VEC3* p, Setting* out, nn::math::VEC3* position,
                                   const u16* rotation)
{
    nn::math::VEC3 d(m_FocusTarget.x - p->x, m_FocusTarget.y - p->y, m_FocusTarget.z - p->z);
    Setting near;
    Setting far;
    const Setting* a;
    const Setting* b;
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        if (stage::GetCurrent() == stage::NAME_DOWNTOWN) {
            a = camera::GetSetting(82);
            b = camera::GetSetting(17);
        } else if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
            a = camera::GetSetting(95);
            b = camera::GetSetting(94);
        } else {
            a = camera::GetSetting(1);
            b = camera::GetSetting(0);
        }
    } else {
        GetSetting(&near, 2, rotation);
        GetSetting(&far, m_pZoomSettings[1], rotation);
        a = &near;
        b = &far;
        ssys::ma::RotateY(&d, math::Angle16::Make(static_cast<u16>(-(rotation != NULL ? *rotation : GetIndexAngle(m_RotationIndex)))));
    }
    f32 radius = std::fabs(d.z);
    d.z *= 1.5f;
    f32 length = std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    if (length < 60.0f) {
        length = 60.0f;
    } else if (length > 320.0f) {
        length = 320.0f;
    }
    LerpCameraSetting(a, b, out, (length - 60.0f) / 260.0f);
    m_FollowRotationY = out->rotation[1];
    out->rotation[1] += m_RotationOffset;
    m_FollowBase = *position;
    m_FollowRadius = radius * 0.5f;
    position->x += nn::math::SinIdx(out->rotation[1]) * m_FollowRadius;
    position->z += nn::math::CosIdx(out->rotation[1]) * m_FollowRadius;
}

// 0x001A35B0 (name is ours)
void CameraGame::UpdateStateUnknown7()
{
    nn::math::VEC3 p = CopyVec(m_To.position);
    GetPlayerTarget(&p);
    ClampX(&p);
    Follow(&p);
    if (!m_IsState7Held) {
        ChangeState(STATE_DEFAULT, 0);
        m_ReturnState = STATE_DEFAULT;
    }
}

// 0x001A3638 (name is ours)
void CameraGame::UpdateStateFollowNpc()
{
    nn::math::VEC3 p = CopyVec(m_To.position);
    if (m_Npc.GetNpc() != NULL) {
        GetNpcTarget(&p, m_Npc.GetNpc());
        if (m_Npc.GetNpc()->m_Action.m_State != 27) {
            ClampX(&p);
            Follow(&p);
            return;
        }
    }
    StartTitleFlight(false);
}

// 0x001A36D0 (name is ours; a nop that falls into the body)
s16 CameraGame::GetDefaultRotationX()
{
    return static_cast<s16>(camera::GetSetting(stage::GetCurrent() == stage::NAME_DOWNTOWN ? 17 : 0)->rotation[0]);
}

// 0x001A3704 (name is ours)
s32 CameraGame::CalcVillageSetting(Setting* out)
{
    if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        *out = *camera::GetSetting(94);
        return 94;
    }
    LerpCameraSetting(camera::GetSetting(0), camera::GetSetting(12), out, g_PlayerWork.unk_0x2AA08);
    return 0;
}

// 0x001A3788 (name is ours)
void CameraGame::BeginStateUnknown7()
{
    SetSetting(camera::GetSetting(12), m_NextTransition);
    m_ReturnState = STATE_UNKNOWN_7;
}

// 0x001A37BC (name is ours)
void CameraGame::BeginStateFollowNpc()
{
    nn::math::VEC3 p;
    GetNpcTarget(&p, m_Npc.GetNpc());
    GetNpcTarget(&m_To.position, m_Npc.GetNpc());
    ClampX(&m_To.position);
    ClampX(&p);
    AssignVec(m_To.position, p);
    SetSetting(camera::GetSetting(0), -1);
}

// 0x001A3880 (name is ours)
void CameraGame::ClampX(nn::math::VEC3* position)
{
    if (m_FieldMaxX > 0.0f) {
        if (m_FieldMaxX - m_FieldMinX <= s_ClampXMargin * 2.0f) {
            position->x = (m_FieldMinX + m_FieldMaxX) * 0.5f;
        } else if (m_FieldMinX + s_ClampXMargin > position->x) {
            position->x = m_FieldMinX + s_ClampXMargin;
        } else if (position->x > m_FieldMaxX - s_ClampXMargin) {
            position->x = m_FieldMaxX - s_ClampXMargin;
        }
    }
}

// 0x001A390C (name is ours)
void CameraGame::UpdateManual()
{
    if (m_IsManualLocked) {
        return;
    }
    if (m_State != STATE_DEFAULT && m_State != STATE_MANUAL && m_State != STATE_MANUAL_OVERVIEW) {
        return;
    }
    if (!stage::IsKind(stage::KIND_HOUSE_OR_GALLERY, stage::GetCurrent())) {
        return;
    }
    if (m_Transition != -1 && camera::GetTransition(m_Transition)->frames * 0.5f > m_TransitionTime) {
        return;
    }

    u8 oldZoom = m_ZoomIndex;
    bool isChanged = false;
    if (Controller::IsTrig(Controller::DPAD_UP) && m_ZoomIndex != 0) {
        if ((this->*m_pSetZoom)(oldZoom - 1)) {
            SoundMgr::PlaySound(SE_SYS_VIEW_ZOOM_IN);
            isChanged = true;
        }
    } else if (Controller::IsTrig(Controller::DPAD_DOWN) && m_ZoomIndex < 2) {
        if ((this->*m_pSetZoom)(oldZoom + 1)) {
            SoundMgr::PlaySound(SE_SYS_VIEW_ZOOM_OUT);
            isChanged = true;
        }
    }

    u8 rotation = m_RotationIndex;
    bool isTurned;
    if (Controller::IsTrig(Controller::DPAD_LEFT)) {
        isTurned = (this->*m_pSetRotation)(rotation > 0 ? rotation - 1 : 11);
    } else if (Controller::IsTrig(Controller::DPAD_RIGHT)) {
        u8 next = rotation + 1;
        if (next >= 12) {
            next = 0;
        }
        isTurned = (this->*m_pSetRotation)(next);
    } else {
        isTurned = false;
    }
    if (isTurned) {
        SoundMgr::PlaySound(SE_SYS_VIEW_ROTATE);
    } else if (!isChanged) {
        return;
    }

    Setting setting;
    GetSetting(&setting, m_pZoomSettings[m_ZoomIndex >= 3 ? 1 : m_ZoomIndex], NULL);
    s8 transition = 0;
    if (m_State == STATE_MANUAL_OVERVIEW && (oldZoom == 2) != (m_ZoomIndex == 2)) {
        transition = 22;
    }
    SetSetting(&setting, transition);
}

// 0x001A3BC4 (name is ours)
void CameraGame::SetSettingAt(const nn::math::VEC3* position, u8 setting, s8 transition, u8 depthFlag)
{
    m_IsSettingFixed = false;
    AssignVec(m_SettingPosition, *position);
    m_SettingIndex = setting;
    m_DepthFlag = depthFlag;
    u8 state = m_State;
    m_NextTransition = transition;
    if (state != STATE_SETTING_AT) {
        m_NextState = STATE_SETTING_AT;
    } else {
        BeginStateSettingAt();
    }
}

// 0x001A3C64 (name is ours)
void CameraGame::StartUpwardTiltNow()
{
    ChangeState(STATE_UPWARD_TILT, 0);
    StartMix(1);
}

// 0x001A3CA8 (name is ours)
void CameraGame::UpdateStateManual()
{
    nn::math::VEC3 p = m_To.position;
    GetPlayerTarget(&p);
    ClampToField(&p);
    m_To.position.x = p.x;
    m_To.position.y = p.y;
    m_To.position.z = p.z;
}

// 0x001A3D20 (name is ours)
void CameraGame::UpdateStateDefault()
{
    nn::math::VEC3 p = CopyVec(m_To.position);
    GetPlayerTarget(&p);
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        ClampX(&p);
        Follow(&p);
        Setting setting;
        CalcVillageSetting(&setting);
        SetTarget(&setting);
    } else if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        ClampToField(&p);
        m_To.position.x = p.x;
        m_To.position.y = p.y;
        m_To.position.z = p.z;
    }
}

// 0x001A3E78 (name is ours)
void CameraGame::BeginStateDefault()
{
    m_pSetRotation = s_IndexFuncs[0];
    m_pSetZoom = s_IndexFuncs[1];
    Setting setting;
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        CalcVillageSetting(&setting);
    } else {
        GetSetting(&setting, m_pZoomSettings[m_ZoomIndex >= 3 ? 1 : m_ZoomIndex], NULL);
    }
    SetSetting(&setting, m_NextTransition);
}

// 0x001A3E10 (name is ours)
void CameraGame::BeginStateManual()
{
    m_pSetRotation = s_IndexFuncs[2];
    Setting setting;
    GetSetting(&setting, m_pZoomSettings[m_ZoomIndex >= 3 ? 1 : m_ZoomIndex], NULL);
    SetSetting(&setting, m_NextTransition);
    m_ReturnState = STATE_MANUAL;
}

// 0x001A3F10 (name is ours)
void CameraGame::StartState4(u8 flag)
{
    m_State4Flag = flag;
    ChangeState(STATE_UNKNOWN_4, 1);
}

// 0x001A3F28 (name is ours)
void CameraGame::SetTargetInterface(ICameraUpdater* updater, s8 transition, u8 depthFlag)
{
    if (updater == NULL) {
        return;
    }
    m_DepthFlag = depthFlag;
    m_pTarget = updater;
    m_NextTransition = transition;
    if (m_State != STATE_TARGET) {
        m_NextState = STATE_TARGET;
    } else {
        BeginStateTarget();
    }
}

// 0x001A3FE0 (name is ours)
void CameraGame::FocusOn(const nn::math::VEC3* position)
{
    f32 limit = GetFocusLimit();
    if (GetDistanceTo(position) > limit) {
        return;
    }
    m_FocusKind = 0;
    if (m_State == STATE_FOCUS) {
        FocusOnUpdate(position);
        return;
    }
    AssignVec(m_FocusTarget, *position);
    ChangeState(STATE_FOCUS, 0);
}

namespace {
// (FitInRoom) turns the rotation offset back by a fifth and places the eye again
inline void TurnBack(CameraGame* camera, CameraBase::Setting* setting, nn::math::VEC3* position)
{
    camera->m_RotationOffset = static_cast<s16>(static_cast<f32>(camera->m_RotationOffset) * 0.8f);
    setting->rotation[1] = camera->m_RotationOffset + camera->m_FollowRotationY;
    position->x = camera->m_FollowBase.x + nn::math::SinIdx(setting->rotation[1]) * camera->m_FollowRadius;
    position->z = camera->m_FollowBase.z + nn::math::CosIdx(setting->rotation[1]) * camera->m_FollowRadius;
}
} // namespace

// 0x001A4074 (name is ours)
void CameraGame::FitInRoom(Setting* setting, nn::math::VEC3* position, const nn::math::VEC3* base,
                           const nn::math::VEC3* p)
{
    s16 savedOffset = m_RotationOffset;
    bool isOutside = false;
    for (s32 i = 0; i < 10; i++) {
        if (!IsOutsideRoom(setting, position)) {
            if (!isOutside) {
                return;
            }
            break;
        }
        isOutside = true;
        TurnBack(this, setting, position);
        if (m_RotationOffset == 0) {
            break;
        }
    }

    Setting keptSetting = *setting;
    nn::math::VEC3 keptPosition = *position;
    s16 keptOffset = m_RotationOffset;
    m_RotationOffset = savedOffset;
    FlipRotationOffset();
    *position = *base;
    CalcFollowSetting(p, setting, position, NULL);
    for (s32 i = 0; i < 10; i++) {
        if (!IsOutsideRoom(setting, position)) {
            break;
        }
        TurnBack(this, setting, position);
        if (m_RotationOffset == 0) {
            break;
        }
    }
    if (m_RotationOffset == 0 ||
        std::fabs(static_cast<f32>(keptOffset) / static_cast<f32>(m_RotationOffset)) > 0.9f) {
        *setting = keptSetting;
        *position = keptPosition;
        m_RotationOffset = keptOffset;
    }
}

// 0x001A4290 (name is ours)
void CameraGame::UpdateStateUnknown10()
{
    nn::math::VEC3 p = CopyVec(m_To.position);
    GetPlayerTarget(&p);
    ClampToField(&p);
    AssignVec(m_To.position, p);
    f32 d = p.z - m_RoomMin.y;
    if (d < 90.0f) {
        d = 90.0f;
    } else if (d > 380.0f) {
        d = 380.0f;
    }
    Setting setting;
    LerpCameraSetting(camera::GetSetting(58), camera::GetSetting(60), &setting, (d - 90.0f) * (1.0f / 290.0f));
    SetTarget(&setting);
}

// 0x001A4388 (name is ours)
void CameraGame::UpdateStateUnknown12()
{
    nn::math::VEC3 p = CopyVec(m_To.position);
    GetPlayerTarget(&p);
    const nn::math::VEC3* object = PlayerGetFloatPosition(netgame::PLAYER_NO_MAX, true);
    f32 y = m_To.position.y;
    const nn::math::VEC3* player = PlayerGetPositionForCamera();
    if (player != NULL) {
        y = player->y + 32.0f;
    }
    if (object != NULL) {
        f32 dy = y - object->y;
        if (dy > 60.0f) {
            f32 v = (dy - 60.0f) / 60.0f;
            if (v > 1.0f) {
                v = 1.0f;
            }
            ssys::ma::Chase(&m_LookUpBlend, v * 0.25f, 0.005f);
        }
        nn::math::VEC3 d(object->x - p.x, object->y - p.y, object->z - p.z);
        p.x += d.x * 0.75f;
        p.y += d.y * (m_LookUpBlend + 0.2f);
        p.z += d.z * 0.75f;
    }
    Follow(&p);
    Setting setting;
    CalcVillageSetting(&setting);
    SetTarget(&setting);
}

// 0x001A44F8 (name is ours)
void CameraGame::UpdateStateManualOverview()
{
    // empty (in the original too)
}

// 0x001A44FC (name is ours)
void CameraGame::UpdateStateUnknown6()
{
    GetPlayerTarget(&m_To.position);
}

// 0x001A4544 (name is ours)
void CameraGame::UpdateStateTurnTo()
{
    // empty (in the original too)
}

// 0x001A4548 (name is ours)
s16 CameraGame::CalcRotationOffset(const nn::math::VEC3* p)
{
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        return 0;
    }
    s16 rotation = GetIndexAngle(m_RotationIndex);
    nn::math::VEC3 d(m_FocusTarget.x - p->x, m_FocusTarget.y - p->y, m_FocusTarget.z - p->z);
    ssys::ma::RotateY(&d, math::Angle16::Make(static_cast<u16>(-rotation)));
    if (d.z >= 0.0f) {
        m_FocusAngle = math::GetAngleY(p, &m_FocusTarget).value;
    } else {
        m_FocusAngle = math::GetAngleY(&m_FocusTarget, p).value;
    }
    s16 angle = static_cast<s16>(m_FocusAngle - rotation);
    m_FocusAngle = angle;
    s32 absAngle = angle < 0 ? -angle : angle;
    if (absAngle >= 0x2000) {
        return 0;
    }
    s16 v = static_cast<s16>(static_cast<s32>(
        30.0f * (static_cast<f32>(0x2000 - absAngle) * (1.0f / 8192.0f)) * (65536.0f / 360.0f)));
    return angle >= 0 ? static_cast<s16>(-v) : v;
}

// 0x001A46A0 (name is ours)
f32 CameraGame::GetDistanceTo(const nn::math::VEC3* position)
{
    const nn::math::VEC3* player = PlayerGetPositionForCamera();
    if (player == NULL) {
        return 321.0f;
    }
    nn::math::VEC3 d(position->x - player->x, position->y - (player->y + 32.0f), position->z - player->z);
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        ssys::ma::RotateY(&d, math::Angle16::Make(static_cast<u16>(-GetIndexAngle(m_RotationIndex))));
    }
    f32 z = d.z * 1.5f;
    return std::sqrt(d.x * d.x + d.y * d.y + z * z);
}

// 0x001A4780 (name is ours)
void CameraGame::BeginStateUnknown10()
{
    f32 d = m_To.position.z - m_RoomMin.y;
    if (d < 90.0f) {
        d = 90.0f;
    } else if (d > 380.0f) {
        d = 380.0f;
    }
    Setting setting;
    LerpCameraSetting(camera::GetSetting(58), camera::GetSetting(60), &setting, (d - 90.0f) * (1.0f / 290.0f));
    SetSetting(&setting, m_NextTransition);
    m_ReturnState = STATE_UNKNOWN_10;
}

// 0x001A482C (name is ours)
void CameraGame::BeginStateUnknown12()
{
    m_LookUpBlend = 0.0f;
    memset(m_Unknown188, 1, sizeof(m_Unknown188));
    Setting setting;
    CalcVillageSetting(&setting);
    SetSetting(&setting, m_NextTransition);
}

// 0x001A4880 (name is ours)
void CameraGame::BeginStateManualOverview()
{
    m_To.position.x = (m_RoomMin.x + m_RoomMax.x) * 0.5f;
    m_To.position.y = m_FloorY + 32.0f;
    m_To.position.z = (m_RoomMin.y + m_RoomMax.y) * 0.5f;
    m_ZoomIndex = 2;
    m_RotationIndex = 0;
    m_pZoomSettings = s_ZoomSettings[4];
    u8 index = 99;
    stage::Name current = stage::GetCurrent();
    FieldName field = GetFieldName(current);
    if (static_cast<u32>(field - FIELD_NAME_PLAYER_HOUSE_0_1F) <
        FIELD_NAME_PLAYER_HOUSE_3_BACK - FIELD_NAME_PLAYER_HOUSE_0_1F + 1) {
        u8 size = GetGardenData()->GetPlayerHouse(Func6FB278(field))->GetRoomSize(Func6FBC1C(field));
        if (size <= 2) {
            index = 101;
            m_pZoomSettings = s_ZoomSettings[6];
        } else if (size == 3) {
            index = 100;
            m_pZoomSettings = s_ZoomSettings[5];
        }
    } else if (static_cast<u32>(field - FIELD_NAME_MUSEUM_SHOWROOM_1) <
               FIELD_NAME_MUSEUM_SHOWROOM_4 - FIELD_NAME_MUSEUM_SHOWROOM_1 + 1) {
        m_pZoomSettings = s_ZoomSettings[4];
    } else if (current == stage::NAME_CHIP_TUTORIAL) {
        index = 100;
        m_pZoomSettings = s_ZoomSettings[5];
    }
    Setting setting;
    GetSetting(&setting, index, NULL);
    SetSetting(&setting, m_NextTransition);
}

// 0x001A49D8 (name is ours)
void CameraGame::BeginStateUnknown6()
{
    m_IsFadeDown = true;
    SetSetting(camera::GetSetting(24), m_NextTransition);
}

namespace {
// (BeginStateTurnTo/BeginStateUnknown17) turns towards the focus target, turnAngle degrees short of it
inline void BeginTurn(CameraGame* camera, f32 turnAngle)
{
    nn::math::VEC3 p = camera->m_To.position;
    GetPlayerTarget(&p);
    u16 angle = math::GetAngleY(&camera->m_FocusTarget, &p).value;
    s32 turn = static_cast<s32>(turnAngle * math::DEG_TO_ANGLE16);
    if (static_cast<s16>(angle - camera->m_Rotation[1]) >= 0) {
        angle = static_cast<u16>(angle - turn);
    } else {
        angle = static_cast<u16>(angle + turn);
    }
    f32 degree = static_cast<f32>(static_cast<s16>(angle)) * math::ANGLE16_TO_DEG;
    u8 index = static_cast<u8>(static_cast<s32>((std::fabs(degree) + 15.0f) * (1.0f / 30.0f)));
    camera->m_RotationIndex = degree < 0.0f ? static_cast<u8>(12 - index) : index;
    camera->m_RotationOffset = 0;
    camera->m_To.position = camera->Midpoint(&p, &camera->m_FocusTarget);
    CameraBase::Setting setting;
    camera->CalcFollowSetting(&p, &setting, &camera->m_To.position, &angle);
    camera->SetSetting(&setting, camera->m_NextTransition);
}
} // namespace

// 0x001A4A0C (name is ours)
void CameraGame::BeginStateTurnTo()
{
    BeginTurn(this, s_TurnAngle24);
}

// 0x001A4B7C (name is ours)
void CameraGame::EndState12()
{
    if (m_State == STATE_UNKNOWN_12) {
        EndState();
    }
}

// 0x001A4B90 (name is ours)
void CameraGame::EndState25()
{
    if (m_State == STATE_MANUAL_OVERVIEW) {
        m_pZoomSettings = s_ZoomSettings[0];
        m_ZoomIndex = 1;
        EndState();
    }
}

// 0x001A4BB8 (name is ours)
void CameraGame::FocusOnUpdate(const nn::math::VEC3* position)
{
    if (m_State != STATE_FOCUS) {
        FocusOn(position);
        return;
    }
    AssignVec(m_FocusTarget, *position);
    m_NextTransition = 0;
    const nn::math::VEC3* player = PlayerGetPositionForCamera();
    if (player != NULL) {
        nn::math::VEC3 p = *player;
        p.y += 32.0f;
        m_RotationOffset = CalcRotationOffset(&p);
        if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) &&
            !stage::IsKind(stage::KIND_HOUSE_OR_GALLERY, stage::GetCurrent())) {
            nn::math::VEC3 middle = Midpoint(&p, &m_FocusTarget);
            Setting setting;
            CalcFollowSetting(&p, &setting, &middle, NULL);
            if (IsOutsideRoom(&setting, &middle)) {
                FlipRotationOffset();
            }
        }
    }
    m_Transition = m_NextTransition;
    m_TransitionTime = 0.0f;
    m_From.position = m_Position;
    m_From.offset = m_Offset;
    m_From.rotation[0] = m_Rotation[0];
    m_From.rotation[1] = m_Rotation[1];
    m_From.distance = m_Distance;
    m_IsFocusChanged = true;
}

// 0x001A4D3C (name is ours)
void CameraGame::UpdateStateUnknown15()
{
    GetPlayerTarget(&m_To.position);
}

// 0x001A4D84 (name is ours)
void CameraGame::UpdateStateUnknown8()
{
    nn::math::VEC3 p = CopyVec(m_To.position);
    GetPlayerTarget(&p);
    ClampXZ(&p);
    Follow(&p);
}

// 0x001A4DF0 (name is ours)
void CameraGame::UpdateStateUnknown14()
{
    if (m_Transition == -1) {
        EndState();
    }
}

// 0x001A4E0C (name is ours)
void CameraGame::UpdateStateUnknown17()
{
    // empty (in the original too)
}

// 0x001A4E10 (name is ours)
void CameraGame::UpdateStateUnknown13()
{
    GetPlayerTarget(&m_To.position);
}

// 0x001A4E58 (name is ours)
void CameraGame::GetSetting(Setting* out, u8 index, const u16* rotation)
{
    *out = *camera::GetSetting(index);
    if (rotation == NULL) {
        out->rotation[1] = GetIndexAngle(m_RotationIndex);
    } else {
        out->rotation[1] = *rotation;
    }
}

// 0x001A4EBC (name is ours)
nn::math::VEC3 CameraGame::Midpoint(const nn::math::VEC3* a, const nn::math::VEC3* b)
{
    return nn::math::VEC3((a->x + b->x) * 0.5f, (a->y + b->y) * 0.5f, (a->z + b->z) * 0.5f);
}

// 0x001A4F24 (name is ours)
void CameraGame::BeginStateUnknown15()
{
    SetSetting(camera::GetSetting(25), m_NextTransition);
}

// 0x001A4F50 (name is ours)
void CameraGame::BeginStateUnknown8()
{
    SetSetting(camera::GetSetting(17), m_NextTransition);
    m_ReturnState = STATE_UNKNOWN_8;
}

// 0x001A4F84 (name is ours)
void CameraGame::BeginStateUnknown14()
{
    SetSetting(camera::GetSetting(55), m_NextTransition);
    GetPlayerTarget(&m_To.position);
}

// 0x001A4FF0 (name is ours)
void CameraGame::BeginStateUnknown17()
{
    BeginTurn(this, s_TurnAngle17);
}

// 0x001A5160 (name is ours)
void CameraGame::BeginStateUnknown13()
{
    m_IsFadeDown = true;
    if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        SetSetting(camera::GetSetting(97), m_NextTransition);
    } else {
        SetSetting(camera::GetSetting(18), m_NextTransition);
    }
}

// 0x001A51C4 (name is ours)
f32 CameraGame::UpdateTransition()
{
    if (m_Transition != -1) {
        const Transition* transition = camera::GetTransition(m_Transition);
        if (m_TransitionTime <= transition->frames) {
            f32 ratio = GetEasedRatio(m_TransitionTime, transition->start, transition->frames, transition->accel,
                                   transition->decel);
            m_Position = m_From.position + (m_To.position - m_From.position) * ratio;
            m_Offset = m_From.offset + (m_To.offset - m_From.offset) * ratio;
            m_Distance = m_From.distance + (m_To.distance - m_From.distance) * ratio;
            m_Rotation[0] = m_From.rotation[0] + static_cast<s16>(static_cast<s32>(
                                static_cast<f32>(static_cast<s16>(m_To.rotation[0] - m_From.rotation[0])) * ratio));
            m_Rotation[1] = m_From.rotation[1] + static_cast<s16>(static_cast<s32>(
                                static_cast<f32>(static_cast<s16>(m_To.rotation[1] - m_From.rotation[1])) * ratio));
            m_TransitionTime += 1.0f;
            return ratio;
        }
    }
    m_Position = m_To.position;
    m_Offset = m_To.offset;
    m_Rotation[0] = m_To.rotation[0];
    m_Rotation[1] = m_To.rotation[1];
    m_Distance = m_To.distance;
    m_Transition = -1;
    return 1.0f;
}

// 0x001A5434 (name is ours)
void CameraGame::ClampXZ(nn::math::VEC3* position)
{
    if (m_FieldMaxX > 0.0f) {
        if (m_FieldMaxX - m_FieldMinX <= s_ClampXZMarginX * 2.0f) {
            position->x = (m_FieldMinX + m_FieldMaxX) * 0.5f;
        } else if (m_FieldMinX + s_ClampXZMarginX > position->x) {
            position->x = m_FieldMinX + s_ClampXZMarginX;
        } else if (position->x > m_FieldMaxX - s_ClampXZMarginX) {
            position->x = m_FieldMaxX - s_ClampXZMarginX;
        }
    }
    if (m_FieldMaxZ > 0.0f) {
        if (m_FieldMaxZ - m_FieldMinZ <= s_ClampXZFront + s_ClampXZBack) {
            position->z = (m_FieldMinZ + m_FieldMaxZ) * 0.5f;
        } else if (m_FieldMinZ + s_ClampXZBack > position->z) {
            position->z = m_FieldMinZ + s_ClampXZBack;
        } else if (position->z > m_FieldMaxZ - s_ClampXZFront) {
            position->z = m_FieldMaxZ - s_ClampXZFront;
        }
    }
}

// 0x001A552C (name is ours)
void CameraGame::UpdateStateUnknown16()
{
    // empty (in the original too)
}

// 0x001A5530 (name is ours)
f32 CameraGame::GetUnknown2()
{
    return 32.0f;
}

// 0x001A553C (name is ours)
void CameraGame::BeginStateUnknown16()
{
    nn::math::VEC3 p((m_RoomMin.x + m_RoomMax.x) * 0.5f, m_FloorY + 32.0f, (m_RoomMin.y + m_RoomMax.y) * 0.5f);
    const nn::math::VEC3* player = PlayerGetPositionForCamera();
    if (player != NULL) {
        f32 d = player->z - m_RoomMax.y;
        if (d > 0.0f) {
            p.z += d;
        }
    }
    Setting setting;
    GetSetting(&setting, (m_RoomMax.y - m_RoomMin.y) / FdInfo::UNIT_WORLD_SIZE_ZF > 6.0f ? 13 : 14, NULL);
    SetSetting(&setting, m_NextTransition);
    f32 k = std::fabs(static_cast<f32>(static_cast<s16>(m_To.rotation[1])) * (-1.0f / 32768.0f));
    if (k > 1.0f) {
        k = 1.0f;
    }
    nn::math::VEC3 d((m_FieldMinX + m_FieldMaxX) * 0.5f - p.x, p.y - p.y,
                     (m_FieldMaxZ - FdInfo::UNIT_WORLD_SIZE_ZF * 2.0f) - p.z);
    p = p + d * k;
    AssignVec(m_To.position, p);
}

// 0x001A56FC (name is ours)
void CameraGame::EndState()
{
    ChangeState(m_ReturnState, 0);
    for (s32 i = 0; i < 2; i++) {
        u8 bit = 1 << i;
        if (m_MixFlags & bit) {
            u8 mix;
            if (i == 1) {
                mix = audio::bgm::TrackMixer::MIX_UNKNOWN_39;
            } else {
                mix = audio::bgm::TrackMixer::MIX_UNKNOWN_43;
            }
            audio::bgm::GetTrackMixer()->RemoveMix(mix);
            m_MixFlags &= ~bit;
        }
    }
}

// 0x001A5774 (name is ours)
void CameraGame::StartState12()
{
    m_NextState = STATE_UNKNOWN_12;
    m_NextTransition = 0;
}

// 0x001A5788 (name is ours)
void CameraGame::StartState25()
{
    if (stage::GetCurrent() == stage::NAME_CHIP_TUTORIAL ||
        (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) &&
         stage::IsKind(stage::KIND_HOUSE_OR_GALLERY, stage::GetCurrent()))) {
        m_NextState = STATE_MANUAL_OVERVIEW;
        m_NextTransition = 0;
    }
}

// 0x001A57E0 (name is ours)
void CameraGame::ChangeState(u8 state, s8 transition)
{
    m_NextState = state;
    m_NextTransition = transition;
}

// 0x001A57EC (name is ours)
void CameraGame::StartState24(const nn::math::VEC3* position)
{
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) &&
        stage::IsKind(stage::KIND_HOUSE_OR_GALLERY, stage::GetCurrent())) {
        AssignVec(m_FocusTarget, *position);
        ChangeState(STATE_TURN_TO, 21);
    }
}

// 0x001A5854 (name is ours)
bool CameraGame::SetRoomDirection(u8 direction)
{
    switch (stage::GetCurrent()) {
    case stage::NAME_MUSEUM_FISH_1:
    case stage::NAME_MUSEUM_INSECT_2:
        if (direction > 3) {
            return false;
        }
        break;
    case stage::NAME_MUSEUM_FISH_2:
    case stage::NAME_MUSEUM_INSECT_1:
        if (static_cast<u32>(direction - 1) < 8) {
            return false;
        }
        break;
    default:
        break;
    }
    m_RotationIndex = direction;
    return true;
}

// 0x001A58B8 (name is ours)
void CameraGame::SetDepthLine()
{
    m_DepthLine = m_To.position + m_To.offset;
    m_DepthRotation = static_cast<s16>(-m_To.rotation[1]);
    f32 margin = s_ClampXMargin + 1.5f;
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent())) {
        // (the original compares with the largest z of the field, not x)
        if (m_DepthLine.x <= m_FieldMinX + margin || !(m_DepthLine.x < m_FieldMaxZ - margin)) {
            m_DepthLine.z -= 5.0f;
        }
    }
}

// 0x001A5988 (name is ours)
void CameraGame::FocusOnImmediate(const nn::math::VEC3* position)
{
    if (m_State != STATE_FOCUS) {
        f32 limit = GetFocusLimit();
        if (GetDistanceTo(position) > limit) {
            return;
        }
        AssignVec(m_FocusTarget, *position);
        ChangeState(STATE_FOCUS, -1);
        BeginStateFocus();
    } else {
        AssignVec(m_FocusTarget, *position);
        m_NextTransition = -1;
        const nn::math::VEC3* player = PlayerGetPositionForCamera();
        if (player != NULL) {
            nn::math::VEC3 p = *player;
            p.y += 32.0f;
            m_RotationOffset = CalcRotationOffset(&p);
            nn::math::VEC3 middle = Midpoint(&p, &m_FocusTarget);
            AssignVec(m_To.position, middle);
            Setting setting;
            CalcFollowSetting(&p, &setting, &m_To.position, NULL);
            if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent()) &&
                !stage::IsKind(stage::KIND_HOUSE_OR_GALLERY, stage::GetCurrent()) &&
                IsOutsideRoom(&setting, &m_To.position)) {
                FlipRotationOffset();
                AssignVec(m_To.position, middle);
                CalcFollowSetting(&p, &setting, &m_To.position, NULL);
            }
            SetTarget(&setting);
        }
    }
    m_Position = m_To.position;
    m_Offset = m_To.offset;
    m_Rotation[0] = m_To.rotation[0];
    m_Rotation[1] = m_To.rotation[1];
    m_Distance = m_To.distance;
    m_Transition = -1;
    m_IsDepthTestOn = true;
    SetDepthLine();
    UpdateEye();
}

// 0x001A5BE4 (name is ours)
void CameraGame::UpdateStateCampPan()
{
    if (!m_IsCampStarted && !PlayerIsExitConnectionWalk(netgame::PLAYER_NO_MAX)) {
        return;
    }
    m_IsCampStarted = true;
    if (!PlayerIsExitConnectionWalk(netgame::PLAYER_NO_MAX)) {
        return;
    }
    nn::math::VEC3 position = m_To.position;
    if (std::fabs(position.x - m_CampTargetX) < 16.0f) {
        ssys::ma::ChaseScale(&m_CampSpeed, 0.1f, 0.2f, 0.3f, 0.05f);
    } else {
        ssys::ma::Chase(&m_CampSpeed, 2.2f, 0.25f);
    }
    bool isDone = false;
    if (stage::GetCurrent() == stage::NAME_AUTO_CAMP_R) {
        position.x = position.x + m_CampSpeed;
        if (position.x > m_CampTargetX) {
            position.x = m_CampTargetX;
            isDone = true;
        }
    } else {
        position.x = position.x - m_CampSpeed;
        if (m_CampTargetX > position.x) {
            position.x = m_CampTargetX;
            isDone = true;
        }
    }
    m_To.position.x = position.x;
    m_To.position.y = position.y;
    m_To.position.z = position.z;
    if (isDone) {
        m_NextState = STATE_DEFAULT;
        m_NextTransition = 23;
    }
}

// 0x001A5D0C (name is ours)
void CameraGame::UpdateStateCampScroll()
{
    nn::math::VEC3 p = CopyVec(m_To.position);
    GetPlayerTarget(&p);
    f32 playerX = p.x;
    ClampToField(&p);
    AssignVec(m_To.position, p);
    if (m_IsCampRevealed) {
        return;
    }
    // 0x00951898 (guard 0x00951894)
    static f32 s_RevealWidth = FdInfo::UNIT_WORLD_SIZE_HALF_XF;
    if (m_To.position.x > m_CampStartX + 2.0f) {
        m_IsCampRevealed = true;
        m_FieldMinX -= s_RevealWidth;
        return;
    }
    if (m_CampPlayerX > playerX) {
        f32 d = m_CampPlayerX - playerX;
        if (d >= s_RevealWidth) {
            d = s_RevealWidth;
            m_IsCampRevealed = true;
        }
        f32 minX = m_FieldMinX;
        m_FieldMinX = m_RoomMin.x - d;
        if (m_FieldMinX <= minX) {
            minX = m_FieldMinX;
        }
        m_FieldMinX = minX;
        ClampToField(&p);
        AssignVec(m_To.position, p);
    }
}

// 0x001A5E8C (name is ours)
void CameraGame::UpdateStateUnknown21()
{
    nn::math::VEC3 p = CopyVec(m_To.position);
    GetPlayerTarget(&p);
    ClampXZ(&p);
    Follow(&p);
    m_NextState = STATE_UNKNOWN_8;
    m_NextTransition = 15;
}

// 0x001A5F08 (name is ours)
void CameraGame::UpdateStateUnknown11()
{
    nn::math::VEC3 p = CopyVec(m_To.position);
    GetPlayerTarget(&p);
    ClampWide(&p);
    Follow(&p);
}

// 0x001A5F74 (name is ours)
void CameraGame::UpdateStateTitleFlight()
{
    nn::math::VEC3 target = m_TitleTarget;
    ssys::ma::Chase(&m_TitleSpeed, 2.0f, 0.01f);
    math::ChaseScale(&m_To.position, &target, 1.0f / 32.0f, m_TitleSpeed, 0.002f);
    nn::math::VEC3 d = m_To.position - target;
    if (std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z) < 0.002f) {
        if (m_TitleTimer != 0) {
            m_TitleTimer--;
            if (m_TitleTimer != 0) {
                return;
            }
        }
        nn::math::VEC3 position;
        do {
            if (ssys::ma::Chase(&m_TitlePoint, 24, 1)) {
                m_TitlePoint = 0;
            }
        } while (!GetStructureUnitPosition(&position, s_TitleFlightPoints[m_TitlePoint].structure));
        position = position + s_TitleFlightPoints[m_TitlePoint].offset;
        m_TitleTarget = position;
        m_TitleSpeed = 0.0f;
        m_TitleTimer = 120;
    }
}

// 0x001A60E0 (name is ours)
void CameraGame::SkipTransition()
{
    if (m_Transition == -1) {
        m_NextTransition = -1;
        return;
    }
    m_Position = m_To.position;
    m_Offset = m_To.offset;
    m_Rotation[0] = m_To.rotation[0];
    m_Rotation[1] = m_To.rotation[1];
    m_Distance = m_To.distance;
    m_Transition = -1;
    bool isDepthTest;
    if (m_State == STATE_TARGET || m_State == STATE_SETTING_AT) {
        isDepthTest = m_DepthFlag != 0;
    } else {
        isDepthTest = (DEPTH_TEST_STATES & (1 << m_State)) != 0;
    }
    if (isDepthTest) {
        m_IsDepthTestOn = true;
        SetDepthLine();
    }
    UpdateEye();
}

// 0x001A61A4 (name is ours)
void CameraGame::BeginStateCampPan()
{
    SetSetting(camera::GetSetting(102), m_NextTransition);
    m_ReturnState = STATE_DEFAULT;
    nn::math::VEC3 position = CopyVec(m_To.position);
    const f32 campOffset = 16.0f;
    if (stage::GetCurrent() == stage::NAME_AUTO_CAMP_R) {
        m_CampTargetX = position.x + campOffset;
        m_To.position.x = position.x - 90.0f;
    } else {
        m_CampTargetX = position.x - campOffset;
        m_To.position.x = position.x + 90.0f;
    }
    // through a pointer: the y and z stores then stay before the store of the speed
    nn::math::VEC3_* to = &m_To.position;
    to->y = position.y;
    to->z = position.z;
    m_CampSpeed = 0.0f;
    m_IsCampStarted = false;
}

// 0x001A6230 (name is ours)
void CameraGame::BeginStateCampScroll()
{
    m_ReturnState = STATE_CAMP_SCROLL;
    m_pSetRotation = s_IndexFuncs[0];
    m_pSetZoom = s_IndexFuncs[1];
    Setting setting;
    GetSetting(&setting, m_pZoomSettings[m_ZoomIndex >= 3 ? 1 : m_ZoomIndex], NULL);
    SetSetting(&setting, m_NextTransition);
    const nn::math::VEC3 from = CopyVec(m_To.position);
    nn::math::VEC3 p = from;
    GetPlayerTarget(&p);
    m_CampPlayerX = p.x;
    ClampToField(&p);
    AssignVec(m_To.position, p);
    m_CampStartX = m_To.position.x;
    m_IsCampRevealed = false;
}

// 0x001A6324 (name is ours)
void CameraGame::BeginStateUnknown21()
{
    SetSetting(camera::GetSetting(86), m_NextTransition);
    m_ReturnState = STATE_UNKNOWN_8;
}

// 0x001A6358 (name is ours)
void CameraGame::BeginStateUnknown11()
{
    SetSetting(camera::GetSetting(63), m_NextTransition);
    m_ReturnState = STATE_UNKNOWN_11;
}

// 0x001A638C (name is ours)
void CameraGame::BeginStateTitleFlight()
{
    m_TitleTarget = m_Position;
    m_TitleSpeed = 0.0f;
    m_TitleTimer = 120;
    ClampX(&m_Position);
    AssignVec(m_To.position, m_Position);
    m_From.position = m_Position;
    SetSetting(camera::GetSetting(0), -1);
}

// 0x001A641C (name is ours)
void CameraGame::ClampWide(nn::math::VEC3* position)
{
    if (m_FieldMaxX > 0.0f) {
        if (m_FieldMaxX - m_FieldMinX <= 320.0f) {
            position->x = (m_FieldMinX + m_FieldMaxX) * 0.5f;
        } else if (position->x < m_FieldMinX + 160.0f) {
            position->x = m_FieldMinX + 160.0f;
        } else if (position->x > m_FieldMaxX - 160.0f) {
            position->x = m_FieldMaxX - 160.0f;
        }
    }
    ClampAxis(&position->z, m_FieldMinZ, m_FieldMaxZ, s_ClampWideFront, s_ClampWideBack);
}

// 0x001A6510 (name is ours)
void CameraGame::StartState17()
{
    if (m_State == STATE_FOCUS && stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        m_NextState = STATE_UNKNOWN_17;
        m_NextTransition = 4;
    }
}

// 0x001A6550 (name is ours)
void CameraGame::StartState13()
{
    ChangeState(STATE_UNKNOWN_13, 2);
    StartMix(2);
}

// 0x001A6594 (name is ours)
void CameraGame::EndState26()
{
    if (m_State == STATE_CAMP_PAN) {
        m_NextState = STATE_DEFAULT;
        m_NextTransition = 23;
    }
}

// 0x001A65B4 (name is ours)
void CameraGame::FocusOnWith(const nn::math::VEC3* position, const nn::math::VEC3* other)
{
    f32 limit = GetFocusLimit();
    if (GetDistanceTo(position) > limit) {
        return;
    }
    m_FocusKind = 1;
    if (m_State == STATE_FOCUS) {
        FocusOnUpdate(position);
        return;
    }
    if (other != NULL &&
        (stage::GetCurrent() == stage::NAME_AUTO_CAMP_L || stage::GetCurrent() == stage::NAME_AUTO_CAMP_R)) {
        m_FocusTarget = nn::math::VEC3(other->x, other->y + 32.0f, other->z);
        const nn::math::VEC3* player = PlayerGetPositionForCamera();
        f32 playerX = limit;
        if (player != NULL) {
            playerX = player->x;
        }
        if (position->x < playerX) {
            m_FocusTarget.x -= (playerX - position->x) * 1.2f;
        }
    } else {
        AssignVec(m_FocusTarget, *position);
    }
    ChangeState(STATE_FOCUS, 0);
}

// 0x001A66F0 (name is ours)
void CameraGame::StartState16()
{
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        m_NextState = STATE_UNKNOWN_16;
        m_NextTransition = 0;
    }
}

// 0x001A6724 (name is ours)
void CameraGame::FlipRotationOffset()
{
    s32 angle = m_FocusAngle < 0 ? -m_FocusAngle : m_FocusAngle;
    if (angle >= 0xAAA) {
        m_RotationOffset = 0;
    } else {
        m_RotationOffset = m_RotationOffset >= 0 ? -0x1555 : 0x1555;
    }
}

// 0x001A6764 (name is ours)
void CameraGame::Follow(const nn::math::VEC3* p)
{
    nn::math::VEC3 d = *p - m_To.position;
    f32 length = std::sqrt(d.x * d.x + d.y * d.y + d.z * d.z) - 16.0f;
    if (length > 0.0f && ssys::ma::Normalize(&d)) {
        m_To.position = m_To.position + d * length;
    }
}

// 0x001A6840 (name is ours)
void CameraGame::SetTargetPosition(const nn::math::VEC3* position)
{
    if (m_State == STATE_SETTING_AT) {
        AssignVec(m_To.position, *position);
    }
}

// 0x001A6868 (name is ours)
void CameraGame::PushFromRoomEdge(nn::math::VEC3* out, f32* value, bool isClamped, f32 eye, f32 max, f32 min)
{
    // 0x00951890 (guard 0x0095188C)
    static f32 s_EdgeMargin = s_ZoomDistances[0] + 3.0f;
    if (!(eye > min) || !(eye < max)) {
        return;
    }
    f32 lo = min + s_EdgeMargin;
    f32 hi = max - s_EdgeMargin;
    f32 d = 0.0f;
    if (*value < lo) {
        if (isClamped) {
            *value = lo;
            return;
        }
        if (*value < min) {
            d = std::fabs(*value - min);
        }
    } else {
        if (!(*value > hi)) {
            return;
        }
        if (isClamped) {
            *value = hi;
            return;
        }
        if (*value > max) {
            d = std::fabs(*value - max);
        }
    }
    u16 rotation = m_To.rotation[1];
    out->x += d * nn::math::SinIdx(rotation);
    out->z += d * nn::math::CosIdx(rotation);
}

// 0x001A69A0 (name is ours)
void CameraGame::StartTitleFlight(bool isPlaced)
{
    bool isFound = false;
    nn::math::VEC3 position;
    m_TitlePoint = static_cast<s16>(GetRandom(24));
    if (GetStructureUnitPosition(&position, s_TitleFlightPoints[m_TitlePoint].structure)) {
        isFound = true;
    } else {
        // (the loop does not stop at the first structure that is found)
        for (s32 i = 0; i < 24; i++) {
            m_TitlePoint = static_cast<s16>(i);
            if (GetStructureUnitPosition(&position, s_TitleFlightPoints[m_TitlePoint].structure)) {
                isFound = true;
            }
        }
    }
    if (isPlaced) {
        if (isFound) {
            m_Position = position;
            m_Position = m_Position + s_TitleFlightPoints[m_TitlePoint].offset;
        } else {
            m_Position = nn::math::VEC3(1700.0f, 144.0f, 600.0f);
        }
    }
    ChangeState(STATE_TITLE_FLIGHT, -1);
}

// 0x001A6AB4 (name is ours)
bool CameraGame::SetRotationIndex(u8 index)
{
    m_RotationIndex = index;
    return true;
}

// 0x001A6AC0 (name is ours)
bool CameraGame::SetZoomIndex(u8 index)
{
    m_ZoomIndex = index;
    return true;
}

// 0x001A6ACC (name is ours)
void CameraGame::SetSettingFixed(u8 depthFlag)
{
    m_DepthFlag = depthFlag;
    m_IsSettingFixed = true;
    if (m_State != STATE_SETTING_AT) {
        ChangeState(STATE_SETTING_AT, -1);
    } else {
        m_NextTransition = -1;
        BeginStateSettingAt();
    }
}

// 0x001A6B58 (name is ours)
s32 CameraGame::GetUnknown100()
{
    return 100;
}

// 0x001A6B60 (name is ours)
void CameraGame::FocusOn2(const nn::math::VEC3* position)
{
    f32 limit = GetFocusLimit();
    if (GetDistanceTo(position) > limit) {
        return;
    }
    m_FocusKind = 2;
    AssignVec(m_FocusTarget, *position);
    ChangeState(STATE_FOCUS, 0);
}

// 0x001A6BD8 (name is ours)
void CameraGame::Draw()
{
    // empty (in the original too)
}

namespace {
// the frames left of the transition (or of the next one; 0 without one)
inline u32 CalcTransitionFramesLeft(const CameraGame* camera)
{
    f32 frames;
    if (camera->m_Transition != -1) {
        frames = camera::GetTransition(camera->m_Transition)->frames - camera->m_TransitionTime;
    } else if (camera->m_NextTransition != -1) {
        frames = camera::GetTransition(camera->m_NextTransition)->frames;
    } else {
        return 0;
    }
    return frames > 0.0f ? static_cast<u32>(frames) : 0;
}
} // namespace

// 0x001A6BDC (name is ours)
void CameraGame::Update()
{
    if (m_NextState != m_State) {
        m_PrevState = m_State;
        m_State = m_NextState;
        m_IsFadeDown = false;
        (this->*s_States[m_State].begin)();
        if (m_State != STATE_TARGET) {
            m_pTarget = NULL;
        }
        if (stage::HasWorldCurve(stage::GetCurrent()) && stage::GetCurrent() != stage::NAME_DOWNTOWN) {
            SoundMgr::SSetFade(m_IsFadeDown, CalcTransitionFramesLeft(this));
        }
    }
    (this->*s_States[m_State].update)();
    f32 ratio = UpdateTransition();
    s8 isDepthTest;
    if (m_State == STATE_TARGET || m_State == STATE_SETTING_AT) {
        isDepthTest = static_cast<s8>(m_DepthFlag);
    } else {
        isDepthTest = (DEPTH_TEST_STATES & (1 << m_State)) != 0;
    }
    if (static_cast<s8>(m_IsDepthTestOn) != isDepthTest && ratio > 0.5f) {
        m_IsDepthTestOn = isDepthTest;
        if (isDepthTest) {
            SetDepthLine();
        }
    }
    UpdateEye();
    if (m_State == STATE_FOLLOW_NPC || m_State == STATE_TITLE_FLIGHT) {
        SoundMgr::SSetSeaListenerPos(&m_Target);
    }
}

namespace {
// (the constructor) the rectangle of an outdoor field in units of the whole field / in blocks
inline void SetFieldRectUnits(CameraGame* camera, Field* field)
{
    s32 maxX = field->GetBlockWidth() * 16 - 1;
    s32 maxZ = field->GetBlockHeight() * 16 - 1;
    nn::math::VEC3 position;
    FdInfo::ToCenterWorld(&position, 0, 0);
    camera->m_FieldMinX = position.x;
    camera->m_FieldMinZ = position.z;
    FdInfo::ToCenterWorld(&position, maxX, maxZ);
    camera->m_FieldMaxX = position.x;
    camera->m_FieldMaxZ = position.z;
}

inline void SetFieldRectBlocks(CameraGame* camera, s32 minX, s32 minZ, s32 maxX, s32 maxZ)
{
    nn::math::VEC3 position;
    FdInfo::ToCenterWorld(&position, minX, minZ, 0, 0);
    camera->m_FieldMinX = position.x;
    camera->m_FieldMinZ = position.z;
    FdInfo::ToCenterWorld(&position, maxX, maxZ, 15, 15);
    camera->m_FieldMaxX = position.x;
    camera->m_FieldMaxZ = position.z;
}
} // namespace

// 0x001A6E04 (name is ours)
CameraGame::CameraGame()
    : m_TitleTimer(0), m_TitlePoint(0), m_TitleSpeed(0.0f), m_NextState(STATE_DEFAULT), m_SettingIndex(0),
      m_Transition(-1), m_NextTransition(-1), m_pTarget(NULL), m_pZoomSettings(NULL),
      m_pSetRotation(s_IndexFuncs[3]), m_pSetZoom(s_IndexFuncs[4]), m_pZoomDistances(NULL),
      m_TransitionTime(0.0f), m_FieldMinX(0.0f), m_FieldMaxX(0.0f), m_FieldMinZ(0.0f), m_FieldMaxZ(0.0f),
      m_FloorY(0.0f), m_Unknown16C(0.0f), m_LookUpBlend(0.0f), m_FollowRadius(0.0f), m_CampStartX(0.0f),
      m_CampPlayerX(0.0f), m_CampSpeed(0.0f), m_CampTargetX(0.0f), m_RotationIndex(0), m_ZoomIndex(1),
      m_FocusAngle(0), m_RotationOffset(0), m_DepthRotation(0), m_FollowRotationY(0), m_MixFlags(0), m_FocusKind(0),
      m_IsDepthTestOn(false), m_IsState7Held(false), m_Unknown1B6(0), m_State4Flag(0), m_IsFocusChanged(false),
      m_DepthFlag(0), m_IsManualLocked(false), m_IsSettingFixed(false), m_IsFadeDown(false), m_IsCampRevealed(false),
      m_IsCampStarted(false)
{
    s_pInstance = this;

    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        SetupRoomRect();
        if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent())) {
            m_FloorY = Func6FB64C();
        } else {
            const nn::math::VEC3* position = PlayerGetMapPosition(netgame::PLAYER_NO_MY_NO, true);
            if (position != NULL) {
                m_FloorY = position->y;
            }
        }
        m_RoomCorner = m_RoomMin;
    } else {
        CameraFieldRect rect;
        if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
            rect = GetGardenPlus()->data.townData.townMap.oceanSide != 0 ? FIELD_RECT_SKIP_FIRST_COLUMN
                                                                         : FIELD_RECT_SKIP_LAST_COLUMN;
        } else if (stage::IsKind(stage::KIND_DOWNTOWN, stage::GetCurrent())) {
            rect = FIELD_RECT_ALL;
        } else if (stage::IsKind(stage::KIND_EXHIBITION, stage::GetCurrent())) {
            rect = FIELD_RECT_INNER;
        } else if (stage::IsKind(stage::KIND_ISLAND, stage::GetCurrent())) {
            rect = FIELD_RECT_ALL;
        } else if (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())) {
            TourData* tour = TourData::s_pInstance;
            if (tour->m_State == 0) {
                rect = tour->m_OceanSide != 0 ? FIELD_RECT_SKIP_FIRST_COLUMN : FIELD_RECT_SKIP_LAST_COLUMN;
            } else if (tour->m_State == 1) {
                rect = FIELD_RECT_SKIP_BOTH_COLUMNS;
            } else {
                rect = FIELD_RECT_ALL;
            }
        } else {
            rect = FIELD_RECT_NONE;
        }

        Field* field = FdInfo::GetCurrentField();
        bool isSet = false;
        if (field != NULL) {
            isSet = true;
            switch (rect) {
            case FIELD_RECT_SKIP_FIRST_COLUMN:
                if (Func6FA888()) {
                    SetFieldRectUnits(this, field);
                } else {
                    SetFieldRectBlocks(this, 1, 0, field->GetBlockWidth() - 1, field->GetBlockHeight() - 1);
                }
                break;
            case FIELD_RECT_SKIP_LAST_COLUMN:
                if (Func6FA888()) {
                    SetFieldRectUnits(this, field);
                } else {
                    SetFieldRectBlocks(this, 0, 0, field->GetBlockWidth() - 2, field->GetBlockHeight() - 1);
                }
                break;
            case FIELD_RECT_SKIP_BOTH_COLUMNS:
                SetFieldRectBlocks(this, 1, 0, field->GetBlockWidth() - 2, field->GetBlockHeight() - 1);
                break;
            case FIELD_RECT_ALL:
                SetFieldRectBlocks(this, 0, 0, field->GetBlockWidth() - 1, field->GetBlockHeight() - 1);
                break;
            case FIELD_RECT_INNER:
                SetFieldRectBlocks(this, 1, 1, field->GetBlockWidth() - 2, field->GetBlockHeight() - 2);
                break;
            default:
                isSet = false;
                break;
            }
        }
        if (!isSet) {
            m_FieldMaxZ = 0.0f;
            m_FieldMinZ = 0.0f;
            m_FieldMaxX = 0.0f;
            m_FieldMinX = 0.0f;
        }
    }

    if (stage::GetCurrent() == stage::NAME_MUSEUM_FISH_1) {
        // the L-shaped room: the inner corner five units from the smaller corner
        m_RoomCorner.x = m_RoomMin.x + FdInfo::UNIT_WORLD_SIZE_XF * 5.0f;
        m_RoomCorner.y = m_RoomMin.y + FdInfo::UNIT_WORLD_SIZE_ZF * 5.0f;
        m_WallFader.m_Ceiling.lineX = m_RoomCorner.x;
        m_WallFader.m_Ceiling.lineZ = m_RoomCorner.y;
    }

    m_pZoomSettings = s_ZoomSettings[0];
    m_pZoomDistances = s_ZoomDistances;
    if (stage::GetCurrent() == stage::NAME_GALLERY) {
        m_pZoomSettings = s_ZoomSettings[1];
    } else if (stage::IsKind(stage::KIND_MUSEUM, stage::GetCurrent()) &&
               stage::IsKind(stage::KIND_HOUSE_OR_GALLERY, stage::GetCurrent())) {
        switch (stage::GetCurrent()) {
        case stage::NAME_MUSEUM_FISH_0:
        case stage::NAME_MUSEUM_FISH_1:
        case stage::NAME_MUSEUM_FISH_2:
        case stage::NAME_MUSEUM_INSECT_0:
        case stage::NAME_MUSEUM_INSECT_1:
        case stage::NAME_MUSEUM_INSECT_2:
            m_pZoomSettings = s_ZoomSettings[2];
            m_pZoomDistances = s_MuseumZoomDistances;
            break;
        case stage::NAME_MUSEUM_FOSSIL_0:
        case stage::NAME_MUSEUM_FOSSIL_1:
        case stage::NAME_MUSEUM_FOSSIL_2:
        case stage::NAME_MUSEUM_PICTURE_0:
        case stage::NAME_MUSEUM_PICTURE_1:
            m_pZoomSettings = s_ZoomSettings[3];
            break;
        case stage::NAME_MUSEUM_SHOWROOM_1:
        case stage::NAME_MUSEUM_SHOWROOM_2:
        case stage::NAME_MUSEUM_SHOWROOM_3:
        case stage::NAME_MUSEUM_SHOWROOM_4:
            m_pZoomSettings = s_ZoomSettings[0];
            break;
        default:
            m_pZoomSettings = s_ZoomSettings[2];
            break;
        }
    }

    bool isFromCamp = false;
    bool isDream = false;
    bool isVillage = false;
    GetPlayerTarget(&m_To.position);
    stage::Name current = stage::GetCurrent();
    if (PlayerGetArrivalType() != PLAYER_ARRIVAL_NONE) {
        m_SettingPosition = m_To.position;
        m_SettingIndex = PlayerGetArrivalType() == PLAYER_ARRIVAL_DOWNTOWN ? 59 : 52;
        m_NextState = STATE_SETTING_AT;
        m_NextTransition = -1;
    } else if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetPrevious()) && current == stage::NAME_VILLAGE &&
               !demo::CheckOrder(demo::ORDER_9, false)) {
        isFromCamp = true;
        m_SettingPosition = m_To.position;
        m_SettingIndex = 106;
        m_NextState = STATE_SETTING_AT;
        m_NextTransition = -1;
    } else if (current == stage::NAME_DOWNTOWN) {
        m_NextState = stage::GetPrevious() == stage::NAME_VILLAGE ? STATE_UNKNOWN_21 : STATE_UNKNOWN_8;
        m_NextTransition = -1;
    } else if ((current == stage::NAME_AUTO_CAMP_L || current == stage::NAME_AUTO_CAMP_R) &&
               stage::GetPrevious() == stage::NAME_VILLAGE) {
        m_NextState = STATE_CAMP_PAN;
        m_NextTransition = -1;
    } else if (current == stage::NAME_CAMPING_CAR_A || current == stage::NAME_CAMPING_CAR_B) {
        m_NextState = STATE_CAMP_SCROLL;
        m_NextTransition = -1;
    } else if (stage::IsKind(stage::KIND_MUSEUM, current) && stage::IsKind(stage::KIND_HOUSE_OR_GALLERY, current)) {
        m_NextState = STATE_MANUAL;
        m_NextTransition = -1;
    } else if (current == stage::NAME_CLUB444 || current == stage::NAME_CLUB444_DJKK) {
        m_NextState = STATE_UNKNOWN_10;
        m_NextTransition = -1;
    } else if (current == stage::NAME_TITLE) {
        u32 id = s_TitleNpcId + 1;
        AcNpc* npc;
        if (BsNpcMgr::s_pInstance != NULL && (npc = Func7670B8(BsNpcMgr::s_pInstance, &id)) != NULL &&
            id != s_TitleNpcId && npc->m_Action.m_State != 27) {
            m_Npc.Clear();
            m_Npc.Set(npc);
            s_TitleNpcId = id;
            m_NextState = STATE_FOLLOW_NPC;
            m_NextTransition = -1;
        } else {
            StartTitleFlight(true);
        }
    } else if (current == stage::NAME_EXHIBITION_ENTRANCE) {
        m_NextState = STATE_UNKNOWN_11;
        m_NextTransition = -1;
    } else if (current == stage::NAME_PHOTO_BOX) {
        m_SettingPosition = m_To.position;
        m_SettingIndex = 26;
        m_NextState = STATE_SETTING_AT;
        m_NextTransition = -1;
    } else if (current == stage::NAME_DREAM) {
        if (g_Unknown94EDD0) {
            isDream = true;
            m_To.position.y -= 32.0f;
            m_SettingPosition = m_To.position;
            m_SettingIndex = 74;
            m_NextState = STATE_SETTING_AT;
            m_NextTransition = -1;
        }
    } else if (current == stage::NAME_VILLAGE) {
        if (g_Unknown94EDD1) {
            isVillage = true;
            m_To.position.y -= 32.0f;
            m_SettingPosition = m_To.position;
            m_SettingIndex = 76;
            m_NextState = STATE_SETTING_AT;
            m_NextTransition = -1;
        }
    } else if (current == stage::NAME_CHIP_TUTORIAL) {
        m_SettingPosition = m_To.position;
        m_SettingPosition.x = (m_FieldMinX + m_FieldMaxX) * 0.5f;
        m_SettingIndex = 4;
        m_NextState = STATE_SETTING_AT;
        m_NextTransition = -1;
    }

    m_PrevState = m_NextState;
    m_State = m_NextState;
    m_ReturnState = STATE_DEFAULT;
    (this->*s_States[m_State].begin)();
    (this->*s_States[m_State].update)();
    m_Position = m_To.position;
    m_Offset = m_To.offset;
    m_Rotation[0] = m_To.rotation[0];
    m_Rotation[1] = m_To.rotation[1];
    m_Distance = m_To.distance;
    m_Transition = -1;
    m_IsManualLocked = false;

    if (PlayerGetArrivalType() != PLAYER_ARRIVAL_NONE) {
        if (PlayerGetArrivalType() == PLAYER_ARRIVAL_DOWNTOWN) {
            m_NextState = m_ReturnState;
            m_NextTransition = 8;
        } else {
            m_NextState = STATE_UNKNOWN_14;
            m_NextTransition = 7;
        }
    } else if (isFromCamp) {
        m_NextState = m_ReturnState;
        m_NextTransition = 25;
    } else if (isDream || isVillage) {
        m_SettingIndex = isDream ? 73 : 75;
        m_SettingPosition = m_To.position;
        m_NextState = STATE_SETTING_AT;
        m_NextTransition = 14;
        m_PrevState = m_State;
        m_State = STATE_SETTING_AT;
        (this->*s_States[STATE_SETTING_AT].begin)();
    }

    UpdateEye();
    if (stage::IsKind(stage::KIND_INDOOR, stage::GetCurrent())) {
        nn::math::VEC2 eye(m_Eye.x, m_Eye.z);
        // (the original passes the larger corner as the first one)
        m_WallFader.InitSideWalls(&eye, &m_RoomMax, &m_RoomMin, static_cast<s16>(m_Rotation[1]));
    }
}

// 0x001A7CEC
// 0x001A7CBC (deleting dtor)
CameraGame::~CameraGame()
{
    s_pInstance = NULL;
}

// 0x0070B450 (name is ours)
const g3d::Camera::PerspectiveParam* CameraGame::InitPerspectiveParam()
{
    ResetPerspectiveParam();
    return CameraGame::GetPerspectiveParam();
}

// 0x0070B488 (name is ours)
const g3d::Camera::PerspectiveParam* CameraGame::GetPerspectiveParam() const
{
    return &s_Param;
}

// 0x0070B2CC (name is ours)
bool CameraGame::IsBeyondDepth(const nn::math::VEC3* position, f32 size) const
{
    f32 half = size * 0.5f;
    if (m_IsDepthTestOn && position->z - half > m_DepthLine.z + s_DepthMargin) {
        return true;
    }
    return false;
}

// 0x0070B318 (name is ours)
f32 CameraGame::GetWallAlpha(const void* /*unused*/, s16 angle) const
{
    if (angle == -0x8000) {
        return m_WallFader.m_Alphas[1].value;
    }
    if (angle == -0x4000) {
        return m_WallFader.m_Alphas[0].value;
    }
    if (angle == 0) {
        return m_WallFader.m_Alphas[3].value;
    }
    if (angle != 0x4000) {
        return 1.0f;
    }
    return m_WallFader.m_Alphas[2].value;
}

// 0x0070B350 (name is ours)
bool CameraGame::IsBeyondDepthRotated(const nn::math::VEC3* position, f32 size) const
{
    if (m_IsDepthTestOn) {
        nn::math::VEC3 d = *position - m_DepthLine;
        if (m_DepthRotation != 0) {
            ssys::ma::RotateY(&d, math::Angle16::Make(static_cast<u16>(m_DepthRotation)));
        }
        if (d.z - size > s_DepthMargin) {
            return true;
        }
    }
    return false;
}

// 0x0070B404 (name is ours)
bool CameraGame::IsWallAlphaLow(const void* /*unused*/, s16 angle) const
{
    f32 value;
    if (angle == -0x8000) {
        value = m_WallFader.m_Alphas[1].value;
    } else if (angle == -0x4000) {
        value = m_WallFader.m_Alphas[0].value;
    } else if (angle == 0) {
        value = m_WallFader.m_Alphas[3].value;
    } else if (angle == 0x4000) {
        value = m_WallFader.m_Alphas[2].value;
    } else {
        value = 1.0f;
    }
    return value < 0.6f;
}

// 0x0070B494 (name is ours)
u32 CameraGame::GetTransitionFramesLeft() const
{
    return CalcTransitionFramesLeft(this);
}

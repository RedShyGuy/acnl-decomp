#include "Camera/camera_Api.h"
#include "ssys/ma/dVec3.h"
#include "Player/dPlayerApi.h"
#include "netgame/dGameFunctions.h"
#include "Sound/sound_Extern.h"
#include "stage/stage_Extern.h"
#include "field/dStrcMap.h"

namespace camera {
namespace {
inline CameraGame* GetGame()
{
    return CameraGame::s_pInstance;
}
} // namespace

// 0x0068F5A8 (name is ours)
bool IsBeyondDepthRotated(const ssys::ma::Vec3* position, f32 size)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        return game->IsBeyondDepthRotated(position, size);
    }
    return false;
}

// 0x0068F5C8 (name is ours)
bool IsBeyondDepthRotated2(const ssys::ma::Vec3* position, f32 size)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        return game->IsBeyondDepthRotated(position, size);
    }
    return false;
}

// 0x0068F5E8 (name is ours)
bool IsBeyondDepth(const ssys::ma::Vec3* position, f32 size)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        return game->IsBeyondDepth(position, size);
    }
    return false;
}

// 0x0068F608 (name is ours)
bool IsUpwardTilt()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        return game->m_State == CameraGame::STATE_UPWARD_TILT;
    }
    return false;
}

// 0x0068F630 (name is ours)
f32 GetCeilingRatio()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        return game->m_WallFader.m_Ceiling.ratio;
    }
    return 1.0f;
}

// 0x0068F664 (name is ours)
void UpdateManual()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->UpdateManual();
    }
}

// 0x0068F680 | libgarden [tier A]
void RevertUpwardTilt()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->RevertUpwardTilt();
    }
}

// 0x0068F69C (name is ours)
void StartUpwardTilt()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->StartUpwardTilt();
    }
}

// 0x0068F6B8 (name is ours)
f32 GetWallAlpha(const void* unused, s16 angle)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        return game->GetWallAlpha(unused, angle);
    }
    return 0.0f;
}

// 0x0068F6E8 (name is ours)
bool IsInTransition()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        return game->m_Transition != -1;
    }
    return false;
}

// 0x0068F714 (name is ours)
bool IsWallAlphaLow(const void* unused, s16 angle)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        return game->IsWallAlphaLow(unused, angle);
    }
    return false;
}

// 0x0068F73C (name is ours)
void SetSettingAt(const nn::math::VEC3* position, u8 setting, s8 transition, u8 depthFlag)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->SetSettingAt(position, setting, transition, depthFlag);
    }
}

// 0x0068F770 (name is ours)
void StartState3()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->ChangeState(CameraGame::STATE_UNKNOWN_3, 0);
    }
}

// 0x0068F794 (name is ours)
void StartUpwardTiltNow()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->StartUpwardTiltNow();
    }
}

// 0x0068F9A0 (name is ours)
void FocusOnUpdate(const ssys::ma::Vec3* position)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->FocusOnUpdate(position);
    }
}

// 0x0068F9C0 (name is ours)
void StartState4()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->StartState4(0);
    }
}

// 0x0068FA0C (name is ours)
void SetTargetInterface(ICameraUpdater* updater, s8 transition, u8 depthFlag)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->SetTargetInterface(updater, transition, depthFlag);
    }
}

// 0x0068FA38 (name is ours)
void StartBoat()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->ChangeState(CameraGame::STATE_BOAT, 0);
    }
}

// 0x0068FA5C (name is ours)
void StartState2()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->ChangeState(CameraGame::STATE_UNKNOWN_2, 0);
    }
}

// 0x0068FA80 (name is ours)
void FocusOn(const ssys::ma::Vec3* position)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->FocusOn(position);
    }
}

// 0x0068FAA0 (name is ours)
void FocusOnWith(const ssys::ma::Vec3* position, const ssys::ma::Vec3* other)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->FocusOnWith(position, other);
    }
}

// 0x0068FAC8 (name is ours)
void EndState12()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->EndState12();
    }
}

// 0x0068FAE4 (name is ours)
void EndState25()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->EndState25();
    }
}

// 0x0068FB00 (name is ours)
void FocusOnImmediate(const ssys::ma::Vec3* position)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->FocusOnImmediate(position);
    }
}

// 0x0068FB20 (name is ours)
void SkipTransition()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->SkipTransition();
    }
}

// 0x0068FB3C (name is ours)
void StartDefault()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->ChangeState(CameraGame::STATE_DEFAULT, 0);
    }
}

// 0x0068FB60 (name is ours)
void StartState2B()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->ChangeState(CameraGame::STATE_UNKNOWN_2, 0);
    }
}

// 0x0068FB84 (name is ours)
bool IsWallMasked(u32 index)
{
    CameraGame* game = GetGame();
    if (game == NULL) {
        return false;
    }
    return (game->m_WallFader.m_Ceiling.wallMask & (1 << index)) != 0;
}

// 0x0068FBB0 (name is ours)
bool IsManualLocked()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        return game->m_IsManualLocked;
    }
    return false;
}

// 0x0068FBCC (name is ours)
void LockManual()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->m_IsManualLocked = true;
    }
}

// 0x0068FBE8 (name is ours; a nop that falls into EndState)
void EndStateEntry()
{
    EndState();
}

// 0x0068FBEC (name is ours)
void EndState()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->EndState();
    }
}

// 0x0068FC08 (name is ours)
void StartState12()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->StartState12();
    }
}

// 0x0068FC24 (name is ours)
void StartState25()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->StartState25();
    }
}

// 0x0068FC40 (name is ours)
void StartState6()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->ChangeState(CameraGame::STATE_UNKNOWN_6, 0);
    }
}

// 0x0068FC64 (name is ours)
void StartState24(const ssys::ma::Vec3* position)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->StartState24(position);
    }
}

// 0x0068FC84 (name is ours)
void UnlockManual()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->m_IsManualLocked = false;
    }
}

// 0x0068FCA0 (name is ours)
void StartState15()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->ChangeState(CameraGame::STATE_UNKNOWN_15, 5);
    }
}

// 0x0068FCC4 (name is ours)
void StartState17()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->StartState17();
    }
}

// 0x0068FCE0 (name is ours)
void StartState13()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->StartState13();
    }
}

// 0x0068FD48 (name is ours)
void SetTargetPosition(const ssys::ma::Vec3* position)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->SetTargetPosition(position);
    }
}

// 0x0068FD68 (name is ours)
void EndState26()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->EndState26();
    }
}

// 0x0068FD84 (name is ours)
void EndState2()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->EndState();
    }
}

// 0x0068FDA0 (name is ours)
void SetSettingAtRaised(const ssys::ma::Vec3* position)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        ssys::ma::Vec3 p = *position;
        p.y += game->GetUnknown2();
        game->SetSettingAt(&p, 27, 20, 0);
    }
}

// 0x0068FE04 (name is ours)
void StartState16()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->StartState16();
    }
}

// 0x0068FE20 (name is ours)
f32 GetLeftWallRatio()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        return game->m_WallFader.GetWallRatio(-0x4000);
    }
    return 1.0f;
}

// 0x0068FE50 (name is ours)
void FocusOn2(const ssys::ma::Vec3* position)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->FocusOn2(position);
    }
}

// 0x0068FE70 (name is ours)
void SetSettingAtTownPlaza()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        ssys::ma::Vec3 p;
        GetStructureUnitPosition(&p, STRUCTURE_TOWN_PLAZA);
        const ssys::ma::Vec3* player = PlayerGetActorPosition(4, true);
        if (player != NULL) {
            p.z = player->z;
        }
        game->SetSettingAt(&p, 77, 19, 0);
    }
}

// 0x0068FED4 (name is ours; a nop, then a tail call)
s32 GetUnknown100()
{
    return CameraGame::GetUnknown100();
}

// 0x0068FEDC (name is ours)
void StartState4Flagged()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->StartState4(1);
    }
}

// 0x0068FEFC (name is ours)
u32 GetTransitionFramesLeft()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        return game->GetTransitionFramesLeft();
    }
    return 0;
}

// 0x0068FF18 (name is ours)
void SetSettingFixed(u8 depthFlag)
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->SetSettingFixed(depthFlag);
    }
}

// 0x0068FF38 (name is ours)
void SetSettingAtTarget()
{
    CameraGame* game = GetGame();
    if (game != NULL) {
        game->SetSettingAt(&game->m_Target, 105, 24, 0);
    }
}

// 0x001A17BC (name is ours)
f32 ResetPerspectiveParam()
{
    return CameraGame::ResetPerspectiveParam();
}

} // namespace camera

#pragma once

#include "decomp.h"
#include "Camera/dCameraBase.h"
#include "Camera/dCameraGame.h"
#include "ssys/ma/dVec3.h"

// The functions of the game for the game camera (CameraGame::s_pInstance; each does nothing or returns the default
// without one) and the tables of the camera settings and transitions. Names are ours except RevertUpwardTilt
// (libgarden).
namespace camera {
// the setting index of the table (107 settings)
CameraBase::Setting* GetSetting(u32 index); // 0x006E2DAC
// the transition index of the table (16 transitions)
const CameraGame::Transition* GetTransition(s32 index); // 0x006E2DC0

// CameraGame::IsBeyondDepthRotated (two copies)
bool IsBeyondDepthRotated(const ssys::ma::Vec3* position, f32 size); // 0x0068F5A8
bool IsBeyondDepthRotated2(const ssys::ma::Vec3* position, f32 size); // 0x0068F5C8
bool IsBeyondDepth(const ssys::ma::Vec3* position, f32 size); // 0x0068F5E8
bool IsUpwardTilt(); // 0x0068F608
// the defaults of the projection; the fovy
f32 ResetPerspectiveParam(); // 0x001A17BC
// the ratio of the ceiling of the room (1 without a camera)
f32 GetCeilingRatio(); // 0x0068F630
void UpdateManual(); // 0x0068F664
void RevertUpwardTilt(); // 0x0068F680 | libgarden [tier A]
void StartUpwardTilt(); // 0x0068F69C
f32 GetWallAlpha(const void* unused, s16 angle); // 0x0068F6B8
// a transition is running
bool IsInTransition(); // 0x0068F6E8
bool IsWallAlphaLow(const void* unused, s16 angle); // 0x0068F714
void SetSettingAt(const nn::math::VEC3* position, u8 setting, s8 transition, u8 depthFlag); // 0x0068F73C
void StartState3(); // 0x0068F770
void StartUpwardTiltNow(); // 0x0068F794
void FocusOnUpdate(const ssys::ma::Vec3* position); // 0x0068F9A0
void StartState4(); // 0x0068F9C0
void SetTargetInterface(ICameraUpdater* updater, s8 transition, u8 depthFlag); // 0x0068FA0C
void StartBoat(); // 0x0068FA38
void StartState2(); // 0x0068FA5C
void FocusOn(const ssys::ma::Vec3* position); // 0x0068FA80
void FocusOnWith(const ssys::ma::Vec3* position, const ssys::ma::Vec3* other); // 0x0068FAA0
void EndState12(); // 0x0068FAC8
void EndState25(); // 0x0068FAE4
void FocusOnImmediate(const ssys::ma::Vec3* position); // 0x0068FB00
void SkipTransition(); // 0x0068FB20
void StartDefault(); // 0x0068FB3C
// (a second copy of StartState2; the menus call it when the player changes clothes)
void StartState2B(); // 0x0068FB60
// the wall index is hidden behind the corner of the room
bool IsWallMasked(u32 index); // 0x0068FB84
bool IsManualLocked(); // 0x0068FBB0
void LockManual(); // 0x0068FBCC
void EndStateEntry(); // 0x0068FBE8 (falls into EndState)
void EndState(); // 0x0068FBEC
void StartState12(); // 0x0068FC08
void StartState25(); // 0x0068FC24
void StartState6(); // 0x0068FC40
void StartState24(const ssys::ma::Vec3* position); // 0x0068FC64
void UnlockManual(); // 0x0068FC84
void StartState15(); // 0x0068FCA0
void StartState17(); // 0x0068FCC4
void StartState13(); // 0x0068FCE0
void SetTargetPosition(const ssys::ma::Vec3* position); // 0x0068FD48
void EndState26(); // 0x0068FD68
// (a second copy of EndState)
void EndState2(); // 0x0068FD84
// STATE_SETTING_AT with setting 27 at position raised by CameraGame::GetUnknown2
void SetSettingAtRaised(const ssys::ma::Vec3* position); // 0x0068FDA0
void StartState16(); // 0x0068FE04
// the ratio of the wall at x = min (1 without a camera)
f32 GetLeftWallRatio(); // 0x0068FE20
void FocusOn2(const ssys::ma::Vec3* position); // 0x0068FE50
// STATE_SETTING_AT with setting 77 at the Town Plaza (z of the player)
void SetSettingAtTownPlaza(); // 0x0068FE70
s32 GetUnknown100(); // 0x0068FED4
void StartState4Flagged(); // 0x0068FEDC
u32 GetTransitionFramesLeft(); // 0x0068FEFC
void SetSettingFixed(u8 depthFlag); // 0x0068FF18
// STATE_SETTING_AT with setting 105 at the current target
void SetSettingAtTarget(); // 0x0068FF38
} // namespace camera

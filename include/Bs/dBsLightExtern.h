#pragma once

#include "decomp.h"
#include "Sv/dSvGlobals.h"
#include "sead/seadColor4f.h"
#include "stage/stage_Api.h"

// Game functions and data that the light classes use and that are not decompiled yet (names after the address where the
// meaning is unknown, else ours).

// the light of the amiibo camera (a byte of amiibo.dat; BsLightMgr::ChangeAmiiboCameraLight cycles it, the demo lights take
// their parameters by it; names after the sound labels SE_SYS_AMIIBO_CAMERA_LIGHT_*)
enum AmiiboCameraLight
{
    AMIIBO_CAMERA_LIGHT_NORMAL = 0,
    AMIIBO_CAMERA_LIGHT_RED = 1,
    AMIIBO_CAMERA_LIGHT_BLUE = 2,
    AMIIBO_CAMERA_LIGHT_NUM = 3,
};
// the offset of the light in amiibo.dat (296 bytes)
const u32 AMIIBO_DATA_CAMERA_LIGHT = 0x11E;
inline u8 GetAmiiboCameraLight()
{
    return static_cast<u8*>(g_pSvAmiiboData)[AMIIBO_DATA_CAMERA_LIGHT];
}
inline void SetAmiiboCameraLight(u8 light)
{
    static_cast<u8*>(g_pSvAmiiboData)[AMIIBO_DATA_CAMERA_LIGHT] = light;
}

// (game code around 0x001E65D8, an object at 0x009530CC; meaning unknown)
void Func1E7A6C(u32 a, stage::Name name); // 0x001E7A6C
void Func1E7554(u32 a, stage::Name name); // 0x001E7554
// a flag of the object (cleared by Func1E83DC when the stage changes)
// the darkness of the shadows for the time of the day (+0x1C of the object; the argument is not read)
f32 Func1E83BC(bool isIndoor); // 0x001E83BC
bool Func1E83CC(); // 0x001E83CC
// a flag of the object: the color of the light changed (SeadParticleHandle::UpdateAll gives the effects the new color and
// clears it)
bool Func1E8A64(); // 0x001E8A64
void Func1E8A74(bool value); // 0x001E8A74
// a flag of the object: the fog color changed (BsFogMgr::UpdateFog takes the new color and clears it)
bool Func1E890C(); // 0x001E890C
void Func1E8A34(bool value); // 0x001E8A34
// the start and end of the fog for the time of the day (+0x20, +0x24 of the object)
f32 Func1E641C(); // 0x001E641C
f32 Func1E8A9C(); // 0x001E8A9C
// a flash of the light into a list of 5 requests at 0x009AC638 (BsThunderMgr: 1, 0, 10, 100; meaning of the values unknown)
void Func1E6898(s32 kind, s32 a, s32 frames, s32 b); // 0x001E6898

// (CRO imports of ModuleClub: the two club lights of the module and a function of each; names after the thunk addresses)
void* Func14FD78(); // 0x0014FD78 (ModuleClub +0xF870)
void Func14FD80(void* light, s32 a, s32 b); // 0x0014FD80 (ModuleClub +0xF880)
void* Func14FD88(); // 0x0014FD88 (ModuleClub +0x102B4)
void Func14FD90(void* light, s32 a, s32 b); // 0x0014FD90 (ModuleClub +0x102C4)

// (game code next to bsobjchkmgr, meaning unknown) a color of the time of the day (BsLightAmbient takes it with 4)
sead::Color4f Func1E5EB8(u32 kind); // 0x001E5EB8
// (game code around 0x001E65D8; meaning unknown) a value of the fixed light (BsLightFixBase for scene 0)
void Func1E7A90(u8 value); // 0x001E7A90

// (game code of the structures) the factor of the point light of the Fire Pit (ModuleOutdoor) on the Auto camp stages;
// 1 without it
f32 Func6CCB3C(); // 0x006CCB3C

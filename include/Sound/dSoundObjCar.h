#pragma once

#include "decomp.h"
#include "Sound/dSoundObj.h"

// RTTI 11SoundObjCar @ 0x008CB348
// vtable 0x008ECD84 (vptr 0x008ECD8C), offset_to_top 0, 14 entries
// A sound source with three sounds that keeps whether it was started, like the AudioObj classes (member and function
// names are ours). AcPikoHanObj of ModuleTour has one and calls the non-virtual functions below.
class SoundObjCar : public ::SoundObj<3>
{
public:
    SoundObjCar(); // 0x001C0CE4
    // 0x001DA1C8
    // 0x001DA134 (deleting dtor)
    virtual ~SoundObjCar();

    // starts at world (relative to the camera)
    void Begin(const nn::math::VEC3* world); // 0x001C0B48
    // stops the sounds if it was started
    void End(); // 0x001C0C88
    void SetWorldPosition(const nn::math::VEC3* world); // 0x001C0B8C
    sead::SoundHandle* Hold(u32 soundId); // 0x001C0B80
    sead::SoundHandle* Play(u32 soundId); // 0x001C0C7C

    bool m_IsStarted; // 0x8C
};
ASSERT_SIZE(SoundObjCar, 0x90);

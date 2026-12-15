#pragma once

#include "decomp.h"
#include "Sound/dSoundObjPlayer.h"

// The sound object of a player for the game (the class name is from the template argument of the RTTI of
// EmoticonActionEx<AudioObjPlayer>; it has no virtual functions; the constructor lies in the code of the game, member names are ours).
class AudioObjPlayer
{
public:
    void Start(const nn::math::VEC3* world); // 0x00250190
    void Walk(f32 speed, u32 walkSound, u32 groundValue); // 0x002501C8
    // (armlink made them nops that fall into the functions of m_Obj)
    void Jump(u32 walkSound, u32 groundValue); // 0x002783D8
    void Land(u32 walkSound, u32 groundValue); // 0x00278410
    void SetIsIgnoreMaster(bool isIgnoreMaster); // 0x00250200
    AudioObjPlayer(); // 0x002508F0
    // a sound that goes on while it is held in every frame / a sound that starts (SoundObj<4>, the results are dropped)
    void HoldSound(u32 soundId); // 0x0025020C
    void StartSound(u32 soundId); // 0x002505E0
    // the position (relative to the camera from it); isListener: the listener follows it
    void SetPosition(const nn::math::VEC3* world, bool isListener); // 0x0025059C
    void Stop(); // 0x002508C8

    SoundObjPlayer m_Obj;  // 0x00
    f32 m_MaxSpeed; // 0xC0 of the steps
    bool m_IsStarted; // 0xC4
};
ASSERT_OFFSET(AudioObjPlayer, m_MaxSpeed, 0xC0);
ASSERT_SIZE(AudioObjPlayer, 0xC8);

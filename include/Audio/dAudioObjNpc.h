#pragma once

#include "decomp.h"
#include "Sound/dSoundObjNpc.h"

// The sound object of a npc for the game (the class name is from the template argument of the RTTI of
// EmoticonActionEx<AudioObjNpc>; it has no virtual functions; the constructor lies in the code of the game, member names are ours).
class AudioObjNpc
{
public:
    AudioObjNpc(); // 0x001C1598
    // (armlink made it a nop that falls into the destructor of m_Obj)
    ~AudioObjNpc(); // 0x001DA714
    // SoundObjNpc::SetNpc of m_Obj (armlink made the body a nop that falls into it)
    void SetNpc(u16 npcId); // 0x001DA318
    void Start(const nn::math::VEC3* world); // 0x001C0DCC
    void SetHumAlwaysMadeUp(bool isAlwaysMadeUp); // 0x001C0E04
    void Walk(f32 speed, u32 walkSound, u32 groundValue); // 0x001C0E0C
    // (a flag of the sound object; forced off on the title screen; meaning unknown; the entry is a nop that falls into
    // the function)
    void Func20B2C4(bool on); // 0x0020B2C4
    void SetFootstepVariable(s32 value); // 0x001C0E44
    // a sound that goes on while it is held in every frame / a sound that starts (SoundObj<2>, the results are dropped)
    void HoldSound(u32 soundId); // 0x001C0E54
    void StartSound(u32 soundId); // 0x001C1210
    // the position (relative to the camera from it)
    void SetPosition(const nn::math::VEC3* world); // 0x001C11D8
    void Stop(); // 0x001C14F8
    // the npc hums in this frame; true when a bar of the tune starts
    bool RequestHum(); // 0x001C1520
    void StopSounds(s32 fadeFrames); // 0x001C1534
    // SoundObjNpc::SetFootstepSize of m_Obj (0..2, larger values are ignored; armlink made the body a nop that falls
    // into it)
    void SetFootstepSize(u32 size); // 0x001DA298

    SoundObjNpc m_Obj;  // 0x00
    f32 m_MaxSpeed; // 0xE4 of the steps
    bool m_IsStarted; // 0xE8
};
ASSERT_OFFSET(AudioObjNpc, m_MaxSpeed, 0xE4);
ASSERT_SIZE(AudioObjNpc, 0xEC);

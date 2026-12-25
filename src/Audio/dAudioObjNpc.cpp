#include "Audio/dAudioObjNpc.h"
#include "Sound/sound_Extern.h"

// 0x001DA714
AudioObjNpc::~AudioObjNpc()
{
    // (only the members are destroyed)
}

// 0x001DA298 (name is ours, after the function it falls into)
void AudioObjNpc::SetFootstepSize(u32 size)
{
    m_Obj.SetFootstepSize(size);
}

// 0x001DA318 (name is ours, after the function it falls into)
void AudioObjNpc::SetNpc(u16 npcId)
{
    m_Obj.SetNpc(npcId);
}

// 0x001C0DCC
void AudioObjNpc::Start(const nn::math::VEC3* world)
{
    nn::math::VEC3 relative;
    ToCameraSpace(&relative, world);
    m_Obj.Start(world, &relative);
    m_IsStarted = true;
}

// 0x001C0E04
void AudioObjNpc::SetHumAlwaysMadeUp(bool isAlwaysMadeUp)
{
    m_Obj.m_Hum.m_IsAlwaysMadeUp = isAlwaysMadeUp;
}

// 0x001C0E0C
void AudioObjNpc::Walk(f32 speed, u32 walkSound, u32 groundValue)
{
    // the speed relative to the fastest step (0..1)
    f32 rate = speed / m_MaxSpeed;
    if (rate < 0.0f) {
        rate = 0.0f;
    } else if (rate > 1.0f) {
        rate = 1.0f;
    }
    m_Obj.Walk(rate, walkSound, groundValue);
}

// 0x001C0E44
void AudioObjNpc::SetFootstepVariable(s32 value)
{
    m_Obj.m_Footstep.m_Variable = value;
}

// 0x001C0E54 (name is ours)
void AudioObjNpc::HoldSound(u32 soundId)
{
    m_Obj.SoundObj<2>::HoldSound(soundId);
}

// 0x001C11D8 (name is ours)
void AudioObjNpc::SetPosition(const nn::math::VEC3* world)
{
    nn::math::VEC3 relative;
    ToCameraSpace(&relative, world);
    m_Obj.SetPosition(world, &relative);
}

// 0x001C1210 (name is ours)
void AudioObjNpc::StartSound(u32 soundId)
{
    m_Obj.SoundObj<2>::StartSound(soundId);
}

// 0x001C14F8 (name is ours)
void AudioObjNpc::Stop()
{
    if (m_IsStarted) {
        m_Obj.Stop();
        m_IsStarted = false;
    }
}

// 0x001C1520 (name is ours)
bool AudioObjNpc::RequestHum()
{
    m_Obj.m_Hum.m_IsRequested = true;
    return m_Obj.m_Hum.m_IsBarStart;
}

// 0x001C1534 (name is ours)
void AudioObjNpc::StopSounds(s32 fadeFrames)
{
    m_Obj.SoundObj<2>::StopSounds(fadeFrames);
}

// 0x001C1598 (name is ours)
AudioObjNpc::AudioObjNpc() : m_MaxSpeed(1.0f), m_IsStarted(false)
{
}

// 0x0020B2C4 (name is ours, after the function it falls into)
void AudioObjNpc::SetIsIgnoreMaster(bool isIgnoreMaster)
{
    m_Obj.SetIsIgnoreMaster(isIgnoreMaster);
}

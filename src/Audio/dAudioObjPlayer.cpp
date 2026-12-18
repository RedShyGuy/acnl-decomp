#include "Audio/dAudioObjPlayer.h"
#include "Sound/sound_Extern.h"

// 0x00250190
void AudioObjPlayer::Start(const nn::math::VEC3* world)
{
    nn::math::VEC3 relative;
    ToCameraSpace(&relative, world);
    m_Obj.Start(world, &relative);
    m_IsStarted = true;
}

// 0x002783D8
void AudioObjPlayer::Jump(u32 walkSound, u32 groundValue)
{
    m_Obj.Jump(walkSound, groundValue);
}

// 0x00278410
void AudioObjPlayer::Land(u32 walkSound, u32 groundValue)
{
    m_Obj.Land(walkSound, groundValue);
}

// 0x002501C8
void AudioObjPlayer::Walk(f32 speed, u32 walkSound, u32 groundValue)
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

// 0x00250200
void AudioObjPlayer::SetIsIgnoreMaster(bool isIgnoreMaster)
{
    m_Obj.SetIsIgnoreMaster(isIgnoreMaster);
}

// 0x0025020C (name is ours)
void AudioObjPlayer::HoldSound(u32 soundId)
{
    m_Obj.SoundObj<4>::HoldSound(soundId);
}

// 0x0025059C (name is ours)
void AudioObjPlayer::SetPosition(const nn::math::VEC3* world, bool isListener)
{
    m_Obj.m_IsListener = isListener;
    nn::math::VEC3 relative;
    ToCameraSpace(&relative, world);
    m_Obj.SetPosition(world, &relative);
}

// 0x002505E0 (name is ours)
void AudioObjPlayer::StartSound(u32 soundId)
{
    m_Obj.SoundObj<4>::StartSound(soundId);
}

// 0x002508C8 (name is ours)
void AudioObjPlayer::Stop()
{
    if (m_IsStarted) {
        m_Obj.Stop();
        m_IsStarted = false;
    }
}

// 0x002508F0 (name is ours)
AudioObjPlayer::AudioObjPlayer() : m_MaxSpeed(1.0f), m_IsStarted(false)
{
}

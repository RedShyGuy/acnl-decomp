#include "Audio/dAudioObjInsectFish.h"
#include "Sound/sound_Extern.h"

// 0x002D5FA0
AudioObjInsectFish::AudioObjInsectFish() : m_IsStarted(false)
{
}

// 0x002D5E7C
void AudioObjInsectFish::Start(const nn::math::VEC3* world, u16 kind, f32 sizeScale)
{
    nn::math::VEC3 relative;
    ToCameraSpace(&relative, world);
    m_Obj.Start(world, &relative, kind, sizeScale);
    m_IsStarted = true;
}

// 0x002D5ECC
bool AudioObjInsectFish::IsPlaying(u32 soundId)
{
    return m_Obj.m_HandleSet.m_Handles[0].GetId() == soundId;
}

// 0x002D5EEC
void AudioObjInsectFish::SetIsUseHeight(bool isUseHeight)
{
    m_Obj.SetIsUseHeight(isUseHeight);
}

// 0x002D5F28
void AudioObjInsectFish::SetIsIgnoreMaster(bool isIgnoreMaster)
{
    m_Obj.SetIsIgnoreMaster(isIgnoreMaster);
}

// 0x002D5F38
void AudioObjInsectFish::SetPosition(const nn::math::VEC3* world)
{
    nn::math::VEC3 relative;
    ToCameraSpace(&relative, world);
    m_Obj.SetPosition(world, &relative);
}

// 0x002D5F68
bool AudioObjInsectFish::IsMoving()
{
    return m_Obj.m_IsMoving;
}

// 0x002D5F70
void AudioObjInsectFish::Stop()
{
    if (m_IsStarted) {
        m_Obj.Stop();
        m_IsStarted = false;
    }
}

// 0x002E91A0 (name is ours)
sead::SoundHandle* AudioObjInsectFish::HoldSound(u32 soundId)
{
    return m_Obj.SoundObjInsectFish::HoldSound(soundId);
}

// 0x002E9294 (name is ours)
sead::SoundHandle* AudioObjInsectFish::StartSound(u32 soundId)
{
    return m_Obj.SoundObjInsectFish::StartSound(soundId);
}

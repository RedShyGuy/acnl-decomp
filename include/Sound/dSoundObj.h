#pragma once

#include "decomp.h"
#include "Sound/dSoundHandleSet.h"
#include "Sound/dSoundObjBase.h"

// Instantiations found in the binary:
//   SoundObj<1>  typeinfo 0x008CD578  vtable 0x008F9E30
//   SoundObj<2>  typeinfo 0x008CD584  vtable 0x008F9E70
//   SoundObj<3>  typeinfo 0x008CD590  vtable 0x008F9EB0
//   SoundObj<4>  typeinfo 0x008CD59C  vtable 0x008F9EF0
// A sound source with N sounds at the same time; the sounds follow the volume and the pans of the object (the class name
// is from the RTTI, everything else is ours).
template <int T0>
class SoundObj : public ::SoundObjBase
{
public:
    SoundObj() {}
    virtual ~SoundObj();
    virtual void Stop();
    virtual void SetPosition(const nn::math::VEC3* world, const nn::math::VEC3* relative);
    virtual bool UpdateChanged();
    virtual sead::SoundHandle* StartSound(u32 soundId); // slot 0x1C
    // with the sequence variable 15
    virtual sead::SoundHandle* StartSound(u32 soundId, s16 value); // slot 0x20
    virtual sead::SoundHandle* HoldSound(u32 soundId); // slot 0x24
    virtual sead::SoundHandle* HoldSound(u32 soundId, s16 value); // slot 0x28
    virtual sead::SoundHandle* PrepareSound(u32 soundId); // slot 0x2C
    virtual void StopSounds(s32 fadeFrames); // slot 0x30
    virtual void SetSoundVolume(f32 volume, s32 index); // slot 0x34

    // the volume and the parameters of the object for a playing sound (name is ours; the second half of SetPosition)
    void UpdateHandle(s32 index)
    {
        if (m_HandleSet.m_Handles[index].m_pSound != NULL) {
            SetSoundVolume(m_Volume, index);
            SoundHandleSetBase::ApplyParam(&m_HandleSet.m_Handles[index], m_PlayerPriority, &m_HandleSet.m_Params[index], m_Pan,
                                           m_SurroundPan);
        }
    }

    SoundHandleSet<T0> m_HandleSet; // 0x44

private:
    // the index of the handle for a new sound and its parameters (-1: it does not start)
    inline s32 PrepareStart(u32 soundId, bool isStopEqual, const SoundParam** outParam);
    inline void ApplyToHandle(s32 index, const SoundParam* param);
};

#include "Sound/dSoundMgr.h"
#include "nw/snd/internal/snd_BasicSound.h"
#include "nw/snd/internal/snd_SequenceSound.h"
#include "nw/snd/snd_SequenceSoundHandle.h"

template <int T0>
SoundObj<T0>::~SoundObj()
{
    SoundObj<T0>::Stop();
}

template <int T0>
void SoundObj<T0>::Stop()
{
    for (s32 i = 0; i < T0; i++) {
        m_HandleSet.m_Handles[i].DetachSound();
    }
    SoundObjBase::Stop();
}

template <int T0>
void SoundObj<T0>::SetPosition(const nn::math::VEC3* world, const nn::math::VEC3* relative)
{
    SoundObjBase::SetPosition(world, relative);
    bool isPlaying = false;
    for (s32 i = 0; i < T0; i++) {
        if (m_HandleSet.m_Handles[i].m_pSound != NULL) {
            isPlaying = true;
            break;
        }
    }
    if (isPlaying) {
        UpdateChanged();
        for (s32 i = 0; i < T0; i++) {
            if (m_HandleSet.m_Handles[i].m_pSound != NULL) {
                SetSoundVolume(m_Volume, i);
                SoundHandleSetBase::ApplyParam(&m_HandleSet.m_Handles[i], m_PlayerPriority, &m_HandleSet.m_Params[i],
                                               m_Pan, m_SurroundPan);
            }
        }
    }
    m_Counter++;
}

template <int T0>
bool SoundObj<T0>::UpdateChanged()
{
    if (m_Counter <= 0) {
        return false;
    }
    SoundObjBase::Calc();
    m_Counter = 0;
    return true;
}

template <int T0>
void SoundObj<T0>::SetSoundVolume(f32 volume, s32 index)
{
    m_HandleSet.SetVolume(volume, index);
}

template <int T0>
inline s32 SoundObj<T0>::PrepareStart(u32 soundId, bool isStopEqual, const SoundParam** outParam)
{
    const SoundParam* param = NULL;
    for (s32 i = 0; i < T0; i++) {
        if (m_HandleSet.m_Params[i].soundId == soundId) {
            param = &m_HandleSet.m_Params[i];
            break;
        }
    }
    UpdateChanged();
    if (m_DistanceVolume <= 0.0f) {
        if (param == NULL) {
            SoundMgr::s_pInstance->ReadSoundUserParam(soundId);
            return -1;
        }
        if (param->_D == 0) {
            return -1;
        }
    }
    s32 index = m_HandleSet.FindFreeIndex(soundId);
    if (index == -1) {
        return -1;
    }
    if (param == NULL) {
        SoundMgr::s_pInstance->ReadSoundParam(&SoundHandleSetBase::s_SoundParam, soundId);
        param = &SoundHandleSetBase::s_SoundParam;
    }
    if (!SoundMgr::s_pInstance->CheckPlayerRoom(soundId, param, m_PlayerPriority, isStopEqual, this)) {
        return -1;
    }
    *outParam = param;
    return index;
}

template <int T0>
inline void SoundObj<T0>::ApplyToHandle(s32 index, const SoundParam* param)
{
    if (m_HandleSet.m_Handles[index].m_pSound == NULL) {
        return;
    }
    if (&m_HandleSet.m_Params[index] != param) {
        m_HandleSet.m_Params[index] = *param;
    }
    if (m_HandleSet.m_Handles[index].m_pSound != NULL) {
        SetSoundVolume(m_Volume, index);
        SoundHandleSetBase::ApplyParam(&m_HandleSet.m_Handles[index], m_PlayerPriority, &m_HandleSet.m_Params[index],
                                       m_Pan, m_SurroundPan);
    }
}

template <int T0>
sead::SoundHandle* SoundObj<T0>::StartSound(u32 soundId)
{
    if (!m_IsActive || SoundMgr::s_pInstance->m_State == 3) {
        return NULL;
    }
    const SoundParam* param;
    s32 index = PrepareStart(soundId, true, &param);
    if (index == -1) {
        return NULL;
    }
    sead::SoundHandle* handle = &m_HandleSet.m_Handles[index];
    handle->Stop(0);
    SoundMgr::s_pInstance->StartSound(handle, soundId);
    ApplyToHandle(index, param);
    return handle;
}

template <int T0>
sead::SoundHandle* SoundObj<T0>::StartSound(u32 soundId, s16 value)
{
    sead::SoundHandle* handle = StartSound(soundId);
    if (handle != NULL) {
        nw::snd::SequenceSoundHandle sequence(handle);
        if (sequence.m_pSound != NULL) {
            sequence.m_pSound->WriteVariable(15, value);
        }
    }
    return handle;
}

template <int T0>
sead::SoundHandle* SoundObj<T0>::HoldSound(u32 soundId)
{
    if (!m_IsActive) {
        return NULL;
    }
    for (s32 i = 0; i < T0; i++) {
        if (m_HandleSet.m_Handles[i].GetId() == soundId) {
            if (m_DistanceVolume <= 0.0f && m_HandleSet.m_Params[i]._D == 0) {
                return NULL;
            }
            SoundMgr::s_pInstance->HoldSound(&m_HandleSet.m_Handles[i], soundId);
            return &m_HandleSet.m_Handles[i];
        }
    }
    const SoundParam* param;
    s32 index = PrepareStart(soundId, false, &param);
    if (index == -1) {
        return NULL;
    }
    sead::SoundHandle* handle = &m_HandleSet.m_Handles[index];
    handle->Stop(0);
    SoundMgr::s_pInstance->HoldSound(handle, soundId);
    ApplyToHandle(index, param);
    UpdateTrainFade(soundId);
    return handle;
}

template <int T0>
sead::SoundHandle* SoundObj<T0>::HoldSound(u32 soundId, s16 value)
{
    sead::SoundHandle* handle = HoldSound(soundId);
    if (handle != NULL) {
        nw::snd::SequenceSoundHandle sequence(handle);
        if (sequence.m_pSound != NULL) {
            sequence.m_pSound->WriteVariable(15, value);
        }
    }
    return handle;
}

template <int T0>
sead::SoundHandle* SoundObj<T0>::PrepareSound(u32 soundId)
{
    if (!m_IsActive) {
        return NULL;
    }
    const SoundParam* param;
    s32 index = PrepareStart(soundId, true, &param);
    if (index == -1) {
        return NULL;
    }
    sead::SoundHandle* handle = &m_HandleSet.m_Handles[index];
    handle->Stop(0);
    SoundMgr::s_pInstance->PrepareSound(handle, soundId);
    ApplyToHandle(index, param);
    return handle;
}

template <int T0>
void SoundObj<T0>::StopSounds(s32 fadeFrames)
{
    if (!m_IsActive) {
        return;
    }
    for (s32 i = 0; i < T0; i++) {
        if (m_HandleSet.m_Handles[i].m_pSound != NULL) {
            m_HandleSet.m_Handles[i].Stop(fadeFrames);
        }
    }
}

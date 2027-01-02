#pragma once

#include "decomp.h"
#include "nw/snd/internal/snd_SequenceSound.h"

namespace nw {
namespace snd {
class SoundHandle;

namespace internal {
class SequenceSound;
} // namespace internal

// A handle of the game to a sequence sound (the class name is from the reference symbols, the member is
// ours; only what SequenceSound uses).
class SequenceSoundHandle
{
public:
    // (inline)
    SequenceSoundHandle() : m_pSound(NULL) {}
    ~SequenceSoundHandle() { DetachSound(); }
    // the sequence sound of the handle (the handle becomes its temporary special handle)
    explicit SequenceSoundHandle(SoundHandle* pHandle); // 0x004C39A4 | nintendogs:bytes-fuzzy (fefates: WaveSoundHandle; the code casts to SequenceSound)
    // (armlink folded the code with WaveSoundHandle::DetachSound 0x00132530)
    void DetachSound();
    // (the game calls it)
    void detail_AttachSoundAsTempHandle(internal::SequenceSound* pSound); // 0x004C3964 (name after SoundHandle)

    // (name after SoundHandle)
    bool IsAttached() const { return m_pSound != NULL; }
    // (inline; the calls on the attached sound, names after SequenceSound)
    void SetVolume(f32 volume, int frames = 0)
    {
        if (m_pSound != NULL) {
            m_pSound->SetVolume(volume, frames);
        }
    }
    void SetPan(f32 pan)
    {
        if (m_pSound != NULL) {
            m_pSound->SetPan(pan);
        }
    }
    void SetSurroundPan(f32 surroundPan)
    {
        if (m_pSound != NULL) {
            m_pSound->SetSurroundPan(surroundPan);
        }
    }
    void SetPlayerPriority(int priority)
    {
        if (m_pSound != NULL) {
            m_pSound->SetPlayerPriority(priority);
        }
    }
    void SetChannelPriority(int priority)
    {
        if (m_pSound != NULL) {
            m_pSound->SetChannelPriority(priority);
        }
    }
    void SetTempoRatio(f32 tempoRatio)
    {
        if (m_pSound != NULL) {
            m_pSound->SetTempoRatio(tempoRatio);
        }
    }
    void SetTrackMute(u32 trackBitFlag, SeqMute mute)
    {
        if (m_pSound != NULL) {
            m_pSound->SetTrackMute(trackBitFlag, mute);
        }
    }
    void SetTrackMute(u32 trackBitFlag, bool isMute)
    {
        if (m_pSound != NULL) {
            m_pSound->SetTrackMute(trackBitFlag, isMute);
        }
    }
    void SetTrackSilence(u32 trackBitFlag, bool isSilence, int fadeTimes)
    {
        if (m_pSound != NULL) {
            m_pSound->SetTrackSilence(trackBitFlag, isSilence, fadeTimes);
        }
    }
    void SetTrackVolume(u32 trackBitFlag, f32 volume)
    {
        if (m_pSound != NULL) {
            m_pSound->SetTrackVolume(trackBitFlag, volume);
        }
    }
    bool ReadVariable(int varNo,
                      s16* pValue) const { return m_pSound != NULL && m_pSound->ReadVariable(varNo, pValue); }
    void WriteVariable(int varNo, s16 value)
    {
        if (m_pSound != NULL) {
            m_pSound->WriteVariable(varNo, value);
        }
    }
    void WriteTrackVariable(int trackNo, int varNo, s16 value)
    {
        if (m_pSound != NULL) {
            m_pSound->WriteTrackVariable(trackNo, varNo, value);
        }
    }
    u32 GetTick() const { return m_pSound != NULL ? m_pSound->GetTick() : 0; }

    internal::SequenceSound* m_pSound; // 0x0
};
} // namespace snd
} // namespace nw

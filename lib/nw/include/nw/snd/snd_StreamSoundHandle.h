#pragma once

#include "decomp.h"
#include "nw/snd/internal/snd_StreamSound.h"

namespace nw {
namespace snd {
class SoundHandle;

namespace internal {
class StreamSound;
} // namespace internal

// The handle of a stream sound for the stream functions (the class and function names are from the
// reference symbols, the member is ours).
class StreamSoundHandle
{
public:
    // the stream sound of the handle (the handle becomes its temporary special handle)
    explicit StreamSoundHandle(SoundHandle* pHandle); // 0x004C08F4 | nintendogs:bytes-fuzzy [tier A]
    // (inline)
    ~StreamSoundHandle() { DetachSound(); }
    void DetachSound(); // 0x004C08BC | fefates:bytes [tier B]

    // (name after SoundHandle)
    bool IsAttached() const { return m_pSound != NULL; }
    // (inline; the calls on the attached sound, names after StreamSound)
    void SetTrackVolume(u32 trackBitFlag, f32 volume, int frames = 0)
    {
        if (m_pSound != NULL) {
            m_pSound->SetTrackVolume(trackBitFlag, volume, frames);
        }
    }
    void SetTrackPan(u32 trackBitFlag, f32 pan)
    {
        if (m_pSound != NULL) {
            m_pSound->SetTrackPan(trackBitFlag, pan);
        }
    }
    void SetTrackSurroundPan(u32 trackBitFlag, f32 surroundPan)
    {
        if (m_pSound != NULL) {
            m_pSound->SetTrackSurroundPan(trackBitFlag, surroundPan);
        }
    }

    internal::StreamSound* m_pSound; // 0x0 (name is ours)
};
} // namespace snd
} // namespace nw

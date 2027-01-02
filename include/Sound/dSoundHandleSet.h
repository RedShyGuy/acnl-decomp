#pragma once

#include "decomp.h"
#include "nw/snd/snd_SoundArchive.h"
#include "nw/snd/snd_SoundHandle.h"
#include "nw/snd/internal/snd_BasicSound.h"
#include "sead/seadCheckedArray.h"
#include "sead/seadSoundHandle.h"

// The parameters of a sound the game keeps next to its handle: the archive's player and priority, the kind from the user
// parameter and which 3D parameters (Sound3DInfo flags) the game applies itself (name and members are ours).
struct SoundParam
{
    SoundParam() // 0x00128EBC
        : soundId(0xFFFFFFFF), playerId(0xFFFFFFFF), priority(64), kind(0), _D(0), isPan(true), isSurroundPan(true),
          isPriority(false)
    {
    }

    u32 soundId;        // 0x00
    u32 playerId;       // 0x04 the index of the player (without the item type)
    s32 priority;       // 0x08 the player priority of the archive
    u8 kind;            // 0x0C the user parameter (bits 0-1)
    u8 _D;              // 0x0D
    bool isPan;         // 0x0E Sound3DInfo flag 4
    bool isSurroundPan; // 0x0F Sound3DInfo flag 8
    bool isPriority;    // 0x10 Sound3DInfo flag 2
};
ASSERT_SIZE(SoundParam, 0x14);

// The helpers of all handle sets (name is ours)
class SoundHandleSetBase
{
public:
    u32 ReadUserParam(u32 soundId); // 0x003220D4
    bool ReadSoundInfo(nw::snd::SoundArchive::SoundInfo* info, u32 soundId); // 0x003220E4
    // the pan, surround pan and priority (lowered by priorityOffset) of the parameters to the sound of the handle
    static void ApplyParam(nw::snd::SoundHandle* handle, s32 priorityOffset, const SoundParam* param, f32 pan,
                           f32 surroundPan); // 0x003220F4

    // the sound info read for a sound without parameters
    static nw::snd::SoundArchive::SoundInfo s_SoundInfo;
    static const f32 s_VolumeCurveOffsets[3];
    static f32 s_VolumeCurveScales[3];
    // the parameters read for a sound without parameters
    static SoundParam s_SoundParam;
};

// N sound handles with the parameters of their sounds (SoundMgr has one with 8, the sound objects SoundObj<N> one with N)
// (name is ours)
template <s32 N>
class SoundHandleSet : public SoundHandleSetBase
{
public:
    // the sounds of all handles are detached (before the handles are destroyed)
    ~SoundHandleSet() { DetachAll(); }

    // the sounds of all handles are detached (name is ours)
    void DetachAll()
    {
        for (s32 i = 0; i < N; i++) {
            m_Handles[i].DetachSound();
        }
    }

    // a handle has a sound (name is ours)
    bool IsAnyAttached() const
    {
        bool isAttached = false;
        for (s32 i = 0; i < N; i++) {
            if (m_Handles[i].IsAttached()) {
                isAttached = true;
                break;
            }
        }
        return isAttached;
    }

    // the sounds of all handles are stopped (name is ours)
    void StopAll(s32 fadeFrames)
    {
        for (s32 i = 0; i < N; i++) {
            if (m_Handles[i].IsAttached()) {
                m_Handles[i].Stop(fadeFrames);
            }
        }
    }

    // a free handle, else the one with the lowest priority if the new sound's priority is not lower (-1: none)
    s32 FindFreeIndex(u32 soundId);
    // the same as a handle (NULL: none)
    sead::SoundHandle* FindFreeHandle(u32 soundId);

    // the volume of a sound: the kinds 1..3 of the user parameter map the volume by a curve
    void SetVolume(f32 volume, s32 index)
    {
        u32 soundId = m_Handles[index].GetId();
        u32 kind = 0xFFFFFFFF;
        for (s32 i = 0; i < N; i++) {
            if (m_Params[i].soundId == soundId) {
                kind = m_Params[i].kind;
                break;
            }
        }
        if (kind == 0xFFFFFFFF) {
            kind = ReadUserParam(soundId) & 3;
        }
        if (kind != 0) {
            volume = (volume - s_VolumeCurveOffsets[kind]) * s_VolumeCurveScales[kind];
        }
        if (volume < 0.0f) {
            volume = 0.0f;
        } else if (volume > 2.0f) {
            volume = 2.0f;
        }
        m_Handles[index].SetVolume(volume, 0);
    }

    // a handle has a sound
    bool IsPlaying() const
    {
        for (s32 i = 0; i < N; i++) {
            if (m_Handles[i].IsAttached()) {
                return true;
            }
        }
        return false;
    }

    // a handle has the sound
    bool IsPlaying(u32 soundId)
    {
        for (s32 i = 0; i < N; i++) {
            if (m_Handles[i].GetId() == soundId) {
                return true;
            }
        }
        return false;
    }

    // the priority of a sound: its parameters if a handle has it, else the archive
    s32 GetPriority(u32 soundId)
    {
        for (s32 i = 0; i < N; i++) {
            if (m_Params[i].soundId == soundId) {
                const SoundParam* param = &m_Params[i];
                if (param != NULL) {
                    return param->priority;
                }
                break;
            }
        }
        ReadSoundInfo(&s_SoundInfo, soundId);
        return s_SoundInfo.playerPriority;
    }

    sead::CheckedArray<sead::SoundHandle, N> m_Handles;
    sead::CheckedArray<SoundParam, N> m_Params;
};

template <s32 N>
s32 SoundHandleSet<N>::FindFreeIndex(u32 soundId)
{
    s32 index = -1;
    s32 lowest = 128;
    for (s32 i = 0; i < N; i++) {
        if (m_Handles[i].m_pSound == NULL) {
            return i;
        }
        if (m_Params[i].priority < lowest) {
            index = i;
            lowest = m_Params[i].priority;
        }
    }
    if (index < 0) {
        return -1;
    }
    if (soundId != 0xFFFFFFFF && GetPriority(soundId) < lowest) {
        return -1;
    }
    return index;
}

template <s32 N>
sead::SoundHandle* SoundHandleSet<N>::FindFreeHandle(u32 soundId)
{
    s32 index = -1;
    s32 lowest = 128;
    s32 i;
    for (i = 0; i < N; i++) {
        if (m_Handles[i].m_pSound == NULL) {
            break;
        }
        if (m_Params[i].priority < lowest) {
            index = i;
            lowest = m_Params[i].priority;
        }
    }
    if (i == N) {
        if (index < 0) {
            return NULL;
        }
        if (soundId != 0xFFFFFFFF && GetPriority(soundId) < lowest) {
            return NULL;
        }
        i = index;
    }
    if (i == -1) {
        return NULL;
    }
    return &m_Handles[i];
}

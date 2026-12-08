#pragma once

#include "decomp.h"
#include "Sound/dSoundMelodyPlayerBase.h"
#include "Sound/dSoundObjWithMelody.h"
#include "nn/math/math_Vector3.h"

namespace sead {
class SoundHandle;
} // namespace sead

// The sound of a house door (with the door chime; all functions are called out of line in the original), like the other AudioObj classes but without virtual functions and
// without RTTI (the class and all names are ours). The doors of hobj and the door sequence 0x002D6198 use it.
class AudioObjDoor
{
public:
    AudioObjDoor(); // 0x002D655C
    // starts at world (relative to the camera)
    DECOMP_NOINLINE void Start(const nn::math::VEC3* world); // 0x002D610C
    DECOMP_NOINLINE void Stop(); // 0x002D6534
    DECOMP_NOINLINE void SetPosition(const nn::math::VEC3* world); // 0x002D6314
    // whether the current sound is soundId
    DECOMP_NOINLINE bool IsPlaying(u32 soundId) const; // 0x002D6144
    // (a copy of SoundObj<1>::StartSound with its helpers inline)
    DECOMP_NOINLINE sead::SoundHandle* StartSound(u32 soundId); // 0x002D6344
    // the door chime with the notes of a packed melody (unpacked into s_DoorChimeMelody)
    DECOMP_NOINLINE void PlayDoorChime(u32 soundId, const u8* packedMelody); // 0x002D6164
    DECOMP_NOINLINE void SetIsIgnoreMaster(bool isIgnoreMaster); // 0x002D6194

    // the notes of the last door chime
    static SoundMelody s_DoorChimeMelody;

    SoundObjWithMelody m_Obj; // 0x00
    bool m_IsStarted;         // 0xDC
};
ASSERT_SIZE(AudioObjDoor, 0xE0);

// The sequence of a door with its sounds at a place (knocking, opening, closing, the door melody; BsIndoorDoorSE plays it at
// the doors of the rooms; the class and all names are ours)
struct AudioDoorSequence
{
    // (inline in the constructor of BsIndoorDoorSE)
    AudioDoorSequence(f32 x, f32 y, f32 z)
        : m_Position(x, y, z), m_IsActive(false), m_Frame(0), m_KnockSound(0xFFFFFFFF), m_OpenSound(0xFFFFFFFF), m_MelodySound(0xFFFFFFFF),
          m_CloseSound(0xFFFFFFFF), m_IsKnock(false), m_IsOpen(false), m_IsSpecialDoor(false)
    {
    }
    // starts the sequence at position with the door sounds of the stage (BsStrcMgr::GetDoorSounds): knocking and/or opening;
    // false: already running, no door or nothing to play
    DECOMP_NOINLINE bool Start(const nn::math::VEC3* position, bool isKnock, bool isOpen, bool isIgnoreMaster); // 0x002564D8
    // (game code, not decompiled yet) the sounds frame by frame
    void Update(); // 0x002D6198

    nn::math::VEC3 m_Position; // 0x000
    AudioObjDoor m_Sound;      // 0x00C
    bool m_IsActive;           // 0x0EC
    s32 m_Frame;               // 0x0F0
    u32 m_KnockSound;          // 0x0F4 (0xFFFFFFFF: none)
    u32 m_OpenSound;           // 0x0F8
    u32 m_MelodySound;         // 0x0FC
    u32 m_CloseSound;          // 0x100
    bool m_IsKnock;            // 0x104
    bool m_IsOpen;             // 0x105
    bool m_IsSpecialDoor;      // 0x106 the flag of GetDoorSounds (tent and automatic doors)
};
ASSERT_SIZE(AudioDoorSequence, 0x108);

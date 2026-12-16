#pragma once

#include "decomp.h"
#include "Sound/dSoundObjInsectFish.h"

// The sound of an insect or a fish for its actor (a member of AcInsectCommon and AcFishFieldBase), like the other
// AudioObj classes but without virtual functions and without RTTI (the class and all names are ours).
class AudioObjInsectFish
{
public:
    AudioObjInsectFish(); // 0x002D5FA0
    // the first position, with the kind (item::ToInsectFishID) and the size scale of the creature
    void Start(const nn::math::VEC3* world, u16 kind, f32 sizeScale); // 0x002D5E7C
    // the sound of the handle is soundId
    bool IsPlaying(u32 soundId); // 0x002D5ECC
    void SetIsUseHeight(bool isUseHeight); // 0x002D5EEC
    void SetIsIgnoreMaster(bool isIgnoreMaster); // 0x002D5F28
    void SetPosition(const nn::math::VEC3* world); // 0x002D5F38
    bool IsMoving(); // 0x002D5F68
    // the sound of the object (entries that fall into the sound object; AcFsFdShadow)
    sead::SoundHandle* HoldSound(u32 soundId); // 0x002E91A0
    sead::SoundHandle* StartSound(u32 soundId); // 0x002E9294
    void Stop(); // 0x002D5F70

    SoundObjInsectFish m_Obj; // 0x00
    bool m_IsStarted;         // 0x68
};
ASSERT_SIZE(AudioObjInsectFish, 0x6C);

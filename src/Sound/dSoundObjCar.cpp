#include "Sound/dSoundObjCar.h"
#include "Sound/sound_Extern.h"

// 0x001C0CE4
SoundObjCar::SoundObjCar() : m_IsStarted(false)
{
}

// 0x001DA1C8
// 0x001DA134 (deleting dtor)
SoundObjCar::~SoundObjCar()
{
    // (only the base is destroyed)
}

// 0x001C0B48 (name is ours)
void SoundObjCar::Begin(const nn::math::VEC3* world)
{
    nn::math::VEC3 relative;
    ToCameraSpace(&relative, world);
    SoundObjBase::Start(world, &relative);
    m_IsStarted = true;
}

// 0x001C0B80 (name is ours)
sead::SoundHandle* SoundObjCar::Hold(u32 soundId)
{
    return SoundObj<3>::HoldSound(soundId);
}

// 0x001C0B8C (name is ours)
void SoundObjCar::SetWorldPosition(const nn::math::VEC3* world)
{
    nn::math::VEC3 relative;
    ToCameraSpace(&relative, world);
    SoundObj<3>::SetPosition(world, &relative);
}

// 0x001C0C7C (name is ours)
sead::SoundHandle* SoundObjCar::Play(u32 soundId)
{
    return SoundObj<3>::StartSound(soundId);
}

// 0x001C0C88 (name is ours)
void SoundObjCar::End()
{
    if (m_IsStarted) {
        SoundObj<3>::Stop();
        m_IsStarted = false;
    }
}

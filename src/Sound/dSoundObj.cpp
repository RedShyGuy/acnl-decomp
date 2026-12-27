#include "Sound/dSoundObj.h"

// 0x00820E1C
template bool SoundObj<1>::UpdateChanged();
// 0x00820E4C
template void SoundObj<1>::SetSoundVolume(f32 volume, s32 index);
// 0x00820F54
template sead::SoundHandle* SoundObj<1>::HoldSound(u32 soundId);
// 0x0082114C
template sead::SoundHandle* SoundObj<1>::HoldSound(u32 soundId, s16 value);
// 0x00821198
template void SoundObj<1>::SetPosition(const nn::math::VEC3* world, const nn::math::VEC3* relative);
// 0x00821210
template sead::SoundHandle* SoundObj<1>::StartSound(u32 soundId);
// 0x008213A4
template sead::SoundHandle* SoundObj<1>::StartSound(u32 soundId, s16 value);
// 0x0020B47C
template void SoundObj<1>::Stop();
// 0x008213F0
template sead::SoundHandle* SoundObj<1>::PrepareSound(u32 soundId);
// 0x00821574
template void SoundObj<1>::StopSounds(s32 fadeFrames);
// 0x008215E8
// 0x002D5FB4 (copy)
// 0x002D60BC (copy)
// 0x00821594 (deleting dtor)
template SoundObj<1>::~SoundObj();
// (0x00250ACC is the constructor of AudioObj1 with this one inline)
template SoundObj<1>::SoundObj();

// 0x00821638
template bool SoundObj<2>::UpdateChanged();
// 0x00821668
template void SoundObj<2>::SetSoundVolume(f32 volume, s32 index);
// 0x00821678
template sead::SoundHandle* SoundObj<2>::HoldSound(u32 soundId);
// 0x0082191C
template sead::SoundHandle* SoundObj<2>::HoldSound(u32 soundId, s16 value);
// 0x00821968
template void SoundObj<2>::SetPosition(const nn::math::VEC3* world, const nn::math::VEC3* relative);
// 0x00821A38
template sead::SoundHandle* SoundObj<2>::StartSound(u32 soundId);
// 0x00821C40
template sead::SoundHandle* SoundObj<2>::StartSound(u32 soundId, s16 value);
// 0x00821C8C
template void SoundObj<2>::Stop();
// 0x00821CC4
template sead::SoundHandle* SoundObj<2>::PrepareSound(u32 soundId);
// 0x00821EC4
template void SoundObj<2>::StopSounds(s32 fadeFrames);
// 0x00821FC0
// 0x00821F2C (deleting dtor)
template SoundObj<2>::~SoundObj();

// 0x00822054
template bool SoundObj<3>::UpdateChanged();
// 0x00822084
template void SoundObj<3>::SetSoundVolume(f32 volume, s32 index);
// 0x008221F0
template sead::SoundHandle* SoundObj<3>::HoldSound(u32 soundId);
// 0x008224A4
template sead::SoundHandle* SoundObj<3>::HoldSound(u32 soundId, s16 value);
// 0x008224F0
template void SoundObj<3>::SetPosition(const nn::math::VEC3* world, const nn::math::VEC3* relative);
// 0x008225C0
template sead::SoundHandle* SoundObj<3>::StartSound(u32 soundId);
// 0x008227D0
template sead::SoundHandle* SoundObj<3>::StartSound(u32 soundId, s16 value);
// 0x0082281C
template void SoundObj<3>::Stop();
// 0x00822854
template sead::SoundHandle* SoundObj<3>::PrepareSound(u32 soundId);
// 0x00822A4C
template void SoundObj<3>::StopSounds(s32 fadeFrames);
// 0x00822B48
// 0x001C0D3C (copy)
// 0x00822AB4 (deleting dtor)
template SoundObj<3>::~SoundObj();

// 0x00822BDC
template bool SoundObj<4>::UpdateChanged();
// 0x00822C0C
template void SoundObj<4>::SetSoundVolume(f32 volume, s32 index);
// 0x00822D78
template sead::SoundHandle* SoundObj<4>::HoldSound(u32 soundId);
// 0x0082302C
template sead::SoundHandle* SoundObj<4>::HoldSound(u32 soundId, s16 value);
// 0x00823078
template void SoundObj<4>::SetPosition(const nn::math::VEC3* world, const nn::math::VEC3* relative);
// 0x00823148
template sead::SoundHandle* SoundObj<4>::StartSound(u32 soundId);
// 0x00823350
template sead::SoundHandle* SoundObj<4>::StartSound(u32 soundId, s16 value);
// 0x0082339C
template void SoundObj<4>::Stop();
// 0x008233D4
template sead::SoundHandle* SoundObj<4>::PrepareSound(u32 soundId);
// 0x008235D4
template void SoundObj<4>::StopSounds(s32 fadeFrames);
// 0x008236D0
// 0x0082363C (deleting dtor)
template SoundObj<4>::~SoundObj();


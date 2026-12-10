#include "Other/dEmoticonActionEx.h"
#include "Audio/dAudioObjNpc.h"
#include "Audio/dAudioObjPlayer.h"

template <typename T>
void EmoticonActionEx<T>::vf_0x00(u32 soundId)
{
    m_pAudio->StartSound(soundId);
}

template <typename T>
void EmoticonActionEx<T>::vf_0x04(u32 soundId)
{
    m_pAudio->HoldSound(soundId);
}

// 0x001C1208 slot 0x00 | slot vf_0x00 of EmoticonAction
template void EmoticonActionEx<AudioObjNpc>::vf_0x00(u32 soundId);
// 0x001C0E4C slot 0x04 | slot vf_0x04 of EmoticonAction
template void EmoticonActionEx<AudioObjNpc>::vf_0x04(u32 soundId);
// 0x002505D8 slot 0x00 | slot vf_0x00 of EmoticonAction
template void EmoticonActionEx<AudioObjPlayer>::vf_0x00(u32 soundId);
// 0x00250204 slot 0x04 | slot vf_0x04 of EmoticonAction
template void EmoticonActionEx<AudioObjPlayer>::vf_0x04(u32 soundId);

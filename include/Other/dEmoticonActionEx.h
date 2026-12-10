#pragma once

#include "decomp.h"
#include "Other/dEmoticonAction.h"

// An emotion action whose hooks play sounds with the sound object T of the character: the start hook starts the sound
// of the step, the update hook holds it in every frame (class name after the RTTI, all other names are ours).
//   EmoticonActionEx<AudioObjNpc>  typeinfo 0x008CC2F8  vtable 0x008F29AC
//   EmoticonActionEx<AudioObjPlayer>  typeinfo 0x008CC304  vtable 0x008F29BC
template <typename T>
class EmoticonActionEx : public ::EmoticonAction
{
public:
    void vf_0x00(u32 soundId) override;
    void vf_0x04(u32 soundId) override;

    T* m_pAudio; // 0x408
};

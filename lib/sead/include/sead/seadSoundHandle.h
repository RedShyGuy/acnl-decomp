#pragma once

#include "decomp.h"
#include "nw/snd/snd_SoundHandle.h"
#include "nw/snd/internal/snd_BasicSound.h"

namespace sead {
// RTTI N4sead11SoundHandleE @ 0x008D1430
//
// The sound handle of nw with the calls that test for an attached sound (pause/unpause are the names of
// the reference symbols, setPan/setVolume are ours).
class SoundHandle : public ::nw::snd::SoundHandle
{
public:
    // (its copy is the element constructor of the handle arrays)
    SoundHandle() : nw::snd::SoundHandle() {} // 0x00132E58
    // (the same code as the destructor of nw: armlink keeps one copy, the element destructor of the handle arrays
    // of both)
    // 0x00138BDC (folded)
    ~SoundHandle() {}
    // (name is ours; a copy that the game calls)
    bool isAttached() const; // 0x0074A85C
    // (name is ours; a copy that the game calls)
    u32 getId() const { return GetId(); } // 0x0074A848
    void pause(int fadeFrames); // 0x00540BA8 | mk7dlp:bytes [tier B]
    void setPan(f32 pan); // 0x00540BC4 (name is ours)
    void unpause(int fadeFrames); // 0x00540BD8 | mk7dlp:bytes [tier B]
    void setVolume(f32 volume, int frames); // 0x00540BF4 (name is ours)
};
} // namespace sead

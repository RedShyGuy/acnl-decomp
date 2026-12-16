#pragma once

#include "decomp.h"

namespace photo {
class Mgr
{
public:
    class SingletonDisposer_;

    // frees the buffers of the photos in the photo heap (for the font font::Mgr loads there; name is ours)
    void FreeBuffers(); // 0x005B3848
    // after the font is gone again
    void Func5B321C(); // 0x005B321C
    // the photo data into buffer (0x6000 bytes, cleared first; false: no photo or it could not be read; name is ours)
    bool ReadPhoto(void* buffer, const void* photo); // 0x005B37F8
    // the top screen as the picture of the passport (AcPhotoMgr; into the u32 SvPlayer::hasTpcPic and the data behind
    // it; name is ours)
    void CaptureTpcPicture(u32* picture); // 0x005B3594

    // (inline; a copy in the shared area) a tick count at +0x150 (BsPikoHanObjMgr adds its time to the frames of the
    // hammer tour; meaning unknown)
    DECOMP_EMIT_COPY DECOMP_NOINLINE s64 GetUnknown150() const { return m_Unknown150; } // 0x00756B08

    static Mgr* s_pInstance;

    u8 _unk000[0x150];
    s64 m_Unknown150; // 0x150
};
} // namespace photo

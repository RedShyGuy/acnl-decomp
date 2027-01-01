#pragma once

#include "decomp.h"
#include "nn/jpeg/CTR/jpeg_JpegMpDecoder.h"
#include "nn/jpeg/CTR/jpeg_JpegMpEncoder.h"

namespace photo {
// the members of Mgr. They are a base of their own: only so the code of the destructor in the SingletonDisposer_ is that
// of the original (name is ours)
struct MgrMembers
{
    u8 _unk000[0x10];
    // photo::Allocator (raw: the original's destructor has no code for it)
    u32 m_Allocator[2];                     // 0x010
    // the buffers of the photos (names are ours)
    void* m_pBuffer0;                       // 0x018
    void* m_pBuffer1;                       // 0x01C
    u32 m_BufferSize;                       // 0x020
    u32 m_Unknown24;                        // 0x024
    u32 m_Unknown28;                        // 0x028
    u32 m_Unknown2C;                        // 0x02C
    u32 m_Unknown30;                        // 0x030
    void* m_pEncoderWork;                   // 0x034
    nn::jpeg::CTR::JpegMpEncoder m_Encoder; // 0x038
    void* m_pDecoderWork;                   // 0x138
    nn::jpeg::CTR::JpegMpDecoder m_Decoder; // 0x13C
    u8 _unk14C[4];
    s64 m_Unknown150; // 0x150
    u8 m_IsReady;     // 0x158 (name is ours)
};

class Mgr : public MgrMembers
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
    s64 GetUnknown150() const { return m_Unknown150; } // 0x00756B08

    // (a value of the pictures it saves, set by Func5B321C; name is ours)
    static s8 s_Unknown954F0C; // 0x00954F0C
    static Mgr* s_pInstance;   // 0x00954F10
    // (name is ours)
    static SingletonDisposer_* s_pDisposer; // 0x00954F14
    // the defaults of the savers (Func5B321C; names are ours)
    static s32 s_MpQuality;   // 0x00954F18
    static f32 s_Unknown954F1C; // 0x00954F1C
    static s32 s_JpegQuality; // 0x00954F20
};
} // namespace photo

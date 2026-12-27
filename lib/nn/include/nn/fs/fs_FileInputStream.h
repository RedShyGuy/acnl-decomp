#pragma once

#include "decomp.h"
#include "nn/err/CTR/CTR_Api.h"
#include "nn/fs/detail/fs_FileBase.h"
#include "nn/fs/fs_IInputStream.h"
#include "nn/util/ADLFireWall/util_NonCopyable.h"

namespace nn {
namespace fs {
// RTTI N2nn2fs15FileInputStreamE @ 0x008CDC20
// vtable 0x008FBD64 (vptr 0x008FBD6C), offset_to_top 0, 12 entries
// A file opened for reading: every function forwards to its FileBase (at +4). The names of the
// functions without a symbol are ours.
class FileInputStream : public ::nn::fs::IInputStream, public ::nn::fs::detail::FileBase, public ::nn::util::ADLFireWall::NonCopyable<nn::fs::FileInputStream>
{
public:
    // inline (e.g. in nn::ubl)
    FileInputStream() {}
    nn::Result TryInitialize(const wchar_t* path) { return FileBase::TryInitialize(path, OPEN_MODE_READ); }
    // (inline, nw::snd::internal::FileReader) a path in the multibyte encoding of the C library
    nn::Result TryInitialize(const char* path) { return FileBase::TryInitialize(path, OPEN_MODE_READ); }

    // 0x00346398 slot 0x04 (deleting dtor)
    virtual ~FileInputStream() {} // 0x0013E5F8 slot 0x00 (then 0x0013E600 | fefates:bytes [tier B])
    virtual nn::Result TrySeek(s64 offset, PositionBase base) // 0x00346380 slot 0x08
    {
        return FileBase::TrySeek(offset, base);
    }
    virtual void Seek(s64 offset, PositionBase base); // 0x0034634C slot 0x0C
    virtual nn::Result TryGetPosition(s64* position) const { return FileBase::TryGetPosition(position); } // 0x007268A0 slot 0x10
    // 0x00726898 slot 0x14
    virtual s64 GetPosition() const
    {
        // (TryGetPosition cannot fail, so there is no check as in GetSize)
        s64 position;
        FileBase::TryGetPosition(&position);
        return position;
    }
    virtual nn::Result TrySetPosition(s64 position); // 0x00346318 slot 0x18
    virtual void SetPosition(s64 position); // 0x003462F4 slot 0x1C
    virtual nn::Result TryGetSize(s64* size) const { return FileBase::TryGetSize(size); } // 0x00726890 slot 0x20
    // 0x007268B4 slot 0x24
    virtual s64 GetSize() const
    {
        s64 size;
        nn::err::CTR::ThrowFatalErrAllIfFailure(FileBase::TryGetSize(&size));
        return size;
    }
    virtual nn::Result TryRead(s32* readSize, void* buffer, size_t size) { return FileBase::TryRead(readSize, buffer, size); } // 0x00346378 slot 0x28
    // 0x00346320 slot 0x2C | fefates:bytes
    virtual s32 Read(void* buffer, size_t size)
    {
        s32 readSize;
        nn::err::CTR::ThrowFatalErrAllIfFailure(FileBase::TryRead(&readSize, buffer, size));
        return readSize;
    }
};
ASSERT_SIZE(FileInputStream, 0x18);
} // namespace fs
} // namespace nn

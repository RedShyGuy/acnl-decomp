#include "nn/fs/fs_FileOutputStream.h"

namespace nn {
namespace fs {

// 0x003463B4 slot 0x30
nn::Result nn::fs::FileOutputStream::TrySetSize(s64 size)
{
    return FileBase::TrySetSize(size);
}

// 0x003463BC slot 0x1C (name is ours)
void nn::fs::FileOutputStream::SetPosition(s64 position)
{
    FileBase::SetPosition(position);
}

// 0x003463E0 slot 0x18
nn::Result nn::fs::FileOutputStream::TrySetPosition(s64 position)
{
    return FileBase::TrySetPosition(position);
}

// 0x003463E8 slot 0x0C (name is ours)
void nn::fs::FileOutputStream::Seek(s64 offset, PositionBase base)
{
    FileBase::Seek(offset, base);
}

// 0x00346414 slot 0x38 (name is ours)
void nn::fs::FileOutputStream::Flush()
{
    FileBase::Flush();
}

// 0x00346438 slot 0x2C (name is ours)
s32 nn::fs::FileOutputStream::Write(const void* buffer, size_t size, bool flush)
{
    return FileBase::Write(buffer, size, flush);
}

// 0x00346474 slot 0x34 (name is ours)
void nn::fs::FileOutputStream::SetSize(s64 size)
{
    FileBase::SetSize(size);
}

// 0x00346498 slot 0x08
nn::Result nn::fs::FileOutputStream::TrySeek(s64 offset, PositionBase base)
{
    return FileBase::TrySeek(offset, base);
}

// 0x003464B0 slot 0x3C
nn::Result nn::fs::FileOutputStream::TryFlush()
{
    return FileBase::TryFlush();
}

} // namespace fs
} // namespace nn

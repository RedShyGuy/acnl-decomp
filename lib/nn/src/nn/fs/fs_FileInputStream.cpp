#include "nn/fs/fs_FileInputStream.h"
#include "nn/err/CTR/CTR_Api.h"

namespace nn {
namespace fs {

// 0x003462F4 slot 0x1C (name is ours)
void nn::fs::FileInputStream::SetPosition(s64 position)
{
    nn::err::CTR::ThrowFatalErrAllIfFailure(FileBase::TrySetPosition(position));
}

// 0x00346318 slot 0x18
nn::Result nn::fs::FileInputStream::TrySetPosition(s64 position)
{
    return FileBase::TrySetPosition(position);
}

// 0x0034634C slot 0x0C (name is ours)
void nn::fs::FileInputStream::Seek(s64 offset, PositionBase base)
{
    nn::err::CTR::ThrowFatalErrAllIfFailure(FileBase::TrySeek(offset, base));
}

} // namespace fs
} // namespace nn

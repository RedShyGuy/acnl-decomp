#include "nn/fs/CTR/MPCore/detail/fs_ContentRomFsArchive.h"
#include "nn/fs/CTR/MPCore/detail/fs_FileServerArchive_File.h"
#include "nn/fs/CTR/MPCore/detail/fs_UserFileSystem.h"
#include "nn/fs/ipc/ipc_FileSystem.h"
#include "nn/svc/svc_Api.h"
#include <new>

namespace nn {
namespace fs {
namespace CTR {
namespace MPCore {
namespace detail {
// 0x00130368 | nintendogs:bytes [tier A]
ContentRomFsArchive::ContentRomFsArchive()
{
}

// 0x00348990 slot 0x3C | fefates:bytes [tier B]
nn::Result nn::fs::CTR::MPCore::detail::ContentRomFsArchive::OpenDirect(nn::fs::CTR::MPCore::detail::IFile** file, nn::Handle handle)
{
    return OpenFileServerFile(file, handle);
}

// 0x00348AB8 slot 0x34 | fefates:bytes [tier B]
// 0x00348A30 slot 0x38 (deleting dtor)
nn::fs::CTR::MPCore::detail::ContentRomFsArchive::~ContentRomFsArchive()
{
    // nothing to do (the RomFsArchive part closes the files)
}
} // namespace detail
} // namespace MPCore
} // namespace CTR
} // namespace fs
} // namespace nn

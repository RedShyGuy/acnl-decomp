#include "nn/fs/CTR/MPCore/detail/fs_UserFileSystem.h"
#include "nn/cfg/CTR/CTR_Api.h"
#include "nn/dbg/dbg_Api.h"
#include "nn/fs/CTR/MPCore/detail/detail_Api.h"
#include "nn/fs/CTR/MPCore/detail/fs_ArchiveTableEntry.h"
#include "nn/fs/CTR/MPCore/detail/fs_FileServerArchive.h"
#include "nn/fs/CTR/MPCore/detail/fs_IDirectory.h"
#include "nn/fs/CTR/MPCore/detail/fs_IFile.h"
#include "nn/fs/fs_Api.h"
#include "nn/fs/ipc/ipc_FileSystem.h"
#include "nn/os/os_Thread.h"
#include "nn/svc/svc_Api.h"
#include <new>
#include <wchar.h>
#include "nn/err/CTR/CTR_Api.h"
#include "nn/fs/CTR/MPCore/detail/fs_ContentRomFsArchive.h"
#include "nn/fs/CTR/MPCore/detail/fs_FileServerArchive_File.h"
#include "nn/fs/CTR/fs_ArchivePaths.h"
#include "nn/fs/CTR/MPCore/detail/fs_IArchive.h"
#include "nn/fs/detail/detail_Api.h"
#include "nn/fs/fs_ExtSaveDataSpecifier.h"
#include "nn/fslow/fslow_Api.h"
#include "nn/srv/srv_Api.h"
#include <string.h>
#include "nn/fs/CTR/CTR_Api.h"
#include "nn/CTR/CTR_SystemMenuData.h"
#include "nn/fs/fs_Types.h"

namespace nn {
namespace fs {
namespace {
using CTR::MPCore::detail::ArchivePath;
using CTR::MPCore::detail::FileServerArchive;
using CTR::MPCore::detail::IArchive;
const bit32 RESULT_ALREADY_MOUNTED = 0xC92044E7;            // status, summary 9, fs, 231: the save data is mounted
const bit32 RESULT_EXT_SAVE_DATA_NOT_FOUND = 0xC8804482;    // status, not found, fs, 130
const bit32 RESULT_ROM_NOT_READABLE = 0xF96047A2;           // fatal, internal, fs, 930: GetRomRequiredMemorySize failed
// archive ids (3dbrew "Filesystem services")
const u32 ARCHIVE_ID_SAVE_DATA = 0x00000004;
// ArchivePath type (3dbrew "FS Path")
const u32 PATH_TYPE_EMPTY = 1;
// FormatSaveData: the blocks of a save data
const u32 SAVE_DATA_BLOCKS = 512;
// ControlArchive: commit the save data (3dbrew "FS:ControlArchive" action 0)
const u32 CONTROL_ARCHIVE_COMMIT = 0;

// errors 220 to 229 of the fs module mean that there is no such extra save data (inline)
nn::Result ConvertExtSaveDataResult(nn::Result result)
{
    bit32 module = result.GetModule();
    if (module != 17) {
        return result;
    }
    s32 description = result.GetDescription();
    if (description < 220) {
        return result;
    }
    if (description > 229) {
        return result;
    }
    return nn::Result(RESULT_EXT_SAVE_DATA_NOT_FOUND);
}

// the program's own image (3dbrew "Filesystem services")
const u32 ARCHIVE_ID_SELF_NCCH = 0x00000003;
// ArchivePath type (3dbrew "FS Path")
const u32 PATH_TYPE_BINARY = 2;
} // namespace

namespace CTR {
namespace {
// a file of SelfNCCH: the ExeFS file of the name (3dbrew: file path type 2)
struct SelfNcchFilePath
{
    u32 type;     // 0x0
    char name[8]; // 0x4, ExeFS file name
};

const u32 SELF_NCCH_FILE_TYPE_EXEFS = 2;
} // namespace

namespace MPCore {
namespace detail {
namespace {
const s32 ARCHIVE_NAME_LENGTH = 8;  // the most characters of a mount name (before ':')
const u32 ARCHIVE_TABLE_SIZE = 32;
const u32 PATH_TYPE_UTF16 = 4;
// archive ids (3dbrew "Filesystem services")
const u32 ARCHIVE_ID_EXT_SAVE_DATA = 0x00000006;
const u32 ARCHIVE_ID_SHARED_EXT_SAVE_DATA = 0x00000007;
const u32 ARCHIVE_ID_BOSS_EXT_SAVE_DATA = 0x12345678;
const u32 ARCHIVE_ID_ACCESSIBLE_SAVE_DATA = 0x567890B4;   // save data the exheader allows access to
// the SDK version this library reports to the FS service
const u32 SDK_VERSION = 0x0B0500C8;
// latency emulation: at most this many extra milliseconds for a read / a write
const u32 MAX_RANDOM_READ_LATENCY = 100;
const u32 MAX_RANDOM_WRITE_LATENCY = 380;
__attribute__((section(".data")))
// the memory of the object heaps (names are ours)
// 0x0094B6C0
bit32 s_ArchiveHeapBuffer[256 / sizeof(bit32)];
__attribute__((section(".data")))
// 0x0094B7C0
bit32 s_FileHeapBuffer[256 / sizeof(bit32)];
__attribute__((section(".data")))
// 0x0094B8C0
bit32 s_DirectoryHeapBuffer[128 / sizeof(bit32)];
// the key of a mount name: up to 8 characters before ':' (one byte each, sign extended);
// 0 if there is no ':' within the first 8 characters (inline)
template <typename CharT>
u64 MakeArchiveKey(const CharT* name)
{
    u64 key = 0;
    for (s32 i = 0; i < ARCHIVE_NAME_LENGTH; i++) {
        if (name[i] == ':') {
            return key;
        }
        key = (key << 8) | static_cast<s64>(static_cast<s8>(name[i]));
    }
    return 0;
}

// copies the mount name of path (up to ':' or the end) and appends ':' (inline); a name of more
// than 8 characters stops the program
const char* GetArchiveName(char* buffer, const char* path)
{
    for (s32 i = 0; i < ARCHIVE_NAME_LENGTH; i++) {
        char c = path[i];
        if (c == '\0' || c == ':') {
            buffer[i] = ':';
            return buffer;
        }
        buffer[i] = c;
    }
    nndbgPanic();
    return "";
}

// the part of path behind "name:" as an ArchivePath (inline)
ArchivePath GetPathInArchive(const wchar_t* path)
{
    while (*path++ != L':') {
    }
    ArchivePath archivePath;
    archivePath.type = PATH_TYPE_UTF16;
    archivePath.data = reinterpret_cast<const u8*>(path);
    archivePath.size = (wcslen(path) + 1) * sizeof(wchar_t);
    return archivePath;
}

// opens an archive of the FS service as a FileServerArchive (inline)
inline nn::Result OpenFileServerArchive(IArchive** archive, u32 archiveId, const ArchivePath& path)
{
    u64 handle;
    nn::Result result = nn::fs::ipc::FileSystem(s_Session).OpenArchive(&handle, archiveId, path.type, path.data, path.size);
    if (result.IsFailure()) {
        return result;
    }
    FileServerArchive* opened = new (s_ArchiveHeap.Allocate()) FileServerArchive(s_Session, handle);
    result = (opened == 0) ? nn::Result(RESULT_OUT_OF_OBJECTS) : nn::Result();
    *archive = opened;
    if (result.IsFailure()) {
        nn::fs::ipc::FileSystem(s_Session).CloseArchive(handle);
    }
    return result;
}

// the contents of titles (3dbrew "Filesystem services")
const u32 ARCHIVE_ID_NCCH = 0x2345678A;

// the binary archive path and file path of ARCHIVE_ID_NCCH (names are ours)
struct NcchArchivePath
{
    u64 programId;
    nn::fs::MediaType mediaType;
    u32 reserved;   // not set
};

struct NcchFilePath
{
    u32 type;           // 0: the RomFS
    u32 contentIndex;
    u32 reserved[3];
};

const s32 CONTENT_ROM_FS_ARCHIVE_COUNT = 16;
__attribute__((section(".data")))
// the memory of the archive heap (name is ours)
// 0x0094B940
bit32 s_ContentRomFsArchiveHeapBuffer[CONTENT_ROM_FS_ARCHIVE_COUNT * sizeof(ContentRomFsArchive) / sizeof(bit32)];
} // namespace
} // namespace detail
} // namespace MPCore
} // namespace CTR
} // namespace fs
} // namespace nn

// ARMCC's static initializer of the file: the constructors of the globals above
// 0x0079BFAC (static initializer)

namespace nn {
namespace fs {
namespace CTR {
namespace MPCore {
namespace detail {
// the globals of this file (ARMCC addresses them all from 0x00975F20)
// 0x00975F20
bool s_IsLatencyEmulationEnabled;
// 0x00975F21
bool s_IsLatencyRandomized;
// 0x00975F24
ObjectHeap* s_pContentRomFsArchiveHeap = NULL;
// 0x00975F28
IArchive* s_pSaveDataArchive = NULL;
// 0x00975F30
nn::Handle s_Session;
// 0x00975F38
s64 s_LatencyMilliSeconds;
// 0x00AE1C04
ObjectHeap s_ArchiveHeap(16, reinterpret_cast<uptr>(s_ArchiveHeapBuffer), sizeof(s_ArchiveHeapBuffer));
// 0x00AE1C40
ObjectHeap s_FileHeap(8, reinterpret_cast<uptr>(s_FileHeapBuffer), sizeof(s_FileHeapBuffer));
// 0x00AE1C7C
ObjectHeap s_DirectoryHeap(8, reinterpret_cast<uptr>(s_DirectoryHeapBuffer), sizeof(s_DirectoryHeapBuffer));
// 0x00AE1CB8
nn::os::CriticalSection s_RomFsArchiveLock((nn::os::CriticalSection::InitializeTag()));
// 0x00AE1CC8
ArchiveTableEntry s_ArchiveTable[ARCHIVE_TABLE_SIZE];
} // namespace detail
} // namespace MPCore
} // namespace CTR

// 0x0011D228 | fefates:bytes [tier B]
void InitializeLatencyEmulation()
{
    using namespace CTR::MPCore::detail;
    s_LatencyMilliSeconds = nn::cfg::CTR::GetFsLatencyEmulationParam() * 10;
    if (nn::cfg::CTR::IsDebugMode()) {
        s_IsLatencyRandomized = true;
    }
    if (s_IsLatencyRandomized || s_LatencyMilliSeconds != 0) {
        s_IsLatencyEmulationEnabled = true;
    }
}

// --- RomFs ---
// 0x001290D8 | fefates:bytes [tier B]
s32 GetRomRequiredMemorySizeImpl(u32 maxFiles, u32 maxDirectories, bool useCache, const nn::fs::CTR::ProgramDataPath& path)
{
    // an empty path (the service does not look at its byte)
    u8 empty;
    nn::fs::Attributes attributes = {0};
    nn::Handle handle;
    nn::Result result = nn::fs::ipc::FileSystem(CTR::MPCore::detail::s_Session).OpenFileDirectly(
        &handle, TRANSACTION_NONE, ARCHIVE_ID_SELF_NCCH, PATH_TYPE_EMPTY, &empty, sizeof(empty), PATH_TYPE_BINARY,
        reinterpret_cast<const u8*>(&path), sizeof(path), OPEN_MODE_READ, attributes);
    nn::err::CTR::ThrowFatalErrAllIfFailure(result);
    FileServerArchive::File* file = new (CTR::MPCore::detail::s_FileHeap.Allocate()) FileServerArchive::File(handle);
    if (file == 0) {
        nn::svc::CloseHandle(handle);
        nn::err::CTR::ThrowFatalErrAllIfFailure(nn::Result(RESULT_ROM_NOT_READABLE));
    }
    s32 size = CTR::MPCore::detail::RomFsArchive::GetRequiredMemorySize(file, maxFiles, maxDirectories, useCache);
    if (size <= 0) {
        nn::svc::CloseHandle(handle);
        nn::err::CTR::ThrowFatalErrAllIfFailure(nn::Result(RESULT_ROM_NOT_READABLE));
    }
    file->Close();
    return size;
}

// 0x00136254 | nintendogs:callgraph [tier A]
nn::Result Unmount(const char* path)
{
    using namespace CTR::MPCore::detail;
    char buffer[ARCHIVE_NAME_LENGTH];
    u64 key = MakeArchiveKey(GetArchiveName(buffer, path));
    for (u32 i = 0; i < ARCHIVE_TABLE_SIZE; i++) {
        ArchiveTableEntry& entry = s_ArchiveTable[i];
        if (entry.key == key) {
            IArchive* archive = entry.archive;
            bool isNotOwned = entry.isNotOwned;
            entry.archive = 0;
            entry.key = 0;
            if (archive != 0 && !isNotOwned) {
                archive->DeleteObject();
                if (archive == s_pSaveDataArchive) {
                    s_pSaveDataArchive = 0;
                }
            }
            return nn::Result();
        }
    }
    return nn::Result(RESULT_ARCHIVE_NOT_FOUND);
}

// 0x003460E4 | nintendogs:callseq [tier A]
nn::Result MountSaveData(const char* name)
{
    if (CTR::MPCore::detail::s_pSaveDataArchive != 0) {
        return nn::Result(RESULT_ALREADY_MOUNTED);
    }
    IArchive* archive;
    nn::Result result = CTR::MPCore::detail::OpenSpecialArchiveRaw(&archive, ARCHIVE_ID_SAVE_DATA);
    if (result.IsFailure()) {
        return result;
    }
    result = CTR::MPCore::detail::RegisterArchive(name, archive, false, false);
    if (result.IsSuccess()) {
        CTR::MPCore::detail::s_pSaveDataArchive = archive;
    } else {
        archive->DeleteObject();
    }
    return result;
}

// 0x003461B0 | fefates:bytes [tier B]
nn::Result CommitSaveData(const char* name)
{
    IArchive* archive = CTR::MPCore::detail::FindArchive(name);
    if (archive == 0) {
        return nn::Result(CTR::MPCore::detail::RESULT_ARCHIVE_NOT_FOUND);
    }
    u8 input;
    u8 output;
    return nn::fs::ipc::FileSystem(CTR::MPCore::detail::s_Session)
        .ControlArchive(static_cast<FileServerArchive*>(archive)->GetArchiveHandle(), CONTROL_ARCHIVE_COMMIT, &input,
                        sizeof(input), &output, sizeof(output));
}

// 0x0034620C | nintendogs:callseq [tier A]
nn::Result FormatSaveData(u32 maxFiles, u32 maxDirectories, bool duplicateData)
{
    u32 directoryBuckets = nn::fslow::QueryOptimalBucketCount(maxDirectories);
    u32 fileBuckets = nn::fslow::QueryOptimalBucketCount(maxFiles);
    // an empty path (the service does not look at its byte)
    u8 empty;
    ArchivePath path;
    path.type = PATH_TYPE_EMPTY;
    path.data = &empty;
    path.size = sizeof(empty);
    return nn::fs::ipc::FileSystem(CTR::MPCore::detail::s_Session)
        .FormatSaveData(ARCHIVE_ID_SAVE_DATA, path.type, path.data, path.size, SAVE_DATA_BLOCKS, maxDirectories, maxFiles,
                        directoryBuckets, fileBuckets, duplicateData);
}

// 0x003465E8 | nintendogs:bytes-fuzzy [tier A]
nn::Result CreateExtSaveData(u64 saveId, const void* smdh, size_t smdhSize, u32 maxDirectories, u32 maxFiles)
{
    nn::fs::ExtSaveDataSpecifier specifier;
    specifier.Make(MEDIA_TYPE_SDMC, saveId);
    // no size limit
    nn::fs::ipc::FileSystem fileSystem(CTR::MPCore::detail::s_Session);
    nn::Result result = fileSystem.CreateExtSaveData(specifier, maxDirectories, maxFiles, -1, smdh, smdhSize);
    return ConvertExtSaveDataResult(result);
}

// 0x00346744 | nintendogs:bytes [tier A]
nn::Result GetFileSystemSizeCore(s64* totalSize, s64* freeSize, nn::fs::SystemMediaType mediaType)
{
    *totalSize = *freeSize = 0;
    nn::fs::ArchiveResource resource;
    nn::fs::ipc::FileSystem fileSystem(CTR::MPCore::detail::s_Session);
    nn::Result result = fileSystem.GetArchiveResource(&resource, mediaType);
    if (IsFailure(result)) {
        return result;
    }
    *freeSize = static_cast<u64>(resource.freeClusters) * resource.clusterSize;
    *totalSize = static_cast<u64>(resource.partitionClusters) * resource.clusterSize;
    return nn::Result();
}

// 0x003467C0 (name is ours)
nn::Result MountAccessibleSaveData(const char* name, nn::fs::MediaType mediaType, u32 saveId, u8 unknown)
{
    using namespace CTR::MPCore::detail;
    // the path of archive 0x567890B4 (3dbrew): media type, save id, a byte
    struct {
        u32 mediaType;
        u32 saveId;
        u8 unknown;
    } binary;
    binary.mediaType = mediaType;
    binary.saveId = saveId;
    binary.unknown = unknown;
    ArchivePath path;
    path.type = PATH_TYPE_BINARY;
    path.data = reinterpret_cast<const u8*>(&binary);
    path.size = sizeof(binary);
    IArchive* archive;
    nn::Result result = OpenFileServerArchive(&archive, ARCHIVE_ID_ACCESSIBLE_SAVE_DATA, path);
    if (result.IsFailure()) {
        return result;
    }
    result = RegisterArchive(name, archive, false, false);
    if (result.IsFailure()) {
        archive->DeleteObject();
    }
    return result;
}

// 0x003468C4 (name is ours)
nn::Result SetSaveArchiveSecureValue(const char* name, u32 slot, u64 value, bool unknown)
{
    IArchive* archive = CTR::MPCore::detail::FindArchive(name);
    if (archive == 0) {
        return nn::Result(CTR::MPCore::detail::RESULT_ARCHIVE_NOT_FOUND);
    }
    return nn::fs::ipc::FileSystem(CTR::MPCore::detail::s_Session)
        .SetSaveArchiveSecureValue(static_cast<FileServerArchive*>(archive)->GetArchiveHandle(), slot, value, unknown);
}

namespace CTR {
// 0x00346A68 | nintendogs:bytes-fuzzy [tier A]
nn::Result GetSelfSystemMenuData(nn::CTR::SystemMenuData* data)
{
    using namespace MPCore::detail;
    FileServerArchive archive(nn::Handle(), 0);

    // an empty path (the service does not look at its byte)
    u8 empty;
    u64 handle;
    nn::Result result = nn::fs::ipc::FileSystem(s_Session).OpenArchive(&handle, ARCHIVE_ID_SELF_NCCH, PATH_TYPE_EMPTY, &empty, sizeof(empty));
    if (IsFailure(result)) {
        return result;
    }
    archive.Attach(s_Session, handle);

    SelfNcchFilePath filePath = {SELF_NCCH_FILE_TYPE_EXEFS, {'i', 'c', 'o', 'n', 0, 0, 0, 0}};
    ArchivePath path;
    path.type = PATH_TYPE_BINARY;
    path.data = reinterpret_cast<const u8*>(&filePath);
    path.size = sizeof(filePath);
    IFile* file;
    result = archive.OpenFile(&file, path, OPEN_MODE_READ);
    if (IsFailure(result)) {
        return result;
    }
    s32 readSize;
    result = file->TryRead(&readSize, 0, data, sizeof(nn::CTR::SystemMenuData));
    file->Close();
    if (IsFailure(result)) {
        return result;
    }
    return nn::Result();
}

namespace MPCore {
namespace detail {
// (the addresses are at the instantiations below)
template <typename CharT>
IArchive* FindArchive(const CharT* path)
{
    u64 key = MakeArchiveKey(path);
    if (key == 0) {
        return 0;
    }
    ArchiveTableEntry* entry = 0;
    for (u32 i = 0; i < ARCHIVE_TABLE_SIZE; i++) {
        if (s_ArchiveTable[i].key == key) {
            entry = &s_ArchiveTable[i];
            break;
        }
    }
    return entry != 0 ? entry->archive : 0;
}

// 0x001359D4 | tier A
template IArchive* FindArchive<wchar_t>(const wchar_t* path);
// 0x007D35B8 | tier A
template IArchive* FindArchive<char>(const char* path);

// 0x0012925C | fefates:bytes [tier B]
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::TryDeleteFile(const wchar_t* path)
{
    IArchive* archive = FindArchive(path);
    if (archive == 0) {
        return nn::Result(RESULT_ARCHIVE_NOT_FOUND);
    }
    return archive->DeleteFile(GetPathInArchive(path));
}

// 0x001292C8 | nintendogs:callseq-callee [tier A] (with 3 parameters; the binary uses 4)
nn::Result RegisterArchive(const char* name, IArchive* archive, bool unknown, bool isNotOwned)
{
    char buffer[ARCHIVE_NAME_LENGTH];
    u64 key = MakeArchiveKey(GetArchiveName(buffer, name));
    if (key == 0) {
        return nn::Result(RESULT_INVALID_ARGUMENT);
    }
    for (s32 i = 0; i < static_cast<s32>(ARCHIVE_TABLE_SIZE); i++) {
        ArchiveTableEntry& entry = s_ArchiveTable[i];
        if (entry.archive == 0) {
            entry.key = key;
            entry.archive = archive;
            entry.unknown0C = unknown;
            entry.isNotOwned = isNotOwned;
            return nn::Result();
        }
        if (entry.key == key) {
            return nn::Result(RESULT_ALREADY_REGISTERED);
        }
    }
    return nn::Result(RESULT_OUT_OF_OBJECTS);
}

// 0x00129424 | fefates:bytes [tier B]
nn::Result nn::fs::CTR::MPCore::detail::ContentRomFsArchive::Create(ContentRomFsArchive** archive, u32 maxFiles, u32 maxDirectories, void* buffer, size_t bufferSize, bool useCache, const nn::fs::CTR::ProgramDataPath& path)
{
    ContentRomFsArchive* created = new (AllocateBuffer()) ContentRomFsArchive();
    if (created == 0) {
        return nn::Result(RESULT_OUT_OF_OBJECTS);
    }
    // an empty path (the service does not look at its byte)
    u8 empty;
    nn::fs::Attributes attributes = {0};
    nn::Handle handle;
    nn::Result result = nn::fs::ipc::FileSystem(s_Session).OpenFileDirectly(
        &handle, TRANSACTION_NONE, ARCHIVE_ID_SELF_NCCH, PATH_TYPE_EMPTY, &empty, sizeof(empty), PATH_TYPE_BINARY,
        reinterpret_cast<const u8*>(&path), sizeof(path), OPEN_MODE_READ, attributes);
    if (result.IsSuccess()) {
        IFile* file = 0;
        result = created->OpenDirect(&file, handle);
        if (result.IsSuccess()) {
            result = created->Initialize(file, maxFiles, maxDirectories, buffer, bufferSize, useCache);
            if (result.IsFailure()) {
                file->Close();
            }
        }
    }
    if (result.IsSuccess()) {
        *archive = created;
        return nn::Result();
    }
    created->DeleteObject();
    return result;
}

// 0x00129584 | nintendogs:bytes [tier B]
nn::Result OpenSharedExtSaveData(IArchive** archive, const nn::fs::ExtSaveDataSpecifier& specifier)
{
    ArchivePath path;
    path.type = PATH_TYPE_BINARY;
    path.data = reinterpret_cast<const u8*>(&specifier);
    path.size = sizeof(specifier);
    return OpenFileServerArchive(archive, ARCHIVE_ID_SHARED_EXT_SAVE_DATA, path);
}

// 0x00130268
void nn::fs::CTR::MPCore::detail::UserFileSystem::CloseFile(void* file)
{
    if (file != 0) {
        static_cast<IFile*>(file)->Close();
    }
}

// 0x00130280 | fefates:bytes [tier B]
void* nn::fs::CTR::MPCore::detail::ContentRomFsArchive::AllocateBuffer()
{
    nn::os::CriticalSection::ScopedLock lock(s_RomFsArchiveLock);
    // 0x00AE1BC8 (name is ours; guard 0x00975F2C)
    static ObjectHeap s_Heap(sizeof(ContentRomFsArchive), reinterpret_cast<uptr>(s_ContentRomFsArchiveHeapBuffer),
                             sizeof(s_ContentRomFsArchiveHeapBuffer));
    s_pContentRomFsArchiveHeap = &s_Heap;
    return s_Heap.Allocate();
}

// 0x0013616C | nintendogs:bytes [tier A]
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::Initialize(nn::Handle session)
{
    s_Session = session;
    nn::fs::ipc::FileSystem fileSystem(session);
    fileSystem.InitializeWithSdkVersion(SDK_VERSION);
    return nn::Result();
}

// 0x00136198 | nintendogs:bytes-fuzzy [tier A]
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::TryCreateFile(const wchar_t* path, s64 size)
{
    IArchive* archive = FindArchive(path);
    if (archive == 0) {
        return nn::Result(RESULT_ARCHIVE_NOT_FOUND);
    }
    return archive->CreateFile(GetPathInArchive(path), size);
}

// 0x0013AE4C | fefates:bytes [tier B]
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::TryOpenFile(void** file, const wchar_t* path, u32 mode)
{
    IArchive* archive = FindArchive(path);
    if (archive == 0) {
        return nn::Result(RESULT_ARCHIVE_NOT_FOUND);
    }
    IFile* opened;
    nn::Result result = archive->OpenFile(&opened, GetPathInArchive(path), mode);
    if (result.IsSuccess()) {
        *file = opened;
    }
    return result;
}

// 0x00140544 | nintendogs:bytes [tier A]
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::TryReadFile(s32* readSize, void* file, s64 offset, void* buffer,
                                                                    size_t size)
{
    if (file == 0 || buffer == 0) {
        return nn::Result(RESULT_INVALID_ARGUMENT);
    }
    LatencyEmulation(true);
    return static_cast<IFile*>(file)->TryRead(readSize, offset, buffer, size);
}

// 0x001405A4 | nintendogs:bytes [tier A]
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::TryWriteFile(s32* writtenSize, void* file, s64 offset,
                                                                     const void* buffer, size_t size, bool flush)
{
    if (writtenSize == 0 || file == 0 || buffer == 0) {
        return nn::Result(RESULT_INVALID_ARGUMENT);
    }
    LatencyEmulation(false);
    return static_cast<IFile*>(file)->TryWrite(writtenSize, offset, buffer, size, flush);
}

// 0x00140608 | nintendogs:callgraph [tier A]
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::TryGetFileSize(s64* size, const void* file)
{
    if (size == 0 || file == 0) {
        return nn::Result(RESULT_INVALID_ARGUMENT);
    }
    return static_cast<const IFile*>(file)->TryGetSize(size);
}

// 0x00142FB0 | nintendogs:bytes [tier A]
// waits like a slow medium (a debug setting of the system)
void LatencyEmulation(bool isRead)
{
    u32 maxRandom = isRead ? MAX_RANDOM_READ_LATENCY : MAX_RANDOM_WRITE_LATENCY;
    u32 random = 0;
    if (!s_IsLatencyEmulationEnabled) {
        return;
    }
    if (s_IsLatencyRandomized) {
        u32 tick = static_cast<u32>(nn::svc::GetSystemTick());
        if (tick & 0x10) {
            random = maxRandom / ((tick & 0xF) + 1);
        }
    }
    u16 milliSeconds = static_cast<u16>(static_cast<u32>(s_LatencyMilliSeconds) + random);
    if (milliSeconds != 0) {
        nn::os::Thread::SleepImpl(nn::fnd::TimeSpan::FromMilliSeconds(milliSeconds));
    }
}

// 0x00347A40 | nintendogs:callgraph [tier A]
void nn::fs::CTR::MPCore::detail::UserFileSystem::CloseDirectory(void* directory)
{
    if (directory != 0) {
        static_cast<IDirectory*>(directory)->Close();
    }
}

// 0x00347A58 (name is ours)
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::TrySetFileSize(void* file, s64 size)
{
    if (file == 0) {
        return nn::Result(RESULT_INVALID_ARGUMENT);
    }
    return static_cast<IFile*>(file)->TrySetSize(size);
}

// 0x00347A78 | nintendogs:callgraph [tier A]
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::TryOpenDirectory(void** directory, const wchar_t* path)
{
    IArchive* archive = FindArchive(path);
    if (archive == 0) {
        return nn::Result(RESULT_ARCHIVE_NOT_FOUND);
    }
    IDirectory* opened;
    nn::Result result = archive->OpenDirectory(&opened, GetPathInArchive(path));
    if (result.IsSuccess()) {
        *directory = opened;
    }
    return result;
}

// 0x00347B04 | nintendogs:bytes [tier A]
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::TryReadDirectory(s32* readCount, void* directory,
                                                                         nn::fs::DirectoryEntry* entries, s32 count)
{
    if (readCount == 0 || directory == 0) {
        return nn::Result(RESULT_INVALID_ARGUMENT);
    }
    LatencyEmulation(true);
    return static_cast<IDirectory*>(directory)->TryRead(readCount, entries, count);
}

// 0x00347B54 (name is ours)
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::TryCreateDirectory(const wchar_t* path)
{
    IArchive* archive = FindArchive(path);
    if (archive == 0) {
        return nn::Result(RESULT_ARCHIVE_NOT_FOUND);
    }
    return archive->CreateDirectory(GetPathInArchive(path));
}

// 0x00347BC0 (name is ours)
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::TryDeleteDirectory(const wchar_t* path)
{
    IArchive* archive = FindArchive(path);
    if (archive == 0) {
        return nn::Result(RESULT_ARCHIVE_NOT_FOUND);
    }
    return archive->DeleteDirectory(GetPathInArchive(path));
}

// 0x00347C2C | fefates:bytes [tier B]
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::TrySetPriorityForFile(void* file, s32 priority)
{
    if (file == 0) {
        return nn::Result(RESULT_INVALID_ARGUMENT);
    }
    return static_cast<IFile*>(file)->TrySetPriority(priority);
}

// 0x00347C4C (name is ours)
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::TryDeleteDirectoryRecursively(const wchar_t* path)
{
    IArchive* archive = FindArchive(path);
    if (archive == 0) {
        return nn::Result(RESULT_ARCHIVE_NOT_FOUND);
    }
    return archive->DeleteDirectoryRecursively(GetPathInArchive(path));
}

// 0x00347CB8 (the name symbols.json gives 0x00347A58)
nn::Result nn::fs::CTR::MPCore::detail::UserFileSystem::TryFlush(void* file)
{
    if (file == 0) {
        return nn::Result(RESULT_INVALID_ARGUMENT);
    }
    return static_cast<IFile*>(file)->TryFlush();
}

// 0x00347CD8 | fefates:bytes [tier B]
nn::Result OpenDataContent(nn::fs::CTR::MPCore::detail::IArchive** archive, const nn::fs::CTR::DataContentArchivePath& path, u32 maxFiles, u32 maxDirectories, void* buffer, size_t bufferSize, bool useCache)
{
    IArchive* opened = 0;
    nn::Result result;
    ContentRomFsArchive* created = new (ContentRomFsArchive::AllocateBuffer()) ContentRomFsArchive();
    if (created == 0) {
        result = nn::Result(RESULT_OUT_OF_OBJECTS);
    } else {
        NcchArchivePath archivePath;
        archivePath.programId = path.programId;
        archivePath.mediaType = static_cast<nn::fs::MediaType>(path.mediaType);
        NcchFilePath filePath = {0, path.contentIndex, {0, 0, 0}};
        nn::fs::Attributes attributes = {0};
        nn::Handle handle;
        result = nn::fs::ipc::FileSystem(s_Session).OpenFileDirectly(
            &handle, TRANSACTION_NONE, ARCHIVE_ID_NCCH, PATH_TYPE_BINARY, reinterpret_cast<const u8*>(&archivePath),
            sizeof(archivePath), PATH_TYPE_BINARY, reinterpret_cast<const u8*>(&filePath), sizeof(filePath),
            OPEN_MODE_READ, attributes);
        if (result.IsSuccess()) {
            IFile* file;
            result = OpenFileServerFile(&file, handle);
            if (result.IsSuccess()) {
                result = created->Initialize(file, maxFiles, maxDirectories, buffer, bufferSize, useCache);
                if (result.IsFailure()) {
                    file->Close();
                }
            }
        }
        if (result.IsSuccess()) {
            opened = created;
        } else {
            created->DeleteObject();
        }
    }
    if (result.IsFailure()) {
        return result;
    }
    *archive = opened;
    return nn::Result();
}

// 0x00347E94 | nintendogs:bytes [tier A]
nn::Result OpenExtSaveData(IArchive** archive, const nn::fs::ExtSaveDataSpecifier& specifier, bool isBoss)
{
    ArchivePath path;
    path.type = PATH_TYPE_BINARY;
    path.data = reinterpret_cast<const u8*>(&specifier);
    path.size = sizeof(specifier);
    return OpenFileServerArchive(archive, isBoss ? ARCHIVE_ID_BOSS_EXT_SAVE_DATA : ARCHIVE_ID_EXT_SAVE_DATA, path);
}

// 0x003489DC slot 0x30 | fefates:bytes [tier B]
void nn::fs::CTR::MPCore::detail::ContentRomFsArchive::DeleteObject()
{
    this->~ContentRomFsArchive();
    s_pContentRomFsArchiveHeap->Free(this);
}

// 0x00348B3C (name is ours)
nn::Handle GetSession()
{
    return s_Session;
}

// 0x00348B4C | nintendogs:callseq [tier A]
nn::Result OpenSpecialArchiveRaw(IArchive** archive, u32 archiveId)
{
    // an empty path (the service does not look at its byte)
    u8 empty;
    ArchivePath path;
    path.type = PATH_TYPE_EMPTY;
    path.data = &empty;
    path.size = sizeof(empty);
    return OpenFileServerArchive(archive, archiveId, path);
}
} // namespace detail
} // namespace MPCore
} // namespace CTR
} // namespace fs
} // namespace nn

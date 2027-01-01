#include "cfl/cfl_Model.h"

#include <string.h>
#include "cfl/cfl_Database.h"
#include "nn/fs/fs_Api.h"
#include "nn/fs/fs_FileInputStream.h"
#include "nn/err/CTR/CTR_Api.h"

namespace {
// the memory areas and the use of nngx (values of the library; names are ours)
const GLenum MEM_FCRAM = 0x10000;
const GLenum MEM_VRAMA = 0x20000;
const GLenum MEM_VRAMB = 0x30000;
const GLenum MEM_TEXTURE = 0x101;
} // namespace

// the resource archive (names are ours)
// 0x00976288
bool s_NandContentMounted = false;
// 0x0097628C
u32 s_ResFileSize = 0;
// 0x00976290
CFLiDevice* s_pResourceDevice = NULL;

namespace {
// the content of the resource archive and the buffer to mount it (names are ours)
const u64 RESOURCE_CONTENT_ID = 0x0004009B00010202;
// 0x00AE5D40
u8 s_ResourceMountBuffer[0x80];
} // namespace

// 0x00155564 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
void CFLi_InitializeResourceDevice(void** buffer, u32* bufferSize)
{
    s_pResourceDevice = CFLi_InitializeDevice(buffer, bufferSize, "$CFLRES:/CFL_Res.dat", CFLi_GetDeviceInterfaceFile());
}

// 0x00135EF8 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
void CFLi_FinalizeResourceDevice()
{
    CFLi_DestroyDevice(s_pResourceDevice);
    s_pResourceDevice = NULL;
}

// 0x00155B94 (name is ours)
s32 CFLi_MountNandContent()
{
    if (s_NandContentMounted) {
        return CFL_RESULT_SUCCESS;
    }
    size_t size = nn::fs::GetContentRequiredMemorySize(nn::fs::MEDIA_TYPE_NAND, RESOURCE_CONTENT_ID, 0, 2, 2);
    if (size > sizeof(s_ResourceMountBuffer)) {
        nndbgPanic();
    }
    nn::Result result = nn::fs::MountContent("$CFLRES:", nn::fs::MEDIA_TYPE_NAND, RESOURCE_CONTENT_ID, 0, 2, 2,
                                             s_ResourceMountBuffer, sizeof(s_ResourceMountBuffer), false);
    if (result.IsSuccess()) {
        s_NandContentMounted = true;
        return CFL_RESULT_SUCCESS;
    }
    nn::err::CTR::ThrowFatalErrAllIfFailure(result);
    return CFL_RESULT_FILE_ERROR;
}

// 0x00135F18 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
void CFLi_UnmountNandContent()
{
    if (s_NandContentMounted) {
        nn::fs::Unmount("$CFLRES:");
        s_NandContentMounted = false;
    }
}

// the size of CFL_Res.dat, 0 if the content cannot be mounted (name is ours)
// 0x00153098 (name is ours)
u32 CFL_GetResFileSize()
{
    u32 size = 0;
    if (CFLi_MountNandContent() != CFL_RESULT_SUCCESS) {
        return size;
    }
    if (s_ResFileSize != 0) {
        return s_ResFileSize;
    }
    nn::fs::FileInputStream stream;
    nn::Result result = stream.TryInitialize("$CFLRES:/CFL_Res.dat");
    if (result.IsSuccess()) {
        s64 fileSize;
        nn::err::CTR::ThrowFatalErrAllIfFailure(stream.FileBase::TryGetSize(&fileSize));
        size = fileSize;
        stream.Finalize();
        s_ResFileSize = size;
    } else {
        nn::err::CTR::ThrowFatalErrAllIfFailure(result);
    }
    return size;
}

// reads CFL_Res.dat into the buffer (name is ours)
// 0x00153794 (name is ours)
s32 CFL_LoadResFile(void* buffer)
{
    s32 status = CFL_RESULT_BROKEN;
    if (CFLi_MountNandContent() != CFL_RESULT_SUCCESS) {
        return status;
    }
    nn::fs::FileInputStream stream;
    nn::Result result = stream.TryInitialize("$CFLRES:/CFL_Res.dat");
    if (result.IsSuccess()) {
        s64 fileSize;
        nn::err::CTR::ThrowFatalErrAllIfFailure(stream.FileBase::TryGetSize(&fileSize));
        s32 size = fileSize;
        s32 readSize;
        result = stream.FileBase::TryRead(&readSize, buffer, size);
        if (result.IsSuccess() && readSize == size) {
            status = CFL_RESULT_SUCCESS;
        }
        stream.Finalize();
    }
    nn::err::CTR::ThrowFatalErrAllIfFailure(result);
    return status;
}

namespace {
// sets status and value (inline; name is ours)
inline s32 SetResult(CFLiDevice* device, s32 status, s32 value)
{
    device->status = status;
    device->value = value;
    return status;
}

// the result of a failed nn::fs call (inline; name is ours)
inline void SetFsError(CFLiDevice* device)
{
    device->status = CFL_RESULT_FILE_ERROR;
    device->value = CFL_REASON_FS_ERROR;
}

// ends the sequence: the result goes to the manager and the callback (inline; name is ours)
inline void FinishSequence(CFLiDevice* device)
{
    s32 status = device->status;
    if (status == CFL_RESULT_BUSY) {
        return;
    }
    s32 value = device->value;
    CFLi_EndWorkingReason(status, value);
    if (device->callback != NULL) {
        device->callback(device, device->value);
    }
}

// marks an asynchronous operation (inline; name is ours)
inline void BeginWorking()
{
    if (CFL_IsAvailable()) {
        CFLi_GetManager()->working = true;
        CFLi_GetManager()->status = CFL_RESULT_BUSY;
    }
}
} // namespace



// the bits per pixel of the texture formats (name is ours)
// 0x008A4114
const s32 s_TexFormatBits[12] = {4, 8, 4, 8, 8, 16, 16, 16, 24, 16, 16, 32};

namespace {
// the size of a texture with all mip levels (inline; name is ours)
inline u32 GetTextureSize(int width, int height, int mipLevels, int format)
{
    int bits = s_TexFormatBits[format];
    u32 size = 0;
    for (int i = 0; i < mipLevels; i++) {
        size += width * height * bits / 8;
        width >>= 1;
        height >>= 1;
    }
    return size;
}

// rounds up to a power of two (inline; name is ours)
inline int RoundUpPow2(int value)
{
    while ((value & -value) != value) {
        value += value & -value;
    }
    return value;
}
} // namespace

// (the flags are what the caller had in r3: the reference symbols name only two parameters)
// 0x0022BD8C | nintendogs:bytes [tier B]
void CFLiTexHandle::CreateFromRes(const CFLiTexHeader* header, unsigned area)
{
    if (header == NULL) {
        self = NULL;
        return;
    }
    Create(header->width, header->height, header->mipLevels, static_cast<CFLTexWrap>(header->wrapS),
           static_cast<CFLTexWrap>(header->wrapT), static_cast<CFLTexFmt>(header->format), header + 1, area, 0);
}

// a texture in the area; data in FCRAM is used in place when flags are set
// 0x0022BDDC | nintendogs:bytes [tier B]
void CFLiTexHandle::Create(int width, int height, int mipLevels, CFLTexWrap wrapS, CFLTexWrap wrapT,
                           CFLTexFmt format, const void* data, unsigned area, unsigned char flags)
{
    this->format = format;
    this->data = data;
    this->width = width;
    this->height = height;
    this->mipLevels = mipLevels;
    this->wrapS = wrapS;
    this->wrapT = wrapT;
    this->allocatedWidth = RoundUpPow2(width);
    this->allocatedHeight = RoundUpPow2(height);
    this->area = area;
    bool allocate = !(data != NULL && area == MEM_FCRAM && flags != 0);
    this->allocated = allocate;
    self = this;
    u32 size = GetTextureSize(allocatedWidth, allocatedHeight, mipLevels, format);
    if (!allocate) {
        address = reinterpret_cast<uptr>(data);
    } else {
        GxAllocateFunction allocateFunction;
        nngxGetAllocator(&allocateFunction, NULL);
        address = reinterpret_cast<uptr>(allocateFunction(area, MEM_TEXTURE, reinterpret_cast<u32>(this), size));
        if (data != NULL) {
            if (area != MEM_FCRAM) {
                nngxlowStoreDataCache(reinterpret_cast<uptr>(data), size);
                nngxAddVramDmaCommand(data, reinterpret_cast<GLvoid*>(address), size);
                return;
            }
            std::memcpy(reinterpret_cast<void*>(address), data, size);
            nngxlowStoreDataCache(address, size);
            return;
        }
    }
    if (area == MEM_FCRAM) {
        nngxlowStoreDataCache(address, size);
    }
}

// 0x0022BFA4 | nintendogs:bytes [tier B]
void CFLiTexHandle::Delete()
{
    if (self == NULL) {
        return;
    }
    if (allocated) {
        GxFreeFunction freeFunction;
        nngxGetAllocator(NULL, &freeFunction);
        freeFunction(area, MEM_TEXTURE, reinterpret_cast<u32>(self), reinterpret_cast<void*>(address));
    }
    self = NULL;
    width = 0;
    height = 0;
    allocated = false;
}

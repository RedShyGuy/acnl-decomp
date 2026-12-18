#include "decomp.h"
#include "Other/dExtSaveData.h"
#include <nn/fs/fs_Api.h>

namespace {
bool IsFsResult(nn::Result result, s32 begin, s32 end)
{
    return result.GetModule() == 17 && static_cast<s32>(result.GetDescription()) >= begin &&
           static_cast<s32>(result.GetDescription()) <= end;
}

// FS 230-339
s32 ToStatusUnacceptable(nn::Result result)
{
    if (IsFsResult(result, 260, 279)) {
        return extsave::STATUS_UNKNOWN_2;
    }
    if (IsFsResult(result, 280, 334)) {
        return extsave::STATUS_UNKNOWN_1;
    }
    return extsave::STATUS_FAILED;
}
} // namespace

namespace extsave {
// 0x00953640 (name is ours)
const char* s_pMountName = "Ext:";
// 0x00953644 (name is ours)
nn::Result s_LastResult = 0xE7E3FFFF;
// 0x00795F90 (static initializer)

// 0x001E8E0C (name is ours)
const nn::Result* GetLastResult()
{
    return &s_LastResult;
}

// 0x001E8E18 (name is ours)
// mounts the archive; creates it when it does not exist, deletes and recreates it when it is broken
s32 Setup(const void* smdh, size_t smdhSize, u32 maxDirectories, u32 maxFiles, u32 saveId)
{
    bool isMissing = false;
    s32 status = STATUS_OK;
    nn::Result result = nn::fs::MountExtSaveData(s_pMountName, saveId);
    if (result.IsFailure()) {
        if (IsFsResult(result, 100, 179)) {
            if (static_cast<s32>(result.GetDescription()) >= 130) {
                s_LastResult = result;
                return STATUS_UNKNOWN_1;
            }
            isMissing = true;
        } else if (IsFsResult(result, 340, 359)) {
            const s32 deleted = Delete(saveId);
            if (deleted != STATUS_OK) {
                return deleted;
            }
            isMissing = true;
        } else if (IsFsResult(result, 360, 389)) {
            s_LastResult = result;
            return STATUS_UNKNOWN_1;
        } else if (IsFsResult(result, 390, 399)) {
            const s32 deleted = Delete(saveId);
            if (deleted != STATUS_OK) {
                return deleted;
            }
            isMissing = true;
        } else if (IsFsResult(result, 230, 339)) {
            s_LastResult = result;
            return ToStatusUnacceptable(result);
        } else {
            s_LastResult = result;
            return STATUS_FAILED;
        }
    } else {
        nn::fs::Unmount(s_pMountName);
    }
    if (!isMissing) {
        return status;
    }

    result = nn::fs::CreateExtSaveData(saveId, smdh, smdhSize, maxDirectories, maxFiles);
    if (result.IsFailure()) {
        if (IsFsResult(result, 200, 219)) {
            status = STATUS_NOT_ENOUGH_SPACE;
        } else if (IsFsResult(result, 340, 359)) {
            status = STATUS_FAILED;
        } else if (IsFsResult(result, 230, 339)) {
            status = ToStatusUnacceptable(result);
        } else {
            status = STATUS_FAILED;
        }
        s_LastResult = result;
        return status;
    }

    result = nn::fs::MountExtSaveData(s_pMountName, saveId);
    if (result.IsFailure()) {
        if (IsFsResult(result, 100, 179)) {
            status = static_cast<s32>(result.GetDescription()) < 130 ? STATUS_FAILED : STATUS_UNKNOWN_1;
        } else if (IsFsResult(result, 340, 359)) {
            status = STATUS_FAILED;
        } else if (IsFsResult(result, 360, 389)) {
            status = STATUS_UNKNOWN_1;
        } else if (IsFsResult(result, 390, 399)) {
            status = STATUS_FAILED;
        } else if (IsFsResult(result, 230, 339)) {
            status = ToStatusUnacceptable(result);
        } else {
            status = STATUS_FAILED;
        }
        s_LastResult = result;
        return status;
    }
    nn::fs::Unmount(s_pMountName);
    return status;
}

// 0x001E9160 (name is ours)
s32 Delete(u32 saveId)
{
    s32 status = STATUS_OK;
    const nn::Result result = nn::fs::DeleteExtSaveData(saveId);
    if (result.IsFailure()) {
        if (IsFsResult(result, 100, 179)) {
            status = static_cast<s32>(result.GetDescription()) < 130 ? STATUS_FAILED : STATUS_UNKNOWN_1;
        } else if (IsFsResult(result, 280, 334)) {
            status = STATUS_UNKNOWN_1;
        } else {
            status = STATUS_FAILED;
        }
        s_LastResult = result;
    }
    return status;
}

// 0x001E91F0 (name is ours)
bool Exists(u32 saveId)
{
    if (nn::fs::MountExtSaveData(s_pMountName, saveId).IsFailure()) {
        return false;
    }
    nn::fs::Unmount(s_pMountName);
    return true;
}
} // namespace extsave

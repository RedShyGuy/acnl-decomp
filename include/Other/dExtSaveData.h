#pragma once

#include "decomp.h"
#include "types.h"
#include <nn/Result.h>

// The extra data of the game (an ExtSaveData archive, mounted as "Ext:"): created on demand by the BOSS code
// (0x6067FC, save id 0x198E). The functions map the FS results to a status (names are ours).
namespace extsave {
enum Status : s32 {
    STATUS_OK = 0,
    STATUS_UNKNOWN_1 = 1, // FS 130-179, 280-334, 360-389 (also after a failed recreation of a broken archive)
    STATUS_UNKNOWN_2 = 2, // FS 260-279
    STATUS_NOT_ENOUGH_SPACE = 3, // creating: FS 200-219
    STATUS_FAILED = 4, // any other failure
};

const nn::Result* GetLastResult(); // 0x001E8E0C
s32 Setup(const void* smdh, size_t smdhSize, u32 maxDirectories, u32 maxFiles, u32 saveId); // 0x001E8E18
s32 Delete(u32 saveId); // 0x001E9160
bool Exists(u32 saveId); // 0x001E91F0
} // namespace extsave

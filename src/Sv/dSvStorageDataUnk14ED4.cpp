#include "Sv/dSvShared.h"
#include "nn/nstd/nstd_String.h"

#include <string.h>

#include "Sv/dSvChecksum.h"

// A record of the shared data with a letter (SvStorageData::unk_0x14ED4 / unk_0x15164; names are ours).

// 0x001B1EBC (name is ours)
bool SvStorageDataUnk14ED4::TakeOver(const SvStorageDataUnk14ED4& other)
{
    if (other.unk_0x4 != STATE_VALID) {
        return false;
    }
    if (unk_0x4 == STATE_VALID && other.unk_0x8 <= unk_0x8) {
        return false;
    }
    if (other.unk_0x8 == 0) {
        return false;
    }
    if (SvCalcCrc32C(&other.unk_0x4, sizeof(SvStorageDataUnk14ED4) - sizeof(u32), 0xFFFFFFFF, 0xFFFFFFFF) !=
        other.checksum) {
        return false;
    }
    if (!Func7596D0(&other.mail, 0)) {
        return false;
    }
    nnnstdMemCpy(this, &other, sizeof(SvStorageDataUnk14ED4));
    return true;
}

// 0x001B1F60 (name is ours)
u32 SvStorageDataUnk14ED4::GetValidState()
{
    return STATE_VALID;
}

// 0x001B1F68
SvStorageDataUnk14ED4::SvStorageDataUnk14ED4()
{
    checksum = 0;
    unk_0x4 = 0;
    unk_0x8 = 0;
    unk_0xC = 0;
    unk_0xD = 0;
    unk_0xF = 0;
}

// 0x0070BE0C (name is ours)
bool SvStorageDataUnk14ED4::IsValid() const
{
    return unk_0x4 == STATE_VALID;
}

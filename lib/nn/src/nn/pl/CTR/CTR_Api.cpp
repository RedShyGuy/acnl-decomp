#include "nn/pl/CTR/CTR_Api.h"
#include "nn/dbg/dbg_Api.h"
#include "nn/ptm/CTR/detail/ptm_PtmIpc.h"
#include "nn/pl/CTR/pl_GameCoin.h"
#include "nn/err/CTR/CTR_Api.h"
#include "nn/fnd/fnd_DateTime.h"
#include "nn/fs/detail/detail_Api.h"
#include "nn/fs/fs_Api.h"
#include "nn/os/os_Thread.h"
#include "nn/ptm/CTR/CTR_Api.h"

namespace nn {
namespace pl {
namespace CTR {
// the start of the shared font memory block (names are ours)
struct SharedFontHeader
{
    u32 unknown0;           // 0x0
    u32 unknown4;           // 0x4
    u32 size;               // 0x8 size of the font data
    u8 unknown0C[0x74];     // 0xC
    // 0x80 the font data
};

ASSERT_SIZE(SharedFontHeader, 0x80);
// 0x00975F96
bool s_IsGameCoinInitialized;

// 0x0011E078 (name is ours)
void InitializeGameCoin()
{
    if (!s_IsGameCoinInitialized) {
        detail::MountGameCoin();
        detail::CreateGameCoinFile();
        s_IsGameCoinInitialized = true;
    }
}

// 0x00123DC8 (name is ours, after PTM:GetStepHistory)
void GetStepHistory(u16* steps, u32 hours, s64 start)
{
    if (nn::ptm::CTR::detail::PtmIpc::GetStepHistory(steps, hours, start).IsFailure()) {
        nndbgPanic();
    }
}

// 0x00123DE4 | nintendogs:bytes [tier B]
u32 GetTotalStepCount()
{
    u32 count = 0;
    nn::ptm::CTR::detail::PtmIpc::GetTotalStepCount(&count);
    return count;
}

// 0x00130964 (name is ours)
void FinalizeGameCoin()
{
    if (s_IsGameCoinInitialized) {
        detail::UnmountGameCoin();
        s_IsGameCoinInitialized = false;
    }
}
} // namespace CTR
} // namespace pl
} // namespace nn

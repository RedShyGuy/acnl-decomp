// cfg_TransferableId.cpp (file name is ours): GetTransferableId without an argument was a file of its own. Callers in
// the game call it, armlink put it right in front of GetTransferableId(u32), so only "mov r0, #0; nop" is left of it.
#include "nn/cfg/CTR/CTR_Api.h"

namespace nn {
namespace cfg {
namespace CTR {

// 0x00350CAC
u64 GetTransferableId()
{
    return GetTransferableId(0);
}

} // namespace CTR
} // namespace cfg
} // namespace nn

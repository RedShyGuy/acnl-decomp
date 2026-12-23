#include "nn/pia/common/common_ByteOrder.h"

namespace nn {
namespace pia {
namespace common {
// 0x00429870 | fefates:bytes [tier B]
u64 nn::pia::common::ByteOrder::Swap64(unsigned long long value)
{
    return Reverse64(value);
}

} // namespace common
} // namespace pia
} // namespace nn

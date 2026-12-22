#include "nn/dbg/dbg_ApiUsage.h"

namespace nn {
namespace dbg {
namespace detail {
// (no address: armlink removed the empty body and every call)
void RecordApiUsage(s32 /*unknown*/, bit32 /*id*/)
{
    // empty (in the original too)
}
} // namespace detail
} // namespace dbg
} // namespace nn

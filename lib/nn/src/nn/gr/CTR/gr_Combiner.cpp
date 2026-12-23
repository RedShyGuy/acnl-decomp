#include "nn/gr/CTR/gr_Combiner.h"
#include "nn/gr/CTR/detail/gr_Command.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"

namespace nn {
namespace gr {
namespace CTR {
// 0x0034B548 | fefates:bytes-fuzzy [tier B]
nn::gr::CTR::Combiner::Combiner() : m_BufferColorR(0), m_BufferColorG(0), m_BufferColorB(0), m_BufferColorA(0)
{
    for (int i = 0; i < STAGE_COUNT; ++i) {
        m_Stages[i] = Stage(i);
    }
}

} // namespace CTR
} // namespace gr
} // namespace nn

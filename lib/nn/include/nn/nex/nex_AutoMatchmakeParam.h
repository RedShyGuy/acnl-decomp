#pragma once

#include "decomp.h"
#include "nn/nex/nex__DDL_AutoMatchmakeParam.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex18AutoMatchmakeParamE @ 0x008CE6F4
// vtable 0x008FD490 (vptr 0x008FD498), offset_to_top 0, 2 entries
class AutoMatchmakeParam : public ::nn::nex::_DDL_AutoMatchmakeParam
{
public:
    AutoMatchmakeParam(); // 0x00387808
    // (the assignment of the list is inline; name is ours)
    void SetSearchCriteria(const qList<MatchmakeSessionSearchCriteria>& criteria); // 0x00387440
    // 0x0038795C slot 0x00
    // 0x0038794C slot 0x04 (deleting dtor)
    virtual ~AutoMatchmakeParam()
    {
        // nothing to do
    }
};
} // namespace nex
} // namespace nn

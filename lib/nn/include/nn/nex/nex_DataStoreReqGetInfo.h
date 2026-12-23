#pragma once

#include "decomp.h"
#include "nn/nex/nex__DDL_DataStoreReqGetInfo.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex19DataStoreReqGetInfoE @ 0x008CE7CC
// vtable 0x008FD690 (vptr 0x008FD698), offset_to_top 0, 2 entries
class DataStoreReqGetInfo : public ::nn::nex::_DDL_DataStoreReqGetInfo
{
public:
    DataStoreReqGetInfo(); // 0x003930C8
    // 0x00393154 slot 0x00
    // 0x0039311C slot 0x04 (deleting dtor)
    virtual ~DataStoreReqGetInfo()
    {
        // nothing to do: the members and bases are destroyed / constructed by the compiler
    }
};
ASSERT_SIZE(DataStoreReqGetInfo, 0x38);
} // namespace nex
} // namespace nn

#pragma once

#include "decomp.h"
#include "nn/nex/nex__DDL_DataStoreReqPostInfo.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex20DataStoreReqPostInfoE @ 0x008CE874
// vtable 0x008FD804 (vptr 0x008FD80C), offset_to_top 0, 2 entries
class DataStoreReqPostInfo : public ::nn::nex::_DDL_DataStoreReqPostInfo
{
public:
    DataStoreReqPostInfo(); // 0x003962B4
    // 0x00396348 slot 0x00
    // 0x00396308 slot 0x04 (deleting dtor)
    virtual ~DataStoreReqPostInfo()
    {
        // nothing to do: the members and bases are destroyed / constructed by the compiler
    }
};
ASSERT_SIZE(DataStoreReqPostInfo, 0x40);
} // namespace nex
} // namespace nn

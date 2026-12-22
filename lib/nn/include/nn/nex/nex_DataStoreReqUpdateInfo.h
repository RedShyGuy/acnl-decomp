#pragma once

#include "decomp.h"
#include "nn/nex/nex__DDL_DataStoreReqUpdateInfo.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex22DataStoreReqUpdateInfoE @ 0x008CEBB0
// vtable 0x008FE014 (vptr 0x008FE01C), offset_to_top 0, 2 entries
class DataStoreReqUpdateInfo : public ::nn::nex::_DDL_DataStoreReqUpdateInfo
{
public:
    DataStoreReqUpdateInfo(); // 0x0039C1A4
    // 0x0039C238 slot 0x00
    // 0x0039C1F8 slot 0x04 (deleting dtor)
    virtual ~DataStoreReqUpdateInfo()
    {
        // nothing to do: the members and bases are destroyed / constructed by the compiler
    }
};
ASSERT_SIZE(DataStoreReqUpdateInfo, 0x38);
} // namespace nex
} // namespace nn

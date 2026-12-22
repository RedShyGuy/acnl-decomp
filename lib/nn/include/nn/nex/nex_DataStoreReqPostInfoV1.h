#pragma once

#include "decomp.h"
#include "nn/nex/nex__DDL_DataStoreReqPostInfoV1.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex22DataStoreReqPostInfoV1E @ 0x008CEBA4
// vtable 0x008FE004 (vptr 0x008FE00C), offset_to_top 0, 2 entries
class DataStoreReqPostInfoV1 : public ::nn::nex::_DDL_DataStoreReqPostInfoV1
{
public:
    DataStoreReqPostInfoV1(); // 0x0039C0D4
    // 0x0039C168 slot 0x00
    // 0x0039C128 slot 0x04 (deleting dtor)
    virtual ~DataStoreReqPostInfoV1()
    {
        // nothing to do: the members and bases are destroyed / constructed by the compiler
    }
};
ASSERT_SIZE(DataStoreReqPostInfoV1, 0x38);
} // namespace nex
} // namespace nn

#pragma once

#include "decomp.h"
#include "nn/nex/nex__DDL_DataStoreReqGetInfoV1.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex21DataStoreReqGetInfoV1E @ 0x008CEA64
// vtable 0x008FDCCC (vptr 0x008FDCD4), offset_to_top 0, 2 entries
class DataStoreReqGetInfoV1 : public ::nn::nex::_DDL_DataStoreReqGetInfoV1
{
public:
    DataStoreReqGetInfoV1(); // 0x00398430
    // 0x003984B0 slot 0x00
    // 0x00398478 slot 0x04 (deleting dtor)
    virtual ~DataStoreReqGetInfoV1()
    {
        // nothing to do: the members and bases are destroyed / constructed by the compiler
    }
};
ASSERT_SIZE(DataStoreReqGetInfoV1, 0x2C);
} // namespace nex
} // namespace nn

#pragma once

#include "decomp.h"
#include "nn/nex/nex__DDL_DataStoreReqGetAdditionalMeta.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex29DataStoreReqGetAdditionalMetaE @ 0x008CF0F0
// vtable 0x008FF158 (vptr 0x008FF160), offset_to_top 0, 2 entries
class DataStoreReqGetAdditionalMeta : public ::nn::nex::_DDL_DataStoreReqGetAdditionalMeta
{
public:
    DataStoreReqGetAdditionalMeta(); // 0x003BF7A8
    // 0x003BF7FC slot 0x00
    // 0x003BF7DC slot 0x04 (deleting dtor)
    virtual ~DataStoreReqGetAdditionalMeta()
    {
        // nothing to do: the members and bases are destroyed / constructed by the compiler
    }
};
ASSERT_SIZE(DataStoreReqGetAdditionalMeta, 0x30);
} // namespace nex
} // namespace nn

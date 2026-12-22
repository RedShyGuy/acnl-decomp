#pragma once

#include "decomp.h"
#include "nn/nex/nex__DDL_DataStoreRatingInitParam.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex24DataStoreRatingInitParamE @ 0x008CED8C
// vtable 0x008FE768 (vptr 0x008FE770), offset_to_top 0, 2 entries
class DataStoreRatingInitParam : public ::nn::nex::_DDL_DataStoreRatingInitParam
{
public:
    // (inline)
    DataStoreRatingInitParam() {}
    // 0x003B24BC slot 0x00
    // 0x003B24B8 slot 0x04 (deleting dtor)
    virtual ~DataStoreRatingInitParam()
    {
        // nothing to do: the members and bases are destroyed / constructed by the compiler
    }
};
ASSERT_SIZE(DataStoreRatingInitParam, 0x20);
} // namespace nex
} // namespace nn

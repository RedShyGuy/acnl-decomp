#pragma once

#include "decomp.h"
#include "nn/nex/nex__DDL_DataStoreRatingInitParamWithSlot.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex32DataStoreRatingInitParamWithSlotE @ 0x008CF284
// vtable 0x008FF56C (vptr 0x008FF574), offset_to_top 0, 2 entries
class DataStoreRatingInitParamWithSlot : public ::nn::nex::_DDL_DataStoreRatingInitParamWithSlot
{
public:
    // (inline)
    DataStoreRatingInitParamWithSlot() {}
    // 0x003C6EE8 slot 0x00
    // 0x003C6ED8 slot 0x04 (deleting dtor)
    virtual ~DataStoreRatingInitParamWithSlot()
    {
        // nothing to do: the members and bases are destroyed / constructed by the compiler
    }
};
ASSERT_SIZE(DataStoreRatingInitParamWithSlot, 0x28);
} // namespace nex
} // namespace nn

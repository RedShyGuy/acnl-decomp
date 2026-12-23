#pragma once

#include "decomp.h"
#include "nn/nex/nex__DDL_DataStoreRatingInfo.h"
#include "nn/nex/nex_qMap.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex19DataStoreRatingInfoE @ 0x008CE7C0
// vtable 0x008FD680 (vptr 0x008FD688), offset_to_top 0, 2 entries
class DataStoreRatingInfo : public ::nn::nex::_DDL_DataStoreRatingInfo
{
public:
    // 0x00392F60
    DataStoreRatingInfo()
    {
        // nothing to do
    }
    virtual ~DataStoreRatingInfo(); // 0x00392F7C slot 0x00
    // 0x00392F78 slot 0x04 (deleting dtor)
};
ASSERT_SIZE(DataStoreRatingInfo, 0x20);

} // namespace nex
} // namespace nn


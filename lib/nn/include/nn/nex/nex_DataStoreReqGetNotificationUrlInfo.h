#pragma once

#include "decomp.h"
#include "nn/nex/nex__DDL_DataStoreReqGetNotificationUrlInfo.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex34DataStoreReqGetNotificationUrlInfoE @ 0x008CF34C
// vtable 0x008FF6E4 (vptr 0x008FF6EC), offset_to_top 0, 2 entries
class DataStoreReqGetNotificationUrlInfo : public ::nn::nex::_DDL_DataStoreReqGetNotificationUrlInfo
{
public:
    DataStoreReqGetNotificationUrlInfo(); // 0x003CB820
    // 0x003CB8AC slot 0x00
    // 0x003CB86C slot 0x04 (deleting dtor)
    virtual ~DataStoreReqGetNotificationUrlInfo()
    {
        // nothing to do: the members and bases are destroyed / constructed by the compiler
    }
};
ASSERT_SIZE(DataStoreReqGetNotificationUrlInfo, 0x2C);
} // namespace nex
} // namespace nn

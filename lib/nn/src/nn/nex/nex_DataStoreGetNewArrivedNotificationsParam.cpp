#include "nn/nex/nex_DataStoreGetNewArrivedNotificationsParam.h"

namespace nn {
namespace nex {

// 0x007D72C4
template <>
void DDLClassMetaType<DataStoreGetNewArrivedNotificationsParam>::Add(Message* pMessage, const nn::nex::DataStoreGetNewArrivedNotificationsParam& value)
{
    DataStoreGetNewArrivedNotificationsParam::Add(pMessage, value);
}

} // namespace nex
} // namespace nn

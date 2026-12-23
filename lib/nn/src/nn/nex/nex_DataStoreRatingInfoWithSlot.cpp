#include "nn/nex/nex_DataStoreRatingInfoWithSlot.h"

namespace nn {
namespace nex {

// 0x007D5798 | fefates:bytes [tier B]
template <>
void _Type_qvector<DDLClassMetaType<DataStoreRatingInfoWithSlot> >::Extract(Message* pMessage, Type* pVector)
{
    ExtractInline(pMessage, pVector);
}

} // namespace nex
} // namespace nn


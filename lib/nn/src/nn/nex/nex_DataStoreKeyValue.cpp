#include "nn/nex/nex_DataStoreKeyValue.h"

namespace nn {
namespace nex {

// 0x007D4FA4 | fefates:bytes [tier B]
template <>
void _Type_qvector<DDLClassMetaType<DataStoreKeyValue> >::Extract(Message* pMessage, Type* pVector)
{
    ExtractInline(pMessage, pVector);
}

} // namespace nex
} // namespace nn


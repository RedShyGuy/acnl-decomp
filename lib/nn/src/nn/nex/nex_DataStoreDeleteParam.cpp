#include "nn/nex/nex_DataStoreDeleteParam.h"

namespace nn {
namespace nex {

// 0x003B85F8
template <>
void DDLClassMetaType<DataStoreDeleteParam>::Add(Message* pMessage, const nn::nex::DataStoreDeleteParam& value)
{
    DataStoreDeleteParam::Add(pMessage, value);
}

} // namespace nex
} // namespace nn


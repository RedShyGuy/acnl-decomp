#pragma once

#include "decomp.h"
#include "nn/nex/nex__DDL_DataStoreDeleteParam.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex20DataStoreDeleteParamE @ 0x008CE868
// vtable 0x008FD7F4 (vptr 0x008FD7FC), offset_to_top 0, 2 entries
class DataStoreDeleteParam : public ::nn::nex::_DDL_DataStoreDeleteParam
{
public:
    // (inline)
    DataStoreDeleteParam() {}
    // 0x003962B0 slot 0x00
    // 0x003962AC slot 0x04 (deleting dtor)
    virtual ~DataStoreDeleteParam()
    {
        // nothing to do: the members and bases are destroyed / constructed by the compiler
    }
};
ASSERT_SIZE(DataStoreDeleteParam, 0x18);

// (out of line)
template <>
void DDLClassMetaType<DataStoreDeleteParam>::Add(Message* pMessage, const nn::nex::DataStoreDeleteParam& value);
} // namespace nex
} // namespace nn


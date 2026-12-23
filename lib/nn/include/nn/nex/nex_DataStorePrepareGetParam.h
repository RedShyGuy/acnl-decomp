#pragma once

#include "decomp.h"
#include "nn/nex/nex__DDL_DataStorePrepareGetParam.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex24DataStorePrepareGetParamE @ 0x008CED74
// vtable 0x008FE748 (vptr 0x008FE750), offset_to_top 0, 2 entries
class DataStorePrepareGetParam : public ::nn::nex::_DDL_DataStorePrepareGetParam
{
public:
    DataStorePrepareGetParam(); // 0x003B2348 | fefates:callgraph [tier C]
    // 0x003B2464 slot 0x00
    // 0x003B2414 slot 0x04 (deleting dtor)
    virtual ~DataStorePrepareGetParam()
    {
        // nothing to do: the members and bases are destroyed / constructed by the compiler
    }
};
ASSERT_SIZE(DataStorePrepareGetParam, 0x40);
} // namespace nex
} // namespace nn

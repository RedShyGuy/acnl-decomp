#pragma once

#include "decomp.h"
#include "nn/nex/nex__DDL_DataStorePrepareUpdateParam.h"

namespace nn {
namespace nex {
// RTTI N2nn3nex27DataStorePrepareUpdateParamE @ 0x008CF018
// vtable 0x008FEF3C (vptr 0x008FEF44), offset_to_top 0, 2 entries
class DataStorePrepareUpdateParam : public ::nn::nex::_DDL_DataStorePrepareUpdateParam
{
public:
    // (inline)
    DataStorePrepareUpdateParam()
    {
        m_DataId = 0;
        m_Size = 0;
        m_UpdatePassword = 0;
        m_ExtraData.clear();
    }
    // 0x003BCF78 slot 0x00
    // 0x003BCF28 slot 0x04 (deleting dtor)
    virtual ~DataStorePrepareUpdateParam()
    {
        // nothing to do: the members and bases are destroyed / constructed by the compiler
    }
};
ASSERT_SIZE(DataStorePrepareUpdateParam, 0x30);
} // namespace nex
} // namespace nn

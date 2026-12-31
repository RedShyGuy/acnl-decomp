#pragma once

#include "decomp.h"
#include "nn/nex/nex_DDLTypes.h"
#include "nn/nex/nex_RootObject.h"

namespace nn {
namespace nex {
// The DDL part of DataStorePermission (DataStore). The member names are from the DDL declarations in the binary.
// RTTI N2nn3nex24_DDL_DataStorePermissionE @ 0x008CEE38
// vtable 0x008FE958 (vptr 0x008FE960), offset_to_top 0, 2 entries
class _DDL_DataStorePermission : public ::nn::nex::RootObject
{
public:
    // (inline)
    _DDL_DataStorePermission() : m_StructureVersion(0), m_RecipientIds(0) {}
    // 0x003B5780 (deleting dtor)
    virtual ~_DDL_DataStorePermission() {} // 0x003B57A8 slot 0x00
    _DDL_DataStorePermission& operator=(const _DDL_DataStorePermission& other); // 0x003B57CC

    static void Add(nn::nex::Message* pMessage, const nn::nex::_DDL_DataStorePermission& data); // 0x007D70EC
    static void Extract(nn::nex::Message* pMessage, nn::nex::_DDL_DataStorePermission* pData); // 0x007D71FC

    u8 m_StructureVersion; // 0x04
    u8 m_Permission; // 0x05
    qVector<u32> m_RecipientIds; // 0x08
};
ASSERT_OFFSET(_DDL_DataStorePermission, m_RecipientIds, 0x8);
ASSERT_SIZE(_DDL_DataStorePermission, 0x14);
} // namespace nex
} // namespace nn

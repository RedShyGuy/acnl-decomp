#include "nn/nex/nex_DataStorePermission.h"

namespace nn {
namespace nex {
// 0x00392DE0 | fefates:bytes [tier B]
nn::nex::DataStorePermission::DataStorePermission(nn::nex::DataStoreConstants::Permission permission, const nn::nex::qVector<unsigned int>& recipientIds)
{
    m_Permission = permission;
    m_RecipientIds = recipientIds;
}

// 0x00392E50
nn::nex::DataStorePermission::DataStorePermission(const nn::nex::DataStorePermission& other) : _DDL_DataStorePermission(other)
{
    // nothing to do: the members and bases are destroyed / constructed by the compiler
}

} // namespace nex
} // namespace nn

#include "nn/pia/local/local_UdsNetworkDescription.h"
#include "byteswap.h"
#include "nn/pia/common/common_Result.h"
#include "nn/pia/common/common_RootObject.h"
#include <string.h>

namespace nn {
namespace pia {
namespace local {
namespace {
// NetworkDescriptionElement::attribute (big endian): no more clients
const u16 ATTRIBUTE_CLIENTS_DISALLOWED = 2;
const u32 BSSID_SIZE = 6;
} // namespace

// 0x0041D5B4 (name is ours)
void nn::pia::local::UdsNetworkDescription::Copy(const nn::pia::local::LocalNetworkDescription* pDescription)
{
    m_Description = static_cast<const UdsNetworkDescription*>(pDescription)->m_Description;
}

// 0x0073155C (name is ours)
void nn::pia::local::UdsNetworkDescription::GetBssid(u8* pBssid) const
{
    if (!common::IsValidPointer(pBssid)) {
        return;
    }
    std::memcpy(pBssid, m_Description.m_Bssid, BSSID_SIZE);
}

// 0x00731598 | fefates:bytes
bool nn::pia::local::UdsNetworkDescription::IsOpened() const
{
    if (!m_Description.m_IsInitialized) {
        return false;
    }
    return (ByteSwap16(m_Description.m_Element.attribute) & ATTRIBUTE_CLIENTS_DISALLOWED) == 0;
}

} // namespace local
} // namespace pia
} // namespace nn

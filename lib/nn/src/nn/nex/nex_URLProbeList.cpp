#include "nn/nex/nex_URLProbeList.h"
#include "nn/nex/nex_String.h"

namespace nn {
namespace nex {
// 0x00361678 | fefates:bytes [tier B]
nn::nex::URLProbe* nn::nex::URLProbeList::FindProbe(const nn::nex::StationURL& url)
{
    for (iterator it = begin(); it != end(); ++it) {
        bool isFound = false;
        if (it->m_URL.GetAddress() == url.GetAddress()) {
            isFound = it->m_URL.GetParamValue(StationURL::KEY_RV_CONNECTION_ID, 0) == url.GetParamValue(StationURL::KEY_RV_CONNECTION_ID, 0);
        }
        if (isFound) {
            return &*it;
        }
    }
    return NULL;
}

// 0x003617A0 slot 0x00 | fefates:bytes
// 0x00361770 (deleting dtor)
nn::nex::URLProbeList::~URLProbeList()
{
    // nothing to do: the list is destroyed by the base
}

} // namespace nex
} // namespace nn


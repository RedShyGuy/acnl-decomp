#include "nn/nex/nex_PRUDPEndPointMap.h"

namespace nn {
namespace nex {
// 0x003833E4 | fefates:bytes [tier B]
nn::nex::PRUDPEndPoint* nn::nex::PRUDPEndPointMap::Locate(const nn::nex::InetAddress& address, nn::nex::VirtualPort port)
{
    iterator it = find(EndPointUniqueID(address, port));
    if (it == end()) {
        return NULL;
    }
    return it->second;
}

} // namespace nex
} // namespace nn


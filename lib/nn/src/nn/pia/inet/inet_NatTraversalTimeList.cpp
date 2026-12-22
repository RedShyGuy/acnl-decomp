#include "nn/pia/inet/inet_NatTraversalTimeList.h"

namespace nn {
namespace pia {
namespace inet {
// 0x003FFE2C | fefates:bytes-fuzzy [tier B]
void nn::pia::inet::NatTraversalTimeList::Add(const nn::pia::inet::NatTraversalTime& time)
{
    NatTraversalTime* pTime = Find(time.m_Location);
    if (pTime == NULL) {
        pTime = PushBackNew();
        if (pTime == NULL) {
            return;
        }
    }
    time.Trace(0x8000);
    *pTime = time;
}

// 0x003FFF40 | fefates:bytes [tier B]
nn::pia::inet::NatTraversalTime* nn::pia::inet::NatTraversalTimeList::Find(const nn::pia::transport::StationLocation& location)
{
    for (Iterator it = Begin(); it != End(); ++it) {
        if (IsSameLocation(*it, location)) {
            return &*it;
        }
    }
    return NULL;
}

// 0x003FFFB0 | fefates:bytes [tier B]
void nn::pia::inet::NatTraversalTimeList::Remove(const nn::pia::transport::StationLocation& location)
{
    for (Iterator it = Begin(); it != End();) {
        NatTraversalTime* pTime = &*it;
        if (IsSameLocation(*pTime, location)) {
            pTime->Trace(0x8000);
            ++it;
            pTime->~NatTraversalTime();
            Erase(pTime);
        } else {
            ++it;
        }
    }
}

} // namespace inet
} // namespace pia
} // namespace nn

#include "nn/nex/nex_StationContactInfo.h"
#include "nn/nex/nex_String.h"

namespace nn {
namespace nex {
// 0x00390314 | fefates:bytes [tier B]
nn::nex::StationContactInfo::StationContactInfo(const nn::nex::qList<nn::nex::StationURL>& urls)
{
    m_Rvcid = 0;
    for (qList<StationURL>::const_iterator it = urls.begin(); it != urls.end(); ++it) {
        const StationURL& url = *it;
        if (url.GetParamValue(StationURL::KEY_RV_CONNECTION_ID, 0) != 0) {
            u32 rvcid = url.GetParamValue(StationURL::KEY_RV_CONNECTION_ID, 0);
            if (m_Rvcid != 0 && m_Rvcid != rvcid) {
                continue;
            }
            m_Rvcid = rvcid;
        }
        m_URLs.push_back(url);
    }
}

// 0x003903E0 slot 0x00 | fefates:bytes
// 0x003903B0 (deleting dtor)
nn::nex::StationContactInfo::~StationContactInfo()
{
    // nothing to do
}

// 0x0072C2B8 | fefates:bytes [tier B]
void nn::nex::StationContactInfo::SortAndFilterTarget(nn::nex::StationContactInfo& target) const
{
    bool isSameNAT = false;
    u32 publicCount = 0;
    for (qList<StationURL>::iterator itTarget = target.m_URLs.begin(); itTarget != target.m_URLs.end() && !isSameNAT; ++itTarget) {
        if (!(itTarget->GetParamValue(StationURL::KEY_TYPE, 0) & StationURL::TYPE_PUBLIC)) {
            continue;
        }
        for (qList<StationURL>::const_iterator it = m_URLs.begin(); it != m_URLs.end() && !isSameNAT; ++it) {
            if (it->GetAddress() == itTarget->GetAddress()) {
                isSameNAT = true;
            }
        }
        publicCount++;
    }
    if (publicCount == 0) {
        return;
    }
    qList<StationURL> urls;
    if (isSameNAT) {
        for (qList<StationURL>::iterator it = target.m_URLs.begin(); it != target.m_URLs.end(); ++it) {
            if (!(it->GetParamValue(StationURL::KEY_TYPE, 0) & StationURL::TYPE_PUBLIC)) {
                urls.push_back(*it);
            }
        }
    }
    for (qList<StationURL>::iterator it = target.m_URLs.begin(); it != target.m_URLs.end(); ++it) {
        if (it->GetParamValue(StationURL::KEY_TYPE, 0) & StationURL::TYPE_PUBLIC) {
            urls.push_back(*it);
        }
    }
    target.m_URLs = urls;
}

} // namespace nex
} // namespace nn

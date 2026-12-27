#pragma once

#include "decomp.h"
#include "nn/nstd/nstd_String.h"
#include "nn/pia/local/local_LocalNetwork.h"
#include "nn/pia/local/local_LocalSessionInfo.h"
#include "nn/pia/local/local_UdsNetworkDescription.h"

namespace nn {
namespace pia {
namespace local {
// RTTI N2nn3pia5local14UdsSessionInfoE @ 0x008CFAEC
// vtable 0x009008B4 (vptr 0x009008BC), offset_to_top 0, 18 entries
//
// A found session of the uds network: its description and its stations. The member names are
// ours.
class UdsSessionInfo : public ::nn::pia::local::LocalSessionInfo
{
public:
    static const s32 STATION_INFO_NUM = 12;

    UdsSessionInfo(); // 0x004168B4
    // (a nop that falls into the destructor of LocalSessionInfo)
    virtual ~UdsSessionInfo(); // 0x00416BDC slot 0x00
    // 0x00416938 slot 0x04 (deleting dtor)
    // 0x00730084 slot 0x08
    virtual u8 GetSubId() const
    {
        if (!m_IsValid) {
            return 0;
        }
        return m_Description.m_Description.GetSubId();
    }
    // 0x007300A0 slot 0x0C
    virtual u32 GetSessionId() const
    {
        if (!common::IsValidPointer(LocalNetwork::s_pInstance) || !m_IsValid) {
            return 0;
        }
        return LocalNetwork::GetSessionId(&m_Description);
    }
    // 0x007301A0 slot 0x10
    virtual u8 GetCurrentParticipants() const
    {
        if (!m_IsValid) {
            return 0;
        }
        return m_Description.m_Description.GetNodeCount();
    }
    // 0x007300E0 slot 0x18
    virtual u8 GetMaxParticipants() const
    {
        if (!m_IsValid) {
            return 0;
        }
        return m_Description.m_Description.GetNodeCountMax();
    }
    // 0x00730214 slot 0x1C
    virtual bool IsOpened() const
    {
        if (!m_IsValid) {
            return false;
        }
        return m_Description.IsOpened();
    }
    virtual void Clear(); // 0x00416868 slot 0x20
    virtual void Trace(u64 flag) const; // 0x004168B0 slot 0x24
    virtual nn::Result GetApplicationData(void* pBuffer, u32 bufferSize) const; // 0x0041672C slot 0x28
    virtual nn::Result GetApplicationDataSize(u32* pSize) const; // 0x004167C4 slot 0x2C
    // 0x007300FC slot 0x34
    virtual nn::Result GetStationInfos(nn::pia::local::LocalStationInfoBuffer* pBuffer) const
    {
        if (!m_IsValid) {
            return common::RESULT_INVALID_STATE;
        }
        if (!common::IsValidPointer(pBuffer)) {
            return common::RESULT_INVALID_ARGUMENT;
        }
        for (u32 i = 0; i < pBuffer->m_InfoNum; i++) {
            LocalStationInfo& info = pBuffer->m_pInfos[i];
            info.m_Role = m_StationInfos[i].m_Role;
            nnnstdMemCpy(info.m_UserName, m_StationInfos[i].m_UserName, sizeof(info.m_UserName));
            nnnstdMemCpy(info.m_ScrambledLocalFriendCode, m_StationInfos[i].m_ScrambledLocalFriendCode, sizeof(info.m_ScrambledLocalFriendCode));
        }
        return nn::Result();
    }
    virtual nn::Result GetBssid(u8* pBssid) const; // 0x007301C4 slot 0x38
    virtual const nn::pia::local::LocalNetworkDescription* GetNetworkDescription() const { return &m_Description; } // 0x007301BC slot 0x3C
    virtual void SetNetworkDescription(const nn::pia::local::LocalNetworkDescription* pDescription); // 0x00416844 slot 0x40
    virtual nn::Result UpdateStationInfos(u32 index); // 0x004167A8 slot 0x44

    nn::pia::local::UdsNetworkDescription m_Description;               // 0x008
    nn::pia::local::LocalStationInfo m_StationInfos[STATION_INFO_NUM]; // 0x114
};
ASSERT_SIZE(UdsSessionInfo, 0x2F4);
} // namespace local
} // namespace pia
} // namespace nn

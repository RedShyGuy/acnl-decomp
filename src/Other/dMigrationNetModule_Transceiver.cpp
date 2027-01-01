#include <string.h>

#include "net/dSystemCallback.h"
#include "Other/dMigrationNetModule_Transceiver.h"
#include "Other/dMoveFromTalkReceptBase.h"
#include "script/dWordCPtrSv.h"
#include "script/dWordPtrSv.h"

// (the inline body of script::WordPtrSv::CopyFrom; the header here has it out of line)
static inline void CopyWord(const script::WordPtrSv& dst, const script::IWord& src)
{
    script::WordPtrSv& word = const_cast<script::WordPtrSv&>(dst);
    word.Copy(src);
}

// ctor candidate(s) 0x0029CD6C, 0x002CFD00 (unverified)
MigrationNetModule::Transceiver::Transceiver()
{
}

// 0x0050D024 slot 0x00
// 0x002E4974 (deleting dtor)
MigrationNetModule::Transceiver::~Transceiver()
{
}

// 0x002E4894 slot 0x08
bool MigrationNetModule::Transceiver::OnJoinApproval(const char16* name, u32 length)
{
    u64 value = m_StationId.m_Low;
    value |= static_cast<u64>(m_StationId.m_High) << 32;
    const nn::pia::StationId invalid(0xFFFFFFFD, 0xFFFFFFFF);
    const u64 invalidValue = invalid.m_Low | (static_cast<u64>(invalid.m_High) << 32);
    if (value != invalidValue) {
        return false;
    }
    return true;
}

// 0x002E48BC slot 0x0C
void MigrationNetModule::Transceiver::OnStationJoined(const nn::pia::StationId& stationId, const char16* name, u32 length, u32 frame)
{
    script::WordCPtrSv source(name, length + 1);
    m_StationId = stationId;
    CopyWord(script::WordPtrSv(m_Name, 11), source);
}

// 0x002E4854 slot 0x10
void MigrationNetModule::Transceiver::OnStationLeft(const nn::pia::StationId& stationId, u32 frame)
{
    u32 mHigh = m_StationId.m_High;
    u32 stationLow = stationId.m_Low;
    u32 stationHigh = stationId.m_High;
    u32 mLow = m_StationId.m_Low;
    if (((stationLow ^ mLow) | (stationHigh ^ mHigh)) == 0) {
        m_StationId = nn::pia::StationId(0xFFFFFFFD, 0xFFFFFFFF);
        memset(m_Name, 0, sizeof(m_Name));
    }
}

// 0x002E4924 slot 0x14
void MigrationNetModule::Transceiver::OnReceive(const nn::pia::StationId& stationId, const void* data, u32 size)
{
    u32 mHigh = m_StationId.m_High;
    u32 stationLow = stationId.m_Low;
    u32 stationHigh = stationId.m_High;
    if (((stationLow ^ m_StationId.m_Low) | (stationHigh ^ mHigh)) == 0) {
        if (m_pReceiveCallback != NULL) {
            m_pReceiveCallback(data, size, m_pReceiveContext);
        }
    }
}

// the shared BitFlag5::Set (the original has it in another unit; an inline definition is not emitted here)
// 0x00814D20
inline void BitFlag5::Set(u32 bit, bool on)
{
    u8* bits = &(&m_Bits)[bit >> 3];
    const u32 mask = 1 << (bit & 7);
    if (on) {
        if (bit < BIT_NUM) {
            *bits |= mask;
        }
    } else {
        if (bit < BIT_NUM) {
            *bits &= ~mask;
        }
    }
}


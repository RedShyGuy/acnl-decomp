#include "Other/dVisitorLocalInfo.h"
#include "Other/dVisitorLocalInfo_SingletonDisposer_.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvNpcMove.h"
#include "Sv/dSvPlayer.h"
#include "nn/nstd/nstd_String.h"
#include "sead/seadNew.h"

#include <string.h>

// 0x0095EF84
VisitorLocalInfo* VisitorLocalInfo::s_pInstance = NULL;
// 0x0095EF88
VisitorLocalInfo::SingletonDisposer_* VisitorLocalInfo::s_pSingletonDisposer = NULL;

// 0x002C2764
SvTownFlags* VisitorLocalInfo::GetTownFlags()
{
    if (m_HasTownFlags) {
        return &m_TownFlags;
    }
    SvGardenData* data = &GetGardenPlus()->data;
    return &data->townData.townFlags;
}

// 0x002C2790
VisitorLocalInfo* VisitorLocalInfo::createInstance(sead::Heap* heap)
{
    if (s_pInstance == NULL) {
        u8* buffer = new (heap, 4) u8[sizeof(VisitorLocalInfo)];
        s_pSingletonDisposer = new (buffer + offsetof(VisitorLocalInfo, m_SingletonDisposerBuf)) SingletonDisposer_(heap);
        s_pInstance = buffer != NULL ? new (buffer) VisitorLocalInfo() : NULL;
    }
    return s_pInstance;
}

// 0x002C27F4
u8* VisitorLocalInfo::GetByte41()
{
    if (m_HasByte41) {
        return &m_Byte41.value;
    }
    // 0x0095EF80 (guard 0x0095EF90)
    static Byte41 s_DefaultByte41;
    s_DefaultByte41.ClearAll();
    return &s_DefaultByte41.value;
}

// 0x002C289C slot 0x00
// 0x002C2858 (deleting dtor)
VisitorLocalInfo::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pSingletonDisposer) {
        s_pSingletonDisposer = NULL;
        s_pInstance = NULL;
    }
}

// 0x002C28D0
VisitorLocalInfo::Flags* VisitorLocalInfo::GetFlags()
{
    if (m_HasFlags) {
        return &m_Flags;
    }
    // 0x0095EF98 (guard 0x0095EF8C)
    static Flags s_DefaultFlags;
    s_DefaultFlags.ClearAll();
    return &s_DefaultFlags;
}

// 0x002C293C
u8* VisitorLocalInfo::GetByte42()
{
    if (m_HasByte42) {
        return &m_Byte42.value;
    }
    // 0x0095EF81 (guard 0x0095EF94)
    static Byte42 s_DefaultByte42;
    s_DefaultByte42.ClearAll();
    return &s_DefaultByte42.value;
}

// 0x002C2A78
void VisitorLocalInfo::SetupByte41()
{
    m_HasByte41 = true;
    m_Byte41.ClearAll();
}

// 0x002C2A90
void VisitorLocalInfo::ResetByte41()
{
    m_HasByte41 = false;
    m_Byte41.ClearAll();
}

// 0x002C2AA8
void VisitorLocalInfo::SetupTownFlags()
{
    SvGardenData* data = &GetGardenPlus()->data;
    nnnstdMemCpy(&m_TownFlags, &data->townData.townFlags, sizeof(SvTownFlags));
    m_HasTownFlags = true;
}

// 0x002C2ADC
void VisitorLocalInfo::SetupTownHash()
{
    m_TownHash = HashTownId(&GetGardenData()->townData.townData1);
    m_HasTownHash = true;
}

// 0x002C2B04
void VisitorLocalInfo::ResetTownFlags()
{
    m_HasTownFlags = false;
}

// 0x002C2B10
void VisitorLocalInfo::SetupFlags()
{
    m_HasFlags = true;
    m_Flags.ClearAll();
}

// 0x002C2B28
void VisitorLocalInfo::ResetTownHash()
{
    m_HasTownHash = false;
}

// 0x002C2B34
void VisitorLocalInfo::SetupByte42()
{
    m_HasByte42 = true;
    m_Byte42.ClearAll();
    SvPlayerData* players = &GetGardenPlus()->data.players;
    BitSet32 candidates;
    candidates.Init(4, false);
    for (s32 i = 0; i < 4; i++) {
        const u8 saveNo = i;
        if (!SvIsAnyPlayerSaveNo(static_cast<PlayerSaveNumber>(saveNo))) {
            continue;
        }
        SvPlayer* player = Func302030(players, saveNo);
        if (player == NULL || player->playerInfo.IsValid()) {
            candidates.Add(i);
        }
    }
    for (s32 n = 0; n < 3 && candidates.count > 0; n++) {
        const s32 pick = candidates.PickRandom();
        candidates.Remove(pick);
        m_Byte42.SetPlayer(pick);
    }
}

// 0x002C2CDC
void VisitorLocalInfo::ResetFlags()
{
    m_HasFlags = false;
    m_Flags.ClearAll();
}

// 0x002C2CF4
void VisitorLocalInfo::ResetByte42()
{
    m_HasByte42 = false;
    m_Byte42.ClearAll();
}

// 0x002C2D70
VisitorLocalInfo::VisitorLocalInfo() : m_TownHash(0)
{
    m_HasTownFlags = false;
    m_HasFlags = false;
    m_HasByte41 = false;
    m_HasByte42 = false;
    m_HasTownHash = false;
}

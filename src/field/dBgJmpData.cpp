#include "field/dBgJmpData.h"

#include "Other/dHeapInit.h"
#include "Sv/dSvBgName.h"
#include "sead/seadExpHeap.h"

namespace {
const char* const OUTDOOR_PATH = "Bg/Data/grd_jmp.bin";
const char* const INDOOR_PATH = "Bg/Data/idr_jmp.bin";
} // namespace

// 0x001C2674 (name is ours)
BgJmpData::~BgJmpData()
{
    // (only the members are destroyed)
}

// 0x003044DC (name is ours)
BgJmpData* BgJmpData::GetInstance()
{
    // 0x0098B134 (guard 0x0094FD4C)
    static BgJmpData s_Instance;
    return &s_Instance;
}

// 0x001C2410 (name is ours)
bool BgJmpData::LoadIndoor(sead::Heap* heap)
{
    if (m_Indoor.m_pData == NULL && !m_Indoor.Load(sead::SafeStringBase<char>(INDOOR_PATH), heap, 4)) {
        return false;
    }
    return true;
}

// 0x001C2474 (name is ours)
bool BgJmpData::ReadOutdoor()
{
    sead::Heap* heap = HeapInit::s_pFieldHeap;
    if (heap == NULL) {
        return true;
    }
    return m_Outdoor.Read(sead::SafeStringBase<char>(OUTDOOR_PATH), heap, 4);
}

// 0x001C24D8 (name is ours)
bool BgJmpData::ReadIndoor(sead::Heap* heap)
{
    if (heap == NULL) {
        return true;
    }
    return m_Indoor.Read(sead::SafeStringBase<char>(INDOOR_PATH), heap, 4);
}

// 0x001C2530 (name is ours)
bool BgJmpData::LoadIndoorBuffered(sead::Heap* heap)
{
    if (heap == NULL) {
        return true;
    }
    return m_Indoor.LoadBuffered(sead::SafeStringBase<char>(INDOOR_PATH), heap, 4);
}

// (falls into LoadSplit::Reset)
// 0x00139580 (name is ours)
void BgJmpData::UnloadIndoor()
{
    m_Indoor.Reset();
}

// 0x001C2588 (name is ours)
const JmpUnit* BgJmpData::GetUnits(u32 bgName) const
{
    if (bgName <= BG_NAME_GRD_CAMP_1) {
        if (IsOutdoorBgName(bgName) && m_Outdoor.m_pData != NULL) {
            return reinterpret_cast<const JmpUnit*>(m_Outdoor.m_pData) + bgName * GROUND_UNIT_NUM;
        }
    } else if (IsIndoorBgName(bgName) && m_Indoor.m_pData != NULL) {
        return reinterpret_cast<const JmpUnit*>(m_Indoor.m_pData) +
               (bgName - BG_NAME_IDR_ROOM_1_T_4_S) * GROUND_UNIT_NUM;
    }
    return NULL;
}

// 0x001C25FC (name is ours)
const JmpUnit* BgJmpData::GetOutdoorUnits(u32 bgName) const
{
    if (IsOutdoorBgName(bgName) && m_Outdoor.m_pData != NULL) {
        return reinterpret_cast<const JmpUnit*>(m_Outdoor.m_pData) + bgName * GROUND_UNIT_NUM;
    }
    return NULL;
}

// 0x001C2630 (name is ours)
const JmpUnit* BgJmpData::GetIndoorUnits(u32 bgName) const
{
    if (IsIndoorBgName(bgName) && m_Indoor.m_pData != NULL) {
        return reinterpret_cast<const JmpUnit*>(m_Indoor.m_pData) +
               (bgName - BG_NAME_IDR_ROOM_1_T_4_S) * GROUND_UNIT_NUM;
    }
    return NULL;
}

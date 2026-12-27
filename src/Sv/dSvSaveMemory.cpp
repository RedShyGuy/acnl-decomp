#include "Sv/dSvSaveMemory.h"
#include "Player/dPlayerWork.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Sv/dSvTownTune.h"
#include "nn/nstd/nstd_String.h"

#include <string.h>

#include "Other/dHeapInit.h"
#include "Other/dSaveProcess.h"
#include "Other/dVisitorLocalInfo.h"
#include "Sound/dSoundMgr.h"
#include "Bs/dBsSvMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvChecksum.h"
#include "ssys/ma/dAllocator.h"
#include "Sv/dSvHolder.h"
#include "Sv/dSvProcExtern.h"
#include "event/event_Api.h"
#include "event/event_Extern.h"
#include "sead/seadGlobalRandom.h"
#include "netgame/dGameFunctions.h"
#include "netgame/dPacketHandlers.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "nn/fs/fs_Api.h"
#include "sead/seadExpHeap.h"
#include "field/dBgJmpData.h"
#include "field/dStrcMap.h"

// 0x005CB0A8 (name is ours)
bool SvIsCrcValid(const void* base, const void* data, u32* checksum, u32 size, bool isLogged)
{
    (void)isLogged;
    const u32 expected = *checksum;
    *checksum = 0;
    const bool isValid = SvCalcCrc32C(data, size - (static_cast<const u8*>(data) - static_cast<const u8*>(base)),
                                      0xFFFFFFFF, 0xFFFFFFFF) == expected;
    *checksum = expected;
    return isValid;
}

// 0x005CB0EC (name is ours)
ssys::ma::Allocator* SvGetSaveAllocator()
{
    return g_SvSaveMemory.pAllocator;
}

// 0x005CB0FC (name is ours)
bool SvCheckSecureValue()
{
    return nn::fs::CheckSaveDataSecureValue(g_SvSaveMemory.pData->secureValue.secureValue);
}

// 0x005CB110 (name is ours)
u16 SvGetSaveVerifier()
{
    return 158;
}

// 0x005CB118 (name is ours)
void SvIncrementSecureValue()
{
    u64& secureValue = g_SvSaveMemory.pData->secureValue.secureValue;
    secureValue++;
    if (secureValue == 0) {
        secureValue++;
    }
}

// 0x005CB158 (name is ours)
void* SvPrepareSaveWrite(const void* data, u32 size, u32 offset)
{
    if (static_cast<u64>(size) + offset > sizeof(SvGardenPlus) || g_SvSaveMemory.pCopy == NULL) {
        return const_cast<void*>(data);
    }
    u8* part = reinterpret_cast<u8*>(g_SvSaveMemory.pCopy) + offset;
    nnnstdMemCpy(part, data, size);
    SvGardenPlus* copy = g_SvSaveMemory.pCopy;
    copy->data.UpdateChecksums();
    copy->sharedData.UpdateChecksums();
    return part;
}

// (a removed call, falls through into SvGetExhibition)
// 0x005CB1C8 (name is ours)
SvExhibition* SvGetExhibitionEntry()
{
    return SvGetExhibition();
}

// 0x005CB1CC (name is ours)
SvExhibition* SvGetExhibition()
{
    return SvExhibitionHolder::GetData();
}

// 0x005CB1D8 (name is ours)
void SvCreateSaveCopy()
{
    if (g_SvSaveMemory.pCopy != NULL) {
        return;
    }
    g_SvSaveMemory.pCopy = static_cast<SvGardenPlus*>(HeapInit::s_pStageHeap->tryAlloc(sizeof(SvGardenPlus), 128));
    if (g_SvSaveMemory.pCopy != NULL) {
        std::memcpy(static_cast<void*>(g_SvSaveMemory.pCopy), g_SvSaveMemory.pData, sizeof(SvGardenPlus));
    }
}

// 0x005CB238 (name is ours)
void SvDestroySaveCopy()
{
    if (g_SvSaveMemory.pCopy != NULL) {
        HeapInit::s_pStageHeap->free(g_SvSaveMemory.pCopy);
        g_SvSaveMemory.pCopy = NULL;
    }
}

// 0x005CB490 (name is ours)
u32 SvGetMinigameDataOffset()
{
    return 0x5033C;
}

// 0x005CB788 (name is ours)
SvExhibition* SvGetExhibitionAlways()
{
    return g_pSvExhibition;
}

// 0x005CB798 (name is ours)
u32 SvGetUnk52BB0Offset()
{
    return 0x52C30;
}

// 0x005CB7EC (name is ours)
void SvClearSaveData(SvGardenPlus* data)
{
    std::memset(static_cast<void*>(data), 0, sizeof(SvGardenPlus));
}

// 0x005CB9C4 (name is ours)
void SvUpdateCrc(const void* base, const void* data, u32* checksum, u32 size)
{
    *checksum = 0;
    *checksum = SvCalcCrc32C(data, size - (static_cast<const u8*>(data) - static_cast<const u8*>(base)), 0xFFFFFFFF,
                             0xFFFFFFFF);
}

// 0x005CB7DC (name is ours)
SvGardenPlus* SvGetSaveMemory()
{
    return g_SvSaveMemory.pData;
}

namespace {
// (inline) the garden data after the checks of the save I/O (GetGardenData, embedded here)
inline SvGardenData* GetGardenDataInline()
{
    IsSaveIoOnMainData();
    IsSaveIoOnWholeFile();
    return &g_SvSaveMemory.pData->data;
}

// (inline) the default units of the indoor grounds are loaded into the stage heap
inline void AttachStageHeap()
{
    sead::Heap* heap = HeapInit::s_pStageHeap;
    if (heap != NULL) {
        BgJmpData::GetInstance()->LoadIndoor(heap);
    }
}
} // namespace

// 0x005CB274 (name is ours)
void Func5CB274(SvGardenPlus* data)
{
    (void)data;
    SvPlayer* player = SvGetCurrentPlayer();
    player->playerFlags.resetPending = 0;
    player->unk_0x8F38 = 0;
    Func116CF4();
    if (player->unk_0x8F77.unk_0x4_6) {
        GetGardenDataInline()->townData.townFlags.unk_0x1_5 = 1;
    }
}

// 0x005CB2EC (name is ours)
void Func5CB2EC()
{
    if (time::SvTimeIsValid(&g_SvSaveMemory.pData->data.townData.unk_0x1E43C)) {
        time::SetCurrentDate(time::SvTimeToParameters(&GetGardenDataInline()->townData.unk_0x1E43C));
    }
    VisitorLocalInfo::s_pInstance->SetupByte42();
    AttachStageHeap();
    Func6A6EE0();
    BgJmpData::GetInstance()->UnloadIndoor();
    GetGardenDataInline()->GetNpcData()->villagers.Func10E7A8();
    ResetEventStructures();
    Func2D5E14();
    Func6FA9E4(1);
    ApplyTownStructureUnits(true, true);
    RebuildStrcUnitMaps();
    SoundMgr::SUpdateTownMelody();
    Func108350(GetGardenDataInline()->townData.bulletinBoard.bBoardMessages);
    Func226DE4();
    SvGardenData* garden = GetGardenDataInline();
    for (u32 i = 0; i < 16; i++) {
        garden->townData.lostAndFound.lostAndFoundItems[i].ClearCommon();
    }
}

// 0x005CB49C (name is ours)
void Func5CB49C()
{
    g_SvSaveMemory.pData->data.npcData.villagers.Func1192A0();
}

// 0x005CB4B4 (name is ours)
void SvRestoreAfterNetVisit(SvGardenPlus* data)
{
    (void)data;
    VisitorLocalInfo::s_pInstance->ResetTownFlags();
    VisitorLocalInfo::s_pInstance->ResetFlags();
    BsTimeBelWindow::StopLocal();
    AttachStageHeap();
    Func6A6EE0();
    RebuildStrcUnitMaps();
    BgJmpData::GetInstance()->UnloadIndoor();
    time::LoadOffset();
    nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&g_SvSaveMemory.pData->data.townData.dayInfo.savedTime);
    event::Update(&date, false, false);
    netgame::Func582F4C();
    netgame::Func30048C(1, 1);
    SvPlayer* player = PlayerGetOwnSvPlayer();
    GetGardenDataInline()->townData.shops.nooksHomes.Func2FC8A4(&player->unk_0x8F0A);
    SvGetCurrentPlayer()->unk_0x8F0A = SvFgName::s_Empty;
    SoundMgr::SUpdateTownMelody();
    SvTownData& town = GetGardenDataInline()->townData;
    if ((town.unk_0x1DAC6 & 0xF0) >> 4 < 10) {
        town.unk_0x1DAC6 += 0x10;
    }
    const u8 value = town.weedingFlags;
    if ((value & 8) && !(value & 0x40)) {
        GetGardenDataInline()->townData.weedingFlags |= 0x40;
    }
    netgame::packet::ResetFishOwnership();
}

// 0x005CB690 (name is ours)
void Func5CB690()
{
    BsTimeBelWindow::StopLocal();
    AttachStageHeap();
    Func6A6EE0();
    RebuildStrcUnitMaps();
    BgJmpData::GetInstance()->UnloadIndoor();
    nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&g_SvSaveMemory.pData->data.townData.dayInfo.savedTime);
    event::Update(&date, false, false);
    RebuildStrcUnitMaps();
    SoundMgr::SUpdateTownMelody();
    Func2FC0DC(Func2FC0D0());
    VisitorLocalInfo::s_pInstance->SetupFlags();
    VisitorLocalInfo::s_pInstance->SetupTownHash();
    netgame::packet::ResetFishOwnership();
}

// 0x005CB7A4 (name is ours)
void Func5CB7A4()
{
    time::SvTimeSetNow(&GetGardenDataInline()->townData.unk_0x1E43C);
}

// 0x005CB7CC (name is ours)
void Func5CB7CC()
{
    VisitorLocalInfo::s_pInstance->SetupTownFlags();
}

namespace {
// (inline) a new secure value, everything cleared
inline void ResetSaveData(SvGardenPlus* data)
{
    sead::GlobalRandom* random = sead::GlobalRandom::s_pInstance;
    const u32 high = random->getU32();
    const u32 low = random->getU32(0xFFFFFFFF) + 1;
    data->secureValue.saveInitialized = 0;
    data->secureValue.secureValue = static_cast<u64>(high) << 32 | low;
    data->data.Clear();
    data->sharedData.Reset();
}
} // namespace

// 0x005CB7F8 (name is ours)
void SvResetSaveData(SvGardenPlus* data)
{
    ResetSaveData(data);
}

// 0x005CB84C (name is ours)
void SvAllocateSaveMemory()
{
    if (g_SvSaveMemory.pData != NULL) {
        return;
    }
    g_SvSaveMemory.pData =
        static_cast<SvGardenPlus*>(g_SvSaveMemory.pAllocator->m_pHeap->tryAlloc(sizeof(SvGardenPlus), 128));
    std::memset(static_cast<void*>(g_SvSaveMemory.pData), 0, sizeof(SvGardenPlus));
    SvGardenPlus* data = g_SvSaveMemory.pData;
    if (data != NULL) {
        new (data) SvGardenPlus();
    }
    ResetSaveData(g_SvSaveMemory.pData);
}

// 0x005CBF6C (name is ours)
SvGardenData::SvGardenData()
{
    // (only the members are built)
}

// 0x005CB9F8 (name is ours)
void SetSvDate(SvDate* date, u16 year, u8 month, u8 day)
{
    date->month = month;
    date->day = day;
    date->year = year;
}

// 0x005CBA08 (name is ours)
SvDate::SvDate(u16 year, u8 month, u8 day) : year(0), month(0), day(0)
{
    SetSvDate(this, year, month, day);
}

// 0x00300148
bool SvDate::IsValid() const
{
    return year != 0 && month != 0 && day != 0;
}

// 0x005CBA34 (name is ours)
void SvSaveHeader::Initialize()
{
    saveVerifier1 = 158;
    saveVerifier2 = 0;
}

// 0x005CBA50 (name is ours)
void SvGardenData::AddPlaytime(s64 time)
{
    const u64 sum = static_cast<u64>(townData.playtime) + static_cast<u64>(time);
    if (sum <= 0x7FFFFFFFFFFFFFFFull) {
        townData.playtime = sum;
    } else {
        townData.playtime = 0x7FFFFFFFFFFFFFFFll;
    }
}

// (falls through into SvGardenData::Func5CBAB8)
// 0x005CBAA0 (name is ours)
void Func5CBAA0(SvGardenPlus* data)
{
    SaveRoomFields();
    data->data.Func5CBAB8();
}

// 0x005CBAB8 (name is ours)
void SvGardenData::Func5CBAB8()
{
    time::SvTimeSet(&townData.unk_0x1AE6E, *time::GetCurrentDate());
}

// 0x005CBADC (name is ours)
void SvGardenData::Func5CBADC(u32 saveNo)
{
    if (!SvIsValidPlayerSaveNo(static_cast<PlayerSaveNumber>(saveNo))) {
        return;
    }
    IsSaveIoOnNpcData();
    Func10D640(npcData.villagers.npcs, saveNo);
    if (saveNo != 0) {
        townData.history.AddPlayer(saveNo);
    }
}

// 0x005CBB30 (name is ours)
void SvGardenData::RemovePlayer(u32 saveNo)
{
    if (!SvIsValidPlayerSaveNo(static_cast<PlayerSaveNumber>(saveNo))) {
        return;
    }
    townData.shops.Func20D640(saveNo);
    townData.museum.RemovePlayer(saveNo);
    IsSaveIoOnNpcData();
    SvNpc* npcs = npcData.villagers.npcs;
    SvVillagers::FromNpcs(npcs)->Func10DF18(saveNo);
    npcData.villagers.unk_0x17448.Func5BBCF0(saveNo);
    SvVillagers::FromNpcs(npcs)->Func10DB4C(saveNo);
    SvPlayer* player = players.Get(saveNo);
    if (player != NULL) {
        npcData.villagers.sickness.RemoveMedicineGiver(&player->playerInfo);
        npcData.villagers.sickness.RemoveVisitor(&player->playerInfo);
    }
    player = players.Get(saveNo);
    if (player != NULL) {
        Func10F040(npcs, player);
    }
    Func32CEB4(&townData.unk_0x1C7A8, saveNo);
    strcData.RemovePlayerHouse(saveNo);
    townData.playerHouses.SetUpNewOf(saveNo);
    Func1147C0(saveNo);
    if (saveNo != 0) {
        townData.history.RemovePlayer(saveNo);
    }
    AttachStageHeap();
    Func6A6EE0();
    RebuildStrcUnitMaps();
    BgJmpData::GetInstance()->UnloadIndoor();
}

// 0x005CBCAC (name is ours)
void SvGardenData::SetupNewTown()
{
    header.Initialize();
    strcData.SetupNewTown();
    townData.playerHouses.ResetAll();
    townData.dayInfo.SetupNewTown();
    townData.unk_0xEE28.InitRandom();
    townData.shops.SetupNewTown();
    townData.museum.ClearExhibits2();
    townData.weather.Init();
    townData.townFlag.ResetToTemplate(22);
}

// 0x005CBD3C (name is ours)
void SvGardenData::Clear()
{
    Func6142B0(&townData.townMap);
    strcData.Clear();
    Func27B044(&players);
    townData.playerHouses.SetUpNewAll();
    townData.unk_0xEE28.Init();
    townData.shops.Clear();
    townData.museum.Init();
    townData.weather.Clear();
    npcData.Func112550();
    Func2BFA34(&minigameData);
    Func2D4B08(&unk_0x52BB0);
    townData.dayInfo.Clear();
    event::Func6140F8(&townData.unk_0x1AE50);
    townData.lostAndFound.Clear();
    time::SvTimeClear(&townData.unk_0x1AE6E);
    InitTownTune(townData.townTune);
    townData.nextPwpToBuild.Clear();
    townData.unk_0x1AE90.Clear();
    Func1082C4(townData.bulletinBoard.bBoardMessages);
    Func77A53C(&townData.unk_0x1C7A8);
    townData.unk_0x1C7A8.fishingConvention.Clear(true);
    townData.unk_0x1C7A8.fishingConvention.flags = 0;
    townData.insectConvention.Clear(true);
    townData.insectConvention.flags = 0;
    Func2EC05C(&townData.unk_0x1CA92);
    Func20DE14(townData.snowmen);
    townData.weedingFlags = 0;
    townData.unk_0x1DABC = 0;
    time::SvTimeClear(&townData.unk_0x1DABE);
    townData.unk_0x1DAC6 = 0;
    ClearPersonalId(&townData.unk_0x1DACA);
    townData.unk_0x1DAC7 = 0;
    townData.unk_0x1DAC8 = 0;
    townData.townFlags.Init();
    townData.townFlag.Clear();
    townData.unk_0x1E444.year = 0;
    townData.unk_0x1E444.month = 0;
    townData.unk_0x1E444.day = 0;
    Func24AAE4(&townData.unk_0x1E448);
    for (u32 i = 0; i < 6; i++) {
        townData.unk_0x1E448.unk_0x14[i] = 0;
    }
    townData.playtime = 0;
}

#include "Other/dTourData.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Bs/dBsTourMgr.h"
#include "Insect/dInsect.h"
#include "Item/item_Api.h"
#include "math/dRandom.h"
#include "Other/dDayHelpers2.h"
#include "Other/dTourResult.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvFgNameSet.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "sead/seadIDisposer.h"
#include "Other/dTourData_SingletonDisposer_.h"

// (name is ours)
// 0x0095D6F0
TourData* TourData::s_pInstance;
// 0x0095D6F4
TourData::SingletonDisposer_* TourData::s_pDisposer;

// (inline in TourData::createInstance 0x006C4634)
TourData::SingletonDisposer_::SingletonDisposer_()
{
}

// 0x006C492C slot 0x00 | slot vf_0x00 of sead::IDisposer
TourData::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pDisposer) {
        s_pDisposer = NULL;
        s_pInstance->~TourData();
        s_pInstance = NULL;
    }
}

// 0x006C5CD0 (name is ours)
TourData::Params::Params()
    : m_Seed(0), m_TourItem(SvFgName::s_Empty), m_TreasurePairNum(0), m_Tour(-1), m_Unknown1D(0), m_Unknown1E(0)
{
    m_PlayerOrder[0] = 0;
    m_PlayerOrder[1] = 1;
    m_PlayerOrder[2] = 2;
    m_PlayerOrder[3] = 3;
}

// 0x006C5D20 (name is ours)
TourData::Params::~Params()
{
    // (only the members are destroyed)
}

namespace {
// the item of the empty slots of the Scavenger Tour
const u16 SCAVENGER_EMPTY_ITEM = SvFgName::NAME_EMPTY;
// the goal of the Bells tours per player: unk_0x9 * BELLS_PER_LEVEL Bells
const u32 BELLS_PER_LEVEL = 10000;
} // namespace

// 0x006C4BD0 (name is ours)
void TourData::Params::SetupNone(s32)
{
    // empty (in the original too)
}

// 0x006C4DD0 (name is ours)
isfactory::TourType GetTourType(s8 tour)
{
    if (tour == -1) {
        return isfactory::TOUR_TYPE_NONE;
    }
    if (tour >= TourData::TOUR_NUM) {
        return isfactory::TOUR_TYPE_HIDE_AND_SEEK;
    }
    return static_cast<isfactory::TourType>(GetTourDetailFile()->entries[tour].type);
}

inline const TourDetailEntry& TourData::Params::GetDetail() const
{
    return GetTourDetailFile()->entries[m_Tour];
}

// 0x0076F804 (name is ours)
u8 TourData::Params::GetMedalLevel() const
{
    return GetDetail().medalLevel;
}

inline bool TourData::Params::IsValid() const
{
    return static_cast<u32>(GetTourType(m_Tour)) < static_cast<u32>(isfactory::TOUR_TYPE_NUM) &&
           static_cast<u32>(m_Tour) < static_cast<u32>(TOUR_NUM);
}

// 0x006C51A0 (name is ours)
void TourData::Params::SetupBalloon(s32 playerNum)
{
    m_Unknown1E = GetDetail().minutes;
    m_TreasurePairNum = playerNum * 20;
}

// 0x006C51D4 (name is ours)
void TourData::Params::SetupFishing(s32 playerNum)
{
    m_Unknown1D = GetDetail().mode;
    m_Unknown1E = GetDetail().minutes;
    m_TourItem = SvFgName::s_Empty;
    switch (m_Unknown1D) {
    case 2:
        m_TourItem = MakeFrequentFishItem();
        // fallthrough
    case 0:
        m_TreasurePairNum = static_cast<s32>(static_cast<f32>(playerNum) * (GetDetail().unk_0x9 == 2 ? 4.0f : 3.0f));
        break;
    case 1:
        m_TreasurePairNum = static_cast<s32>(static_cast<f32>(playerNum) *
                                             static_cast<f32>(static_cast<u32>(GetDetail().unk_0x9 * BELLS_PER_LEVEL)));
        break;
    }
}

// 0x006C5320 (name is ours)
void TourData::Params::SetupPikohan(s32 playerNum)
{
    m_Unknown1E = GetDetail().minutes;
    m_TreasurePairNum = playerNum * 30;
}

// 0x006C5354 (name is ours)
void TourData::Params::SetupFossilDig(s32 playerNum)
{
    m_Unknown1D = 0;
    m_Unknown1E = GetDetail().minutes;
    m_TourItem = SvFgName::s_Empty;
    m_TreasurePairNum = playerNum;
}

// 0x006C5398 (name is ours)
void TourData::Params::SetupHideAndSeek(s32 playerNum)
{
    // (the minutes by the players)
    if (playerNum == 1) {
        m_Unknown1E = 8;
    } else if (playerNum == 2) {
        m_Unknown1E = 7;
    } else if (playerNum == 3) {
        m_Unknown1E = 6;
    } else if (playerNum == 4) {
        m_Unknown1E = 5;
    } else {
        m_Unknown1E = 1;
    }
    m_TourItem = SvFgName::s_Empty;
    m_TreasurePairNum = 4;
}

// 0x006C53FC (name is ours)
void TourData::Params::Log() const
{
    if (IsValid()) {
        static_cast<void>(GetDetail());
    }
}

// 0x006C5444 (name is ours)
void TourData::Params::SetupTreasureHunt(s32 playerNum)
{
    m_Unknown1E = GetDetail().minutes;
    m_TreasurePairNum = playerNum > 1 ? 24 : 16;
}

// 0x006C547C (name is ours)
void TourData::Params::Setup(s8 tour)
{
    m_Seed = 0;
    m_Tour = -1;
    m_Unknown1D = 0;
    m_Unknown1E = 0;
    m_TourItem = SvFgName::s_Empty;
    m_TreasurePairNum = 0;
    m_PlayerOrder[0] = 0;
    m_PlayerOrder[1] = 1;
    m_PlayerOrder[2] = 2;
    m_PlayerOrder[3] = 3;
    m_Tour = tour;
    m_Seed = math::GetRandomState();
    if (!IsValid() || GetDetail().unk_0x9 >= 3) {
        return;
    }
    u32 playerNum = BsTourMgr::GetPlayerNum();
    if (playerNum == 0) {
        playerNum = 1;
    }
    for (u32 i = 0; i < playerNum; i++) {
        for (u32 j = 0; j < playerNum; j++) {
            if (i != j && GetRandom(2) == 0) {
                const u8 other = m_PlayerOrder[i];
                m_PlayerOrder[i] = m_PlayerOrder[j];
                m_PlayerOrder[j] = other;
            }
        }
    }
    (this->*s_SetupFuncs[GetTourType(m_Tour) + 1])(playerNum);
    TourResult::s_pInstance->Reset();
}

// 0x006C5614 (name is ours)
void TourData::Params::SetupBorrowingRace(s32 playerNum)
{
    m_Unknown1D = 0;
    m_Unknown1E = GetDetail().minutes;
    m_TourItem = SvFgName::s_Empty;
    m_TreasurePairNum = playerNum;
    for (s32 i = 0; i < 6; i++) {
        for (s32 j = 0; j < 10; j++) {
            m_ScavengerItems.lists[i][j] = SCAVENGER_EMPTY_ITEM;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 10; j++) {
            m_ScavengerItems.playerItems[i][j] = SCAVENGER_EMPTY_ITEM;
        }
    }
}

// 0x006C56E8 (name is ours)
void TourData::Params::SetupFlowerPicking(s32 playerNum)
{
    m_Unknown1E = GetDetail().minutes;
    m_TourItem = SvFgName::s_Empty;
    if (playerNum == 1) {
        m_TreasurePairNum = 25;
    } else if (playerNum == 2) {
        m_TreasurePairNum = 49;
    } else if (playerNum == 3) {
        m_TreasurePairNum = 64;
    } else {
        m_TreasurePairNum = 81;
    }
    // (the flower to pick: 0 any, 1 a color, 2 a species, 3 one flower)
    switch (GetDetail().unk_0x9) {
    case 0:
        m_Unknown1D = 0;
        break;
    case 1:
        m_Unknown1D = GetRandom(2) != 0 ? 1 : 2;
        break;
    case 2:
        m_Unknown1D = 3;
        break;
    }
    switch (m_Unknown1D) {
    case 1: {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_TOUR_FLOWER_DUMMY, item::GROUP_TOUR_FLOWER_COLORS, false);
        Func30031C(&m_TourItem, 1, &set);
        break;
    }
    case 2: {
        SvFgNameSet set;
        set.AddOfKind(item::KIND_TOUR_FLOWER_DUMMY, item::GROUP_TOUR_FLOWER_SPECIES, false);
        Func30031C(&m_TourItem, 1, &set);
        break;
    }
    case 3: {
        // (a bag of flower seeds, then its flower)
        SvFgNameSet set;
        set.AddOfKind(item::KIND_SEED, item::GROUP_FLOWER_BAGS, false);
        Func30031C(&m_TourItem, 1, &set);
        m_TourItem = SvFgName(item::KIND_FLOWER, item::GetIndex(m_TourItem));
        break;
    }
    }
    // (the result of a check whose debug output armlink removed)
    m_TourItem.IsEmpty();
}

// 0x006C58C8 (name is ours)
void TourData::Params::SetupInsectCatching(s32 playerNum)
{
    m_Unknown1D = GetDetail().mode;
    m_Unknown1E = GetDetail().minutes;
    m_TourItem = SvFgName::s_Empty;
    switch (m_Unknown1D) {
    case 2:
        m_TourItem = MakeFrequentInsectItem();
        // fallthrough
    case 0:
        m_TreasurePairNum = (GetDetail().unk_0x9 + 3) * playerNum;
        break;
    case 1:
        m_TreasurePairNum = static_cast<s32>(static_cast<f32>(playerNum) *
                                             static_cast<f32>(static_cast<u32>(GetDetail().unk_0x9 * BELLS_PER_LEVEL)));
        break;
    }
}

// 0x008914B0
void (TourData::Params::* const TourData::Params::s_SetupFuncs[isfactory::TOUR_TYPE_NUM + 1])(s32 playerNum) = {
    &TourData::Params::SetupNone,          &TourData::Params::SetupHideAndSeek,  &TourData::Params::SetupFlowerPicking,
    &TourData::Params::SetupFishing,       &TourData::Params::SetupInsectCatching, &TourData::Params::SetupBalloon,
    &TourData::Params::SetupTreasureHunt,  &TourData::Params::SetupPikohan,      &TourData::Params::SetupMaze,
    &TourData::Params::SetupMining,        &TourData::Params::SetupFossilDig,    &TourData::Params::SetupDiving,
    &TourData::Params::SetupBorrowingRace,
};

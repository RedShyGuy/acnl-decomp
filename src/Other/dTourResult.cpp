#include "Other/dTourResult.h"
#include "Ac/dAcPlayer.h"
#include "Bs/dBsBalloonChat.h"
#include "Bs/dBsSvMgr.h"
#include "Bs/dBsTimeBelWindow.h"
#include "ftr/dFtrApi.h"
#include "Item/item_Api.h"
#include "netgame/dPacketId.h"
#include "Other/dTourData.h"
#include "script/dScriptExtern.h"
#include "sead/seadHeap.h"
#include "sead/seadNew.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerInventory.h"
#include <new>

// (name after libgarden)
// 0x0095D73C
TourResult* TourResult::s_pInstance;
// 0x0095D740
TourResult::SingletonDisposer_* TourResult::s_pSingletonDisposer;

// 0x001B7B24 (name is ours)
bool TourResult::AddScore(netgame::PlayerNo player, long score, const SvFgName& item)
{
    TourData* data = TourData::s_pInstance;
    const s32 old = m_Scores[player];
    switch (GetTourType(data->m_Tour)) {
    case isfactory::TOUR_TYPE_FLOWER_PICKING:
        m_Scores[player] += score;
        if (!TourData::Func76F828(&TourData::s_pInstance->m_Seed, &item)) {
            m_OtherScores[player] += score;
        }
        break;
    case isfactory::TOUR_TYPE_FISHING:
    case isfactory::TOUR_TYPE_INSECT_CATCHING:
    case isfactory::TOUR_TYPE_DIVING:
        // (TourData::m_Unknown1D: 0 the score as it is, 1 Bells (1000 per point without an item, else the quarter of
        // the price per point), 2 only the items that TourData::Func76F828 accepts)
        switch (TourData::s_pInstance->m_Unknown1D) {
        case 0:
            m_Scores[player] += score;
            break;
        case 1:
            if (item.IsEmpty()) {
                m_Scores[player] += score * 1000;
            } else {
                m_Scores[player] += AcPlayer::GetQuarterPrice(&item) * score;
            }
            break;
        case 2:
            if (TourData::Func76F828(&TourData::s_pInstance->m_Seed, &item)) {
                m_Scores[player] += score;
            }
            break;
        }
        break;
    default:
        m_Scores[player] += score;
        break;
    }
    return m_Scores[player] != old;
}

// 0x001B7C44
TourResult* TourResult::createInstance(sead::Heap* heap)
{
    if (s_pInstance == NULL) {
        u8* buffer = new (heap, 4) u8[sizeof(TourResult)];
        s_pSingletonDisposer = new (buffer) SingletonDisposer_(heap);
        s_pInstance = new (buffer) TourResult; // (no constructor runs)
    }
    return s_pInstance;
}

// 0x001B7CA8 (name is ours)
bool TourResult::IsTourItem(const SvFgName* item)
{
    if (TourData::s_pInstance == NULL) {
        return false;
    }
    switch (GetTourType(TourData::s_pInstance->m_Tour)) {
    case isfactory::TOUR_TYPE_TREASURE_HUNT: {
        const item::Kind kind = item->GetKind();
        return kind == item::KIND_DUMMY_FTR || kind == item::KIND_FOSSIL || kind == item::KIND_HANIWA;
    }
    case isfactory::TOUR_TYPE_MAZE: {
        const item::Kind kind = item->GetKind();
        return kind == item::KIND_FRUIT || kind == item::KIND_GOOD_FRUIT || kind == item::KIND_BAD_FRUIT ||
               kind == item::KIND_MT_FRUIT || kind == item::KIND_GOOD_MT_FRUIT;
    }
    case isfactory::TOUR_TYPE_MINING: {
        const item::Kind kind = item->GetKind();
        return kind == item::KIND_ORE || kind == item::KIND_RUDE_ORE;
    }
    case isfactory::TOUR_TYPE_FOSSIL_DIG:
        return item->GetKind() == item::KIND_FOSSIL;
    case isfactory::TOUR_TYPE_BORROWING_RACE:
        return TourData::Func76FC28(&TourData::s_pInstance->m_Seed, item) || item->GetKind() == item::KIND_RENTAL_LIST;
    default:
        return false;
    }
}

// 0x001B7E14 slot 0x00
// 0x001B7DD0 (deleting dtor)
TourResult::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pSingletonDisposer) {
        s_pSingletonDisposer = NULL;
        s_pInstance = NULL;
    }
}

// 0x001B7E48 (name is ours)
void TourResult::RemoveRentalItems(bool keepTourItems)
{
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(i));
        if (player == NULL) {
            continue;
        }
        SvPlayerOutfit* outfit = &player->playerAppearance.playerOutfit;
        if (IsRentalItem(outfit->GetHeldItem())) {
            outfit->heldItem = SvFgName::s_Empty;
        }
        if (IsRentalItem(outfit->GetTopWear())) {
            Func27B1EC(outfit);
        }
    }
    RemoveRentalItemsFromPockets(keepTourItems);
}

// 0x001B7ED4 (name is ours)
void TourResult::RemoveRentalItemsFromPockets(bool keepTourItems)
{
    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        SvPlayer* player = SvGetNetPlayer(static_cast<netgame::PlayerNo>(i));
        if (player == NULL || !player->playerInfo.IsValid()) {
            continue;
        }
        SvPlayerInventory* inventory = &player->inventory;
        for (u32 slot = 0; slot < SvPlayerInventory::SIZE; slot++) {
            if (IsRentalItem(inventory->GetItem(slot))) {
                Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
            }
        }
        if (keepTourItems) {
            continue;
        }
        for (u32 slot = 0; slot < SvPlayerInventory::SIZE; slot++) {
            if (IsTourItem(inventory->GetItem(slot))) {
                Func2BFF98(inventory, slot, &SvFgName::s_Empty, 0, 1);
            }
        }
    }
}

// 0x001B80CC (name is ours)
void TourResult::ScoreMarkedHut()
{
    if (TourData::s_pInstance == NULL || GetTourType(TourData::s_pInstance->m_Tour) != isfactory::TOUR_TYPE_FOSSIL_DIG) {
        return;
    }
    const s32 hut = (stage::GetPrevious() - stage::NAME_ISLAND_HUT_0) / 2;
    if (m_HutsMarked[hut] && !m_HutsScored[hut]) {
        m_HutsScored[hut] = true;
        ChangeScore(netgame::GetMyPlayerNo(), 1, SvFgName::s_Empty);
    }
}

// 0x001B814C (name is ours)
void TourResult::MarkHutIfFtrSame()
{
    if (TourData::s_pInstance == NULL || GetTourType(TourData::s_pInstance->m_Tour) != isfactory::TOUR_TYPE_FOSSIL_DIG) {
        return;
    }
    if (!stage::IsOddIslandHut(stage::GetCurrent())) {
        return;
    }
    bool* marked = &m_HutsMarked[(stage::GetCurrent() - stage::NAME_ISLAND_HUT_0) / 2];
    if (*marked || !ftr::IsFtrSameAsPreviousStage(stage::GetCurrent())) {
        return;
    }
    *marked = true;
    if (netgame::IsMultiPlayer() && netgame::GetPlayerCount() > 1) {
        netgame::EnqueuePacket(netgame::PACKET_TOUR_HUT_MARKED, netgame::PLAYER_NO_TARGET_ALL);
    }
}

// 0x001B81F0 (name is ours)
void TourResult::Reset()
{
    for (s32 i = 0; i < 4; i++) {
        m_Scores[i] = 0;
        m_OtherScores[i] = 0;
    }
    m_FinishTime = 0;
    switch (GetTourType(TourData::s_pInstance->m_Tour)) {
    case isfactory::TOUR_TYPE_FOSSIL_DIG:
        for (s32 i = 0; i < 4; i++) {
            m_HutsMarked[i] = false;
            m_HutsScored[i] = false;
        }
        break;
    default:
        m_HutsMarkedAll = 0;
        break;
    }
}

// 0x001B82A4 | libgarden [tier A]
void TourResult::ChangeScore(netgame::PlayerNo player, long score, const SvFgName& item)
{
    if (!IsTourStage() || !AddScore(player, score, item)) {
        return;
    }
    if (netgame::IsMultiPlayer() && netgame::GetPlayerCount() > 1 && netgame::GetMyPlayerNo() == player) {
        TourData* data = TourData::s_pInstance;
        switch (GetTourType(data->m_Tour)) {
        case isfactory::TOUR_TYPE_MAZE:
            if (data->m_TreasurePairNum > GetTotalScore()) {
                BsBalloonChat::s_pInstance->ShowReport2();
            }
            break;
        case isfactory::TOUR_TYPE_FOSSIL_DIG:
            if (data->m_TreasurePairNum > GetTotalScore()) {
                BsBalloonChat::s_pInstance->ShowReport3();
            }
            break;
        case isfactory::TOUR_TYPE_BORROWING_RACE:
            if (data->m_TreasurePairNum > GetTotalScore()) {
                BsBalloonChat::s_pInstance->ShowReport4();
            }
            break;
        default:
            break;
        }
    }
    if (netgame::IsMultiPlayer() && netgame::GetPlayerCount() > 1) {
        if (netgame::IsHost()) {
            for (s32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
                const netgame::PlayerNo target = static_cast<netgame::PlayerNo>(i);
                if (target == netgame::PLAYER_NO_HOST || target == player || !netgame::ExistsPlayer(target)) {
                    continue;
                }
                ScorePacket packet;
                packet.item = item;
                packet.score = score;
                packet.player = player;
                netgame::EnqueuePacket(netgame::PACKET_TOUR_SCORE, target, &packet, sizeof(packet));
            }
        } else if (netgame::GetMyPlayerNo() == player) {
            ScorePacket packet;
            packet.item = item;
            packet.score = score;
            packet.player = player;
            netgame::EnqueuePacket(netgame::PACKET_TOUR_SCORE, netgame::PLAYER_NO_HOST, &packet, sizeof(packet));
        }
    }
    if (m_FinishTime <= 0 && netgame::IsHost() && Func70D8E0()) {
        const s32 seconds = BsTimeBelWindow::GetTourSeconds();
        m_FinishTime = seconds <= 0 ? 1 : seconds + 1;
        if (netgame::IsMultiPlayer() && netgame::GetPlayerCount() > 1) {
            s32 time = BsTimeBelWindow::GetTourSeconds();
            netgame::EnqueuePacket(netgame::PACKET_TOUR_FINISHED, netgame::PLAYER_NO_TARGET_ALL, &time, sizeof(time));
        }
    }
}

// 0x0070D6AC (name is ours; ARMCC embeds it into ChangeScore)
s32 TourResult::GetTotalScore() const
{
    s32 total = 0;
    for (s32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        const netgame::PlayerNo player = static_cast<netgame::PlayerNo>(i);
        if (player == netgame::PLAYER_NO_HOST || netgame::ExistsPlayer(player)) {
            total += m_Scores[i];
        }
    }
    return total;
}

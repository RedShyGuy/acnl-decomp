#include "Other/dTourResult.h"
#include "Ac/dAcPlayer.h"
#include "Bs/dBsBalloonChat.h"
#include "Bs/dBsSvMgr.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Bs/dBsTourMgr.h"
#include "Other/dDayHelpers2.h"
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
    if (m_FinishTime <= 0 && netgame::IsHost() && IsGoalReached()) {
        const s32 seconds = BsTimeBelWindow::GetTourSeconds();
        m_FinishTime = seconds <= 0 ? 1 : seconds + 1;
        if (netgame::IsMultiPlayer() && netgame::GetPlayerCount() > 1) {
            s32 time = BsTimeBelWindow::GetTourSeconds();
            netgame::EnqueuePacket(netgame::PACKET_TOUR_FINISHED, netgame::PLAYER_NO_TARGET_ALL, &time, sizeof(time));
        }
    }
}

// 0x0070CE60 (name is ours)
s32 TourResult::GetMyScore() const
{
    return m_Scores[netgame::GetMyPlayerNo()];
}

// 0x0070CE78 (name is ours)
bool TourResult::IsHutMarked(stage::Name stage) const
{
    if (TourData::s_pInstance == NULL || GetTourType(TourData::s_pInstance->m_Tour) != isfactory::TOUR_TYPE_FOSSIL_DIG) {
        return false;
    }
    return m_HutsMarked[(stage - stage::NAME_ISLAND_HUT_0) / 2];
}

namespace {

// the number of other players that exist and have a higher score than player (players with the same score share a
// position)
DECOMP_ALWAYS_INLINE s32 GetSharedRankOf(const TourResult* result, netgame::PlayerNo player)
{
    s32 rank = 0;
    for (s32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        const netgame::PlayerNo other = static_cast<netgame::PlayerNo>(i);
        if (netgame::ExistsPlayer(other) && other != player && result->m_Scores[player] < result->m_Scores[i]) {
            rank++;
        }
    }
    return rank;
}

// the position of player by the score, the same score ordered by the player number (GetRank; ARMCC embeds it into
// GetScoreOfRank and GetRankMedals)
DECOMP_ALWAYS_INLINE s32 GetRankOf(const TourResult* result, netgame::PlayerNo player)
{
    s32 rank = 0;
    for (s32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        const netgame::PlayerNo other = static_cast<netgame::PlayerNo>(i);
        if (netgame::ExistsPlayer(other) && other != player &&
            (result->m_Scores[player] < result->m_Scores[i] ||
             (result->m_Scores[player] == result->m_Scores[i] && player > other))) {
            rank++;
        }
    }
    return rank;
}

// the score of the player at position rank (GetScoreOfRank; ARMCC embeds it into GetRankMedals)
DECOMP_ALWAYS_INLINE s32 GetScoreOfRankOf(const TourResult* result, s32 rank)
{
    for (s32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        const netgame::PlayerNo player = static_cast<netgame::PlayerNo>(i);
        if ((player == netgame::PLAYER_NO_HOST || netgame::ExistsPlayer(player)) && GetRankOf(result, player) == rank) {
            return result->m_Scores[i];
        }
    }
    return 0;
}

} // namespace

// 0x0070CEC4 (name is ours)
s32 TourResult::GetMyRankMedals() const
{
    return GetRankMedals(GetSharedRankOf(this, netgame::GetMyPlayerNo()));
}

inline s32 TourResult::CountPlayersOfSharedRank(s32 rank) const
{
    s32 num;
    do {
        num = 0;
        for (s32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
            const netgame::PlayerNo player = static_cast<netgame::PlayerNo>(i);
            if ((player == netgame::PLAYER_NO_HOST || netgame::ExistsPlayer(player)) &&
                GetSharedRankOf(this, player) == rank) {
                num++;
            }
        }
        rank--;
    } while (num <= 0 && rank >= 0);
    return num;
}

// 0x0070CF28 (name is ours)
s32 TourResult::GetRankMedals(s32 rank) const
{
    s32 medals = 0;
    // the first position of the players with the score of the position rank
    s32 first = 0;
    while (GetScoreOfRankOf(this, first) != GetScoreOfRankOf(this, rank)) {
        first++;
    }
    for (s32 position = first; position < first + CountPlayersOfSharedRank(rank); position++) {
        medals += GetTourMedalFile()->rankMedals[netgame::PLAYER_NO_MAX - BsTourMgr::GetPlayerNum() + position]
                                                [TourData::s_pInstance->GetParams().GetMedalLevel()];
    }
    return medals / CountPlayersOfSharedRank(rank);
}

// 0x0070D2F0 (name is ours)
s32 TourResult::GetScoreOfRank(s32 rank) const
{
    return GetScoreOfRankOf(this, rank);
}

namespace {

// (names are ours) the grade of a tour with a time: the finish time in minutes of 60, 80 or 120 seconds above 0.9999
const f32 GRADE_TIME_BASE = 0x1.fff2e4p-1f;      // 0.9999
const f32 GRADE_PER_SECOND_60 = 0x1.111112p-6f;  // 1 / 60
const f32 GRADE_PER_SECOND_80 = 0x1.99999ap-7f;  // 1 / 80
const f32 GRADE_PER_SECOND_120 = 0x1.111112p-7f; // 1 / 120

} // namespace

// 0x0070D398 (name is ours)
s32 TourResult::GetGrade() const
{
    // by the time left when the goal was reached (the Gardening Tour loses 10 seconds per point of m_OtherScores), or
    // by the total of the scores against the goal
    f32 ratio = 0.0f;
    switch (GetTourType(TourData::s_pInstance->m_Tour)) {
    case isfactory::TOUR_TYPE_FLOWER_PICKING: {
        const s32 time = m_FinishTime - GetTotalOtherScore() * 10;
        if (time > 0) {
            ratio = GRADE_TIME_BASE + static_cast<f32>(time) * GRADE_PER_SECOND_60;
        }
        break;
    }
    case isfactory::TOUR_TYPE_MAZE:
    case isfactory::TOUR_TYPE_TREASURE_HUNT:
        if (m_FinishTime > 0) {
            ratio = GRADE_TIME_BASE + static_cast<f32>(m_FinishTime) * GRADE_PER_SECOND_60;
        }
        break;
    case isfactory::TOUR_TYPE_FOSSIL_DIG:
    case isfactory::TOUR_TYPE_BORROWING_RACE:
        if (m_FinishTime > 0) {
            ratio = GRADE_TIME_BASE + static_cast<f32>(m_FinishTime) * GRADE_PER_SECOND_80;
        }
        break;
    case isfactory::TOUR_TYPE_HIDE_AND_SEEK:
        if (m_FinishTime > 0) {
            ratio = GRADE_TIME_BASE + static_cast<f32>(m_FinishTime) * GRADE_PER_SECOND_120;
        }
        break;
    default:
        ratio = static_cast<f32>(GetTotalScore()) / static_cast<f32>(TourData::s_pInstance->m_TreasurePairNum);
        break;
    }

    switch (GetTourType(TourData::s_pInstance->m_Tour)) {
    case isfactory::TOUR_TYPE_HIDE_AND_SEEK:
    case isfactory::TOUR_TYPE_FLOWER_PICKING:
    case isfactory::TOUR_TYPE_TREASURE_HUNT:
    case isfactory::TOUR_TYPE_MAZE:
    case isfactory::TOUR_TYPE_FOSSIL_DIG:
    case isfactory::TOUR_TYPE_BORROWING_RACE:
        if (ratio < 1.0f) {
            return 0;
        }
        if (ratio < 1.5f) {
            return 1;
        }
        if (ratio < 2.0f) {
            return 2;
        }
        if (ratio < 2.5f) {
            return 3;
        }
        return 4;
    default:
        if (ratio < 1.0f) {
            return 0;
        }
        if (ratio < 1.3f) {
            return 1;
        }
        if (ratio < 1.6f) {
            return 2;
        }
        if (ratio < 2.0f) {
            return 3;
        }
        return 4;
    }
}

// 0x0070D640 (name is ours)
s32 TourResult::GetGradeMedals() const
{
    const s32 grade = GetGrade();
    s32 medals = GetTourMedalFile()->gradeMedals[GRADE_MAX - grade][TourData::s_pInstance->GetParams().GetMedalLevel()];
    if (grade > GRADE_NONE) {
        medals += GetTourMedalFile()->bonusMedals[GetTourType(TourData::s_pInstance->m_Tour)];
    }
    return medals;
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

// 0x0070D6F8 (name is ours)
s32 TourResult::GetRank(netgame::PlayerNo player) const
{
    return GetRankOf(this, player);
}

// 0x0070D760 (name is ours)
s32 TourResult::GetTotalOtherScore() const
{
    s32 total = 0;
    for (s32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        const netgame::PlayerNo player = static_cast<netgame::PlayerNo>(i);
        if (player == netgame::PLAYER_NO_HOST || netgame::ExistsPlayer(player)) {
            total += m_OtherScores[i];
        }
    }
    return total;
}

// 0x0070D7AC (name is ours)
void TourResult::ReportTourItem(const SvFgName* item)
{
    if (TourData::s_pInstance == NULL || GetTourType(TourData::s_pInstance->m_Tour) == isfactory::TOUR_TYPE_NONE ||
        item->IsEmpty() || BsTourMgr::GetPlayerNum() < 2) {
        return;
    }
    switch (GetTourType(TourData::s_pInstance->m_Tour)) {
    case isfactory::TOUR_TYPE_FISHING:
        if (item->GetKind() != item::KIND_FISH) {
            return;
        }
        break;
    case isfactory::TOUR_TYPE_INSECT_CATCHING:
        if (item->GetKind() != item::KIND_INSECT) {
            return;
        }
        break;
    case isfactory::TOUR_TYPE_TREASURE_HUNT:
        break;
    case isfactory::TOUR_TYPE_MINING:
        if (item->GetKind() != item::KIND_ORE && item->GetKind() != item::KIND_RUDE_ORE) {
            return;
        }
        break;
    case isfactory::TOUR_TYPE_FOSSIL_DIG:
        if (item->GetKind() != item::KIND_FOSSIL) {
            return;
        }
        break;
    case isfactory::TOUR_TYPE_DIVING:
        if (item->GetKind() != item::KIND_DIVE_FISH) {
            return;
        }
        break;
    default:
        return;
    }
    BsBalloonChat::s_pInstance->ShowItemReport(item);
}

// 0x0070D8D4 (name is ours)
s32 TourResult::GetScore(netgame::PlayerNo player) const
{
    return m_Scores[player];
}

// 0x0070D8E0 (name is ours)
bool TourResult::IsGoalReached() const
{
    switch (GetTourType(TourData::s_pInstance->m_Tour)) {
    case isfactory::TOUR_TYPE_HIDE_AND_SEEK:
    case isfactory::TOUR_TYPE_FLOWER_PICKING:
    case isfactory::TOUR_TYPE_TREASURE_HUNT:
    case isfactory::TOUR_TYPE_MAZE:
    case isfactory::TOUR_TYPE_FOSSIL_DIG:
    case isfactory::TOUR_TYPE_BORROWING_RACE:
        return GetTotalScore() >= TourData::s_pInstance->m_TreasurePairNum;
    default:
        return false;
    }
}

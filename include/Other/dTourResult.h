#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Sv/dSvFgName.h"
#include "sead/seadIDisposer.h"
#include "stage/stage_Api.h"

namespace sead {
class Heap;
} // namespace sead

// The scores of the players on a tour (game code 0x001B7B24..0x001B85C4 and 0x0070CE60..; the class name is from the
// RTTI of its SingletonDisposer_, ChangeScore and s_pInstance after libgarden, all other names are ours).
class TourResult
{
public:
    class SingletonDisposer_;
    // the grade of the result (GetGrade; names are ours): GRADE_NONE while the goal is not reached, then by the time left
    // or by how far the scores pass the goal
    enum Grade : s32
    {
        GRADE_NONE = 0,
        GRADE_MAX = 4,
    };
    // the packet of a change of the score (netgame::PACKET_TOUR_SCORE; names are ours)
    struct ScorePacket
    {
        SvFgName item; // 0x0
        s32 score;     // 0x4
        u8 player;     // 0x8 netgame::PlayerNo
    };

    // adds score to the score of player (on a tour stage only) and sends the change to the other players: the host to
    // all others, a guest to the host when it is its own score; the own player of a Labyrinth, Fossil Finder's or
    // Scavenger Tour gets a report of BsBalloonChat while the total is below the goal (TourData::m_TreasurePairNum).
    // The host records the finish time when IsGoalReached holds (packet PACKET_TOUR_FINISHED).
    void ChangeScore(netgame::PlayerNo player, long score, const SvFgName& item); // 0x001B82A4 | libgarden [tier A]

    // the instance (60 bytes) in heap, with its SingletonDisposer_ at its start (name after the sead singletons)
    static TourResult* createInstance(sead::Heap* heap); // 0x001B7C44

    // the item is one that the players do not keep after the tour (by the tour type: Item-Matching: dummy furniture,
    // fossils, gyroids; Labyrinth: fruit; Ore-Hunter: ores; Fossil Finder's: fossils; Scavenger: an item of the list
    // of the tour (TourData::Func76FC28) or the list itself)
    static bool IsTourItem(const SvFgName* item); // 0x001B7CA8
    // removes the rental tools from the held item and the tops of the outfits of all players, then from their pockets
    // (RemoveRentalItemsFromPockets; called by ModuleTour)
    static void RemoveRentalItems(bool keepTourItems); // 0x001B7E48
    // removes the rental tools, and without keepTourItems also the tour items (IsTourItem), from the pockets of all
    // players
    static void RemoveRentalItemsFromPockets(bool keepTourItems); // 0x001B7ED4

    // clears the scores and the finish time, on a Fossil Finder's Tour the marks of the huts (called by
    // TourData::SetParams)
    void Reset(); // 0x001B81F0

    // (names are ours) with at least two players on a tour, an item that a player got that counts on the tour (a fish on
    // the fishing tours, a bug on the bug-catching tours, a deep-sea creature on the diving tours, an ore on the
    // Ore-Hunter Tour, a fossil on the Fossil Finder's Tour, any item on the Item-Matching Tour) is shown to all with
    // BsBalloonChat::ShowItemReport
    void ReportTourItem(const SvFgName* item); // 0x0070D7AC
    // the score of the own player / of player
    s32 GetMyScore() const; // 0x0070CE60
    s32 GetScore(netgame::PlayerNo player) const; // 0x0070D8D4
    // the total of the scores / of m_OtherScores of the players that exist (the host always counts; GetTotalScore: ARMCC
    // embeds it into ChangeScore)
    s32 GetTotalScore() const; // 0x0070D6AC
    s32 GetTotalOtherScore() const; // 0x0070D760
    // (on a Fossil Finder's Tour) the hut of stage (an island hut) is marked; false on any other tour (ModuleOutdoor)
    bool IsHutMarked(stage::Name stage) const; // 0x0070CE78
    // the position of player in the results: the players that exist and have a higher score, or the same score and a
    // lower number (ModuleKotobuki, ModuleTour)
    s32 GetRank(netgame::PlayerNo player) const; // 0x0070D6F8
    // the score of the player at position rank (by GetRank), 0 when there is none (ModuleKotobuki)
    s32 GetScoreOfRank(s32 rank) const; // 0x0070D2F0
    // the medals for the position of the own player, where players with the same score share it (the number of players
    // with a higher score) (ModuleKotobuki)
    s32 GetMyRankMedals() const; // 0x0070CEC4
    // the medals for a shared position rank (see GetMyRankMedals): the medals of the positions that the players with the
    // same score take, divided among them (TourMedalFile::rankMedals; ModuleKotobuki, ModuleTour)
    s32 GetRankMedals(s32 rank) const; // 0x0070CF28
    // the grade of the result (BsTimeBelWindow plays SE_SYS_TOUR_NORMA_CLEAR when it is above GRADE_NONE)
    s32 GetGrade() const; // 0x0070D398
    // the medals for the grade (TourMedalFile::gradeMedals, above GRADE_NONE plus the bonus of the tour type)
    // (ModuleKotobuki)
    s32 GetGradeMedals() const; // 0x0070D640
    // the goal of the tour is reached: the total of the scores reaches TourData::m_TreasurePairNum (on the Hide-and-Seek,
    // Gardening, Item-Matching, Labyrinth, Fossil Finder's and Scavenger Tours; false on the others). ChangeScore
    // records the finish time when it holds.
    bool IsGoalReached() const; // 0x0070D8E0
    // (on a Fossil Finder's Tour, in an odd island hut) marks the hut once when ftr::IsFtrSameAsPreviousStage of the
    // stage holds and sends PACKET_TOUR_HUT_MARKED to all
    void MarkHutIfFtrSame(); // 0x001B814C
    // (on a Fossil Finder's Tour, after leaving a hut) once for a hut marked by MarkHutIfFtrSame: ChangeScore(own
    // player, 1, SvFgName::s_Empty)
    void ScoreMarkedHut(); // 0x001B80CC

    // (name after libgarden)
    static TourResult* s_pInstance;
    // (name after the sead singletons)
    static SingletonDisposer_* s_pSingletonDisposer;

private:
    // adds score to the score of player (by the tour type and TourData::m_Unknown1D; see the definition); true when
    // the score changed
    bool AddScore(netgame::PlayerNo player, long score, const SvFgName& item); // 0x001B7B24
    // the players that exist (the host always) with the given shared position (see GetMyRankMedals); with none, the
    // positions below it, down to 0 (inline in GetRankMedals)
    s32 CountPlayersOfSharedRank(s32 rank) const;

public:
    u32 m_SingletonDisposerBuf[4]; // 0x00 (SingletonDisposer_, built by createInstance)
    s32 m_Scores[4];               // 0x10 the scores of the players
    // 0x20 (Gardening Tour) the part of the scores of the items that TourData::Func76F828 rejects
    s32 m_OtherScores[4];
    // 0x30 the tour seconds + 1 when the host found IsGoalReached (0: not yet; > 0: BsTourMgr finishes the tour after
    // BsTimeBelWindow::FinishTour)
    s32 m_FinishTime;
    union {
        bool m_HutsMarked[4]; // 0x34 the huts of a Fossil Finder's Tour marked by MarkHutIfFtrSame (or by another player)
        u32 m_HutsMarkedAll;  // 0x34 (Reset clears it as one word off the Fossil Finder's Tour)
    };
    u8 m_HutsScored[4]; // 0x38 the huts that ScoreMarkedHut has scored (or another player)
};
ASSERT_SIZE(TourResult, 0x3C);
ASSERT_OFFSET(TourResult::ScorePacket, player, 0x8);
ASSERT_SIZE(TourResult::ScorePacket, 0xC);

// RTTI N10TourResult18SingletonDisposer_E @ 0x008CD858
// vtable 0x008FAACC (vptr 0x008FAAD4), offset_to_top 0, 2 entries
class TourResult::SingletonDisposer_ : public ::sead::IDisposer
{
public:
    explicit SingletonDisposer_(sead::Heap* heap) : IDisposer(heap, sead::IDisposer::HEAP_NULL_OPTION_CURRENT_HEAP) {}
    virtual ~SingletonDisposer_(); // 0x001B7E14 slot 0x00
    // 0x001B7DD0 slot 0x04 (deleting dtor)
};

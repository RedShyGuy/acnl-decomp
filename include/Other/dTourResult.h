#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Sv/dSvFgName.h"
#include "sead/seadIDisposer.h"

namespace sead {
class Heap;
} // namespace sead

// The scores of the players on a tour (game code 0x001B7B24..0x001B85C4 and 0x0070CE60..; the class name is from the
// RTTI of its SingletonDisposer_, ChangeScore and s_pInstance after libgarden, all other names are ours).
class TourResult
{
public:
    class SingletonDisposer_;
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
    // The host records the finish time when Func70D8E0 holds (packet PACKET_TOUR_FINISHED).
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

    // an ore that a player picked up on a tour (name after the address until it is decompiled)
    void Func70D7AC(const SvFgName* item); // 0x0070D7AC
    // (names are ours) the score of the own player (m_Scores; game code, not decompiled yet), the total of the
    // players that exist (in dTourResult.cpp: ARMCC embeds it into ChangeScore)
    s32 GetMyScore() const; // 0x0070CE60
    s32 GetTotalScore() const; // 0x0070D6AC
    // (game code, not decompiled yet; name after the address) the goal of the tour is reached (BsTimeBelWindow plays
    // SE_SYS_TOUR_NORMA_CLEAR)
    // (on a Fossil Finder's Tour, in an odd island hut) marks the hut once when ftr::IsFtrSameAsPreviousStage of the
    // stage holds and sends PACKET_TOUR_HUT_MARKED to all
    void MarkHutIfFtrSame(); // 0x001B814C
    // (on a Fossil Finder's Tour, after leaving a hut) once for a hut marked by MarkHutIfFtrSame: ChangeScore(own
    // player, 1, SvFgName::s_Empty)
    void ScoreMarkedHut(); // 0x001B80CC
    bool Func70D398() const; // 0x0070D398
    // (game code, not decompiled yet; a test by the tour type over the scores; ChangeScore records the finish time when
    // it holds; name after the address)
    bool Func70D8E0() const; // 0x0070D8E0

    // (name after libgarden)
    static TourResult* s_pInstance;
    // (name after the sead singletons)
    static SingletonDisposer_* s_pSingletonDisposer;

private:
    // adds score to the score of player (by the tour type and TourData::m_Unknown1D; see the definition); true when
    // the score changed
    bool AddScore(netgame::PlayerNo player, long score, const SvFgName& item); // 0x001B7B24

public:
    u32 m_SingletonDisposerBuf[4]; // 0x00 (SingletonDisposer_, built by createInstance)
    s32 m_Scores[4];               // 0x10 the scores of the players
    // 0x20 (Gardening Tour) the part of the scores of the items that TourData::Func76F828 rejects
    s32 m_OtherScores[4];
    // 0x30 the tour seconds + 1 when the host found Func70D8E0 (0: not yet; > 0: BsTourMgr finishes the tour after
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

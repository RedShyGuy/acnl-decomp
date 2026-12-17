#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Sv/dSvFgName.h"

namespace sead {
class Heap;
} // namespace sead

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

    void ChangeScore(netgame::PlayerNo, long, SvFgName const&); // 0x001B82A4 | libgarden [tier A]

    // the instance (60 bytes) in heap, with its SingletonDisposer_ (name after the sead singletons)
    static TourResult* createInstance(sead::Heap* heap); // 0x001B7C44

    // an ore that a player picked up on a tour (name after the address until it is decompiled)
    void Func70D7AC(const SvFgName* item); // 0x0070D7AC
    // (game code, not decompiled yet; names are ours) the score of the own player (m_Scores), of all players, the goal of the
    // tour is reached (BsTimeBelWindow plays SE_SYS_TOUR_NORMA_CLEAR)
    s32 GetMyScore() const; // 0x0070CE60
    s32 GetTotalScore() const; // 0x0070D6AC
    // (on a Fossil Finder's Tour, in a stage of a hut) marks the hut (byte 0x34 + (stage - 129) / 2) once when
    // ftr::IsFtrSameAsPreviousStage of the stage holds and sends packet 69 to all (name after the address until it is
    // decompiled)
    void Func1B814C(); // 0x001B814C
    // (on a Fossil Finder's Tour, in a stage of a hut) once for a hut marked by Func1B814C (byte 0x38 + (stage - 129) / 2):
    // ChangeScore(own player, 1, SvFgName::s_Empty) (name after the address until it is decompiled)
    void Func1B80CC(); // 0x001B80CC
    bool Func70D398() const; // 0x0070D398

    // (name after libgarden)
    static TourResult* s_pInstance;

    // (the members that BsTourMgr reads; names are ours)
    u32 _unk00[4];
    s32 m_Scores[4]; // 0x10 the scores of the players
    u32 _unk20[4];
    s32 m_Unknown30; // 0x30 (> 0: BsTourMgr finishes the tour after BsTimeBelWindow::FinishTour; meaning unknown)
    u8 m_HutsMarked[4];  // 0x34 the huts of a Fossil Finder's Tour marked by Func1B814C (or by another player)
    u8 m_HutsScored[4];  // 0x38 the huts that Func1B80CC has scored (or another player)
};
ASSERT_SIZE(TourResult, 0x3C);
ASSERT_OFFSET(TourResult::ScorePacket, player, 0x8);
ASSERT_SIZE(TourResult::ScorePacket, 0xC);

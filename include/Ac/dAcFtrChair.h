#pragma once

#include "decomp.h"
#include "Ac/dAcFtr.h"

// RTTI 10AcFtrChair @ 0x008CAF28
// vtable 0x008EB8B0 (vptr 0x008EB8B8), offset_to_top 0, 67 entries
// vtable 0x008EB9C4 (vptr 0x008EB9CC), offset_to_top -104, 4 entries
// vtable 0x008EB9DC (vptr 0x008EB9E4), offset_to_top -176, 72 entries
// vtable 0x008EBB04 (vptr 0x008EBB0C), offset_to_top -300, 14 entries
// the chairs: the own player sits down when it walks against the seat (names are ours)
class AcFtrChair : public ::AcFtr
{
public:
    // the frames the player has to walk against the seat before it sits down
    static const u16 SIT_DOWN_WAIT_FRAMES = 10;

    ~AcFtrChair() override; // 0x0018D160 slot 0x00
    // 0x0018D150 slot 0x04 (deleting dtor)
    bool OnModelBuilt() override;             // 0x0018D0C0 slot 0xB0
    bool OnCalc() override;                   // 0x0018CF74 slot 0xB8
    bool PlayMoveSound(bool isPush) override; // 0x0018D004 slot 0xF8

    // the animation goes on in this frame (m_IsAnimKept; without it, OnCalc sets the animation back to its start; also
    // called from 0x004E81C0 for the chairs IsChair17Or18 at a unit)
    void KeepAnim(); // 0x0018D0A8
    // the own player sits down on the chair when it has walked against the seat for SIT_DOWN_WAIT_FRAMES
    // (PlayerStartFtrChairSitdownPrepare)
    void UpdateSitDown(); // 0x0018C9EC

    // the kind of the entry of g_Unknown9C9FD4 for each side of AcPlayer::ActionFtrChairSitdown::Side (UpdateSitDown
    // without a kind of chair of its own)
    static const u8 s_EntryKindOfSide[3];

    u16 m_SitDownWait; // 0x834 the frames the player walks against the seat
    u8 _836[2];
};
ASSERT_SIZE(AcFtrChair, 0x838);

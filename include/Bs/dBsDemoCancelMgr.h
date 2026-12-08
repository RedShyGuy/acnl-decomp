#pragma once

#include "decomp.h"
#include "Other/dBase.h"

// Cancels an open menu during an order of the network game (Island Shack and island, TYPE_RANDOM_MATCH) so that the player
// is free again. Class name after the RTTI, the rest is ours.
// RTTI 15BsDemoCancelMgr @ 0x008CBED8
// vtable 0x008F1230 (vptr 0x008F1238), offset_to_top 0, 16 entries
class BsDemoCancelMgr : public ::Base
{
public:
    // m_State
    enum State : u8
    {
        STATE_NONE = 0,
        STATE_TALK = 1, // a talk began during the order: the menu is cancelled at once, like in STATE_NONE
        STATE_WAIT = 2, // the menu is cancelled when the time is over
    };
    // m_Limit
    static const s32 TIME_LIMIT = 150;

    BsDemoCancelMgr(); // 0x002850B0
    virtual ~BsDemoCancelMgr(); // 0x002850F0 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x002850E0 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x00284FAC slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x00285098 slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x00284FC8 slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x00284F90 slot 0x30 | slot vf_0x30 of oml::framework::Process
    // the time of the order starts (BsTelop: the player has to close a window or end a talk); false: not possible
    bool Activate(); // 0x00284ECC
    // the menus are cancelled
    static void CancelMenu(); // 0x00284F3C
    // (demo::UpdateEnding calls it when an order ends)
    void Reset(); // 0x00284F98
    // net play of type 2 in the stages 103/104 (name is ours)
    static bool IsActiveStage(); // 0x00284F58
    // (inline; name is ours)
    DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsTimeOver() const { return m_Limit <= m_Time; } // 0x0071B88C

    // (names are ours)
    u8 m_IsActive;  // 0x13
    u8 m_State;     // 0x14 (0..2; a talk during the order turns 0 into 1)
    s32 m_Time;     // 0x18
    s32 m_Limit;    // 0x1C (150)

    static BsDemoCancelMgr* s_pInstance; // (name after libgarden)
};

#pragma once

#include "decomp.h"
#include "Npc/dNpcLockPlayerPermitBit.h"

// The test of a player before it answers a lock packet of NpcLockPlayerPermitBit (class name after the RTTI, the
// members are ours; the base has no vtable of its own).
// RTTI 17TryLockPlayerBase @ 0x008CC700
class TryLockPlayerBase
{
public:
    // (inline)
    explicit TryLockPlayerBase(const NpcLockPlayerPermitBit::LockPacket* packet) : m_pPacket(packet) {}

    // the player may be locked (in stage)
    virtual bool Check(u32 player, u32 stage) = 0; // slot 0x00

    const NpcLockPlayerPermitBit::LockPacket* m_pPacket; // 0x4
};

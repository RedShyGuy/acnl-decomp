#pragma once

#include "decomp.h"
#include "Other/dTryLockPlayerBase.h"

// The players may talk together with a NPC: the own player is in stage, nothing of 0x00976400/0x00976404 is busy and
// Func566AD0 agrees (class name after the RTTI).
// RTTI 22TryLockPlayerSyncSpeak @ 0x008CCE68
// vtable 0x008F6CE8 (vptr 0x008F6CF0), offset_to_top 0, 1 entries
class TryLockPlayerSyncSpeak : public ::TryLockPlayerBase
{
public:
    // the value of NpcLockPlayerPermitBit::LockPacket::check
    static const u8 CHECK = NpcLockPlayerPermitBit::CHECK_SYNC_SPEAK;

    // (inline)
    explicit TryLockPlayerSyncSpeak(const NpcLockPlayerPermitBit::LockPacket* packet) : TryLockPlayerBase(packet) {}

    bool Check(u32 player, u32 stage) override; // 0x00333084 slot 0x00
};

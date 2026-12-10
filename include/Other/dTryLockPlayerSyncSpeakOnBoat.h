#pragma once

#include "decomp.h"
#include "Other/dTryLockPlayerBase.h"

// The players may talk together with a NPC on the boat (a class of ModuleKappei; code.bin reaches its test through the
// import thunk of static.crs at 0x00150140 and its vtable through a data import; class name after the RTTI).
// vtable +0x33B4 in ModuleKappei.cro, offset_to_top 0, 1 entries
class TryLockPlayerSyncSpeakOnBoat : public ::TryLockPlayerBase
{
public:
    // the value of NpcLockPlayerPermitBit::LockPacket::check
    static const u8 CHECK = NpcLockPlayerPermitBit::CHECK_SYNC_SPEAK_ON_BOAT;

    // (inline)
    explicit TryLockPlayerSyncSpeakOnBoat(const NpcLockPlayerPermitBit::LockPacket* packet) : TryLockPlayerBase(packet)
    {
    }

    bool Check(u32 player, u32 stage) override; // ModuleKappei.cro +0x0021F8 slot 0x00
};

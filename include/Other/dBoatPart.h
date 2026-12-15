#pragma once

#include "decomp.h"

class Actor;
class SeaDemoCtrl;

// the members of the boat (AcStrcBoat of ModuleOutdoor) that code.bin uses, from +0x2EB0 (the layout of the module
// class is not written yet; names are ours)
struct BoatPart
{
    SeaDemoCtrl* ctrl;       // 0x00 (0x2EB0)
    u8 _unk4[0x6B];
    u8 isRocked;             // 0x6F (0x2F1F) set when a player lands in the boat (AcPlayer::RockBoat)
    u8 _unk70[4];
    u8 sound[0x60];          // 0x74 (0x2F24) an AudioObj1
    u32 soundId;             // 0xD4 (0x2F84)
    u8 _unkD8[4];
    bool isEngineSound;      // 0xDC (0x2F8C) (cleared at a crank and at the departure, set when the engine runs)
};

inline BoatPart* GetBoatPart(Actor* boat)
{
    return reinterpret_cast<BoatPart*>(reinterpret_cast<u8*>(boat) + 0x2EB0);
}

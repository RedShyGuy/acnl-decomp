// A reference to a villager (SvNpcRef, Sv/dSvNpcRef.h; names are ours).

#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Sv/dSvPersonalId.h"
#include "Sv/dSvPlayer.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvNpcMove.h"
#include <string.h>
#include "Sc/dScStageExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcDay.h"
#include "stage/stage_Api.h"

// (a villager reference is set: a valid villager id and personality and a valid town)
// 0x00302050
bool SvNpcRef::Func302050() const
{
    return villagerId < 0x18F && villagerPersonality < 8 && townData2.IsValid();
}

// 0x003081A8 (name is ours)
void SvNpcRef::SetNpcRef(const u16* villagerId, const u8* personality, const SvTownId* town)
{
    townData1.AssignTownId(town);
    townData2.AssignTownId(town);
    this->villagerId = *villagerId;
    villagerPersonality = *personality;
}

// 0x0030836C (name is ours)
void SvNpcRef::Func30836C()
{
    ClearTownId(&townData1);
    ClearTownId(&townData2);
    villagerId = 0xFFFF;
    villagerPersonality = 8;
}

// 0x0030E3B4 (name is ours)
u32 SvNpcRef::GetNpcGender() const
{
    u8 personality = villagerPersonality;
    if (personality >= 8 || personality <= 3) {
        return 0;
    }
    return personality <= 7 ? 1 : 2;
}

// 0x00318B64 (the same villager id and the same two towns)
bool Func318B64(const SvNpcRef* a, const SvNpcRef* b)
{
    return IsSameNpc(*a, *b);
}

// (a person of a letter is copied)
// 0x006148BC
void Func6148BC(SvNpcRef* dst, const SvNpcRef* src)
{
    std::memcpy(dst, src, 48);
}

// A reference to a villager (SvNpcRef, Sv/dSvNpcRef.h; names are ours). The Thumb part.
#pragma thumb

namespace {
// the villagers of the town
const u32 VILLAGER_NUM = 10;

// the room of a villager: 16 x 16 spots in two layers
const s32 ROOM_SIZE = 16;

const u32 ROOM_LAYER_NUM = 2;
} // namespace

// 0x00319650
void SvNpcRef::Func319650(bool isOn) const
{
    const u32 villager = FindVillagerIndex(this, GetGardenPlus()->data.npcData.villagers.npcs, VILLAGER_NUM);
    if (villager >= VILLAGER_NUM) {
        return;
    }
    u32* bits = &g_NpcDayState.unk_0x8;
    const u32 bit = 1 << villager;
    if (((*bits & bit) != 0) == isOn) {
        return;
    }
    for (s32 z = 0; z < ROOM_SIZE; z++) {
        for (s32 x = 0; x < ROOM_SIZE; x++) {
            for (u32 layer = 0; layer < ROOM_LAYER_NUM; layer++) {
                Func319770(x, z, layer, true, stage::GetCurrent());
            }
        }
    }
    if (isOn) {
        *bits |= bit;
    } else {
        *bits &= ~bit;
    }
    g_UnknownAD655C[villager] = 0;
}

#pragma arm

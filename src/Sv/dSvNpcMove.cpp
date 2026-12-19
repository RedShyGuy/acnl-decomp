#include "Sv/dSvNpcMove.h"

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvInsectConventionExtern.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvPlayer.h"
#include "Npc/dNpcVillager.h"
#include "event/event_Extern.h"
#include "field/field_Extern.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"

// The ARM part of the daily functions of the villagers (Sv/dSvNpcMove.h; all names are ours unless noted).

namespace {
// (inline; like Func30A834) the request is cleared
DECOMP_ALWAYS_INLINE void ClearRequest(SvPlayerUnk8DFA* data)
{
    data->unk_0x8 = 33;
    time::SvTimeClear(&data->time);
    data->unk_0x9 = 0xFF;
    data->unk_0xA = 9;
    data->villager = -1;
    data->unk_0xC = -1;
}
} // namespace

// one bit per letter of a villager (set by Func1138BC)
// 0x00AD655C
u16 g_UnknownAD655C[10];

// (the static initializer 0x00784E40 builds the globals of several files; TODO(merge): the method 0x00113704)
// 0x00AD6584
sead::Delegate1<SvNpc, script::Phrase*> g_NpcPhraseDelegate;

// 0x00112E48 (name is ours)
void Func112E48(SvPlayerUnk8DFA* data, s32 days, s32 player)
{
    const u8 state = data->unk_0x9;
    if (state == 11) {
        ClearRequest(data);
        return;
    }
    if (days != 0) {
        if (state < 3) {
            SvNpc* npc = Func305AC0(GetGardenData()->GetNpcData()->npcs, data->villager);
            if (npc != NULL) {
                Func112FB0(npc, -2, NULL, 1);
            }
        }
        ClearRequest(data);
        return;
    }
    if (time::IsFlagBit3() && data->unk_0x8 < 33 && data->unk_0x9 != 3) {
        nn::fnd::DateTimeParameters end = time::SvTimeToParameters(&data->time);
        if (!Func2FB6DC(*time::GetCurrentDate(), end)) {
            ClearRequest(data);
            return;
        }
    }
    if (state == 1) {
        data->unk_0x9 = 6;
        SvNpc* npc = Func305AC0(GetGardenData()->GetNpcData()->npcs, data->unk_0xC);
        if (npc != NULL) {
            Func112FB0(npc, -1, NULL, 1);
        }
    }
}

// (in the collection area 0x313xxx) the villager id has an entry and the low four bits of VillagerEntry::kinds are 0
// 0x00313844 (name is ours)
bool Func313844(u16 villagerId)
{
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(villagerId);
    return entry != NULL && (entry->kinds & 15) == 0;
}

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

// one bit per letter of a villager (set by Func1138BC)
// 0x00AD655C
u16 g_UnknownAD655C[10];

// (the static initializer 0x00784E40 builds the globals of several files; TODO(merge): the method 0x00113704)
// 0x00AD6584
sead::Delegate1<SvNpc, script::Phrase*> g_NpcPhraseDelegate;


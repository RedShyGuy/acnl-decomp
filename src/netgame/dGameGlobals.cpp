#include "netgame/dGameGlobals.h"
#include "fgobj/fgobj_Extern.h"
#include "script/dScriptExtern.h"
#include "event/event_Extern.h"

namespace netgame {
// (bits 0..3: the chat of a player is on, 4..7: set by BsBalloonChat from the other players; the static initializer of
// BsBalloonChat sets the start value)
// 0x0094FD82
volatile u8 g_PlayerFlags = 0xF;
// 0x009516CC
u8 g_EnteringPlayer = PLAYER_NO_INVALID;
// 0x00954238
Unknown954238* g_pUnknown954238;
// 0x00A83000
UnknownA83000 g_UnknownA83000;

// 0x00713910
SvFgName Unknown954238::Items::GetIslandShopItem(u32 index) const
{
    if (index >= 4) {
        return SvFgName::s_Empty;
    }
    if (index == 3 && GetNetgameType() != TYPE_RANDOM_MATCH && !IsMultiplePlayer()) {
        return SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_CLUB_TORTIMER_FORM_SPRITE));
    }
    // (the words are SvFgName)
    return *reinterpret_cast<const SvFgName*>(&words[index]);
}
} // namespace netgame

namespace event {
// (the original addresses it directly in event_Api, BsEventMgr, BsNpcMgr and the day change: it is defined in a
// file that does not use it, between the data of AcFtrBed and AcNpcSpTourDesk; which one is not known)
// 0x0094EDF8
u8 g_Unknown94EDF8;
} // namespace event

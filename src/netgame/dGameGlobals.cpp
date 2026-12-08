#include "netgame/dGameGlobals.h"
#include "fgobj/fgobj_Extern.h"
#include "script/dScriptExtern.h"

namespace netgame {
// 0x0094EB2C
const void* g_pUnknown94EB2C;
// 0x0094EE08
TourStatus g_TourStatus;
// (bits 0..3: the chat of a player is on, 4..7: set by BsBalloonChat from the other players; the static initializer of
// BsBalloonChat sets the start value)
// 0x0094FD82
volatile u8 g_PlayerFlags = 0xF;
// 0x009516CC
u8 g_EnteringPlayer = PLAYER_NO_INVALID;
// 0x00954238
void* g_pUnknown954238;
// 0x00954884
void* g_pUnknown954884;
// 0x0095488C
void* g_pUnknown95488C;
// 0x00A83000
u8 g_UnknownA83000[4];
// 0x00AAFF14
u8 g_UnknownAAFF14;
} // namespace netgame

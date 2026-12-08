#include "Bs/dBsEventMgr.h"

// The states of BsEventMgr (in their own file: GCC would fold them otherwise).

// 0x008475A4
const BsEventMgr::StateFunc BsEventMgr::s_StateFuncs[STATE_NUM] = {
    &BsEventMgr::UpdateWait, &BsEventMgr::UpdatePhase, &BsEventMgr::UpdateAnnounce, &BsEventMgr::UpdateWaitEnd,
    &BsEventMgr::UpdateCountdown,
};

#include "Bs/dBsReturnSaveMgr.h"

// The states of BsReturnSaveMgr (in their own file: GCC would fold them otherwise).

// 0x0095138C
BsReturnSaveMgr::StateFunc BsReturnSaveMgr::s_StateFuncs[STATE_NUM] = {
    &BsReturnSaveMgr::UpdateKeep,      &BsReturnSaveMgr::UpdateLoad,       &BsReturnSaveMgr::UpdateRestore,
    &BsReturnSaveMgr::UpdateDataStore, &BsReturnSaveMgr::UpdateTransition, &BsReturnSaveMgr::UpdateError,
};

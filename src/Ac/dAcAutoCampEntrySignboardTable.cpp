#include "Ac/dAcAutoCampEntrySignboard.h"

// (in its own file: GCC would otherwise resolve the member function pointers of the states at the calls)
// 0x0083EEA4
const AcAutoCampEntrySignboard::StateFuncs AcAutoCampEntrySignboard::s_StateFuncs[STATE_NUM] = {
    {&AcAutoCampEntrySignboard::BeginWait, &AcAutoCampEntrySignboard::CalcWait, &AcAutoCampEntrySignboard::EndWait},
    // (ARMCC points the begin of STATE_TALK to the this-adjusting entry 0x0023B51C of ObjTalkRecept::BeginAndStartTalk)
    {&AcAutoCampEntrySignboard::BeginAndStartTalk, &AcAutoCampEntrySignboard::CalcStateTalk, &AcAutoCampEntrySignboard::EndStateTalk},
};

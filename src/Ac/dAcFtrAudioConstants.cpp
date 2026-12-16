#include "Ac/dAcFtrAudio.h"

// The tables of AcFtrAudio (in a file of their own, otherwise GCC calls the state functions directly).

// (the begin functions of the music states)
// 0x0083F70C
const AcFtrAudio::BeginFunc AcFtrAudio::s_BeginFuncs[MUSIC_STATE_NUM] = {
    &AcFtrAudio::BeginOff,       &AcFtrAudio::BeginOn,       &AcFtrAudio::BeginPlay,     &AcFtrAudio::BeginSync,
    &AcFtrAudio::BeginSyncWait,  &AcFtrAudio::BeginSyncPlay, &AcFtrAudio::BeginNext,     &AcFtrAudio::BeginNextPlay,
    &AcFtrAudio::BeginPreviewOff, &AcFtrAudio::BeginPreviewOn, &AcFtrAudio::BeginClear,
};

// (the stereo is switched on in the state)
// 0x0083F764
const bool AcFtrAudio::s_IsMusicOnStates[MUSIC_STATE_NUM] = {
    false, true, true, true, true, true, true, true, false, true, false,
};

// (the update functions of the music states)
// 0x0083F770
const AcFtrAudio::UpdateFunc AcFtrAudio::s_UpdateFuncs[MUSIC_STATE_NUM] = {
    &AcFtrAudio::UpdateOff,        &AcFtrAudio::UpdateOn,        &AcFtrAudio::UpdatePlay,   &AcFtrAudio::UpdateSync,
    &AcFtrAudio::UpdateSyncWait,   &AcFtrAudio::UpdateSyncPlay,  &AcFtrAudio::UpdateNext,   &AcFtrAudio::UpdateNextPlay,
    &AcFtrAudio::UpdatePreviewOff, &AcFtrAudio::UpdatePreviewOn, &AcFtrAudio::UpdateClear,
};

// (the begin functions of the sub states)
// 0x0083F7C8
const AcFtrAudio::BeginFunc AcFtrAudio::s_SubBeginFuncs[SUB_STATE_NUM] = {
    &AcFtrAudio::BeginSubNone,     &AcFtrAudio::BeginSubMenuWait, &AcFtrAudio::BeginSubMenu,
    &AcFtrAudio::BeginSubMenuEnd,  &AcFtrAudio::BeginSubTalkWait, &AcFtrAudio::BeginSubTalk,
    &AcFtrAudio::BeginSubTalking,
};

// (the update functions of the sub states)
// 0x0083F800
const AcFtrAudio::UpdateFunc AcFtrAudio::s_SubUpdateFuncs[SUB_STATE_NUM] = {
    &AcFtrAudio::UpdateSubNone,    &AcFtrAudio::UpdateSubMenuWait, &AcFtrAudio::UpdateSubMenu,
    &AcFtrAudio::UpdateSubMenuEnd, &AcFtrAudio::UpdateSubTalkWait, &AcFtrAudio::UpdateSubTalk,
    &AcFtrAudio::UpdateSubTalking,
};

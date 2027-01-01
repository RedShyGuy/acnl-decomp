#include "Sound/dSoundMgr.h"
#include "Other/dHeapInit.h"
#include "Sound/dSoundRoomMusicPlayer.h"
#include "sead/seadExpHeap.h"

// The static interface of the sound layer: the music of the rooms (a file of its own: its global has a block of its own).

// 0x0094F455
bool SoundMgr::s_IsRoomMusicCreated = false;

// 0x0058DD08
void SoundMgr::SInitializeRoomMusic()
{
    if (s_IsRoomMusicCreated) {
        SoundRoomMusicPlayer::s_pInstance->Initialize();
    }
}

// 0x0058DD30
void SoundMgr::SCreateRoomMusic()
{
    SoundRoomMusicPlayer::createInstance(HeapInit::s_pStageHeap);
    s_IsRoomMusicCreated = true;
}

// 0x0058DD58
void SoundMgr::SDestroyRoomMusic()
{
    s_IsRoomMusicCreated = false;
    SoundRoomMusicPlayer::destroyInstance();
}

// 0x0058DD6C
void SoundMgr::SUpdateRoomMusic()
{
    if (s_IsRoomMusicCreated) {
        SoundRoomMusicPlayer::s_pInstance->Update();
    }
}

#include "Sound/dSoundMgr.h"
#include "Other/dHeapInit.h"
#include "Sound/dSoundBarcarollePlayer.h"
#include "sead/seadExpHeap.h"

// The static interface of the sound layer: the boat songs (a file of its own: its global has a block of its own).

// 0x0094F448
bool SoundMgr::s_IsBarcarolleCreated = false;

// nothing sets it
// 0x0094F449
bool SoundMgr::s_IsBarcarolleFlag = false;

// 0x00583A00
bool SoundMgr::SIsBarcarolleBetween()
{
    return SoundBarcarollePlayer::s_pInstance->m_State == SoundBarcarollePlayer::STATE_BETWEEN;
}

// 0x00583A20
bool SoundMgr::SIsBarcarolleSinging()
{
    return SoundBarcarollePlayer::s_pInstance->m_IsSinging;
}

// 0x00583A38
s16 SoundMgr::SGetBarcarolleNoteIndex()
{
    return SoundBarcarollePlayer::s_pInstance->m_NoteIndex;
}

// 0x00583A4C
s16 SoundMgr::SGetBarcarollePhrase()
{
    return SoundBarcarollePlayer::s_pInstance->m_Phrase;
}

// 0x00583A64
void SoundMgr::SStopBarcarolleAndClear()
{
    SoundBarcarollePlayer::s_pInstance->Stop();
    s_IsBarcarolleFlag = false;
}

// 0x00583A8C
s32 SoundMgr::SGetBarcarolleFrames()
{
    return SoundBarcarollePlayer::s_pInstance->m_Frames;
}

// 0x00583ABC
void SoundMgr::SPlayBarcarollePacked(u32 param)
{
    SoundBarcarollePlayer::s_pInstance->Play((param & 0x1000000) >> 24, (param << 16) >> 24, (param << 8) >> 24);
}

// 0x00583AE4
void SoundMgr::SCreateBarcarolle()
{
    SoundBarcarollePlayer::createInstance(HeapInit::s_pStageHeap);
    s_IsBarcarolleCreated = true;
}

// 0x00583B0C
void SoundMgr::SDestroyBarcarolle()
{
    SoundBarcarollePlayer::destroyInstance();
    s_IsBarcarolleCreated = false;
}

// 0x00583B28
void SoundMgr::SPlayBarcarolleSecond()
{
    SoundBarcarollePlayer::s_pInstance->PlaySecond();
}

// 0x00583B38
void SoundMgr::SStopBarcarolle()
{
    SoundBarcarollePlayer::s_pInstance->Stop();
}

// 0x00583B48
void SoundMgr::SPlayBarcarolle(u32 kind, u32 song, u32 variation)
{
    SoundBarcarollePlayer::s_pInstance->Play(kind, song, variation);
}

// 0x00583B64
u8 SoundMgr::SGetBarcarollePart()
{
    return SoundBarcarollePlayer::s_pInstance->GetPart();
}

// 0x00583B74
void SoundMgr::SStopBarcarolleNow(s32 arg)
{
    SoundBarcarollePlayer::s_pInstance->StopNow(arg);
}

// 0x00583B88
bool SoundMgr::SIsBarcarolleActive()
{
    return SoundBarcarollePlayer::s_pInstance->m_State != SoundBarcarollePlayer::STATE_NONE;
}

// 0x00583BA4
void SoundMgr::SPlayBarcarolleRandomMatching(u32 kind)
{
    SoundBarcarollePlayer::s_pInstance->PlayRandomMatching(kind);
}

// 0x00583BB8
void SoundMgr::SUpdateBarcarolle()
{
    SoundBarcarollePlayer::s_pInstance->Update();
}

// 0x00583BC8
s16 SoundMgr::SGetBarcarolleNoteKind()
{
    return SoundBarcarollePlayer::s_pInstance->m_NoteKind;
}

#include "Sound/dSoundMgr.h"
#include "Sound/dSoundDataLoadThread.h"
#include "Player/dPlayerWork.h"
#include "Player/dPlayerApi.h"
#include "Audio/bgm/dBgmMgr.h"
#include "Audio/bgm/dBgmRequestMgr.h"
#include "Audio/bgm/dBgmTrackMixer.h"
#include "Other/dHeapInit.h"
#include "Sound/sound_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "sead/seadExpHeap.h"
#include "Sv/dSvPlayer.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "stage/stage_Api.h"
#include "time/time_Api.h"
#include <string.h>

// The static interface of the sound layer (a code block of its own in the original).

// the interface of the game ---------------------------------------------------------------------------------------------

// 0x0094F438
s16 SoundMgr::s_NextSoundValue = -1;
// 0x0094F434
bool SoundMgr::s_IsJinglePending = false;
// 0x0094F436
s16 SoundMgr::s_NextBgmParam = -1;
// 0x0094F43C
u32 SoundMgr::s_PendingJingle = 0;

namespace {
// 0x00987A80
SoundMelody s_PlayMelodyNotes;
// 0x00987A60
SoundMelody s_TownMelody;

// (name is ours)
inline void PlayMelodyCopy(u32 soundId, const u8* notes)
{
    SoundMgr* mgr = SoundMgr::s_pInstance;
    if (mgr->m_MelodyMgr.m_Player.m_State != 0 || mgr->m_MelodyMgr.m_Delay > 0) {
        return;
    }
    std::memcpy(s_PlayMelodyNotes.notes, notes, sizeof(s_PlayMelodyNotes.notes));
    mgr = SoundMgr::s_pInstance;
    if (!mgr->IsPaused() && !mgr->m_IsStopped) {
        mgr->m_MelodyMgr.Play(soundId, s_PlayMelodyNotes.notes);
    }
}
} // namespace

// 0x00583BE0
void SoundMgr::SPlayTownMelody(u32 soundId)
{
    SoundMelody melody;
    UnpackMelody(GetGardenData()->townData.townTune, &melody);
    PlayMelodyCopy(soundId, melody.notes);
}

// 0x00583C88
void SoundMgr::SPlayPackedMelody(u32 soundId, const u8* packed)
{
    SoundMelody melody;
    UnpackMelody(packed, &melody);
    PlayMelodyCopy(soundId, melody.notes);
}

// 0x0058E014
void SoundMgr::SUpdateTownMelody()
{
    UnpackMelody(GetGardenPlus()->data.townData.townTune, &s_TownMelody);
    s_pInstance->m_MelodyMgr.SetMelody(s_TownMelody);
}


// 0x005838B8
void SoundMgr::SUnpause10(u32 arg)
{
    s_pInstance->Unpause10(arg);
}

// 0x005838CC
void SoundMgr::SPlayBgm(u32 soundId)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_BgmMgr.Play(soundId);
}

// 0x00583920
void SoundMgr::SSetRainState(u32 state)
{
    s_pInstance->SetRainState(state);
}

// 0x005839E4
void SoundMgr::SBeginPlay()
{
    if (s_pInstance != NULL) {
        s_pInstance->BeginPlay();
    }
}

// 0x00583D20
void SoundMgr::SPlayMelody(u32 soundId, const u8* notes)
{
    PlayMelodyCopy(soundId, notes);
}

// 0x00583DA8
void SoundMgr::SStopJingle(s32 fadeFrames)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_BgmMgr.StopJingle(fadeFrames);
}

// 0x00583DCC
void SoundMgr::SStopSub(s32 fadeFrames)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_BgmMgr.StopSub(fadeFrames);
}

// 0x00583DE8
void SoundMgr::SPause10()
{
    s_pInstance->Pause10();
}

// 0x00583DF8
void SoundMgr::SPlayCarnival(u8 mode)
{
    s_pInstance->m_BgmMgr.PlayCarnival(mode);
}

// 0x00583E14
bool SoundMgr::SIsBgmActive()
{
    return s_pInstance->m_BgmMgr.m_State != 0;
}

// 0x00583E68
void SoundMgr::SMuteSystemAndSpeech(bool isMute)
{
    s_pInstance->MuteSystemAndSpeech(isMute);
}

// 0x00583E7C
void SoundMgr::SSetBgmVolume(f32 volume, s32 frames)
{
    s_pInstance->m_BgmMgr.SetVolume(volume, frames);
}

// 0x00583E98
void SoundMgr::SPlaySystemSound(u32 soundId, f32 pan)
{
    s_pInstance->PlaySystemSound(soundId, pan);
}

// 0x00583EAC
void SoundMgr::SPlayJingle(u32 soundId)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_BgmMgr.PlayJingle(soundId);
}

// 0x00583ECC
void SoundMgr::SStartJinglePrepared()
{
    s_pInstance->m_BgmMgr.StartJinglePrepared();
}

// 0x00583F08
void SoundMgr::SStopSubNow(s32 fadeFrames)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_BgmMgr.StopSubNow(fadeFrames);
}

// 0x00583F28
void SoundMgr::SResetSub()
{
    s_pInstance->m_BgmMgr.ResetSubEntry();
}

// 0x00583F40
void SoundMgr::SStopTimeChime()
{
    s_pInstance->m_MelodyMgr.m_TimeChime.Stop(20);
}

// 0x00583FA4
bool SoundMgr::SHasHeaps23()
{
    return s_pInstance->HasHeaps23();
}

// 0x00583FB4
void SoundMgr::SLoadStageGroups(stage::Name stage)
{
    s_pInstance->LoadStageGroups(stage);
}

// 0x00583FE4
void SoundMgr::SSetEnvPosition(s32 x, s32 y)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_EnvMgr.SetPosition(x, y);
}

// 0x00584004
void SoundMgr::SPlayBingo()
{
    s_pInstance->m_BgmMgr.PlayBingo(s_NextBgmParam != -1);
    s_NextBgmParam = -1;
}

// 0x00584048
void SoundMgr::SPlayPrologue()
{
    s_pInstance->m_BgmMgr.PlayPrologue();
}

// 0x00584060
void SoundMgr::SPlayTimeChime()
{
    SoundMgr* mgr = s_pInstance;
    if (!mgr->IsPaused() && !mgr->m_IsStopped) {
        mgr->m_MelodyMgr.PlayTimeChime();
    }
}

// 0x005840A8
void SoundMgr::SSetBoost(bool isBoost)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_BgmMgr.SetBoost(isBoost);
}

// 0x005840C4
void SoundMgr::SSetPrologueStep(u8 step)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_BgmMgr.SetPrologueStep(step);
}

// 0x005840E0
const SoundMelody* SoundMgr::SGetExtraDefaultMelody()
{
    return s_pInstance->m_MelodyMgr.GetExtraDefaultMelody();
}

// 0x005840F8
void SoundMgr::SPlayEditPreview(const f32* pos, f32 pan)
{
    s_pInstance->PlayEditPreview(pos, pan);
}

// 0x00584128
void SoundMgr::SPlayJingleDelayed(u32 soundId)
{
    s_PendingJingle = soundId;
    s_IsJinglePending = true;
}

// 0x00584140
void SoundMgr::SPlaySymbolTree()
{
    s_pInstance->m_BgmMgr.PlaySymbolTree();
}

// 0x00584158
void SoundMgr::SSetDowntownLevel(u8 level)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_BgmMgr.SetDowntownLevel(level);
}

// 0x00584174
void SoundMgr::SSetVolume(u32 volume, f32 value, s32 frames)
{
    s_pInstance->SetVolume(volume, value, frames);
}

// 0x005841A8
void SoundMgr::SPlayCharacterMelody(const sead::SafeStringBase<char>& name)
{
    s_pInstance->PlayCharacterMelody(name, NULL);
}

// 0x005841C0
void SoundMgr::SUnloadStageGroups(u32 arg)
{
    s_pInstance->UnloadStageGroups(arg);
}

// 0x005841D4
u32 SoundMgr::SGetBgmId()
{
    return s_pInstance->m_BgmMgr.m_Handle.getId();
}

// 0x005841EC
bool SoundMgr::SIsMelodyBusy()
{
    SoundMelodyMgr& melodyMgr = s_pInstance->m_MelodyMgr;
    return melodyMgr.m_Player.m_State != 0 || melodyMgr.m_Delay > 0;
}

// 0x00584224
void SoundMgr::SPause20()
{
    s_pInstance->Pause20();
}

// 0x00584234
void SoundMgr::SStartHeldSound(u32 soundId, f32 pan)
{
    s_pInstance->StartHeldSound(soundId, pan);
}

// 0x00584248
void SoundMgr::SStopEnvLoops(s32 fadeFrames)
{
    s_pInstance->m_EnvMgr.StopLoops(fadeFrames);
}

// 0x00584260
const SoundMelody* SoundMgr::SGetRandomDefaultMelody()
{
    return s_pInstance->m_MelodyMgr.GetRandomDefaultMelody();
}

// 0x00584278
s32 SoundMgr::SGetMelodyNoteIndex()
{
    return s_pInstance->m_MelodyMgr.m_Player.m_NoteIndex;
}

// 0x0058428C
void SoundMgr::SPlayInsectSound(u32 insect)
{
    s_pInstance->PlayInsectSound(insect);
}

// 0x005842A0
bool SoundMgr::SIsJingleAttached()
{
    return s_pInstance->m_BgmMgr.m_JingleHandle.m_pSound != NULL;
}

// 0x005842BC
void SoundMgr::SUnpause20()
{
    s_pInstance->Unpause20();
}

// 0x005842CC
void SoundMgr::SPrepareStageChange(stage::Name next)
{
    s_pInstance->PrepareStageChange(next);
}

// 0x005842E0
void SoundMgr::SPlayMuffledSound(u32 soundId)
{
    s_pInstance->PlayMuffledSound(soundId);
}

// 0x005842F4
void SoundMgr::SStartShaper()
{
    s_pInstance->m_EnvMgr.StartShaper();
}

// 0x0058430C
void SoundMgr::SStartBgmPrepared()
{
    s_pInstance->m_BgmMgr.StartPrepared();
}

// 0x00584324
bool SoundMgr::SIsTimeChimeActive()
{
    return s_pInstance->m_MelodyMgr.m_TimeChime.m_State != 0;
}

// 0x00584340
void SoundMgr::SEnterStage(stage::Name stage)
{
    if (s_pInstance != NULL) {
        s_pInstance->EnterStage(stage);
    }
}

// 0x00584360
void SoundMgr::SSetFade(bool isDown, s32 frames)
{
    s_pInstance->SetFade(isDown, frames);
}

// 0x00584378
void SoundMgr::SetNextBgmParam(s16 param)
{
    s_NextBgmParam = param;
}

// 0x00584388
s32 SoundMgr::SGetHaniwaPlayableCount()
{
    return s_pInstance->GetHaniwaPlayableCount();
}

// 0x00584398
void SoundMgr::SUpdateTrainFaraway(const nn::math::VEC3* pos)
{
    s_pInstance->UpdateTrainFaraway(pos);
}

// 0x005843AC
bool SoundMgr::SIsLoadingStageGroup()
{
    return s_pInstance->IsLoadingStageGroup();
}

// 0x005843BC
s8 SoundMgr::SGetBgmE2()
{
    return s_pInstance->m_BgmMgr._E2;
}

// 0x005843D4
void SoundMgr::SSetEnvLoopParam(f32 distance, f32 pan)
{
    s_pInstance->m_EnvMgr.SetLoopParam(distance, pan);
}

// 0x0058441C
u32 SoundMgr::SGetJingleId()
{
    return s_pInstance->m_BgmMgr.m_JingleHandle.getId();
}

// 0x00584500
void SoundMgr::SPlayEditorNote(u32 soundId, u8 note)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_MelodyMgr.PlayEditorNote(soundId, &note);
}

// 0x0058452C
void SoundMgr::SPlayCandyBreak(s16 chain, s16 value, f32 pan)
{
    s_pInstance->PlayCandyBreak(chain, value, pan);
}

// 0x00584544
void SoundMgr::SPlayPanelBreak(u32 size, s16 chain, s16 value, f32 pan)
{
    s_pInstance->PlayPanelBreak(size, chain, value, pan);
}

// 0x00584560
void SoundMgr::SStopBgm()
{
    s_pInstance->m_BgmMgr.Stop();
}

// 0x00584580
void SoundMgr::SStopObjSong(s32 fadeFrames)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_BgmMgr.StopObjSong(fadeFrames);
}

// 0x0058459C
void SoundMgr::SMuteForEvent(bool isMute, s32 frames)
{
    s_pInstance->MuteForEvent(isMute, frames);
}

// 0x005845D0
void SoundMgr::SSetPlantTree()
{
    s_pInstance->m_IsPlantTree = true;
}

// 0x005845F0
void SoundMgr::SSetFx6(bool isOn)
{
    s_pInstance->SetFx6(isOn);
}

// 0x00584604
void SoundMgr::SSetPuzzleLevel(f32 level)
{
    s_pInstance->m_BgmMgr.SetPuzzleLevel(level);
}

// 0x0058461C
void SoundMgr::SStartCafe()
{
    s_pInstance->m_BgmMgr.StartCafe();
}

// 0x00584638
void SoundMgr::SStartSubPrepared()
{
    s_pInstance->m_BgmMgr.StartSubPrepared();
}

// 0x00584658
void SoundMgr::SPlayObjSong(u32 song)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_BgmMgr.PlayObjSong(song);
}

// 0x00584674
s8 SoundMgr::SGetBgmE1()
{
    return s_pInstance->m_BgmMgr._E1;
}

// 0x005846A8
void SoundMgr::SPlayPanelGarbage(s16 chain, f32 pan)
{
    s_pInstance->PlayPanelGarbage(chain, pan);
}

// 0x005846BC
void SoundMgr::SSetFx7(bool isOn)
{
    s_pInstance->SetFx7(isOn);
}

// 0x005846D0
bool SoundMgr::SIsRainAudible()
{
    if (s_pInstance == NULL) {
        return false;
    }
    return s_pInstance->m_EnvMgr.m_RainArea != 0;
}

// 0x005846F4
void SoundMgr::SSetBgmTrackVolume(u32 trackBitFlag, f32 volume, s32 frames)
{
    s_pInstance->m_BgmMgr.SetTrackVolume(trackBitFlag, volume, frames);
}

// 0x00584714
bool SoundMgr::SIsObjSongActive()
{
    return s_pInstance->m_BgmMgr.m_ObjState != 0;
}

// 0x00584730
void SoundMgr::SPlayFurnitureMove(f32 speed)
{
    s_pInstance->PlayFurnitureMove(speed);
}

// 0x00584740
void SoundMgr::SSetFx8(bool isOn)
{
    s_pInstance->SetFx8(isOn);
}

// 0x00584770
bool SoundMgr::SPlayAmiiboCameraTrans(f32 speed)
{
    return s_pInstance->PlayAmiiboCameraTrans(speed);
}

// 0x00584780
void SoundMgr::SPlayAmiiboCameraSlider(f32 position, f32 filter)
{
    s_pInstance->PlayAmiiboCameraSlider(position, filter);
}

// 0x0058D6FC
void SoundMgr::SCreateEnvMgrs()
{
    SCreateRiverMgr();
    SCreateSeaMgr();
}

// 0x0058D968
void SoundMgr::SDestroyEnvMgrs()
{
    SDestroyRiverMgr();
    SDestroySeaMgr();
}

// 0x0058D9EC
void SoundMgr::SCalc()
{
    if (s_IsJinglePending && s_pInstance->m_BgmMgr.m_JingleHandle.m_pSound == NULL) {
        s_pInstance->m_BgmMgr.PlayJingleStartPrepared(s_PendingJingle);
        s_IsJinglePending = false;
    }
    s_pInstance->Calc();
}

// 0x0058DDF8
void SoundMgr::SSetHeldSoundPan(u32 soundId, f32 pan)
{
    s_pInstance->SetHeldSoundPan(soundId, pan);
}

// 0x0058DE0C
void SoundMgr::SStopSound(u32 soundId, s32 fadeFrames)
{
    s_pInstance->StopSound(soundId, fadeFrames);
}

// 0x0058DE24
void SoundMgr::SPause2()
{
    s_pInstance->Pause2();
}

// 0x0058DE34
void SoundMgr::SUnpause2()
{
    s_pInstance->Unpause2();
}

// 0x0058DE44
void SoundMgr::SPause1()
{
    s_pInstance->Pause1();
}

// 0x0058DE54
void SoundMgr::SUnpause1()
{
    s_pInstance->Unpause1();
}

// 0x0058DE64
void SoundMgr::SPauseHard(bool isStop)
{
    s_pInstance->PauseHard(isStop);
}

// 0x0058DE78
void SoundMgr::SUnpauseHard()
{
    s_pInstance->UnpauseHard();
}

// 0x0058DE8C
void SoundMgr::SStopAll()
{
    s_pInstance->StopAll();
}

// 0x0058DECC
void SoundMgr::SPlaySystemSoundChecked(u32 soundId, s16 value, f32 pan)
{
    s_pInstance->PlaySystemSoundChecked(soundId, value, pan);
}

// 0x0058DEE4
void SoundMgr::SStopBgmFade(s32 fadeFrames)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_BgmMgr.Stop(fadeFrames);
}

// 0x0058DF00
void SoundMgr::SPauseBgm(bool isPause, s32 frames)
{
    s_pInstance->m_BgmMgr.Pause(isPause, frames);
}

// 0x0058DF28
void SoundMgr::SPlayBgmNow(u32 soundId)
{
    s_pInstance->m_BgmMgr.PlayNow(soundId, static_cast<s8>(s_NextBgmParam));
    s_NextBgmParam = -1;
}

// 0x0058DF60
void SoundMgr::SInitialize()
{
    s_pInstance->Initialize();
}

// 0x0058DF70
void SoundMgr::SReset()
{
    s_pInstance->Reset();
}

// 0x0058DFCC
void SoundMgr::SPrepareSoundInFreeHandle(u32 soundId)
{
    s_pInstance->PrepareSoundInFreeHandle(soundId);
}

// 0x0058DE9C | libgarden [tier A]
void SoundMgr::PlaySound(SeID id, float pan)
{
    s_pInstance->PlaySystemSoundChecked(id, s_NextSoundValue, pan);
    s_NextSoundValue = -1;
}

// 0x005844F0
void SoundMgr::SetNextSoundValue(s16 value)
{
    s_NextSoundValue = value;
}

// the rest of the interface -----------------------------------------------------------------------------------------------

// 0x005838E8
void SoundMgr::SSetSpeechMood(u32 mood)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_DoubutsugoMgr.SetMood(mood);
}

// 0x00583904
void SoundMgr::SSetSpeechVoices(const sead::CheckedArray<u8, 4>& voices)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_DoubutsugoMgr.SetVoices(voices);
}

// 0x00583934
void SoundMgr::SPlaySharedSound(u32 soundId, const nn::math::VEC3* world, const void* owner, bool isIgnoreMaster)
{
    nn::math::VEC3 relative;
    ToCameraSpace(&relative, world);
    SoundMgr* mgr = s_pInstance;
    mgr->m_SharedObjMgr.PlaySound(soundId, world, &relative, owner, isIgnoreMaster);
}

// 0x00583984
void SoundMgr::SPlaySharedSoundWithValue(u32 soundId, const nn::math::VEC3* world, const void* owner, s16 value, bool isIgnoreMaster)
{
    nn::math::VEC3 relative;
    ToCameraSpace(&relative, world);
    SoundMgr* mgr = s_pInstance;
    mgr->m_SharedObjMgr.PlaySoundWithValue(soundId, world, &relative, owner, value, isIgnoreMaster);
}

// 0x00583E30
bool SoundMgr::SIsSpeechSyllableEntry(const script::TalkSystem* /* talk */)
{
    return SIsSpeechSyllable();
}

// 0x00583E34
bool SoundMgr::SIsSpeechSyllable()
{
    return s_pInstance->m_DoubutsugoMgr.m_IsSyllable;
}

// 0x00583EC8
void SoundMgr::SStartJinglePreparedEntry()
{
    SStartJinglePrepared();
}

// 0x00583EE4
void SoundMgr::SStopSharedSounds(s32 fadeFrames)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_SharedObjMgr.StopSounds(fadeFrames);
}

// 0x00583F5C
void SoundMgr::SSetSharedSoundPosition(const nn::math::VEC3* world, const void* owner)
{
    nn::math::VEC3 relative;
    ToCameraSpace(&relative, world);
    s_pInstance->m_SharedObjMgr.SetPosition(world, &relative, owner);
}

// 0x00583FC8
void SoundMgr::SSetSpeechCharFrames(u32 frames)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_DoubutsugoMgr.SetCharFrames(frames);
}

// 0x005840A0
void SoundMgr::SSetBoostOn()
{
    SSetBoost(true);
}

// 0x0058410C
bool SoundMgr::SIsSharedSoundUsedBy(const void* owner)
{
    return s_pInstance->m_SharedObjMgr.IsUsedBy(owner);
}

// 0x0058418C
void SoundMgr::SSetSharedVolumeScale(const void* owner, f32 scale)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_SharedObjMgr.SetVolumeScale(owner, scale);
}

// 0x005843E8
void SoundMgr::SWriteSharedVariable(u32 soundId, const void* owner, s16 value, s32 variable)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_SharedObjMgr.WriteVariable(soundId, owner, value, variable);
}

// 0x00584434
bool SoundMgr::SIsChimeStage(stage::Name stage)
{
    if (stage == stage::NAME_STATION_ENTRY_DEMO || stage == 157 || stage == 158) {
        return false;
    }
    SoundMgr* mgr = s_pInstance;
    if (mgr->GetStageSoundKind(stage) != 0) {
        SvPlayer* player = PlayerGetOwnSvPlayer();
        if (player == NULL) {
            return true;
        }
        if (!player->playerFlags.finishedFirstDay || player->playerFlags.unk_0x2B_7) {
            return false;
        }
        return true;
    }
    if (audio::bgm::GetStageOpusMgr()->m_Flags & audio::bgm::StageOpusMgr::FLAG_CEREMONY) {
        return false;
    }
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return false;
    }
    return mgr->GetStageSoundKind(stage) != 0;
}

// 0x005845B4
void SoundMgr::SPlaySpeechChar(u32 c, f32 pan)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_DoubutsugoMgr.PlayChar(c, pan);
}

// 0x005845E8
void SoundMgr::SSetFx6On()
{
    SSetFx6(true);
}

// 0x0058468C
void SoundMgr::SSetSpeechFilterOn()
{
    SSetSpeechFilter(true);
}

// 0x00584694
void SoundMgr::SSetSpeechFilter(bool isOn)
{
    s_pInstance->SetSpeechFilter(isOn);
}

// 0x00584754
void SoundMgr::SPlaySpeechLongChar(u32 c, f32 pan)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_DoubutsugoMgr.PlayLongChar(c, pan);
}

// 0x00584D10
void SoundMgr::SStartCarnival()
{
    audio::bgm::GetStageOpusMgr()->StartCarnival();
}

// 0x0058503C
void SoundMgr::SEndCarnivalLong()
{
    audio::bgm::GetStageOpusMgr()->EndCarnivalLong();
}

// 0x0058584C
void SoundMgr::SNothing()
{
    audio::bgm::GetStageOpusMgr()->Nothing();
}

// 0x00585A84
void SoundMgr::SStartCarnival2()
{
    audio::bgm::GetStageOpusMgr()->StartCarnival2();
}

// 0x00585B20
void SoundMgr::SStartCarnival4()
{
    audio::bgm::GetStageOpusMgr()->StartCarnival4();
}

// 0x00585D48
void SoundMgr::SStartClub444Live()
{
    audio::bgm::GetStageOpusMgr()->StartClub444Live();
}

// 0x00585D8C
void SoundMgr::SStopCarnival()
{
    audio::bgm::GetStageOpusMgr()->StopCarnival();
}

// 0x00585E58
void SoundMgr::SStopClub444Live()
{
    audio::bgm::GetStageOpusMgr()->StopClub444Live();
}

// 0x00585E98
void SoundMgr::SEndCarnivalShort()
{
    audio::bgm::GetStageOpusMgr()->EndCarnivalShort();
}

// 0x0058AF64
void SoundMgr::SSetFanfareGetWait(s32 wait)
{
    audio::bgm::GetFieldMusic()->SetFanfareGetWait(wait);
}

// 0x0058DE88
void SoundMgr::SStopAllEntry()
{
    SStopAll();
}

// 0x0058DF80
void SoundMgr::SHoldSharedSound(u32 soundId, const nn::math::VEC3* world, const void* owner)
{
    nn::math::VEC3 relative;
    ToCameraSpace(&relative, world);
    SoundMgr* mgr = s_pInstance;
    mgr->m_SharedObjMgr.HoldSound(soundId, world, &relative, owner);
}

// 0x0058DFE0
void SoundMgr::SQueueSpeechChar(u16 c, s32 level)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_DoubutsugoMgr.Queue(c, level);
}

// 0x0058E000
void SoundMgr::SOnGameLoaded()
{
    PlayerRestoreInventory0();
    time::LoadOffset();
    SUpdateTownMelody();
}

// 0x0058E058
void SoundMgr::SStopSharedSoundsOf(const void* owner, s32 fadeFrames)
{
    SoundMgr* mgr = s_pInstance;
    mgr->m_SharedObjMgr.StopSounds(owner, fadeFrames);
}

// 0x002FF09C
void SoundMgr::SWakeDataLoadThread()
{
    SoundDataLoadThread::Wake();
}

// 0x0013608C
void SoundMgr::SDestroyDataLoadThread()
{
    SoundDataLoadThread::Destroy();
}

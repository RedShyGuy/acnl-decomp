#include "Ac/dAcFtr.h"
#include "ftr/dFtrApi.h"
#include "Ac/dAcFtrAudio.h"
#include "Ac/dAcFtrExtern.h"
#include <cstring>
#include "Audio/bgm/dBgmRequestMgr.h"
#include "Audio/dAudioObjFurnitureBase.h"
#include "Bs/dBsFtrMgr.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Bs/dBsMenuMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Demo/demo_Api.h"
#include "Other/dCatalogList.h"
#include "Sc/dScStage.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "bg/bg_Extern.h"
#include "event/event_Extern.h"
#include "fgobj/fgobj_Extern.h"
#include "field/field_Extern.h"
#include "net/dNet.h"
#include "netgame/dGameGlobals.h"
#include "script/dNpcObjCommonLabel.h"
#include "script/dScriptExtern.h"
#include "stage/stage_Api.h"

namespace {
// the frames until the music menu has opened (SUB_STATE_MENU_WAIT)
const u32 MENU_WAIT_FRAMES = 40;

// the songs a player has: a bit per song (SvPlayer::addedSongs; inline in the original)
DECOMP_ALWAYS_INLINE u32 CountOwnedSongs(const u32* songs)
{
    u32 count = 0;
    u32 n = 0;
    for (u32 word = 0; word < 3; word++) {
        for (u32 bit = 0; bit < 32; bit++) {
            n++;
            if ((songs[word] >> bit) & 1) {
                count++;
            }
            if (n >= AcFtrAudio::SONG_NUM) {
                return count;
            }
        }
    }
    return count;
}
DECOMP_ALWAYS_INLINE bool HasSong(const u32* songs, u32 song)
{
    return song <= AcFtrAudio::SONG_NUM - 1 && ((songs[song >> 5] >> (song & 31)) & 1);
}
DECOMP_ALWAYS_INLINE SvFgName MakeSongItem(s32 song)
{
    return SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_KK_CHORALE + song));
}
// the songs the player does not have are removed from the set
DECOMP_ALWAYS_INLINE void RemoveMissingSongs(SvFgNameSet* set, const u32* songs)
{
    for (u32 i = 0; i < AcFtrAudio::SONG_NUM; i++) {
        if (!HasSong(songs, i)) {
            SvFgName song = MakeSongItem(i);
            set->RemoveFgName(&song);
        }
    }
}

// the music of the room of the stage is cleared (inline in BeginClear and StopMusic)
DECOMP_ALWAYS_INLINE void ClearRoomMusic(stage::Name stage)
{
    SvRoom* room = Func6FA758(stage);
    if (room == NULL) {
        return;
    }
    room->SetSongs(SvFgName::s_Empty, SvFgName::s_Empty);
    if (BsFtrMgr::s_pInstance != NULL) {
        BsFtrMgr::s_pInstance->ResetMusic();
    }
    netgame::RoomMusic* record = netgame::GetRoomMusic(stage);
    if (record != NULL) {
        record->SetSong(0, &SvFgName::s_Empty);
        record->nextSong = -1;
    }
}

// this console decides the music of the stage (inline in the original)
DECOMP_ALWAYS_INLINE bool IsMusicControl()
{
    return !netgame::IsMultiPlayer() || (netgame::IsMultiPlayer() && netgame::IsStageControl());
}
DECOMP_ALWAYS_INLINE bool IsMusicControl(stage::Name stage)
{
    return !netgame::IsMultiPlayer() || (netgame::IsMultiPlayer() && netgame::IsStageControl(stage));
}

// the animations of the stereos 39 and 40 when they are switched off / on (inline in the begin functions)
DECOMP_ALWAYS_INLINE void PlayOffAnims(AcFtrAudio* ftr)
{
    const u8 kind = ftr->GetFtrKind();
    if (kind == AcFtr::FTR_KIND_AUDIO_39) {
        ftr->PlayAnim(0, 1, 0, 1.0f, 30);
        ftr->PlayAnim(0, 1, static_cast<u32>(ftr->GetAnimFrame()), 0.0f, 1);
    } else if (kind == AcFtr::FTR_KIND_AUDIO_40) {
        ftr->SetAnimSpeed(31, -1.0f);
    }
}
DECOMP_ALWAYS_INLINE void PlayOnAnims(AcFtrAudio* ftr)
{
    const u8 kind = ftr->GetFtrKind();
    if (kind == AcFtr::FTR_KIND_AUDIO_39) {
        ftr->PlayAnim(1, 1, 0, 1.0f, 30);
        ftr->PlayAnim(0, 1, static_cast<u32>(ftr->GetAnimFrame()), 1.0f, 1);
    } else if (kind == AcFtr::FTR_KIND_AUDIO_40) {
        ftr->PlayAnimsFromEnd(0, 0, 31, 1.0f);
    }
}
DECOMP_ALWAYS_INLINE void UpdateOffAnims(AcFtrAudio* ftr)
{
    const u8 kind = ftr->GetFtrKind();
    if (kind == AcFtr::FTR_KIND_AUDIO_39) {
        ftr->UpdateAnims(30, -10.0f);
    } else if (kind == AcFtr::FTR_KIND_AUDIO_40) {
        ftr->UpdateAnims(31, -10.0f);
    }
}

// the song of the room plays (UpdatePlay and UpdateSyncPlay are two copies)
DECOMP_ALWAYS_INLINE void UpdatePlaying(AcFtrAudio* ftr)
{
    ftr->UpdateAnims(31, -10.0f);
    ftr->m_DayNight.Set(true, true, false);
    SvRoom* room = Func6FA758(stage::GetCurrent());
    if (ftr->IsOnChanged()) {
        ftr->SetLightOn(true, false);
        ftr->StartTalk(true);
        return;
    }
    if (room == NULL || !room->HasNextSong()) {
        return;
    }
    BsFtrMgr* mgr = BsFtrMgr::s_pInstance;
    if (mgr == NULL || !static_cast<AudioObjFurnitureBase&>(mgr->m_MusicAudio).IsMusicStopped() ||
        !static_cast<AudioObjFurnitureBase&>(mgr->m_MusicAudio).IsMusicFinished()) {
        return;
    }
    if (ftr->m_MusicState != AcFtrAudio::MUSIC_STATE_PLAY) {
        ftr->SetMusicState(AcFtrAudio::MUSIC_STATE_NEXT_PLAY, AcFtrAudio::START_TIME_NONE);
        return;
    }
    ftr->StopMusic(static_cast<u8>(ftr->m_Song), false, false);
    ftr->SetMusicState(AcFtrAudio::MUSIC_STATE_NEXT, AcFtrAudio::START_TIME_NONE);
}
} // namespace

// (the song requested for the stereos of the stage: the next stereo that starts does not start it again; the original
// keeps it in .data with the item 0, not the empty item)
// 0x0094E758
SvFgName AcFtrAudio::s_RequestedMusic;

// 0x007EBD18
template oml::framework::Process* oml::framework::Process::Create<AcFtrAudio>();

// 0x005781E0 slot 0x00 (a nop that falls into AcFtr::~AcFtr)
// 0x005782B0 (deleting dtor)
// 0x00771C54 (thunk 104)
// 0x00771C40 (deleting thunk 104)
// 0x00775540 (thunk 176)
// 0x0077552C (deleting thunk 176)
// 0x007763AC (thunk 300)
// 0x00776398 (deleting thunk 300)
AcFtrAudio::~AcFtrAudio()
{
    // (only the bases are destroyed)
}

// 0x00189FE8
void AcFtrAudio::UpdateSubNone()
{
    // empty (in the original too)
}

// 0x00189FEC (falls into SetSubState through a nop)
void AcFtrAudio::UpdateSubTalkWait()
{
    SetSubState(SUB_STATE_TALK);
}

// 0x00189FF4
bool AcFtrAudio::SetSubState(u32 state)
{
    if (state < SUB_STATE_NUM && (this->*s_SubBeginFuncs[state])()) {
        m_SubState = state;
        return true;
    }
    return false;
}

// 0x0018A054
bool AcFtrAudio::BeginSubNone()
{
    return true;
}

// 0x0018A05C slot 0xB8
bool AcFtrAudio::OnCalc()
{
    if (m_IsClearRequested) {
        ftr::StartRoomMusic(this, MUSIC_STATE_CLEAR, net::Net::s_Instance.GetSessionTime(), &SvFgName::s_Empty,
                   &SvFgName::s_Empty, true);
        m_IsClearRequested = false;
    }
    if (m_Flags & FLAG_UNKNOWN_1) {
        StartMusicOfStage();
        m_Flags &= ~FLAG_UNKNOWN_1;
    }
    if (m_SubState < SUB_STATE_NUM) {
        (this->*s_SubUpdateFuncs[m_SubState])();
    }
    if (m_MusicState < MUSIC_STATE_NUM) {
        (this->*s_UpdateFuncs[m_MusicState])();
    }
    m_DayNight.Update();
    return true;
}

// 0x0018A170 slot 0x98
bool AcFtrAudio::SetMusicState(u32 state, u64 startTime)
{
    AcFtr::SetMusicState(state, startTime);
    if (state < MUSIC_STATE_NUM && (this->*s_BeginFuncs[state])()) {
        m_MusicState = state;
        return true;
    }
    return false;
}

// 0x0018A1D4
void AcFtrAudio::UpdateSubMenuEnd()
{
    demo::EndTalk(this);
    if (BsFtrMgr::s_pInstance != NULL) {
        BsFtrMgr::s_pInstance->SetMusicIgnoreMaster(false);
    }
    SetSubState(SUB_STATE_NONE);
}

// 0x0018A208
void AcFtrAudio::UpdateOff()
{
    UpdateOffAnims(this);
    m_DayNight.Set(false, true, false);
    if (IsOnChanged() && !stage::IsHutOfBorrowingRace(stage::GetCurrent()) &&
        (stage::IsOwnHouseRoom(stage::GetCurrent()) || stage::IsOwnShowroom(stage::GetCurrent()))) {
        SetLightOn(false, false);
        StartTalk(true);
    }
}

// 0x0018A2FC
void AcFtrAudio::UpdateNextPlay()
{
    UpdateAnims(31, -10.0f);
    m_DayNight.Set(true, true, false);
    BsFtrMgr* mgr = BsFtrMgr::s_pInstance;
    if (mgr != NULL && static_cast<AudioObjFurnitureBase&>(mgr->m_MusicAudio).IsMusicStopped() &&
        static_cast<AudioObjFurnitureBase&>(mgr->m_MusicAudio).IsMusicFinished()) {
        StopMusic(static_cast<u8>(m_Song), false, false);
        SetMusicState(MUSIC_STATE_NEXT, START_TIME_NONE);
        return;
    }
    if (IsOnChanged()) {
        SetLightOn(true, false);
        StartTalk(true);
    }
}

// 0x0018A3E4
void AcFtrAudio::BuildPlaylist(s32* songs, stage::Name stage)
{
    std::memset(songs, -1, netgame::RoomMusic::PLAYLIST_NUM * sizeof(s32));
    u32 n = 0;
    netgame::RoomMusic* record = netgame::GetRoomMusic(stage);
    SvPlayer* owner = Func6F91F4(stage);
    if (record == NULL || owner == NULL) {
        return;
    }
    const u32* owned = owner->addedSongs;
    const u32 count = CountOwnedSongs(owned);
    if (count <= netgame::RoomMusic::PLAYLIST_NUM) {
        // the last song first, then the others in their order
        songs[0] = record->GetSong(count - 1, true);
        for (n = 1; n < count; n++) {
            songs[n] = record->GetSong(n - 1, true);
        }
        return;
    }
    const s32 last = record->GetSong(netgame::RoomMusic::PLAYLIST_NUM - 1, true);
    if (last == -1) {
        return;
    }
    songs[0] = last;
    n++;
    // the other songs at random from the songs of the owner that are not in the playlist
    SvFgNameSet set;
    set.Func302978(item::KIND_MUSIC);
    RemoveMissingSongs(&set, owned);
    for (u32 i = 0; i < netgame::RoomMusic::PLAYLIST_NUM; i++) {
        const s32 song = record->GetSong(i, true);
        if (song != -1) {
            SvFgName item = MakeSongItem(song);
            set.RemoveFgName(&item);
        }
    }
    while (n < netgame::RoomMusic::PLAYLIST_NUM) {
        SvFgName pick = set.PickFgName();
        songs[n] = item::GetIndex(pick);
        n++;
        const s32 back = n - 2;
        if (back >= 0) {
            SvFgName item = MakeSongItem(record->GetSong(back, true));
            set.Func302F80(&item);
        }
        set.RemoveFgName(&pick);
    }
}

// 0x0018A67C
bool AcFtrAudio::BeginSubMenuEnd()
{
    return true;
}

// 0x0018A684
bool AcFtrAudio::BeginOff()
{
    SetLightOn(false, false);
    if (m_Flags & FLAG_INITIALIZED) {
        StopMusic(static_cast<u8>(m_Song), true, true);
    }
    PlayOffAnims(this);
    return true;
}

// 0x0018A760
bool AcFtrAudio::BeginNextPlay()
{
    const stage::Name stage = stage::GetCurrent();
    if (IsMusicControl(stage)) {
        ftr::SetRoomMusicTime(stage, net::Net::s_Instance.GetSessionTime());
        ftr::UpdateRoomSongs(stage, m_Song, m_NextSong);
    }
    netgame::RoomMusic* record = netgame::GetRoomMusic(stage);
    if (IsMusicControl(stage) && record != NULL) {
        const s32 index = record->FindSong(-1);
        if (index == -1) {
            m_IsClearRequested = true;
            return true;
        }
        if (record->GetSong(index + 1, true) == -1) {
            // the end of the playlist: the next playlist becomes the playlist
            s32 playlist[netgame::RoomMusic::PLAYLIST_NUM];
            s32 next[netgame::RoomMusic::PLAYLIST_NUM];
            std::memset(playlist, -1, sizeof(playlist));
            std::memset(next, -1, sizeof(next));
            for (u32 i = 0; i < netgame::RoomMusic::PLAYLIST_NUM; i++) {
                playlist[i] = record->GetSong(i, false);
            }
            ftr::SetRoomPlaylist(playlist, stage, true);
            ftr::SetRoomPlaylist(next, stage, false);
        }
    }
    return true;
}

// 0x0018A8E8
void AcFtrAudio::UpdateSubMenuWait()
{
    if (BsMenuMgr::OpenAudioPlayerMgr()) {
        SoundMgr::PlaySound(SE_SYS_AUDIO_CALL, 0.0f);
        SetSubState(SUB_STATE_MENU);
        return;
    }
    if (m_MenuTimer.Tick()) {
        SetSubState(SUB_STATE_MENU_END);
    }
}

// 0x0018A948
void AcFtrAudio::ClearRequestedMusic()
{
    s_RequestedMusic = SvFgName::s_Empty;
}

// 0x0018A95C slot 0xC0
bool AcFtrAudio::OnStartFinalize()
{
    AcFtr::OnStartFinalize();
    StopMusic(static_cast<u8>(m_Song), m_State == STATE_SOLD, false);
    if (s_RequestedMusic.GetKind() == item::KIND_MUSIC) {
        s_RequestedMusic = SvFgName::s_Empty;
    }
    return true;
}

// 0x0018A9B4 slot 0xBC
bool AcFtrAudio::OnCalcHidden()
{
    return OnCalc();
}

// 0x0018A9C0
bool AcFtrAudio::BeginSubTalkWait()
{
    return true;
}

// 0x0018A9C8
bool AcFtrAudio::BeginSubMenuWait()
{
    m_MenuTimer.Set(MENU_WAIT_FRAMES);
    return true;
}

// 0x0018A9E0
void AcFtrAudio::StartMusicOfStage()
{
    if (GetFtrKind() == FTR_KIND_AUDIO_40) {
        if (IsOn()) {
            PlayAnimsFromEnd(0, 0, 31, 1.0f);
        } else {
            PlayAnim(0, 0, 0, -1.0f, 31);
        }
    }
    const stage::Name stage = stage::GetCurrent();
    if (!IsOn() || stage::IsKind(stage::KIND_OUTDOOR_OTHER, stage) || stage::IsKind(stage::KIND_MODEL_HOUSE, stage)) {
        return;
    }
    const u64 now = net::Net::s_Instance.GetSessionTime();
    u64 time = 0;
    netgame::RoomMusic* record = netgame::GetRoomMusic(stage);
    if (record != NULL) {
        // the controller continues the song of the room
        if (netgame::IsMultiPlayer() && netgame::IsStageControl()) {
            time = record->startTime;
            if (time == 0) {
                time = now;
            }
        }
        if (stage::IsKind(stage::KIND_NPC_HOUSE, stage)) {
            // the song of the villager (K.K. Birthday on the birthday)
            SvNpc* npc = static_cast<SvNpc*>(
                event::Func300928(&GetGardenPlus()->data.npcData.villagers.npcs, stage::GetNpcHouseIndex(stage::GetCurrent())));
            if (npc != NULL) {
                if (npc->Func11A3A8()) {
                    m_Song = SONG_KK_BIRTHDAY;
                    m_IsBirthdaySong = true;
                } else {
                    SvFgName song(npc->song);
                    if (song.GetKind() == item::KIND_MUSIC) {
                        m_Song = item::GetIndex(song);
                    }
                }
            }
            if (s_RequestedMusic.GetKind() != item::KIND_MUSIC) {
                SvFgName song(static_cast<SvFgName::ID>(SvFgName::GetNameOfKind(item::KIND_MUSIC, m_Song)));
                if (IsMusicControl()) {
                    if (ftr::StartRoomMusic(this, MUSIC_STATE_ON, time, &song, &SvFgName::s_Empty, true)) {
                        s_RequestedMusic = song;
                    }
                } else if (SetMusicState(MUSIC_STATE_ON, START_TIME_NONE)) {
                    s_RequestedMusic = song;
                }
                return;
            }
        } else if (stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage)) {
            // the radio of the camper plays the song of the camper
            SvFgName song(*ScStage::GetCampingCarMusic());
            m_Song = song.GetKind() == item::KIND_MUSIC ? item::GetIndex(song) : -1;
            if (s_RequestedMusic.GetKind() != item::KIND_MUSIC &&
                GetItem()->GetFgNameId() == SvFgName::NAME_RV_RADIO_INVISIBLE && m_Song != -1) {
                if (IsMusicControl()) {
                    if (ftr::StartRoomMusic(this, MUSIC_STATE_ON, time, &song, &SvFgName::s_Empty, true)) {
                        s_RequestedMusic = song;
                    }
                } else if (SetMusicState(MUSIC_STATE_ON, START_TIME_NONE)) {
                    s_RequestedMusic = song;
                }
            } else if (IsMusicControl()) {
                ftr::StartRoomMusic(this, MUSIC_STATE_OFF, now, &SvFgName::s_Empty, &SvFgName::s_Empty, true);
            } else {
                SetMusicState(MUSIC_STATE_OFF, START_TIME_NONE);
            }
            return;
        } else if (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage) || stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage)) {
            // the songs of the room
            SvRoom* room = Func6FA758(stage);
            if (room == NULL) {
                return;
            }
            SvFgName song(room->playingSong);
            if (song.GetKind() != item::KIND_MUSIC) {
                ftr::StartRoomMusic(this, MUSIC_STATE_OFF, now, &SvFgName::s_Empty, &SvFgName::s_Empty, true);
            } else if (IsMusicControl()) {
                SvFgName next(room->nextSong);
                ftr::StartRoomMusic(this, MUSIC_STATE_ON, time, &song, &next, true);
            } else {
                SetMusicState(MUSIC_STATE_ON, START_TIME_NONE);
            }
            return;
        }
    }
    if (IsMusicControl()) {
        ftr::StartRoomMusic(this, MUSIC_STATE_OFF, now, &SvFgName::s_Empty, &SvFgName::s_Empty, true);
    } else {
        SetMusicState(MUSIC_STATE_OFF, START_TIME_NONE);
    }
}

// 0x0018B058
void AcFtrAudio::UpdateSubMenu()
{
    if (BsMenuMgr::IsIdle()) {
        SetSubState(SUB_STATE_MENU_END);
    }
}

// 0x0018B080
bool AcFtrAudio::BeginSubMenu()
{
    if (BsFtrMgr::s_pInstance != NULL) {
        BsFtrMgr::s_pInstance->SetMusicIgnoreMaster(true);
    }
    return true;
}

// 0x0018B0A4
void AcFtrAudio::UpdateSyncPlay()
{
    UpdatePlaying(this);
}

// 0x0018B1DC
void AcFtrAudio::UpdateNext()
{
    BsFtrMgr* mgr = BsFtrMgr::s_pInstance;
    if (mgr != NULL && static_cast<AudioObjFurnitureBase&>(mgr->m_MusicAudio).IsMusicPlaying()) {
        SetMusicState(MUSIC_STATE_NEXT_PLAY, 0);
    }
}

// 0x0018B23C
bool AcFtrAudio::NextSongs()
{
    const stage::Name stage = stage::GetCurrent();
    netgame::RoomMusic* record = netgame::GetRoomMusic(stage);
    SvPlayer* owner = Func6F91F4(stage);
    if (record == NULL || owner == NULL) {
        return false;
    }
    const u32* owned = owner->addedSongs;
    const s32 index = record->FindSong(m_Song);
    if (index != -1) {
        if (record->GetSong(index + 1, true) == -1) {
            // the end of the playlist: from the start
            m_Song = record->GetSong(0, true);
            m_NextSong = record->GetSong(1, true);
        } else {
            m_Song = record->GetSong(index + 1, true);
            if (record->GetSong(index + 2, true) != -1) {
                m_NextSong = record->GetSong(index + 2, true);
            } else if (CountOwnedSongs(owned) <= netgame::RoomMusic::PLAYLIST_NUM) {
                m_NextSong = record->GetSong(0, true);
            } else {
                m_NextSong = record->GetSong(1, true);
            }
        }
    } else {
        const s32 next = record->FindSong(m_NextSong);
        if (next == -1) {
            return false;
        }
        m_Song = m_NextSong;
        m_NextSong = record->GetSong(next + 1, true);
    }
    return m_NextSong < static_cast<s32>(SONG_NUM) && m_NextSong != -1;
}

// 0x0018B3FC
void AcFtrAudio::UpdateSubTalk()
{
    if (ObjTalkRecept::IsTalking()) {
        SetSubState(SUB_STATE_TALKING);
    }
}

// 0x0018B428
bool AcFtrAudio::BeginSyncPlay()
{
    if (netgame::IsMultiPlayer() && netgame::IsStageControl()) {
        const u64 time = net::Net::s_Instance.GetSessionTime();
        ftr::SetRoomMusicTime(stage::GetCurrent(), time);
    }
    const u8 kind = GetFtrKind();
    if (kind == FTR_KIND_AUDIO_39) {
        PlayAnim(1, 1, 0, 1.0f, 30);
        PlayAnim(0, 1, static_cast<u32>(GetAnimFrame()), 1.0f, 1);
    } else if (kind == FTR_KIND_AUDIO_40) {
        SetAnimSpeed(31, 1.0f);
    }
    return true;
}

// 0x0018B510
bool AcFtrAudio::BeginNext()
{
    if (!NextSongs()) {
        m_IsClearRequested = true;
        return true;
    }
    const stage::Name stage = stage::GetCurrent();
    netgame::RoomMusic* record = netgame::GetRoomMusic(stage);
    if (record != NULL) {
        PlayMusic(static_cast<u8>(m_Song), 0, m_NextSong);
        if (IsMusicControl(stage) && record->IsNextPlaylistEmpty()) {
            s32 songs[netgame::RoomMusic::PLAYLIST_NUM];
            BuildPlaylist(songs, stage);
            ftr::SetRoomPlaylist(songs, stage, false);
        }
    }
    return true;
}

// 0x0018B5D8
void AcFtrAudio::UpdatePlay()
{
    UpdatePlaying(this);
}

// 0x0018B710
void AcFtrAudio::UpdateSync()
{
    if (!netgame::IsMultiPlayer() ||
        (netgame::IsMultiPlayer() &&
         static_cast<u64>(net::Net::s_Instance.GetSessionTime()) >= m_MusicStartTime)) {
        SetMusicState(MUSIC_STATE_SYNC_WAIT, 0);
    }
}

// 0x0018B774
void AcFtrAudio::UpdateClear()
{
    SetMusicState(MUSIC_STATE_OFF, START_TIME_NONE);
}

// 0x0018B78C
bool AcFtrAudio::BeginSubTalk()
{
    SetFile("NPC_Obj_Common");
    ObjTalkRecept::StartTalk();
    SvFgName song;
    song = SvFgName::s_Empty;
    s32 number = NPC_OBJ_COMMON_NO_MUSIC_PLAYING;
    if (stage::IsKind(stage::KIND_NPC_HOUSE, stage::GetCurrent())) {
        SvNpc* npc = static_cast<SvNpc*>(
            event::Func300928(&GetGardenPlus()->data.npcData.villagers.npcs, stage::GetNpcHouseIndex(stage::GetCurrent())));
        if (npc != NULL) {
            if (m_IsBirthdaySong) {
                song = SvFgName(SvFgName::NAME_KK_BIRTHDAY);
            } else {
                song = SvFgName(npc->song);
            }
            if (song.GetKind() == item::KIND_MUSIC) {
                number = NPC_OBJ_COMMON_MUSIC_PLAYING;
            }
        }
    } else if (static_cast<u32>(m_Song) < SONG_NUM) {
        number = NPC_OBJ_COMMON_MUSIC_PLAYING;
        song = SvFgName::MakeOfKind(item::KIND_MUSIC, m_Song);
    }
    if (song.GetKind() == item::KIND_MUSIC) {
        SetItemWord(&song, 0);
    } else {
        number = NPC_OBJ_COMMON_NO_MUSIC_PLAYING;
    }
    SetNumberText(number);
    return true;
}

// 0x0018B91C
bool AcFtrAudio::BeginPlay()
{
    const stage::Name stage = stage::GetCurrent();
    net::Net::s_Instance.GetSessionTime();
    netgame::RoomMusic* record = netgame::GetRoomMusic(stage);
    u64 time = 0;
    if (netgame::IsMultiPlayer() && record != NULL) {
        time = record->startTime;
    }
    PlayMusic(static_cast<u8>(m_Song), time, m_NextSong);
    if (static_cast<u32>(m_NextSong) < SONG_NUM && record != NULL && record->IsPlaylistEmpty()) {
        // a new playlist: the song, the next song and songs of the owner at random
        SvPlayer* owner = Func6F91F4(stage);
        if (owner == NULL) {
            m_IsClearRequested = true;
        }
        // (the original reads the songs also without an owner)
        const u32* owned = owner->addedSongs;
        u32 count = CountOwnedSongs(owned);
        if (count < 3) {
            m_IsClearRequested = true;
        }
        s32 songs[netgame::RoomMusic::PLAYLIST_NUM];
        std::memset(songs, -1, sizeof(songs));
        songs[0] = m_Song;
        songs[1] = m_NextSong;
        SvFgNameSet set;
        set.Func302978(item::KIND_MUSIC);
        RemoveMissingSongs(&set, owned);
        SvFgName current = SvFgName::MakeOfKind(item::KIND_MUSIC, m_Song);
        set.RemoveFgName(&current);
        SvFgName next = SvFgName::MakeOfKind(item::KIND_MUSIC, m_NextSong);
        set.RemoveFgName(&next);
        SvFgName picks[netgame::RoomMusic::PLAYLIST_NUM - 2];
        for (u32 i = 0; i < netgame::RoomMusic::PLAYLIST_NUM - 2; i++) {
            picks[i] = SvFgName::s_Empty;
        }
        if (count > netgame::RoomMusic::PLAYLIST_NUM) {
            count = netgame::RoomMusic::PLAYLIST_NUM;
        }
        Func30031C(picks, count - 2, &set);
        for (u32 i = 2; i < count; i++) {
            songs[i] = item::GetIndex(picks[i - 2]);
        }
        ftr::SetRoomPlaylist(songs, stage, true);
    }
    PlayOnAnims(this);
    return true;
}

// 0x0018BC84
bool AcFtrAudio::BeginSync()
{
    SetAllFtrLightsOn(false, AcFtr::IsAudioOn, false);
    SetLightOn(true, false);
    netgame::RoomMusic* record = netgame::GetRoomMusic(stage::GetCurrent());
    if (record != NULL) {
        m_Song = record->song;
        m_NextSong = record->nextSong;
        m_MusicStartTime = record->startTime;
    }
    return true;
}

// 0x0018BCE4
bool AcFtrAudio::BeginClear()
{
    ClearRoomMusic(stage::GetCurrent());
    return true;
}

// 0x0018BD84 slot 0xB4
bool AcFtrAudio::SetupAudio()
{
    const u8 placeType = m_CreateArg.placeType;
    ScStage* scene = stage::GetScene();
    if (scene == NULL) {
        return false;
    }
    // (the allocator of the bank is the argument of the sound object, as in AcFtr::SetupAudio)
    ScStage::FtrSoundBank* bank = scene->m_FtrSoundBanks.GetBank(&m_SoundHandle);
    m_pAudio = AudioObjFurnitureBase::Create(reinterpret_cast<const SoundCreateArg*>(bank->GetAllocator(0)), 0);
    if (m_pAudio != NULL) {
        m_pAudio->Start(&m_CenterPosition, GetFtrSoundKind(), false);
        UpdateAudioIgnoreMaster();
    }
    const u64 now = net::Net::s_Instance.GetSessionTime();
    const stage::Name stage = stage::GetCurrent();
    if (!IsOn() || stage::IsKind(stage::KIND_OUTDOOR_OTHER, stage)) {
        SetMusicState(MUSIC_STATE_OFF, START_TIME_NONE);
        return true;
    }
    if (stage::IsHutOfBorrowingRace(stage)) {
        SetLightOn(false, false);
        ftr::StartRoomMusic(this, MUSIC_STATE_OFF, now, &SvFgName::s_Empty, &SvFgName::s_Empty, true);
        return true;
    }
    if (placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY) {
        // on display: off, with the songs of the room
        SetLightOn(false, false);
        u64 time = 0;
        SvFgName song(SvFgName::s_Empty);
        SvFgName next(SvFgName::s_Empty);
        netgame::RoomMusic* record = netgame::GetRoomMusic(stage);
        if (record != NULL) {
            time = record->startTime;
            const s32 current = record->song;
            const s32 following = record->nextSong;
            if (static_cast<u32>(current) < SONG_NUM) {
                song = SvFgName::MakeOfKind(item::KIND_MUSIC, current);
            }
            if (static_cast<u32>(following) < SONG_NUM) {
                next = SvFgName::MakeOfKind(item::KIND_MUSIC, following);
            }
        }
        ftr::StartRoomMusic(this, MUSIC_STATE_OFF, time, &song, &next, true);
        return true;
    }
    if (IsOn() && placeType == BsFtrMgr::CreateFtrArg::PLACE_TYPE_DEFAULT &&
        (stage::IsKind(stage::KIND_PLAYER_HOUSE, stage) || stage::IsKind(stage::KIND_MUSEUM_SHOWROOM, stage))) {
        SvRoom* room = Func6FA758(stage);
        if (room != NULL) {
            SvFgName song(room->playingSong);
            if (song.GetKind() != item::KIND_MUSIC) {
                ftr::StartRoomMusic(this, MUSIC_STATE_OFF, now, &SvFgName::s_Empty, &SvFgName::s_Empty, true);
            }
        }
        return true;
    }
    if (IsPreviewPlace()) {
        SetMusicState(MUSIC_STATE_OFF, 0);
    } else if (stage::IsKind(stage::KIND_MODEL_HOUSE, stage)) {
        const bool isOn = IsOn();
        SvRoom* room = Func6FA758(stage::GetCurrent());
        bool hasNext = false;
        if (room != NULL) {
            SvFgName next(room->nextSong);
            hasNext = next.GetKind() == item::KIND_MUSIC;
        }
        if (isOn && !hasNext) {
            SetMusicState(MUSIC_STATE_PREVIEW_ON, START_TIME_NONE);
        } else {
            SetMusicState(MUSIC_STATE_PREVIEW_OFF, START_TIME_NONE);
        }
    } else if (stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage) &&
               GetItem()->GetFgNameId() != SvFgName::NAME_RV_RADIO_INVISIBLE) {
        SetLightOn(false, false);
        ftr::StartRoomMusic(this, MUSIC_STATE_OFF, now, &SvFgName::s_Empty, &SvFgName::s_Empty, true);
    }
    return true;
}

// 0x0018C1F0
void AcFtrAudio::UpdatePreviewOn()
{
    UpdateAnims(31, -10.0f);
    m_DayNight.Set(true, true, false);
}

// 0x0018C224
void AcFtrAudio::UpdateOn()
{
    SetMusicState(MUSIC_STATE_PLAY, 0);
}

// 0x0018C23C
void AcFtrAudio::UpdateSyncWait()
{
    BsFtrMgr* mgr = BsFtrMgr::s_pInstance;
    if (mgr != NULL && static_cast<AudioObjFurnitureBase&>(mgr->m_MusicAudio).IsMusicPlaying()) {
        SetMusicState(MUSIC_STATE_SYNC_PLAY, 0);
    }
}

// 0x0018C29C
void AcFtrAudio::UpdatePreviewOff()
{
    UpdateOffAnims(this);
    m_DayNight.Set(false, true, false);
}

// 0x0018C304
bool AcFtrAudio::BeginPreviewOn()
{
    SetAllFtrLightsOn(false, AcFtr::IsAudioOn, false);
    SetLightOn(true, false);
    SvRoom* room = Func6FA758(stage::GetCurrent());
    if (room != NULL) {
        SvFgName song(room->playingSong);
        if (song.GetKind() == item::KIND_MUSIC) {
            m_Song = item::GetIndex(song);
        }
        m_NextSong = -1;
        PlayMusic(static_cast<u8>(m_Song), 0, -1);
    }
    PlayOnAnims(this);
    return true;
}

// 0x0018C448
bool AcFtrAudio::BeginOn()
{
    SetAllFtrLightsOn(false, AcFtr::IsAudioOn, false);
    SetLightOn(true, false);
    SvRoom* room = Func6FA758(stage::GetCurrent());
    if (room != NULL) {
        SvFgName song(room->playingSong);
        if (song.GetKind() != item::KIND_MUSIC) {
            m_IsClearRequested = true;
        } else {
            m_Song = item::GetIndex(song);
        }
        SvFgName next(room->nextSong);
        m_NextSong = next.GetKind() == item::KIND_MUSIC ? item::GetIndex(next) : -1;
    }
    return true;
}

// 0x0018C514
bool AcFtrAudio::BeginSyncWait()
{
    PlayMusic(static_cast<u8>(m_Song), 0, m_NextSong);
    return true;
}

// 0x0018C540 slot 0xB0
bool AcFtrAudio::OnModelBuilt()
{
    m_NextSong = -1;
    m_Song = -1;
    m_IsBirthdaySong = false;
    m_IsClearRequested = false;
    switch (GetFtrKind()) {
    case FTR_KIND_AUDIO_38:
        MatchesAnimCount(1, 31);
        BuildAnims(0, 1, 0, 1.0f, 31);
        break;
    case FTR_KIND_AUDIO_39:
        MatchesAnimCount(1, 1);
        MatchesAnimCount(2, 30);
        BuildAnims(0, 1, 0, 1.0f, 31);
        break;
    case FTR_KIND_AUDIO_40:
        MatchesAnimCount(1, 31);
        BuildAnims(0, 0, 0, 1.0f, 31);
        break;
    }
    const bool isOn = IsOn();
    m_DayNight.Setup(GetResModel(0), isOn);
    return true;
}

// 0x0018C688
void AcFtrAudio::UpdateSubTalking()
{
    if (!ObjTalkRecept::IsTalking()) {
        static_cast<ObjTalkRecept*>(this)->ReleaseTalk();
        demo::EndTalk(this);
    }
}

// 0x0018C6C0
bool AcFtrAudio::BeginPreviewOff()
{
    SetLightOn(false, false);
    PlayOffAnims(this);
    return true;
}

// 0x0018C770
bool AcFtrAudio::BeginSubTalking()
{
    return true;
}

// 0x0018C778
void AcFtrAudio::StopMusic(u32 song, bool clearRoom, bool reset)
{
    if (m_IsMusicPlaying && song < Func5360A8(item::KIND_MUSIC)->count) {
        audio::bgm::GetRequestMgr()->SetFade(audio::bgm::KIND_MUSIC_OBJ, song, 5, 0, 0);
        if (clearRoom) {
            ClearRoomMusic(stage::GetCurrent());
        }
        m_IsMusicPlaying = false;
    }
    if (reset) {
        m_Song = -1;
        m_NextSong = -1;
    }
}

// 0x0018C884 slot 0x50
void AcFtrAudio::vf_0x50(u8 message, netgame::PlayerNo player)
{
    if (OnMessage(message, player)) {
        return;
    }
    // (the values of the messages are not named yet)
    if (message == 4) {
        // A at the stereo: the music menu in the own house, else the talk about the song
        if (stage::IsOwnHouseRoom(stage::GetCurrent()) || stage::IsOwnShowroom(stage::GetCurrent())) {
            SetSubState(SUB_STATE_MENU_WAIT);
        } else {
            SetSubState(SUB_STATE_TALK_WAIT);
        }
    } else if (message == 14) {
        SetSubState(SUB_STATE_NONE);
    }
}

// 0x0018C928
void AcFtrAudio::PlayMusic(u32 song, u64 time, s32 nextSong)
{
    if (m_IsMusicPlaying) {
        return;
    }
    const u32 count = Func5360A8(item::KIND_MUSIC)->count;
    if (song >= count) {
        return;
    }
    BsFtrMgr* mgr = BsFtrMgr::s_pInstance;
    if (mgr != NULL) {
        mgr->m_MusicFtrIndex = ftr::GetFtrActors()->GetIndex(this);
        mgr->m_SongIndex = song;
        mgr->m_MusicStartTime[0] = static_cast<u32>(time);
        mgr->m_MusicStartTime[1] = static_cast<u32>(time >> 32);
        mgr->m_Unknown860 = static_cast<u32>(nextSong) < count;
        static_cast<AudioObjFurnitureBase&>(mgr->m_MusicAudio).SetKind(GetFtrSoundKind());
    }
    audio::bgm::GetRequestMgr()->RequestStage(audio::bgm::KIND_MUSIC_OBJ, song, 0,
                                              audio::bgm::RequestMgr::StageTimes(-1, 0));
    m_IsMusicPlaying = true;
}

// 0x0070B280 slot 0x94
bool AcFtrAudio::IsBusy()
{
    return m_SubState != SUB_STATE_NONE;
}

// 0x0070B290 slot 0x9C
bool AcFtrAudio::IsMusicOnState(u32 state)
{
    if (state < MUSIC_STATE_NUM) {
        return s_IsMusicOnStates[state];
    }
    return false;
}

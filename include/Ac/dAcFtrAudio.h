#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Ac/dAcFtr.h"

// The stereos (class name after the RTTI; the furniture of AcFtr::FTR_KIND_AUDIO_37..40; the other names are ours).
// Switched on in a room, the stereo plays the song of the room (SvRoom::playingSong) and then the songs of the playlist
// of the room (netgame::RoomMusic, built from the songs the owner of the house has); in a network game the controller of
// the stage decides and the others follow its start time. A at the stereo opens the music menu (BsMenuMgr::
// OpenAudioPlayerMgr) in the own house, elsewhere it tells the song that plays (NPC_Obj_Common).
// RTTI 10AcFtrAudio @ 0x008CAF1C
// vtable 0x008EB61C (vptr 0x008EB624), offset_to_top 0, 67 entries
// vtable 0x008EB730 (vptr 0x008EB738), offset_to_top -104, 4 entries
// vtable 0x008EB748 (vptr 0x008EB750), offset_to_top -176, 72 entries
// vtable 0x008EB870 (vptr 0x008EB878), offset_to_top -300, 14 entries
class AcFtrAudio : public ::AcFtr
{
public:
    // m_MusicState (the begin functions s_BeginFuncs, the update functions s_UpdateFuncs)
    enum MusicState : u8
    {
        MUSIC_STATE_OFF = 0,           // switched off: the light is off and the music stops
        MUSIC_STATE_ON = 1,            // switched on: the songs of the room are read
        MUSIC_STATE_PLAY = 2,          // the song of the room starts (and the playlist is built)
        MUSIC_STATE_SYNC = 3,          // the songs and the start time of the room music are read
        MUSIC_STATE_SYNC_WAIT = 4,     // (a guest) until the start time, then the song starts
        MUSIC_STATE_SYNC_PLAY = 5,     // until the song plays
        MUSIC_STATE_NEXT = 6,          // the next song of the playlist starts
        MUSIC_STATE_NEXT_PLAY = 7,     // the song of the playlist plays
        MUSIC_STATE_PREVIEW_OFF = 8,   // (the model houses) off
        MUSIC_STATE_PREVIEW_ON = 9,    // (the model houses) the song of the room plays once
        MUSIC_STATE_CLEAR = 10,        // the music of the room is cleared, then MUSIC_STATE_OFF
        MUSIC_STATE_NUM = 11,
    };
    // m_SubState: the menu and the talk at the stereo (s_SubBeginFuncs, s_SubUpdateFuncs)
    enum SubState : u8
    {
        SUB_STATE_NONE = 0,
        SUB_STATE_MENU_WAIT = 1,    // the music menu opens (m_MenuTimer)
        SUB_STATE_MENU = 2,         // until the menu is idle
        SUB_STATE_MENU_END = 3,
        SUB_STATE_TALK_WAIT = 4,    // then SUB_STATE_TALK
        SUB_STATE_TALK = 5,         // the talk of the song that plays starts
        SUB_STATE_TALKING = 6,      // until the talk ends
        SUB_STATE_NUM = 7,
    };

    typedef bool (AcFtrAudio::*BeginFunc)();
    typedef void (AcFtrAudio::*UpdateFunc)();

    // the songs (the KIND_MUSIC items from SvFgName::NAME_KK_CHORALE on)
    static const u32 SONG_NUM = 91;
    static const s8 SONG_KK_BIRTHDAY = 90;
    // SetMusicState: no start time
    static const u64 START_TIME_NONE = static_cast<u64>(-1);

    // (inline in Process::Create<AcFtrAudio> 0x007EBD18)
    AcFtrAudio()
    {
        m_DayNight.m_Num = 0;
        m_MenuTimer.Clear();
    }
    ~AcFtrAudio() override; // 0x005781E0 slot 0x00
    // 0x005782B0 slot 0x04 (deleting dtor)
    void vf_0x50(u8 message, netgame::PlayerNo player) override; // 0x0018C884 slot 0x50
    bool IsBusy() override; // 0x0070B280 slot 0x94
    bool SetMusicState(u32 state, u64 startTime) override; // 0x0018A170 slot 0x98
    bool IsMusicOnState(u32 state) override; // 0x0070B290 slot 0x9C
    bool OnModelBuilt() override; // 0x0018C540 slot 0xB0
    bool SetupAudio() override; // 0x0018BD84 slot 0xB4
    bool OnCalc() override; // 0x0018A05C slot 0xB8
    bool OnCalcHidden() override; // 0x0018A9B4 slot 0xBC
    bool OnStartFinalize() override; // 0x0018A95C slot 0xC0

    // the song requested for the stereos of the stage is forgotten
    static void ClearRequestedMusic(); // 0x0018A948

    DECOMP_NOINLINE bool SetSubState(u32 state); // 0x00189FF4
    // the music of the stage starts (after the appearance, FLAG_UNKNOWN_1)
    DECOMP_NOINLINE void StartMusicOfStage(); // 0x0018A9E0
    // the playlist of the next songs of the room (8 songs, -1: none)
    DECOMP_NOINLINE void BuildPlaylist(s32* songs, stage::Name stage); // 0x0018A3E4
    // m_Song and m_NextSong become the next songs of the playlist (false: none)
    DECOMP_NOINLINE bool NextSongs(); // 0x0018B23C
    // the song stops (clearRoom: the songs of the room are cleared; reset: m_Song and m_NextSong are cleared)
    DECOMP_NOINLINE void StopMusic(u32 song, bool clearRoom, bool reset); // 0x0018C778
    // the song starts at time (BsFtrMgr plays it; nextSong: the song after it, -1: none)
    DECOMP_NOINLINE void PlayMusic(u32 song, u64 time, s32 nextSong); // 0x0018C928

    // the states (MusicState)
    bool BeginOff(); // 0x0018A684
    bool BeginOn(); // 0x0018C448
    bool BeginPlay(); // 0x0018B91C
    bool BeginSync(); // 0x0018BC84
    bool BeginSyncWait(); // 0x0018C514
    bool BeginSyncPlay(); // 0x0018B428
    bool BeginNext(); // 0x0018B510
    bool BeginNextPlay(); // 0x0018A760
    bool BeginPreviewOff(); // 0x0018C6C0
    bool BeginPreviewOn(); // 0x0018C304
    bool BeginClear(); // 0x0018BCE4
    void UpdateOff(); // 0x0018A208
    void UpdateOn(); // 0x0018C224
    void UpdatePlay(); // 0x0018B5D8
    void UpdateSync(); // 0x0018B710
    void UpdateSyncWait(); // 0x0018C23C
    void UpdateSyncPlay(); // 0x0018B0A4
    void UpdateNext(); // 0x0018B1DC
    void UpdateNextPlay(); // 0x0018A2FC
    void UpdatePreviewOff(); // 0x0018C29C
    void UpdatePreviewOn(); // 0x0018C1F0
    void UpdateClear(); // 0x0018B774

    // the sub states (SubState)
    bool BeginSubNone(); // 0x0018A054
    bool BeginSubMenuWait(); // 0x0018A9C8
    bool BeginSubMenu(); // 0x0018B080
    bool BeginSubMenuEnd(); // 0x0018A67C
    bool BeginSubTalkWait(); // 0x0018A9C0
    bool BeginSubTalk(); // 0x0018B78C
    bool BeginSubTalking(); // 0x0018C770
    void UpdateSubNone(); // 0x00189FE8
    void UpdateSubMenuWait(); // 0x0018A8E8
    void UpdateSubMenu(); // 0x0018B058
    void UpdateSubMenuEnd(); // 0x0018A1D4
    void UpdateSubTalkWait(); // 0x00189FEC
    void UpdateSubTalk(); // 0x0018B3FC
    void UpdateSubTalking(); // 0x0018C688

    static const BeginFunc s_BeginFuncs[MUSIC_STATE_NUM];
    static const UpdateFunc s_UpdateFuncs[MUSIC_STATE_NUM];
    static const BeginFunc s_SubBeginFuncs[SUB_STATE_NUM];
    static const UpdateFunc s_SubUpdateFuncs[SUB_STATE_NUM];
    static const bool s_IsMusicOnStates[MUSIC_STATE_NUM];
    static SvFgName s_RequestedMusic;

    u8 m_MusicState;                    // 0x834 MusicState
    u8 _835;
    u8 m_SubState;                      // 0x836 SubState
    u8 _837;
    MaterialDayNightList m_DayNight;    // 0x838 the materials of the display
    bool m_IsMusicPlaying;              // 0x8DC
    s8 m_Song;                          // 0x8DD the index of the song (-1: none)
    s8 m_NextSong;                      // 0x8DE
    u8 _8DF;
    Timer m_MenuTimer;                  // 0x8E0
    bool m_IsBirthdaySong;              // 0x8E8 (an NPC house on the birthday of the villager: K.K. Birthday)
    bool m_IsClearRequested;            // 0x8E9 MUSIC_STATE_CLEAR is sent at the next OnCalc
    u8 _8EA[6];
};
ASSERT_OFFSET(AcFtrAudio, m_MusicState, 0x834);
ASSERT_OFFSET(AcFtrAudio, m_DayNight, 0x838);
ASSERT_OFFSET(AcFtrAudio, m_IsMusicPlaying, 0x8DC);
ASSERT_OFFSET(AcFtrAudio, m_MenuTimer, 0x8E0);
ASSERT_OFFSET(AcFtrAudio, m_IsClearRequested, 0x8E9);
ASSERT_SIZE(AcFtrAudio, 0x8F0);

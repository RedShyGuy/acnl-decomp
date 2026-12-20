#pragma once

#include "decomp.h"
#include "netgame/dStateId.h"
#include "nn/fnd/fnd_DateTime.h"
#include "Other/dBase.h"
#include "Other/dLayout.h"
#include "script/dWordPtr.h"
#include "Sound/dSoundLabel.h"
#include "Sv/dSvCommon.h"
#include "ssys/ma/dLoadSplit.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class NpcTalkRecept;
class Group;
class Pane;
class TextBox;
} // namespace lyt
} // namespace nw

// The window of the clock and the timers (time_bel_win.bclyt: date and time; event_timer.bclyt: the remaining time and
// the counters of the timers, the tours and the weeding) with the amount of money of a kind (MoneyProc). Class names
// after the RTTI, all other names are ours. The state of the timers is global (s_State), so the window is made again
// whenever its process is. The timers run on the time of the game and are kept in sync in the net game through the
// net state STATE_ID (the host sends, the guests follow; Packet).
// RTTI 15BsTimeBelWindow @ 0x008CBFE0
// vtable 0x008F1794 (vptr 0x008F179C), offset_to_top 0, 16 entries
// vtable 0x008F17DC (vptr 0x008F17E4), offset_to_top -20, 3 entries
class BsTimeBelWindow : public ::Base, public ::state::Mode<BsTimeBelWindow>
{
public:
    class MoneyProc;

    // what the window shows (State::mode, State::nextMode)
    enum Mode : u8
    {
        MODE_NONE = 0,          // the clock
        MODE_HIDE_AND_SEEK = 1, // hide-and-seek in the town (the music of EvOpusHide; no counter)
        MODE_TIMER = 2,         // a timer of some minutes (BsMenuItem) with three counters (counts)
        MODE_WEED = 3,          // the weeding: an hour with the number of the weeds left (counts[0])
        MODE_TOUR = 4,          // a tour on the island
        MODE_NUM = 5,           // State::nextMode: nothing requested
    };

    // the counters of the timer pane (m_Kind; index of s_KindPanes, the panes are named after them)
    enum Kind : u8
    {
        KIND_NONE = 0,
        KIND_FISH_BUG = 1,     // N_fis_bug_00 (MODE_TIMER)
        KIND_FISH = 2,         // N_fis_01
        KIND_BUG = 3,          // N_bug_01
        KIND_WEED = 4,         // N_weed_00 (MODE_WEED)
        KIND_BALLOON = 5,      // N_bln_00
        KIND_TREASURE = 6,     // N_tresr_00
        KIND_DIVE = 7,         // N_dive_00
        KIND_BELL = 8,         // N_bel_00 (the tours of the types 2, 3 and 10 with TourData::m_Unknown1D 1; m_SubKind)
        KIND_FOSSIL = 9,       // N_fsl_00 (marks m_Marks)
        KIND_HIDE_AND_SEEK = 10, // N_kakurenbo_00 (marks m_HideMarks)
        KIND_NUM = 11,
    };

    // the amount MoneyProc shows (State::moneyKind; the sounds of the rolling number follow it)
    enum MoneyKind : u8
    {
        MONEY_KIND_POCKET = 0,       // SvPlayer::pocketMoney
        MONEY_KIND_INVENTORY = 1,    // the money in the inventory (GetBellsInPockets)
        MONEY_KIND_MEDALS = 2,       // SvPlayer::medalAmount
        MONEY_KIND_GAME_COINS = 3,   // Func6C9D58 (SE_SYS_GAME_COIN_ROLL)
        MONEY_KIND_MEOW_COUPONS = 4, // SvPlayer::meowCouponData
        MONEY_KIND_NONE = 5,
    };

    // the global state of the timers (0x00951718)
    struct State
    {
        u8 mode;              // 0x00 Mode
        u8 nextMode;          // 0x01 the mode to change to (MODE_NUM: none)
        bool isShown;         // 0x02 the window is in (the state Wait after In)
        bool hasCounter;      // 0x03 m_Kind is not KIND_NONE
        bool isLimited;       // 0x04 KIND_BALLOON or KIND_TREASURE
        bool isEnded;         // 0x05 the timer has run out or was stopped
        bool isReceiving;     // 0x06 a change of the host is applied (UpdateNet)
        bool isCountdown;     // 0x07 the last seconds of a minute are counted down with sounds
        bool isSaving;        // 0x08 set by the step "preparation of the save" of BsSvMgr (ResetUnlessSaving)
        bool isMoneyAtOnce;   // 0x09 MoneyProc shows the money without the animation
        bool isMoneyShown;    // 0x0A
        u8 moneyKind;         // 0x0B MoneyKind
        BsTimeBelWindow* pWindow; // 0x0C
        s32 counts[3];        // 0x10 the counters of the timers (MODE_WEED: counts[0] = the weeds left)
        s32 seconds;          // 0x1C the minutes * 60 + seconds left (MODE_WEED: the minutes left)
    };

    // the net state STATE_ID of the timers (16 bytes; names are ours)
    struct Packet
    {
        // the requests of a guest (bits 4-5 of +0xE)
        enum Request
        {
            REQUEST_NONE = 0,
            REQUEST_START_TIMER = 1,
            REQUEST_STOP_TIMER = 2,
        };
        // the mode of the host (bits 30-31 of +8)
        enum PacketMode
        {
            PACKET_MODE_NONE = 0,
            PACKET_MODE_STARTED = 1,
            PACKET_MODE_STOPPED = 2,
            PACKET_MODE_ENDED = 3,
        };
        // the command of the host (bits 23-26 of +8)
        enum Command
        {
            COMMAND_NONE = 0,
            COMMAND_TIMER = 1,
            COMMAND_WEED = 2,
            COMMAND_TOUR = 3,
        };

        DECOMP_NOINLINE void Load(const void* state); // 0x001CE4C0
        DECOMP_NOINLINE void SetCount(s32 count); // 0x001CE324 (of the own player)
        DECOMP_NOINLINE void SetRequest(u32 request); // 0x001CE380
        DECOMP_NOINLINE void ClearRequest(); // 0x001CE398
        DECOMP_NOINLINE void SetMode(u32 mode); // 0x001CE3A8
        DECOMP_NOINLINE void ClearCounts(); // 0x001CE3BC
        DECOMP_NOINLINE void ClearMode(); // 0x001CE3D8
        DECOMP_NOINLINE void SetFlag(bool flag); // 0x001CE3E8
        DECOMP_NOINLINE void SetPlayers(); // 0x001CE408
        DECOMP_NOINLINE void ClearPlayers(); // 0x001CE458
        DECOMP_NOINLINE void ClearMissingPlayers(); // 0x001CE468
        DECOMP_NOINLINE void Clear(); // 0x001CE4D4
        DECOMP_NOINLINE void SetCommand(u32 command); // 0x001CE4E8
        DECOMP_NOINLINE s32 GetCount(u32 player) const; // 0x001CE500
        DECOMP_NOINLINE void ClearCommand(); // 0x001CE544
        DECOMP_NOINLINE void SetMinutes(u32 minutes); // 0x001CE554
        DECOMP_EMIT_COPY u32 GetRequest() const { return (m_Bytes[0] << 26) >> 30; } // 0x0070EFD4
        DECOMP_EMIT_COPY u32 GetMode() const { return m_Word >> 30; } // 0x0070EFE4
        DECOMP_EMIT_COPY u32 GetFlag() const { return (m_Half & 0x8000) >> 15; } // 0x0070EFF0
        bool IsForMe() const; // 0x0070F000
        DECOMP_EMIT_COPY u32 GetCommand() const { return (m_Word << 5) >> 28; } // 0x0070F034
        DECOMP_EMIT_COPY u32 GetMinutes() const { return m_Bytes[0] & 0xF; } // 0x0070F044

        u32 m_Time[2];  // 0x0 SvTime: the end of the timer
        // bits 0-23: the counts of the players 1..3 (7 bits each), 23-26 Command, 26-29 the players that took it over,
        // 30-31 PacketMode
        u32 m_Word;     // 0x8
        u16 m_Half;     // 0xC bits 0-14: the count of player 0, bit 15 a flag (SetFlag)
        u8 m_Bytes[2];  // 0xE [0] bits 0-3: the minutes, bits 4-5: Request
    };

    // a number of a counter of the timer that rolls to its target (48 bytes)
    struct Number
    {
        typedef void (Number::*DrawFunc)();

        Number() : m_Draw(NULL), m_pTextBox(NULL), m_Value(0), m_Target(0), m_Step(0), m_SavedScore(0), m_Digits(0),
                   m_FrameMax(0), m_Frame(0), m_Sound(0), m_IsTour(false), m_IsDone(false)
        {
        }

        DECOMP_NOINLINE void Draw(); // 0x00290750
        DECOMP_NOINLINE void Setup(s32 value, nw::lyt::TextBox* textBox, bool isTour, s32 digits); // 0x002907B4
        DECOMP_NOINLINE bool Update(); // 0x002908B8
        void DrawTour(); // 0x00290AA8

        DrawFunc m_Draw;              // 0x00 Draw or DrawTour
        nw::lyt::TextBox* m_pTextBox; // 0x08
        s32 m_Value;                  // 0x0C
        s32 m_Target;                 // 0x10
        s32 m_Step;                   // 0x14 (0: not rolling)
        s32 m_SavedScore;             // 0x18 the score of the player when the counter started on the tour
        s32 m_Digits;                 // 0x1C
        u32 m_FrameMax;               // 0x20 (8)
        u32 m_Frame;                  // 0x24
        u32 m_Sound;                  // 0x28 SeID of the tours
        bool m_IsTour;                // 0x2C
        bool m_IsDone;                // 0x2D the sound SE_SYS_TOUR_NORMA_CLEAR has played (or is not wanted)
    };

    // a mark that turns on when a fossil / a hidden player was found (72 bytes)
    struct Mark
    {
        Mark(); // 0x00295ACC
        ~Mark(); // 0x00295B00
        void Setup(const ssys::ma::lyt::ResAccInterface* resAcc, ::Layout* layout, const char* name, s32 no); // 0x00295970

        ::Layout* m_pLayout;            // 0x00
        ssys::ma::lyt::Animation m_Anim; // 0x04 "event_timer_change"
        nw::lyt::Group* m_pGroup;       // 0x2C G_<name>_<no>
        nw::lyt::Pane* m_pPane;         // 0x30 P_Mrk_<name>_<no>
        s32 m_No;                       // 0x34 1..
        s32 m_SavedScore;               // 0x38
        u32 m_Frame;                    // 0x3C
        bool m_IsActive;                // 0x40
        u32 m_Sound;                    // 0x44 SeID
    };

    // the amount of money of MoneyProc (200 bytes)
    struct MoneyCounter
    {
        MoneyCounter() : m_pLayout(NULL), m_pTextBox(NULL), m_pGroup(NULL), m_Word(m_Text, 19), m_Value(-1), m_Target(-1),
                         m_Step(0), m_Kind(MONEY_KIND_NONE), m_IsIn(false), m_IsOut(false)
        {
        }

        DECOMP_NOINLINE void Setup(::Layout* layout, const ssys::ma::lyt::ResAccInterface* resAcc); // 0x001AD8A8
        DECOMP_NOINLINE void Draw(); // 0x001AD9A0
        DECOMP_NOINLINE void SetKind(u8 kind); // 0x001ADA4C

        ::Layout* m_pLayout;                // 0x00
        ssys::ma::lyt::Animation m_AnimIn;  // 0x04 "time_bel_win_in"
        ssys::ma::lyt::Animation m_AnimOut; // 0x2C "time_bel_win_out"
        ssys::ma::lyt::Animation m_AnimColor; // 0x54 "time_bel_win_clr_mdl" (frame = the kind)
        nw::lyt::TextBox* m_pTextBox;       // 0x7C T_bell_00
        nw::lyt::Group* m_pGroup;           // 0x80 G_bell_00
        char16 m_Text[20];                  // 0x84
        script::WordPtr m_Word;             // 0xAC
        s32 m_Value;                        // 0xB8
        s32 m_Target;                       // 0xBC
        s32 m_Step;                         // 0xC0
        u8 m_Kind;                          // 0xC4 MoneyKind
        bool m_IsIn;                        // 0xC5
        bool m_IsOut;                       // 0xC6
    };


    // shows the amount of money of a kind (248 bytes)
    // RTTI N15BsTimeBelWindow9MoneyProcE @ 0x008CDA6C
    // vtable 0x008FB9D8 (vptr 0x008FB9E0), offset_to_top 0, 3 entries
    class MoneyProc : public ::state::Mode<BsTimeBelWindow::MoneyProc>
    {
    public:
        MoneyProc() : m_pLayout(NULL), m_pPane(NULL), m_IsShown(false) {}
        virtual ~MoneyProc(); // 0x0029593C slot 0x00
        // 0x00295904 slot 0x04 (deleting dtor)

        DECOMP_NOINLINE void Setup(const ssys::ma::lyt::ResAccInterface* resAcc, ::Layout* layout); // 0x00295194
        void State_Wait(); // 0x00295270
        void Trans_Wait(); // 0x00295274
        void State_Count(); // 0x00295278
        void Trans_Count(); // 0x00295330
        void State_In(); // 0x002953A4
        void Trans_In(); // 0x00295420
        void State_Out(); // 0x00295490
        void Trans_Out(); // 0x00295520
        DECOMP_NOINLINE void Update(); // 0x00295570

        static const Info s_StateInfos[4]; // 0x00857C84

        ::Layout* m_pLayout;    // 0x24 the clock layout
        nw::lyt::Pane* m_pPane; // 0x28 N_bell
        bool m_IsShown;         // 0x2C
        MoneyCounter m_Counter; // 0x30
    };

    BsTimeBelWindow(); // 0x00295B8C
    virtual ~BsTimeBelWindow(); // 0x00295E68 slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x00295E58 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual oml::framework::Result Initialize(); // 0x00293ACC slot 0x0C | slot vf_0x0C of oml::framework::Process
    virtual oml::framework::Result Finalize(); // 0x00294DC8 slot 0x18 | slot vf_0x18 of oml::framework::Process
    virtual oml::framework::Result Calc(); // 0x00294918 slot 0x24 | slot vf_0x24 of oml::framework::Process
    virtual oml::framework::Result Draw(); // 0x00293A30 slot 0x30 | slot vf_0x30 of oml::framework::Process

    // (the timers; the guests send their requests to the host)
    static void Stop(); // 0x002904BC
    DECOMP_NOINLINE static void StartTimer(u32 minutes); // 0x00290544
    static void ResetUnlessSaving(); // 0x00290690
    static void AddCount2(); // 0x002906C4
    static nw::lyt::Pane* GetTimePane(); // 0x00290700
    static void SetTimeVisible(bool visible); // 0x00290718
    static void FinishTour(); // 0x00290B40
    static bool ShowMoney(u8 kind); // 0x002912B8
    static void AddCount0(); // 0x00291B6C
    static s32 GetWeedMinutes(); // 0x00291BA8
    static u8 GetMoneyKind(); // 0x002927F8
    static bool IsMoneyShown(); // 0x00293168
    static void StartTour(s8 minutes); // 0x00293184
    // (called by the talk of the villagers with the talk at object; the flag 7 of the set at +0x224 hides the money)
    static void HideMoneyOfTalk(NpcTalkRecept* recept); // 0x0029323C
    static bool HideMoney(); // 0x00293264
    static void AddCount1(); // 0x00293288
    static void StopLocal(); // 0x002932C4
    static bool IsWeeding(); // 0x002932E4
    static bool ShowMoneyAtOnce(u8 kind); // 0x00293348
    static bool ChangeMoney(u8 kind); // 0x00293378
    static s32 GetTourSeconds(); // 0x002935A0
    DECOMP_NOINLINE static void EndWeeding(); // 0x002935BC
    static void ClearPlayersOfPacket(); // 0x00293814
    DECOMP_NOINLINE static void StartWeeding(); // 0x00293854
    static void EndWeedingEvent(); // 0x00293988
    static void CancelHideAndSeek(); // 0x002948FC
    static bool LoadArchive(); // 0x00294D68
    DECOMP_NOINLINE static void StopTimer(); // 0x00294E4C
    static void StartHideAndSeek(); // 0x00295B14

    // (the states; Info: transition, state)
    void State_Wait(); // 0x00291BC4
    void Trans_Wait(); // 0x00291E24
    void State_ClockIn(); // 0x00293430
    void State_TimerIn(); // 0x00293490
    void Trans_ClockIn(); // 0x002934E8
    void Trans_TimerIn(); // 0x00293548
    void State_ClockOut(); // 0x002936A0
    void State_TimerOut(); // 0x00293724
    void Trans_ClockOut(); // 0x0029379C
    void Trans_TimerOut(); // 0x002937DC

    DECOMP_NOINLINE void UpdateClock(); // 0x00290BF4
    DECOMP_NOINLINE void UpdateCounters(); // 0x002912E4
    DECOMP_NOINLINE void DrawClock(); // 0x00291E8C
    DECOMP_NOINLINE void DrawTimer(); // 0x00291F4C
    DECOMP_NOINLINE void DrawNumber(s32 value, u8 padMode, nw::lyt::TextBox* textBox, nw::lyt::TextBox* shadow); // 0x00291FD4
    void DrawHour24(); // 0x00292060
    void DrawHour12(); // 0x00292088
    DECOMP_NOINLINE void UpdateNet(); // 0x002920C4
    DECOMP_NOINLINE void Setup(bool isStart); // 0x00292824
    void DrawHour0To11(); // 0x002933BC
    DECOMP_NOINLINE void SetColonVisible(bool visible); // 0x002933EC
    DECOMP_NOINLINE void PlayCountdownSound(); // 0x002947AC
    DECOMP_NOINLINE void DrawDate(); // 0x002950F8

    static const Info s_StateInfos[5]; // 0x00857B70
    // (the tables of the file; names are ours)
    static const u8 s_MenuKinds[5]; // 0x00857A64 (the window goes out while one of these menus is open)
    static const s32 s_KindMax[KIND_NUM]; // 0x00857B1C
    static const u32 s_MoneyFinishSounds[MONEY_KIND_NONE]; // 0x00857B48
    static const u32 s_MoneyRollSounds[MONEY_KIND_NONE]; // 0x00857B5C
    static const u32 s_TourCountdownSounds[6]; // 0x00857BD4
    static const u32 s_WeedCountdownSounds[6]; // 0x00857BEC
    static const u32 s_CountdownSounds[6]; // 0x00857C04
    static const wchar_t* s_AmPm[2];
    static const char* s_KindPanes[KIND_NUM];
    static const char* s_CountNames[KIND_NUM][3];
    static const char* s_BellPanes[3];

    // the global state
    static State s_State;
    // the net state of the timers
    static const u32 STATE_ID = netgame::STATE_TIME_BEL_WINDOW;
    // the end of the timer (MODE_WEED: an hour after the start; the end of the hour when no weeds are left)
    static nn::fnd::DateTimeParameters s_EndDate;
    // the start of the timer (MODE_TIMER and MODE_TOUR: the end with the minute set to the length in minutes)
    static nn::fnd::DateTimeParameters s_StartDate;
    // time_bel_win.arc
    static ssys::ma::LoadSplit s_File;
    // the text of a Number
    static char16 s_NumberText[26];
    static script::WordPtr s_NumberWord;

    char16 m_Text[20];                       // 0x038
    script::WordPtr m_Word;                  // 0x060
    ::Layout m_ClockLayout;                  // 0x06C time_bel_win.bclyt
    ::Layout m_TimerLayout;                  // 0x1B8 event_timer.bclyt
    ssys::ma::lyt::ArcResAccReader m_ResAcc; // 0x304
    ssys::ma::lyt::Animation m_ClockIn;      // 0x54C
    ssys::ma::lyt::Animation m_TimerIn;      // 0x574
    ssys::ma::lyt::Animation m_ClockOut;     // 0x59C
    ssys::ma::lyt::Animation m_TimerOut;     // 0x5C4
    ssys::ma::lyt::Animation m_TimerBalloon; // 0x5EC "bln"
    ssys::ma::lyt::Animation m_TimerChange;  // 0x614 "change"
    ssys::ma::lyt::Animation m_TimerSwitch;  // 0x63C "swich" (a counter of a tour reached its target)
    u32 m_Unknown664[2];                     // 0x664 (never used)
    nw::lyt::TextBox* m_pMonth;              // 0x66C
    nw::lyt::TextBox* m_pDay;                // 0x670
    nw::lyt::TextBox* m_pWeekday;            // 0x674
    nw::lyt::TextBox* m_pHour;               // 0x678
    nw::lyt::TextBox* m_pHourShadow;         // 0x67C
    nw::lyt::TextBox* m_pMinutes;            // 0x680 the minutes of the clock or of the timer
    nw::lyt::TextBox* m_pMinutesShadow;      // 0x684
    nw::lyt::TextBox* m_pSeconds;            // 0x688 the seconds of the timer
    nw::lyt::TextBox* m_pSecondsShadow;      // 0x68C
    nw::lyt::TextBox* m_pAmPm;               // 0x690
    nw::lyt::TextBox* m_pAmPmShadow;         // 0x694
    nw::lyt::TextBox* m_pCountA;             // 0x698
    nw::lyt::TextBox* m_pCountB;             // 0x69C
    u32 m_Unknown6A0;                        // 0x6A0 (never used)
    nw::lyt::TextBox* m_pCountC;             // 0x6A4
    nw::lyt::Pane* m_pKindPanes[KIND_NUM];   // 0x6A8
    nw::lyt::Pane* m_pBellPanes[3];          // 0x6D4 P_Mrk_fish_01, P_Mrk_btfly_01, P_Mrk_dive_01 (m_SubKind)
    nw::lyt::Pane* m_pTimePane;              // 0x6E0 N_time
    nw::lyt::Pane* m_pTimerPane;             // 0x6E4 N_timer
    nw::lyt::TextBox* m_pColon;              // 0x6E8
    nw::lyt::TextBox* m_pColonShadow;        // 0x6EC
    nw::lyt::Group* m_pClockGroup;           // 0x6F0 G_clock
    void (BsTimeBelWindow::*m_DrawHour)();   // 0x6F4 by the region
    Mark m_Marks[9];                         // 0x6FC "fsl"
    Mark m_HideMarks[4];                     // 0x984 "kaku"
    nn::fnd::DateTimeParameters m_Date;      // 0xAA4 the time shown (the timers: the time left)
    nn::fnd::DateTimeParameters m_EndDate;   // 0xAB0 s_EndDate
    nn::fnd::DateTimeParameters m_StartDate; // 0xABC s_StartDate
    s32 m_BlinkCounter;                      // 0xAC8 of the colon
    s32 m_WaitCounter;                       // 0xACC
    Number m_NumberA;                        // 0xAD0
    Number m_NumberC;                        // 0xB00
    Number m_NumberB;                        // 0xB30
    s32 m_SyncCounter;                       // 0xB60 frames until the weeds are counted again
    MoneyProc m_Money;                       // 0xB64
    u8 m_Kind;                               // 0xC5C Kind
    s32 m_SubKind;                           // 0xC60 KIND_BELL: the tour of the type 2 (0), 3 (1) or 10 (2)
    s32 m_Max;                               // 0xC64 the most a counter of the kind shows
    u32 m_TreasureNum;                       // 0xC68 TourData::m_TreasurePairNum
    bool m_IsTour;                           // 0xC6C the stage is a tour or an island hut
    bool m_IsDisabled;                       // 0xC6D (KIND_SCREEN stages and the Dream Suite)
    bool m_IsAmPmHidden;                     // 0xC6E (never set)
    s8 m_IsAm;                               // 0xC6F
    u8 m_DatePadMode;                        // 0xC70 script::NumberFormat::PadMode of the date
};
ASSERT_SIZE(BsTimeBelWindow::State, 0x20);
ASSERT_SIZE(BsTimeBelWindow::Packet, 0x10);
ASSERT_SIZE(BsTimeBelWindow::Number, 0x30);
ASSERT_SIZE(BsTimeBelWindow::Mark, 0x48);
ASSERT_SIZE(BsTimeBelWindow::MoneyCounter, 0xC8);
ASSERT_SIZE(BsTimeBelWindow::MoneyProc, 0xF8);
ASSERT_OFFSET(BsTimeBelWindow, m_Text, 0x38);
ASSERT_OFFSET(BsTimeBelWindow, m_ClockLayout, 0x6C);
ASSERT_OFFSET(BsTimeBelWindow, m_ResAcc, 0x304);
ASSERT_OFFSET(BsTimeBelWindow, m_pMonth, 0x66C);
ASSERT_OFFSET(BsTimeBelWindow, m_DrawHour, 0x6F4);
ASSERT_OFFSET(BsTimeBelWindow, m_Marks, 0x6FC);
ASSERT_OFFSET(BsTimeBelWindow, m_Date, 0xAA4);
ASSERT_OFFSET(BsTimeBelWindow, m_NumberA, 0xAD0);
ASSERT_OFFSET(BsTimeBelWindow, m_Money, 0xB64);
ASSERT_OFFSET(BsTimeBelWindow, m_Kind, 0xC5C);
ASSERT_OFFSET(BsTimeBelWindow, m_DatePadMode, 0xC70);
ASSERT_SIZE(BsTimeBelWindow, 0xC74);

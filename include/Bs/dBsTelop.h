#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "Other/dLayout.h"
#include "script/dRenderGarden.h"
#include "script/dWordFix.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class Pane;
class TextBox;
} // namespace lyt
} // namespace nw

// The line of text that scrolls over the upper screen (Layout/Telop/telop.arc): messages of the network game, the tours, the
// photos and the stopwatch. A request waits until no more important one is shown; the shown one goes on in the next stage.
// Class name after the RTTI, TelopName, ShowTelop and ShowTourTelop after libgarden, the rest is ours.
// RTTI 7BsTelop @ 0x008CD37C
// vtable 0x008F9020 (vptr 0x008F9028), offset_to_top 0, 16 entries
// vtable 0x008F9068 (vptr 0x008F9070), offset_to_top -20, 3 entries
class BsTelop : public ::Base, public ::state::Mode<BsTelop>
{
public:
    // the telops (their texts: s_TelopLabels, the comments of Sys2DUiLabel)
    enum TelopName : u32
    {
        TELOP_SOMEONE_HERE = 0,
        TELOP_SOMEONE_LEAVING = 1,
        TELOP_SOMEONE_SAVES = 2,
        TELOP_TIME_TO_GO_HOME = 3,
        TELOP_ISLAND_SOMEONE_ARRIVED = 4,
        TELOP_ISLAND_SOMEONE_LEAVING = 5,
        TELOP_END_CONVERSATION = 6,
        TELOP_CLOSE_WINDOW = 7,
        TELOP_SELECTION_CANCELED = 8,
        TELOP_GATHER_AT_DOCK = 9,
        TELOP_BOAT_TRIP_CANCELING = 10,
        TELOP_BOAT_TRIP_CANCELED = 11,
        TELOP_PLAYER_ARRIVED = 12,
        TELOP_WAITING_FOR_FRIENDS = 13,
        TELOP_GET_OFF_BOAT = 14,
        TELOP_SD_NOT_INSERTED = 15,
        TELOP_SD_WRITE_PROTECTED = 16,
        TELOP_SD_FULL = 17,
        TELOP_PHOTO_LIMIT = 18,
        TELOP_SD_NOT_RECOGNIZED = 19,
        TELOP_SD_ERROR = 20,
        TELOP_TOUR_DEPARTING = 21,
        TELOP_TOUR_DEPARTING_SOON = 22,
        TELOP_TOUR_DEPARTED = 23,
        TELOP_TOUR_CANCELED = 24,
        TELOP_TOWN_DEPARTING_SOON = 25,
        TELOP_TOWN_CANCELED = 26,
        TELOP_NEW_FRIEND = 27,
        TELOP_GAME_30_SECONDS = 28,
        TELOP_GAME_TIME_UP = 29,
        TELOP_GAME_OVER = 30,
        TELOP_HIDE_AND_SEEK_START = 31,
        TELOP_HIDE_AND_SEEK_TIME_UP = 32,
        TELOP_WEEDING_START = 33,
        TELOP_WEEDING_STOP_2 = 34,
        TELOP_WEEDING_STOP = 35,
        TELOP_TIMER_START = 36,
        TELOP_TIMER_STOP = 37,
        TELOP_TIMER_TIME_UP = 38,
        TELOP_STORE_NOT_STAFFED = 39,
        TELOP_NONE = 40,
    };
    // the groups of the telops, the most important first (GetGroup)
    enum Group
    {
        GROUP_PHOTO = 0,
        GROUP_TOUR = 1,
        GROUP_TOWN = 2,
        GROUP_NETWORK = 3,
        GROUP_FRIEND = 4,
        GROUP_GAME = 5,
        GROUP_HIDE_AND_SEEK = 6,
        GROUP_WEEDING = 7,
        GROUP_TIMER = 8,
        GROUP_OTHER = 9,
    };
    static const u32 TEXT_LENGTH = 120;

    BsTelop(); // 0x0060CAC8
    virtual ~BsTelop(); // 0x0060CC50 slot 0x00
    // 0x0060CBDC slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x0060C37C slot 0x0C
    oml::framework::Result Finalize() override; // 0x0060CA24 slot 0x18
    oml::framework::Result Calc() override; // 0x0060C734 slot 0x24
    oml::framework::Result Draw() override; // 0x0060C35C slot 0x30

    // a telop with the name of a tour (GROUP_TOUR) / without a name / with the name of a player (GROUP_FRIEND)
    static void ShowTourTelop(BsTelop::TelopName telop, TourName tour); // 0x0060BBC8 | libgarden [tier A]
    static void ShowTelop(BsTelop::TelopName telop); // 0x0060C900 | libgarden [tier A]
    static void ShowNameTelop(BsTelop::TelopName telop, const script::IWord* name); // 0x0060C2A0
    // the shown and the requested telop end
    static void EndTelop(); // 0x0060BB90
    // a telop cannot be shown now (the title, the photo booth, the QR menus; demos: only GROUP_PHOTO)
    static bool IsBlocked(u32 telop); // 0x0060BD08
    static u32 GetGroup(u32 telop); // 0x0060BDC4
    // the layout archive (BsMenuMgr loads it with the resident files); true: done
    static bool LoadArchive(); // 0x0060C8A8

    // moves the text to the left; at the end again from the right or the next one
    void Scroll(); // 0x0060BA30
    // the text of the requested telop (isSilent: the shown one again, without its sound)
    void SetupText(bool isSilent); // 0x0060BEFC

    // the states (the names in the comments are the debug names of the binary)
    void State_Wait();  // 0x0060C238 待機処理 (wait)
    void Enter_Wait();  // 0x0060C29C
    void State_In();    // 0x0060BAEC 入場処理 (coming in)
    void Enter_In();    // 0x0060BB3C
    void State_Out();   // 0x0060BE50 退場処理 (going out)
    void Enter_Out();   // 0x0060BECC
    void State_Show();  // 0x0060C1C8 表示処理 (shown)
    void Enter_Show();  // 0x0060C298

    typedef ::state::Mode<BsTelop>::Info StateInfo;
    static const StateInfo s_StateInfos[4];

    ssys::ma::lyt::ArcResAccReader m_Reader;  // 0x038
    Layout m_Layout;                          // 0x280
    ssys::ma::lyt::Animation m_InAnim;        // 0x3CC
    ssys::ma::lyt::Animation m_OutAnim;       // 0x3F4
    ssys::ma::lyt::Animation m_PosAnim;       // 0x41C
    nw::lyt::Pane* m_pPane;                   // 0x444 N_telop
    nw::lyt::Pane* m_pTextPane;               // 0x448 N_txt_00
    nw::lyt::TextBox* m_pTextBox;             // 0x44C T_msg_00_W
    nw::lyt::TextBox* m_pTextBox2;            // 0x450 (always NULL)
    u32 m_Unknown454;                         // 0x454
    script::RenderGarden m_Render;            // 0x458
    script::WordFix<TEXT_LENGTH> m_Text;      // 0x51C
    s32 m_InitStep;                           // 0x624
    f32 m_StartX;                             // 0x628 the text starts here and ends at -m_StartX
    bool m_Unknown62C;                        // 0x62C
    f32 m_Unknown630;                         // 0x630
    bool m_IsScenePosition;                   // 0x634 m_PosAnim is at its end
};
ASSERT_OFFSET(BsTelop, m_Render, 0x458);
ASSERT_OFFSET(BsTelop, m_InitStep, 0x624);
ASSERT_SIZE(BsTelop, 0x638);

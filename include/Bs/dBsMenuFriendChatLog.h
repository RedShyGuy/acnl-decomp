#pragma once

#include "decomp.h"
#include "List/dCommonScrollBar.h"
#include "List/dContentNode.h"
#include "netgame/dNetGameMgr.h"
#include "Other/dComButton1Lyt.h"
#include "Other/dFriendChatLogText.h"
#include "Other/dLayout.h"
#include "Other/dMenuBase.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "state/dMode.h"

namespace nw {
namespace lyt {
class Group;
} // namespace lyt
} // namespace nw

// The log of the texts of the best friends (Layout/Friend/friend.arc): five rows that scroll over the history of
// NetGameMgr::BestFriendMgr (name, town, text and how long ago; own notifications in another frame) and a close button.
// Class name from the RTTI, the state names from the table, all other names are ours.
// RTTI 19BsMenuFriendChatLog @ 0x008CC96C
// vtable 0x008F4E10 (vptr 0x008F4E18), offset_to_top 0, 25 entries
// vtable 0x008F4E7C (vptr 0x008F4E84), offset_to_top -40, 3 entries
class BsMenuFriendChatLog : public ::MenuBase, public ::state::Mode<BsMenuFriendChatLog>
{
public:
    static const s32 ROW_NUM = 5;

    BsMenuFriendChatLog(); // 0x002F2E1C (name after the RTTI)
    // 0x002F2F68 (deleting dtor)
    // 0x002F2F68 (deleting dtor)
    // 0x00777A08 (thunk)
    // 0x007779F4 (deleting thunk)
    virtual ~BsMenuFriendChatLog() // 0x002F2F78 slot 0x00
    {
        // (only the members are destroyed)
    }
    oml::framework::Result Initialize(); // 0x002F2990 slot 0x0C
    oml::framework::Result Finalize(); // 0x002F2DC8 slot 0x18
    oml::framework::Result Calc(); // 0x002F2D24 slot 0x24
    oml::framework::Result Draw(); // 0x002F2950 slot 0x30

    // the log of the best friends is open (read by other menus)
    static u8 s_IsOpen; // 0x009509E9

private:
    // the text boxes of the rows
    void SetupTexts(); // 0x002F18EC
    // the scroll bar with the rows as its contents
    void SetupScrollBar(); // 0x002F1A54
    // the scroll bar calls it when the scroll changes (falls into UpdateRows)
    static void OnScrollCallback(void* container); // 0x002F2190
    // the messages of the history from the scroll on the rows
    void UpdateRows(); // 0x002F2194
    // how long ago the message was sent (minutes, hours or "a while ago")
    void SetTimeText(const netgame::NetGameMgr::BestFriendMgr::Message* message, s32 row); // 0x002F2564

    // the states (names from the table)
    void State_In(); // 0x002F1DFC In
    void Trans_In(); // 0x002F1EF8 In
    void State_Neutral(); // 0x002F1C0C Neutral
    void Trans_Neutral(); // 0x002F1D80 Neutral
    void State_Out(); // 0x002F1FB0 Out
    void Trans_Out(); // 0x002F20D8 Out
    void State_MoveScroll(); // 0x002F28D4 MoveScroll
    void Trans_MoveScroll(); // 0x002F294C MoveScroll
    void State_Idle(); // 0x002F1A4C Idle
    void Trans_Idle(); // 0x002F1A50 Idle

    static const Info s_StateInfos[5]; // 0x0084B458

public:
    ssys::ma::lyt::ArcResAccReader m_Reader;        // 0x004C Layout/Friend/friend.arc
    ::Layout m_ListLayout;                          // 0x0294 friend_log_cntnt
    ssys::ma::lyt::Animation m_ListInAnim;          // 0x03E0 friend_log_cntnt_in
    ssys::ma::lyt::Animation m_ListOutAnim;         // 0x0408 friend_log_cntnt_out
    ssys::ma::lyt::Animation m_ListKindAnim;        // 0x0430 friend_log_cntnt_kind (frame 1: a notification)
    ::Layout m_BaseLayout;                          // 0x0458 friend_log
    ssys::ma::lyt::Animation m_BaseInAnim;          // 0x05A4 friend_log_in
    ssys::ma::lyt::Animation m_BaseOutAnim;         // 0x05CC friend_log_out
    CommonScrollBar m_ScrollBar;                    // 0x05F4
    ContentNode m_ContentNodes[ROW_NUM];            // 0x0D8C N_list_nn
    FriendChatLogText m_Rows[ROW_NUM];              // 0x0E18
    nw::lyt::Group* m_pRowGroups[ROW_NUM];          // 0x1D7C G_list_nn
    ComButton1Lyt m_Button;                         // 0x1D90 the close button
    s32 m_HistoryNum;                               // 0x2758 the messages of the history
    s32 m_PrevHistoryNum;                           // 0x275C the number when the scroll was set
};
ASSERT_OFFSET(BsMenuFriendChatLog, m_Reader, 0x4C);
ASSERT_OFFSET(BsMenuFriendChatLog, m_ListLayout, 0x294);
ASSERT_OFFSET(BsMenuFriendChatLog, m_BaseLayout, 0x458);
ASSERT_OFFSET(BsMenuFriendChatLog, m_ScrollBar, 0x5F4);
ASSERT_OFFSET(BsMenuFriendChatLog, m_ContentNodes, 0xD8C);
ASSERT_OFFSET(BsMenuFriendChatLog, m_Rows, 0xE18);
ASSERT_OFFSET(BsMenuFriendChatLog, m_pRowGroups, 0x1D7C);
ASSERT_OFFSET(BsMenuFriendChatLog, m_Button, 0x1D90);
ASSERT_OFFSET(BsMenuFriendChatLog, m_HistoryNum, 0x2758);
ASSERT_SIZE(BsMenuFriendChatLog, 0x2760);

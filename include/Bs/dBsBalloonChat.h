#pragma once

#include "decomp.h"
#include "lyt/dTextAreaMail.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "Other/dLayout.h"
#include "script/dRenderGarden.h"
#include "script/dWordPtrSv.h"
#include "ssys/ma/lyt/dAnimation.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "Sv/dSvCommon.h"

class SvFgName;
namespace nw {
namespace lyt {
class Pane;
class Picture;
class TextBox;
} // namespace lyt
} // namespace nw

// The speech balloons of the upper screen (Layout/Balloon/chat_balloon.arc): the chat of the players, replies of the
// villagers, texts of best friends and reports (items found on a tour, the stopwatch, finished tours). The balloons follow
// their speakers and make room for each other. Also the balloon with the name of an item over the player and the sign "Off"
// over players of an island tour whose chat is turned off. Class name after the RTTI, the rest is ours.
// RTTI 13BsBalloonChat @ 0x008CB8B4
// vtable 0x008EECB4 (vptr 0x008EECBC), offset_to_top 0, 16 entries
class BsBalloonChat : public ::Base
{
public:
    // what a balloon shows (also the kind of the sent state)
    enum Kind
    {
        KIND_PLAYER = 0,         // a chat text
        KIND_VILLAGER = 1,       // a reply of a villager
        KIND_SPECIAL_NPC = 2,    // a reply of a special character
        KIND_TO_FRIEND = 3,      // a text to one best friend (or from a best friend)
        KIND_TO_FRIENDS = 4,     // to all best friends
        KIND_ITEM = 5,           // an item was found (STR_Tour_GetReport)
        KIND_NPC_REPORT = 6,     // the same with a villager
        KIND_FRIEND_REGIST = 7,  // a player became a best friend
        KIND_TIMER = 8,          // the time of the stopwatch
        KIND_REPORT = 9,         // another text of STR_Tour_GetReport
        KIND_CHAT_FLAGS = 10,    // (sent only: the chat of a player was turned on or off)
    };

    // a balloon
    struct Balloon
    {
        typedef void (Balloon::*StateFunc)();

        Balloon(); // 0x002151A0
        // (ARMCC's copy of the implicit destructor, for __aeabi_vec_dtor of m_Balloons; in the collection area 0x308xxx)
        ~Balloon(); // 0x003082A4

        // the place over the speaker (the state is called first)
        void Update(); // 0x002146B8
        // the target, kept inside of the screen (a too wide balloon gets smaller)
        void SetTarget(const nn::math::VEC3* position); // 0x00213E24
        // moves the balloon to its target
        void Move(); // 0x00213EEC
        // adds balloon to the list that starts with this one, the highest first; gives the first
        Balloon* Insert(Balloon* balloon); // 0x00214110
        // makes room: above lower (NULL: the lowest one) and below m_pPrev; false: no room
        bool MakeRoom(Balloon* lower); // 0x00214DB8
        // the panes by the width of the text / of the name
        void SetupMessage(); // 0x00214C3C
        void SetupName(); // 0x00215094
        // the text is shown next
        void Request(u8 kind, s32 speaker, ssys::ma::lyt::Animation* colorAnim, s16 frames)
        {
            m_Kind = kind;
            m_Speaker = speaker;
            m_NameRender.SetText(&m_Name);
            m_pColorAnim = colorAnim;
            m_RequestFrames = frames;
            m_IsRequested = true;
            m_IsActive = true;
        }
        // the text as it is shown
        void SetupText();
        void PlaySound();

        // the states: the requested text, the check of the text of another player, coming in, shown, going out
        void StateStart(); // 0x0021418C
        void StateCheck(); // 0x002143D0
        void StateIn(); // 0x00214040
        void StateShow(); // 0x00214554
        void StateOut(); // 0x00214094

        script::WordPtrSv m_Message;             // 0x000
        script::WordPtrSv m_ShownMessage;        // 0x00C
        script::WordPtrSv m_Name;                // 0x018
        SvTime m_ReceivedTime;                   // 0x024 the time of the last state of the player
        Layout m_Layout;                         // 0x02C
        script::RenderGarden m_MessageRender;    // 0x178
        script::RenderGarden m_NameRender;       // 0x23C
        nw::lyt::TextBox* m_pMessageBox;         // 0x300 T_msg_00
        nw::lyt::TextBox* m_pNameBox;            // 0x304 T_nam_00
        nw::lyt::Picture* m_pMessageMiddle;      // 0x308 P_hokan_00
        nw::lyt::Picture* m_pMessageRight;       // 0x30C P_bln_R
        nw::lyt::Picture* m_pNameRight;          // 0x310 P_bln_R_00
        nw::lyt::Picture* m_pNameMiddle;         // 0x314 P_hokan
        nw::lyt::Picture* m_pNameLeft;           // 0x318 P_bln_L_00
        nw::lyt::Pane* m_pPane;                  // 0x31C N_chatbln
        ssys::ma::lyt::Animation* m_pColorAnim;  // 0x320
        ssys::ma::lyt::Animation m_InAnim;       // 0x324
        ssys::ma::lyt::Animation m_OutAnim;      // 0x34C
        nw::lyt::Pane* m_pFriendIcon;            // 0x374 P_icon_00
        nw::lyt::Pane* m_pFriendsIcon;           // 0x378 P_icon_01
        u32 m_Unknown37C[3];                     // 0x37C
        f32 m_NameWidth;                         // 0x388
        f32 m_NameHeight;                        // 0x38C the part above the position
        f32 m_MessageWidth;                      // 0x390
        f32 m_MessageHeight;                     // 0x394 the part below the position
        f32 m_HalfWidth;                         // 0x398 of both
        u32 m_Unknown39C[4];                     // 0x39C
        nn::math::VEC3 m_Center;                 // 0x3AC N_center
        nn::math::VEC3 m_Offset;                 // 0x3B8 of the middle of the balloon
        f32 m_NameOffset;                        // 0x3C4 from N_chat_baloon to N_chat_Name
        f32 m_Scale;                             // 0x3C8
        nn::math::VEC3 m_Target;                 // 0x3CC
        nn::math::VEC3 m_Position;               // 0x3D8
        f32 m_MessageX;                          // 0x3E4 of m_pMessageBox
        u8 m_Kind;                               // 0x3E8 Kind
        s32 m_Speaker;                           // 0x3EC the player, the villager or the special character (-1: none)
        s16 m_Frames;                            // 0x3F0 left
        s16 m_RequestFrames;                     // 0x3F2 of the requested text
        bool m_IsActive;                         // 0x3F4
        bool m_IsShown;                          // 0x3F5
        bool m_IsRequested;                      // 0x3F6 a text waits
        bool m_IsPlaced;                         // 0x3F7 m_Position is set
        bool m_WasShown;                         // 0x3F8 the text came in (else the best friend text counts as not read)
        char16 m_NameBuffer[9];                  // 0x3FA
        char16 m_MessageBuffer[65];              // 0x40C
        char16 m_ShownMessageBuffer[65];         // 0x48E
        ::lyt::TextCheck m_TextCheck;            // 0x510
        StateFunc m_StateFunc;                   // 0x520
        Balloon* m_pPrev;                        // 0x528 the next higher one
        Balloon* m_pNext;                        // 0x52C the next lower one
    };

    // the sign "Off" over a player
    struct OffSign
    {
        // m_Flags
        enum Flag
        {
            FLAG_OFF = 1 << 0,       // the own player turned the chat of the player off
            FLAG_OFF_BY_PLAYER = 1 << 1, // the player turned the chat of the own player off
            FLAG_IN_VIEW = 1 << 2,
            FLAG_DRAW = 1 << 3,
            FLAG_IS_IN = 1 << 4,     // came in
        };

        OffSign(); // 0x00217C04
        ~OffSign(); // 0x00217C54

        void Setup(); // 0x002176D8
        // the place over the player
        void Update(); // 0x00217864
        void SetFlag(u8 flag, bool value)
        {
            if (value) {
                m_Flags |= flag;
            } else {
                m_Flags &= ~flag;
            }
        }

        Layout m_Layout;                        // 0x000
        nw::lyt::Pane* m_pPane;                 // 0x14C N_chatbln
        ssys::ma::lyt::Animation m_ColorAnim;   // 0x150
        nw::lyt::TextBox* m_pNameBox;           // 0x178 T_nam_00
        script::RenderGarden m_Render;          // 0x17C
        ssys::ma::lyt::Animation* m_pAnim;      // 0x240 m_InAnim or m_OutAnim while it runs
        ssys::ma::lyt::Animation m_InAnim;      // 0x244
        ssys::ma::lyt::Animation m_OutAnim;     // 0x26C
        f32 m_Depth;                            // 0x294 the signs are drawn by it
        u8 m_Player;                            // 0x298
        u8 m_Unknown299[2];                     // 0x299
        u8 m_Flags;                             // 0x29B Flag
    };

    typedef void (BsBalloonChat::*ItemFunc)();

    // the value of the netgame states netgame::STATE_CHAT_FIRST + player, as set / as stored (the update functions of
    // the states convert it, src/netgame/dStateFunctions.cpp)
    struct ChatState
    {
        const script::IWord* text; // 0x0
        u8 kind;                   // 0x4 Kind
        u32 value;                 // 0x8 the item, the villager, the player or the text
    };
    struct StoredChatState
    {
        // the text is copied into out (a copy in the collection area; name is ours)
        void CopyText(script::IWord* out) const; // 0x0070BD08

        SvTime time;     // 0x0 when the balloon ends (set + s_ChatFrames / 30 seconds)
        u32 value;       // 0x8
        u8 kind;         // 0xC
        u8 playerFlags;  // 0xD a bit for each player whose bit in netgame::g_PlayerFlags is clear
        char16 text[65]; // 0xE
    };

    // the frames a chat of a player is shown (the update functions of the chat states read it; the balloons use
    // the same value as an immediate)
    static const u32 s_ChatFrames;

    // the balloon of the players and of the own player, the one of the NPCs and the one of the best friends
    static const s32 BALLOON_NUM = 5;
    static const s32 BALLOON_NPC = 1;
    static const s32 BALLOON_FRIEND = 4;

    BsBalloonChat(); // 0x0021837C
    virtual ~BsBalloonChat(); // 0x00218578 slot 0x00
    // 0x002184AC slot 0x04 (deleting dtor)
    oml::framework::Result Initialize(); // 0x00216A58 slot 0x0C
    oml::framework::Result Finalize(); // 0x00217C84 slot 0x18
    oml::framework::Result Calc(); // 0x002170D8 slot 0x24
    oml::framework::Result Draw(); // 0x00216830 slot 0x30

    // the layout archive (BsMenuMgr loads it with the resident files); true: done
    static bool LoadArchive(); // 0x00217678
    // no balloon is shown now (screens, menus, demos)
    static bool IsHidden(); // 0x00215444
    // the item whose name is shown over the player (not in the tour NAME_ISLAND_TREASURE_HUNT) / none
    static void SetItem(const SvFgName* item); // 0x002169DC
    static void ClearItem(); // 0x00216A24

    // the own player: a chat text, the time of the stopwatch, a new best friend, a found item or villager (sent to the
    // others; true)
    bool ShowChat(const script::IWord& text); // 0x00218104
    bool ShowTimer(const script::IWord* text); // 0x00215330
    bool ShowFriendRegist(s32 player); // 0x00215508
    bool ShowItemReport(const SvFgName* item); // 0x002157A8
    bool ShowNpcReport(u16 npcId); // 0x00218204
    // the texts 2, 3 and 4 of STR_Tour_GetReport
    bool ShowReport2(); // 0x00215E4C
    bool ShowReport3(); // 0x002164FC
    bool ShowReport4(); // 0x002163E4
    // a text to a best friend or to all
    void ShowFriendChat(const script::IWord* text, bool isToFriend); // 0x00215248
    // the reply of a villager (-1: a random one of the four) / a special character
    void ShowVillager(s32 villager, s32 reply); // 0x00215D14
    bool ShowSpecialNpc(const char* model); // 0x00216614
    // the state of another player (false: it is kept for later)
    bool Receive(const char16* text, u8 player, u8 kind, u32 value); // 0x00215928
    // the chat of a player was turned on or off (netgame::g_PlayerFlags): sent to the others
    void UpdateChatFlags(); // 0x00216760

    // the texts of the best friends
    void UpdateFriend(); // 0x00215670
    void SetupItemBalloon(); // 0x0021626C
    void UpdateItem(); // 0x00215F64
    // the item balloon over the player
    void MoveItemBalloon(); // 0x00217EC0
    void UpdateItemIn(); // 0x00217618
    void UpdateItemShow(); // 0x0021808C
    void UpdateItemOut(); // 0x00217E60

    // a text of STR_Tour_GetReport (inline in ShowReport2..4)
    bool ShowReport(u32 index);
    // the state of the own player for the others
    static void SendState(u32 player, const script::IWord* text, u8 kind, u32 value);

    static BsBalloonChat* s_pInstance;

    ssys::ma::lyt::ArcResAccReader m_Reader;       // 0x0014
    ssys::ma::lyt::Animation m_InAnim;             // 0x025C (chat_balloon_in / _out; not used)
    ssys::ma::lyt::Animation m_OutAnim;            // 0x0284
    ssys::ma::lyt::Animation m_PlayerAnims[4];     // 0x02AC the colors of the players
    ssys::ma::lyt::Animation m_NpcAnims[3];        // 0x034C the colors of male and female villagers, special characters
    ssys::ma::lyt::Animation m_FriendAnim;         // 0x03C4 the color of the best friends
    ssys::ma::lyt::Animation m_FriendRegistAnim;   // 0x03EC
    ssys::ma::lyt::Animation m_ItemInAnim;         // 0x0414
    ssys::ma::lyt::Animation m_ItemOutAnim;        // 0x043C
    Balloon m_Balloons[BALLOON_NUM];               // 0x0464
    u8 m_Unknown1E54[BALLOON_NUM];                 // 0x1E54 (cleared)
    Layout m_ItemLayout;                           // 0x1E5C itm_balloon
    script::RenderGarden m_ItemRender;             // 0x1FA8
    bool m_IsItemShown;                            // 0x206C
    ItemFunc m_ItemFunc;                           // 0x2070 (NULL: the item balloon is not there)
    nw::lyt::Pane* m_pItemMiddle;                  // 0x2078 P_bln_C
    nw::lyt::Pane* m_pItemLeft;                    // 0x207C P_bln_L
    nw::lyt::Pane* m_pItemRight;                   // 0x2080 P_bln_R
    u32 m_OffSignNum;                              // 0x2084
    OffSign* m_pOffSigns;                          // 0x2088 (netgame::TYPE_RANDOM_MATCH)
    ssys::ma::lyt::ArcResAccReader m_Reader2;      // 0x208C (not used)
    u8 m_Unknown22D4[0x3C]; // 0x22D4 the members of the module class (not decompiled yet)
};
ASSERT_OFFSET(BsBalloonChat::Balloon, m_Layout, 0x2C);
ASSERT_OFFSET(BsBalloonChat::Balloon, m_NameWidth, 0x388);
ASSERT_OFFSET(BsBalloonChat::Balloon, m_Kind, 0x3E8);
ASSERT_OFFSET(BsBalloonChat::Balloon, m_NameBuffer, 0x3FA);
ASSERT_SIZE(BsBalloonChat::Balloon, 0x530);
ASSERT_SIZE(BsBalloonChat::OffSign, 0x29C);
ASSERT_SIZE(BsBalloonChat::ChatState, 0xC);
ASSERT_OFFSET(BsBalloonChat::StoredChatState, playerFlags, 0xD);
ASSERT_OFFSET(BsBalloonChat::StoredChatState, text, 0xE);
ASSERT_OFFSET(BsBalloonChat, m_Balloons, 0x464);
ASSERT_OFFSET(BsBalloonChat, m_ItemLayout, 0x1E5C);
ASSERT_OFFSET(BsBalloonChat, m_OffSignNum, 0x2084);
ASSERT_SIZE(BsBalloonChat, 0x2310);

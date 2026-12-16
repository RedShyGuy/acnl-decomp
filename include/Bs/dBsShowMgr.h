#pragma once

#include "decomp.h"
#include "Ac/dAcInsectFieldBase.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "ssys/ma/dHeapAllocator.h"

class AcObjectShow;
class BookParameterAccess;
class HumanModel;
class SvFgName;

class AcPlayer;

// Showing a caught fish or insect (class, Show, InitializeFromPacket, ShowPacket and s_pInstance after libgarden, the rest is
// ours): an AcObjectShow per player shows the item, the others get it through PACKET_SHOW; the insects of the field that a
// player shows go through the steps of PACKET_SHOW_INSECT (the stage control decides). It also loads the parameter files of the
// insects of the field and of the showing, and the book parameters.
// RTTI 9BsShowMgr @ 0x008CD748
// vtable 0x008FA488 (vptr 0x008FA490), offset_to_top 0, 16 entries
class BsShowMgr : public ::Base
{
public:
    // PACKET_SHOW: the item shown at a position (libgarden)
    struct ShowPacket
    {
        u32 cmd : 2;  // 1
        u32 id : 7;   // item::ToInsectFishID
        u32 x : 10;   // the position / 4
        u32 z : 10;
    };

    // PACKET_SHOW_INSECT: a step of showing an insect of the field (names are ours)
    struct InsectPacket
    {
        // the steps (meanings of some unknown)
        enum Step : u8
        {
            STEP_NONE = 0,
            STEP_REQUEST = 1,         // a player asks the stage control to show the insect
            STEP_ACCEPT = 2,          // the stage control lets it be shown
            STEP_REFUSE = 3,          // not possible (the insect is gone or shown already)
            STEP_UNKNOWN_4 = 4,       // the stage control stops the insect, the others set its show state 3
            STEP_TO_HAND = 5,         // the insect is put into the left hand of the sender
            STEP_UNKNOWN_6 = 6,       // the insect gets show state 1 (if it is free)
            STEP_REQUEST_LOCAL = 7,   // the request as sent to the stage control itself
        };

        // (armlink folded the constructors of the packets of two bytes, see BsFishFieldMgr::OwnershipPacket)
        DECOMP_NOINLINE InsectPacket();
        DECOMP_NOINLINE void Clear(); // 0x002BBA5C
        // the request of the own player for the insect of serial (the first argument is not used)
        DECOMP_NOINLINE void SetRequest(u32 unused, u8 serial); // 0x002BBA20
        // the request is not answered yet
        DECOMP_EMIT_COPY DECOMP_NOINLINE bool IsRequested() const { return step == STEP_REQUEST; } // 0x0071DF68

        u8 serial;      // 0x0 BsInsectFieldMgr::ListInsectEntry::serial
        u8 step : 4;    // 0x1 Step
        u8 player : 2;  // the player that shows it
        u8 _unk1_6 : 2;
    };

    // a fish or insect in Insect/InsectFishShowParam.bin (by item::ToInsectFishID)
    struct ShowParam
    {
        nn::math::VEC3_ offset; // 0x00
        f32 scale;              // 0x0C
        s16 rotationY;          // 0x10
        u16 _unk12;
    };

    // the parameters of the showing (Insect/InsectFishShowParam.bin)
    class ShowParamAccess;
    // the parameters of the insects of the field (Insect/InsectFieldParameter.bin; their parts in the globals g_pInsectParam*)
    class InsectFdParamAccess;

    // the fish and insects of the show parameters (while an insect is in the hand: its own table)
    static const u32 SHOW_PARAM_NUM = 107;
    static const u32 INSECT_PARAM_NUM = 83;

    BsShowMgr(); // 0x006DB2EC
    virtual ~BsShowMgr(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Initialize() override; // 0x006DAFF4 slot 0x0C
    oml::framework::Result Finalize() override; // 0x006DB268 slot 0x18
    oml::framework::Result Calc() override; // 0x006DB260 slot 0x24
    oml::framework::Result Draw() override; // 0x006DAFEC slot 0x30

    static BsShowMgr* Get() { return s_pInstance; }

    // the own player wants to show the insect of serial (the first argument, 1, is not used; false: a request still runs)
    static bool RequestInsect(u32 unused, u8 serial); // 0x006D9C98
    // InsectPacket::Step of the request for the insect of serial (STEP_REFUSE: there is none)
    static u8 GetInsectStep(u32 unused, u8 serial); // 0x006D9DBC
    // the item in the hand of a player at position
    static void ShowInHand(const SvFgName* item, const nn::math::VEC3* position, const nn::math::VEC3* scale,
                           u32 player); // 0x006D9DFC
    // the player lets the item go (a fish falls to target; isInsect: the insect of the field is put at position)
    static bool Release(const SvFgName* item, const nn::math::VEC3* position, u32 player, const nn::math::VEC3* target,
                        bool isInsect); // 0x006DA024
    // the position of what the player shows (AcObjectShow::GetShownPosition)
    static const nn::math::VEC3* GetShownPosition(u32 player, u8* value); // 0x006DA210
    // the own player shows an insect of the field
    static bool IsInsectShown(); // 0x006DA24C
    // Insect/InsectFieldParameter.bin (NULL: not loaded)
    static u8* GetInsectFieldParam(); // 0x006DA280
    // GetShowSize of a fish or a sea creature (false: another item)
    static bool GetFishShowSize(f32* width, f32* depth, f32* height, const SvFgName* item); // 0x006DA298
    // the fish or sea creature at position, scaled (BsHandItem)
    static void ShowFish(const SvFgName* item, const nn::math::VEC3* position, const nn::math::VEC3* scale,
                         u32 player); // 0x006DA2E0
    // the insect the player shows is gone
    static void EndInsect(u32 player); // 0x006DA3B4
    // nothing is shown any more (sent by the own player)
    static void Hide(const AcPlayer* player); // 0x006DA544
    static void Hide(u32 player); // 0x006DA54C
    // AcObjectShow::m_State is 3
    static bool IsShowState3(const AcPlayer* player); // 0x006DA5C8
    static bool IsShowState3(u32 player); // 0x006DA5D0
    // the player puts the item away (the flea stays)
    static void End(const SvFgName* item, u32 player); // 0x006DA60C
    // the item shown by another player (PACKET_SHOW)
    static void InitializeFromPacket(netgame::PlayerNo sender, const ShowPacket& packet); // 0x006DA6E0 | libgarden
    // the own player shows the item at position (sent to the others)
    static void Show(const SvFgName& item, const nn::math::VEC3& position); // 0x006DA7FC | libgarden
    // the size of a shown item (width, depth, height; NULL: not wanted); gives its scale
    static f32 GetShowSize(f32* width, f32* depth, f32* height, const SvFgName& item); // 0x006DA988
    // the request to show the insect of the serial (on the stage control decided at once, else sent to it)
    void RequestShowInsect(InsectPacket* packet, u8 serial); // 0x006DAA88
    // the insect is shown by the player of the packet (sent to all)
    void AcceptShowInsect(AcInsectFieldBase* insect, InsectPacket* packet); // 0x006DAB80
    // a received PACKET_SHOW_INSECT
    void OnInsectPacket(u8 sender, const InsectPacket* packet); // 0x006DAC44

    static BsShowMgr* s_pInstance;
    static ShowParamAccess* s_pShowParam;
    static InsectFdParamAccess* s_pInsectFdParam;

    ssys::ma::HeapAllocator m_Allocator;              // 0x014 "BsShowMgr"
    AcObjectShow* m_Shows[netgame::PLAYER_NO_MAX];       // 0x01C one per player
    InsectPacket m_Packet;                            // 0x02C the request of the own player
    u8 _unk2E[2];
    BookParameterAccess* m_pBook;                     // 0x030
    AcInsectFieldBase::Link m_Links[netgame::PLAYER_NO_MAX]; // 0x034 the insects shown by the players
};
ASSERT_OFFSET(BsShowMgr, m_Packet, 0x2C);
ASSERT_OFFSET(BsShowMgr, m_Links, 0x34);
ASSERT_SIZE(BsShowMgr, 0x54);

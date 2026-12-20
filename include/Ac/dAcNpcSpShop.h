#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Ac/dAcNpcSp.h"
#include "shopfollower/dShopFollower.h"


// The base of the shop NPCs (the classes of the modules): the NPC stands at its home unit of the unit map of the shop and
// walks after the player when the player stands at the counter or in the shop area (ShopFollower), it turns to the
// player, and the A button in front of an item of the shop starts the talk about that item (vf_0x174/vf_0x178 with the
// talk recept ShopNpcTalkRecept). (Names are ours.)
// RTTI 11AcNpcSpShop @ 0x008CB220
// vtable 0x008EC60C (vptr 0x008EC614), offset_to_top 0, 100 entries
class AcNpcSpShop : public ::AcNpcSp
{
public:
    class ShopNpcTalkRecept;
    class AcNpcSpShopHioNode;

    // the kinds of the unit map of the shop (GetShopUnitKind / Func3007BC, Other/dShopUnitMap.h; names after their use)
    enum UnitKind : u8 {
        UNIT_KIND_HOME = 1,               // the home unit of the NPC
        UNIT_KIND_HOME_2 = 2,             // the home unit of the gardening shop and of the remake shop
        UNIT_KIND_HOME_3 = 3,             // the home unit of the remake shop when SvTownShopsUnk13428::IsRemakeUnlocked does not hold
        UNIT_KIND_HOME_4 = 4,             // the home unit of PROC_AC_NPC_SP_SHOP_MAMEKICHI in Retail
        UNIT_KIND_HOME_MULTIPLAYER = 5,   // the home unit in the net game
        // the sales places of the shops (src/Other/dShopUnitMap.cpp puts the items there; the numbers 6..37 are places of
        // different shops, meaning of the single numbers unknown)
        UNIT_KIND_UNKNOWN_6 = 6,
        UNIT_KIND_UNKNOWN_7 = 7,
        UNIT_KIND_UNKNOWN_8 = 8,
        UNIT_KIND_UNKNOWN_9 = 9,
        UNIT_KIND_UNKNOWN_10 = 10,
        UNIT_KIND_UNKNOWN_11 = 11,
        UNIT_KIND_UNKNOWN_12 = 12,
        UNIT_KIND_UNKNOWN_13 = 13,
        UNIT_KIND_UNKNOWN_14 = 14,
        UNIT_KIND_UNKNOWN_15 = 15,
        UNIT_KIND_UNKNOWN_16 = 16,
        UNIT_KIND_UNKNOWN_17 = 17,
        UNIT_KIND_UNKNOWN_18 = 18,
        UNIT_KIND_UNKNOWN_19 = 19,
        UNIT_KIND_UNKNOWN_20 = 20,
        UNIT_KIND_UNKNOWN_21 = 21,
        UNIT_KIND_UNKNOWN_22 = 22,
        UNIT_KIND_UNKNOWN_23 = 23,
        UNIT_KIND_UNKNOWN_24 = 24,
        UNIT_KIND_UNKNOWN_25 = 25,
        UNIT_KIND_UNKNOWN_26 = 26,
        UNIT_KIND_UNKNOWN_27 = 27,
        UNIT_KIND_UNKNOWN_28 = 28,
        UNIT_KIND_UNKNOWN_29 = 29,
        UNIT_KIND_UNKNOWN_30 = 30,
        UNIT_KIND_UNKNOWN_31 = 31,
        UNIT_KIND_UNKNOWN_32 = 32,
        UNIT_KIND_UNKNOWN_33 = 33,
        UNIT_KIND_UNKNOWN_34 = 34,
        UNIT_KIND_UNKNOWN_35 = 35,
        UNIT_KIND_UNKNOWN_36 = 36,
        UNIT_KIND_UNKNOWN_37 = 37,
        UNIT_KIND_GRACIE_MANNEQUIN = 38,  // a display mannequin of Gracie (NAME_GRACIE_DISPLAY_MANNEQUIN_1/2)
        UNIT_KIND_REDD = 39,              // an item of Redd
        UNIT_KIND_RETAIL = 40,            // an item of Re-Tail
        UNIT_KIND_COUNTER = 41,           // the item on the counter (PlayerIsOwnSaveValid must hold)
        UNIT_KIND_NOOKS_HOMES = 42,       // an item of Nook's Homes
        UNIT_KIND_MUSEUM_SHOP = 43,       // an item of the museum shop
        UNIT_KIND_LOST_AND_FOUND = 44,    // an item of the lost and found of the police station
        UNIT_KIND_ISLAND_SHOP = 45,       // an item of the shop of the tour desk
        UNIT_KIND_CAMPGROUND = 46,        // an item of the shop of the campground
        UNIT_KIND_FRONT_FORWARD = 47,     // in front of an item: the item is one unit further in z (not at the TourDesk)
        UNIT_KIND_FRONT_FORWARD_LEFT = 48, // in front of an item: one unit to the left and further (not at the TourDesk)
        UNIT_KIND_FRONT_BACK = 49,        // in front of an item at the TourDesk: one unit back in z
        UNIT_KIND_FRONT_BACK_LEFT = 50,   // in front of an item at the TourDesk: one unit to the left and back
        UNIT_KIND_NONE = 51,              // no item to talk about
    };

    // 0x001C0934
    AcNpcSpShop(NpcTalkRecept* recept, NpcModel* model);
    AcNpcSpShop(); // (placeholder for the derived classes that are not decompiled yet)
    // 0x001C0A7C slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x001C09B4 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual ~AcNpcSpShop();
    oml::framework::Result Calc() override; // 0x00605C2C slot 0x24
    // not while the player looks at an item that it could talk about
    bool vf_0x48(DemoActor* actor) override; // 0x0070E2D8 slot 0x48
    void vf_0x50(u8 message, netgame::PlayerNo player) override; // 0x0057BB04 slot 0x50
    const nn::math::VEC3_* vf_0x54() override; // 0x0070DD10 slot 0x54
    const nn::math::VEC3_* vf_0x58() override; // 0x00752DB4 slot 0x58
    void* vf_0x5C() override; // 0x0070D9EC slot 0x5C
    const nn::math::VEC3_* vf_0x60() override; // 0x0070DC60 slot 0x60
    bool StartInitialize() override; // 0x00106C11 slot 0x78
    bool EndInitialize() override; // 0x001BF064 slot 0x80
    bool EndFinalize() override; // 0x001BF310 slot 0x8C
    void vf_0x90(u8 message) override; // 0x00578340 slot 0x90
    void vf_0x11C() override; // 0x006E5080 slot 0x11C
    bool vf_0x148() override; // 0x001BF7E4 slot 0x148
    // whether the NPC walks after the player (not in the net game, not after a screen stage)
    virtual bool vf_0x164(); // 0x0070DA7C slot 0x164
    // whether the NPC has a transition handle (not in the net game)
    virtual bool vf_0x168(); // 0x0070DA64 slot 0x168
    virtual bool vf_0x16C(); // 0x0070DC58 slot 0x16C
    // the transition handle is added to the TransitionMgr (when vf_0x168 holds)
    virtual void vf_0x170(); // 0x001BF408 slot 0x170
    // the item in front of the actor that the NPC talks about: the item, its unit and its price (false: none)
    virtual bool vf_0x174(DemoActor* actor, SvFgName* item, s32* x, s32* z, u32* price); // 0x0070DE08 slot 0x174
    // the item in front of the own player is given to the talk recept (true: the unit has an index)
    virtual bool vf_0x178(); // 0x001C0874 slot 0x178
    virtual bool vf_0x17C(); // 0x0070DDC0 slot 0x17C
    virtual ShopNpcTalkRecept* GetShopRecept() = 0; // slot 0x180
    virtual const ShopNpcTalkRecept* GetShopRecept() const = 0; // slot 0x184
    virtual bool vf_0x188(); // 0x0070DC50 slot 0x188
    // whether the NPC turns to the player
    virtual bool vf_0x18C(); // 0x0070DAC8 slot 0x18C

    // (the modules call these)
    // the NPC walks to the target of GetWalkTarget: true when the player is farther than farDistance or the NPC stands at
    // the target; it turns first when the target is behind it, and walks slowly up to nearDistance (false: on the way)
    bool Func1BF120(f32 nearDistance, f32 farDistance); // 0x001BF120
    // the own player has come into the transition area of the NPC (true once, until the player leaves it again; not
    // during the demo order 14)
    bool Func1BF350(); // 0x001BF350
    // where the NPC walks: next to the unit of the player in the shop area, or back to the home unit (isNewSearch: the
    // path is searched again)
    DECOMP_NOINLINE nn::math::VEC3 GetWalkTarget(bool isNewSearch); // 0x001BF450

    u8 m_1DD4;                           // 0x1DD4 (vf_0x18C)
    u8 m_1DD5;                           // 0x1DD5 (1)
    u8 _1DD6[2];
    nn::math::VEC3 m_WalkTarget;         // 0x1DD8 (Func1BF120)
    s32 m_1DE4;                          // 0x1DE4 (2)
    s8 m_TransitionHandle;               // 0x1DE8 (-1: none)
    bool m_IsPlayerInArea;               // 0x1DE9 (Func1BF350)
    bool m_IsReturning;                  // 0x1DEA the NPC walks back to its home unit
    u8 _1DEB;
    s32 m_HomeX;                         // 0x1DEC the home unit
    s32 m_HomeZ;                         // 0x1DF0
    s32 m_PlayerX;                       // 0x1DF4 the last unit of the player in the shop area (-1: none)
    s32 m_PlayerZ;                       // 0x1DF8
    shopfollower::ShopFollower m_Follower; // 0x1DFC

private:
    // whether the unit column x is outside the area that the NPC walks in (the gardening shop and its neighbour on
    // the ground floor of T&T Emporium share a room; the right part of Retail belongs to PROC_AC_NPC_SP_SHOP_RECYCLE)
    bool IsOutsideArea(s32 x) const;
};
ASSERT_OFFSET(AcNpcSpShop, m_1DD4, 0x1DD4);
ASSERT_OFFSET(AcNpcSpShop, m_WalkTarget, 0x1DD8);
ASSERT_OFFSET(AcNpcSpShop, m_TransitionHandle, 0x1DE8);
ASSERT_OFFSET(AcNpcSpShop, m_HomeX, 0x1DEC);
ASSERT_OFFSET(AcNpcSpShop, m_Follower, 0x1DFC);
ASSERT_SIZE(AcNpcSpShop, 0x3280);

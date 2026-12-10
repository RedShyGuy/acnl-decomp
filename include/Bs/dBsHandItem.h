#pragma once

#include "decomp.h"
#include "Ac/dAcNpcHandle.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBase.h"
#include "Sv/dSvFgName.h"

class AcNpc;
extern const nn::math::VEC3 VEC3_ZERO;

// The items that are handed over between the players and the NPCs: one item per player. An item appears in a hand, moves to
// the hand of the other one and vanishes there (the states of Item). Class name after the RTTI, the rest is ours.
// RTTI 10BsHandItem @ 0x008CAF6C
// vtable 0x008EBD2C (vptr 0x008EBD34), offset_to_top 0, 16 entries
class BsHandItem : public ::Base
{
public:
    static const u32 ITEM_NUM = 4;

    // draws something else instead of the item (the code of the users implements it)
    class Drawer
    {
    public:
        virtual bool Draw(const nn::math::VEC3* position, const nn::math::VEC3* scale) = 0;
    };

    // a vertical plane between the two that hand the item over: the item stays on the side of its owner
    struct Plane
    {
        Plane();
        // between a and b (a little nearer to the camera)
        void Set(const nn::math::VEC3* a, const nn::math::VEC3* b); // 0x002B865C
        // moves position to the plane if it lies on the other side than base
        void Push(nn::math::VEC3* position, const nn::math::VEC3* base) const; // 0x0071DCB0

        nn::math::VEC3 m_Normal; // 0x0
        f32 m_Distance;          // 0xC
    };

    struct Item
    {
        // the states (s_StateFuncs; "NPC" is m_Npc, "NPC2" the second one of StartNpcToNpc)
        enum State : u8
        {
            STATE_PLAYER_APPEAR = 0,    // grows in the hand of the player, then PLAYER_HOLD
            STATE_PLAYER_HOLD = 1,
            STATE_TO_PLAYER = 2,        // moves to the hand of the player, then PLAYER_HOLD
            STATE_PLAYER_VANISH = 3,    // shrinks in the hand of the player, then NONE
            STATE_NPC_APPEAR = 4,       // the same with the NPC
            STATE_NPC_HOLD = 5,
            STATE_NPC_HOLD_NEAR = 6,    // held a little nearer
            STATE_TO_NPC = 7,
            STATE_NPC_VANISH = 8,
            STATE_NPC_MOUTH = 9,        // at the mouth of the NPC, shrinks after a while
            STATE_NPC2_APPEAR = 10,
            STATE_NPC2_HOLD = 11,
            STATE_NPC2_HOLD_NEAR = 12,
            STATE_TO_NPC2 = 13,
            STATE_NPC2_VANISH = 14,
            STATE_NPC2_VANISH_LATE = 15, // shrinks after a while
            STATE_END = 16,
            STATE_FREE = 17,            // stays where it is
            STATE_TO_FREE = 18,         // moves to BsHandItem::m_FreePosition, then FREE
            STATE_NUM = 19,
            STATE_NONE = 19,
        };
        // how the item is held
        enum HoldKind : u8
        {
            HOLD_KIND_FRONT = 0,  // in front of the owner, at the height of the hand
            HOLD_KIND_FISH = 1,   // by the size of the fish or sea creature
            HOLD_KIND_HAND = 2,   // in the left hand
            HOLD_KIND_HAND_3 = 3, // near the left hand (only NPCs)
            HOLD_KIND_BODY = 4,   // in front of the bone "base" (only players)
        };
        // m_Wrap
        enum Wrap : u8
        {
            WRAP_NONE = 0,
            WRAP_PRESENT = 1,         // drawn as SvFgName::NAME_PRESENT
            WRAP_PRESENT_FOR_OTHER = 2, // drawn as SvFgName::NAME_PRESENT_FOR_ANOTHER_VILLAGER_SPRITE
        };
        // m_Side: the side of the player on which a fish is held
        enum Side : u8
        {
            SIDE_NONE = 0,
            SIDE_LEFT = 1,
            SIDE_RIGHT = 2,
        };

        typedef void (Item::*StateFunc)();
        struct StateFuncs
        {
            StateFunc enter;
            StateFunc update;
        };

        Item(); // 0x001CB97C
        ~Item(); // 0x001CBA00

        void SetState(u8 state); // 0x001C9E38
        // the item is gone
        void Reset()
        {
            m_State = STATE_NONE;
            m_Npc.Clear();
            m_Npc2.Clear();
            m_IsPlaced = false;
        }
        void SetScale(f32 scale)
        {
            m_Scale.x = scale;
            m_Scale.y = scale;
            m_Scale.z = scale;
        }

        // the place in front of the NPC / its mouth / the player / the second NPC (distance: a factor; false: no owner)
        bool CalcNpcTarget(nn::math::VEC3* out, f32 distance); // 0x0070E6C4
        bool CalcMouthTarget(nn::math::VEC3* out, f32 distance); // 0x0070E8F0
        bool CalcPlayerTarget(nn::math::VEC3* out); // 0x0070EB3C
        bool CalcNpc2Target(nn::math::VEC3* out, f32 distance); // 0x0070ED2C
        // a step to the target in frames (true: there)
        bool MoveTo(const nn::math::VEC3* target, s32 frames); // 0x001CB6D4
        // the steps of the states: at the mouth / with the player / the second NPC / the NPC
        void MoveMouth(); // 0x001C9E94
        void MovePlayer(); // 0x001C9F5C
        void MoveNpc2(); // 0x001CA1CC
        void MoveNpc(); // 0x001CB7B8
        // into the hand of the NPC / the player / the second NPC (m_Offset shrinks)
        void VanishNpc(); // 0x001CA650
        void VanishPlayer(); // 0x001CA918
        void VanishNpc2(); // 0x001CAA58
        bool Draw(); // 0x001CA3AC
        // the item grows (a little too large first) / shrinks (true: done)
        bool ScaleUp(); // 0x001CA544
        bool ScaleDown(); // 0x001CA87C

        void EnterPlayerAppear(); // 0x001CB06C
        void UpdatePlayerAppear(); // 0x001CB2BC
        void EnterPlayerHold(); // 0x001CABDC
        void UpdatePlayerHold(); // 0x001CA394
        void EnterToPlayer(); // 0x001CAD14
        void UpdateToPlayer(); // 0x001CAE10
        void EnterPlayerVanish(); // 0x001CB3B0
        void UpdatePlayerVanish(); // 0x001CB510
        void EnterNpcAppear(); // 0x001CAC54
        void UpdateNpcAppear(); // 0x001CAD54
        void EnterNpcHold(); // 0x001CA7F4
        void UpdateNpcHold(); // 0x001CA82C
        void EnterNpcHoldNear(); // 0x001CACEC
        void UpdateNpcHoldNear(); // 0x001CADE4
        void EnterToNpc(); // 0x001CA858
        void UpdateToNpc(); // 0x001CA8D0
        void EnterNpcVanish(); // 0x001CAEE4
        void UpdateNpcVanish(); // 0x001CAFD4
        void EnterNpcMouth(); // 0x001CB364
        void UpdateNpcMouth(); // 0x001CB494
        void EnterNpc2Appear(); // 0x001CB210
        void UpdateNpc2Appear(); // 0x001CB2F0
        void EnterNpc2Hold(); // 0x001CABF0
        void UpdateNpc2Hold(); // 0x001CAC28
        void EnterNpc2HoldNear(); // 0x001CB294
        void UpdateNpc2HoldNear(); // 0x001CB338
        void EnterToNpc2(); // 0x001CAD30
        void UpdateToNpc2(); // 0x001CAE44
        void EnterNpc2Vanish(); // 0x001CB438
        void UpdateNpc2Vanish(); // 0x001CB588
        void EnterNpc2VanishLate(); // 0x001CB5F4
        void UpdateNpc2VanishLate(); // 0x001CB650
        void EnterEnd(); // 0x001CAF40
        void UpdateEnd(); // 0x001CB040
        void EnterFree(); // 0x001CACD8
        void UpdateFree(); // 0x001CAD9C
        void EnterToFree(); // 0x001CAE8C
        void UpdateToFree(); // 0x001CAF6C

        static StateFuncs s_StateFuncs[STATE_NUM];

        nn::math::VEC3 m_Position; // 0x00
        nn::math::VEC3 m_Target;   // 0x0C
        nn::math::VEC3 m_Offset;   // 0x18 from the target (vanishing)
        nn::math::VEC3 m_Scale;    // 0x24
        u8 m_State;                // 0x30 State
        u8 m_HoldKind;             // 0x31 HoldKind
        u32 m_Player;              // 0x34 the index of the item = the player
        s32 m_Frame;               // 0x38 of the scaling
        s32 m_MoveFrames;          // 0x3C left until the target
        f32 m_MaxScale;            // 0x40
        AcNpcHandle m_Npc;         // 0x44
        AcNpcHandle m_Npc2;        // 0x4C
        AcNpcHandle m_OwnerNpc;    // 0x54 the item is drawn while it is there
        Plane m_Plane;             // 0x5C
        SvFgName m_Item;           // 0x6C
        u8 m_Wrap;                 // 0x70 Wrap
        u8 m_Side;                 // 0x71 Side
        bool m_IsPlaced;           // 0x72 m_Position is set
        Drawer* m_pDrawer;         // 0x74
    };

    BsHandItem(); // 0x00190198
    virtual ~BsHandItem(); // 0x00190204 slot 0x00
    // 0x001901C8 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x001900C4 slot 0x0C
    oml::framework::Result Finalize() override; // 0x00190138 slot 0x18
    oml::framework::Result Calc() override; // 0x001900D8 slot 0x24
    oml::framework::Result Draw() override; // 0x001900BC slot 0x30

    // (index: the item; the functions give false for another index or if npc is not the NPC of the item)
    bool End(u32 index, AcNpc* npc); // 0x0018FC04
    bool SetState(u32 index, AcNpc* npc, u8 state); // 0x0018FC58
    bool SetWrap(u32 index, AcNpc* npc, u8 wrap); // 0x0018FC94
    bool SetPlane(u32 index, AcNpc* npc, const nn::math::VEC3* a, const nn::math::VEC3* b); // 0x0018FE50
    bool SetHoldKind(u32 index, AcNpc* npc, u8 holdKind); // 0x0018FE98
    bool SetItem(u32 index, AcNpc* npc, const SvFgName* item, u8 wrap); // 0x00190150
    // an item between npc and the player
    bool Start(u32 index, const SvFgName* item, AcNpc* npc, u8 state, f32 scale, u8 holdKind, Drawer* drawer); // 0x0018FCC4
    // an item between two NPCs (owner: Item::m_OwnerNpc, else npc)
    bool StartNpcToNpc(u32 index, const SvFgName* item, AcNpc* npc, AcNpc* npc2, u8 state, f32 scale, u8 holdKind,
                       Drawer* drawer); // 0x0018FEC8
    bool StartNpcToNpc(u32 index, const SvFgName* item, AcNpc* npc, AcNpc* npc2, AcNpc* owner, u8 state, f32 scale, u8 holdKind,
                       Drawer* drawer); // 0x0018FFC0

    // (inline) the state / the second NPC / the position of an item
    u8 GetState(u32 index) const { return index < ITEM_NUM ? m_Items[index].m_State : static_cast<u8>(Item::STATE_NONE); }
    AcNpc* GetNpc2(u32 index) const { return index < ITEM_NUM ? m_Items[index].m_Npc2.GetNpc() : NULL; }
    const nn::math::VEC3* GetPosition(u32 index) const
    {
        return index < ITEM_NUM ? &m_Items[index].m_Position : &VEC3_ZERO;
    }

    static BsHandItem* s_pInstance;

    Item m_Items[ITEM_NUM];        // 0x014
    nn::math::VEC3 m_FreePosition; // 0x1F4 STATE_TO_FREE
    bool m_HasFreePosition;        // 0x200
};
ASSERT_SIZE(BsHandItem::Item, 0x78);
ASSERT_OFFSET(BsHandItem, m_Items, 0x14);
ASSERT_OFFSET(BsHandItem, m_FreePosition, 0x1F4);

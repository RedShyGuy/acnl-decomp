#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"

class Actor;
class AcNpc;
class DemoActor;

// What the head of a NPC looks at: a stack of up to three targets with priorities (a target replaces the top one
// unless the top one has a higher priority; Push keeps the old one below it). Each kind of target has an update that
// turns the head of the model (HumanModel::HeadCtrl::SetTarget). Class name after the RTTI, all other names are ours.
// RTTI 11NpcHeadCtrl @ 0x008CB2F4
// vtable 0x008ECC34 (vptr 0x008ECC3C), offset_to_top 0, 2 entries
class NpcHeadCtrl
{
public:
    // Target::kind (the index of s_UpdateFuncs)
    enum Kind : u8
    {
        KIND_NONE = 0,       // the head does not follow anything
        KIND_MY_PLAYER = 1,  // the own player when it is in view, else *pActorRef
        KIND_POSITION = 2,   // position
        KIND_PLAYER = 3,     // the player when it is in view
        KIND_SWING = 4,      // the head swings from side to side
        KIND_ACTOR = 5,      // pActor
        KIND_ACTOR_REF = 6,  // *pActorRef
        KIND_ACTOR_REF2 = 7, // *pActorRef2
        KIND_NUM = 8,
    };

    // a target (40 bytes)
    struct Target
    {
        // (inline)
        Target();

        u8 kind;              // 0x00 Kind
        u8 priority;          // 0x01
        u8 player;            // 0x02 netgame::PlayerNo (KIND_PLAYER)
        DemoActor* pActor;    // 0x04
        Actor** pActorRef;    // 0x08
        Actor** pActorRef2;   // 0x0C
        nn::math::VEC3 position; // 0x10
        s16 phase;            // 0x1C (KIND_SWING: the angle of the swing; KIND_PLAYER: the player was in view)
        s16 speed;            // 0x1E (KIND_SWING)
        s16 count;            // 0x20 (KIND_SWING: the swings left)
        s16 divisor;          // 0x22
        s16 returnDivisor;    // 0x24
    };

    typedef void (NpcHeadCtrl::*UpdateFunc)();

    static const u32 TARGET_NUM = 3;

    NpcHeadCtrl(); // 0x001CDE44
    virtual ~NpcHeadCtrl(); // 0x001CDEEC slot 0x00
    // 0x001CDEE8 slot 0x04 (deleting dtor)

    // the top target becomes kind (false: it has a higher priority)
    DECOMP_NOINLINE bool Set(u8 kind, u8 priority, s16 divisor, s16 returnDivisor); // 0x001CD214
    bool LookAtActor(u8 priority, DemoActor* actor, s16 divisor, s16 returnDivisor); // 0x001CD434
    bool LookAtPosition(u8 priority, const nn::math::VEC3* position, s16 divisor, s16 returnDivisor); // 0x001CD49C
    // the player that the NPC talks to in a network game, else the own player
    bool LookAtPlayer(u8 priority); // 0x001CD518
    bool Swing(u8 priority, s16 count, s16 speed); // 0x001CDAF4
    bool LookAtActorRef(u8 priority, Actor** actor); // 0x001CDBB4
    bool LookAtNothing(u8 priority); // 0x001CDC24
    bool LookAtMyPlayer(u8 priority); // 0x001CDC4C
    bool LookAtPlayerNo(u8 priority, u8 player, s16 divisor, s16 returnDivisor); // 0x001CDC74
    // a copy of the top target on the stack (the new top one changes, the old one waits below)
    void Push(); // 0x001CDD00
    // the top target is removed (the last one stays; inline)
    void Pop()
    {
        if (static_cast<u32>(m_pEnd - m_pBegin) > 1) {
            m_pEnd--;
        }
    }
    bool Initialize(AcNpc* npc); // 0x001CDDCC
    // the head follows the top target in this frame
    void Update(); // 0x001CDDD8

    // the updates of the kinds
    void UpdateActor(); // 0x001CD2B8
    void UpdatePosition(); // 0x001CD354
    void UpdateActorRef2(); // 0x001CD3B4
    void UpdateSwing(); // 0x001CD5F0
    void UpdateActorRef(); // 0x001CD78C
    void UpdateNone(); // 0x001CD80C
    void UpdateMyPlayer(); // 0x001CD820
    void UpdatePlayer(); // 0x001CD974

    // (inline)
    Target* GetTop() { return &m_pBegin[(m_pEnd - m_pBegin) - 1]; }

    static const UpdateFunc s_UpdateFuncs[KIND_NUM];
    // how far the own player may be (KIND_MY_PLAYER) and the half angle of the view (AcNpcSp reads them from memory)
    static const s16 MY_PLAYER_VIEW_ANGLE;
    static const f32 MY_PLAYER_DISTANCE;

    AcNpc* m_pNpc;                              // 0x04
    Target* m_pBegin;                           // 0x08
    Target* m_pEnd;                             // 0x0C
    u32 m_Capacity;                             // 0x10 TARGET_NUM
    u32 m_Targets[TARGET_NUM * 40 / 4];         // 0x14 the storage of the targets
    u8 m_Unknown8C;                             // 0x8C
};
ASSERT_SIZE(NpcHeadCtrl, 0x90);

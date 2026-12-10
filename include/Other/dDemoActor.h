#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Other/dActor.h"
#include "Other/dListId.h"
#include "Other/dListNodeId.h"

// An actor that the demos (demo::Order) and the other actors find by its id: it is in the list s_List while it lives.
// The flags at +0x64 give a state 0..2 (bits 0 and 1) and two more bits; the reach (m_ReachDistanceSq, m_ReachHeight)
// decides whether another actor is close enough and turned towards it (vf_0x4C). Class name after the RTTI, all other
// names are ours; the slots keep their numbers while their meaning is unknown.
// RTTI 9DemoActor @ 0x008CD778
// vtable 0x008FA5D8 (vptr 0x008FA5E0), offset_to_top 0, 30 entries
class DemoActor : public ::Actor
{
public:
    // the node of the actor in the list of the demo actors; the id finds the actor
    // RTTI N9DemoActor17ListNodeDemoActorE @ 0x008D40D8
    // vtable 0x0090C258 (vptr 0x0090C260), offset_to_top 0, 2 entries
    class ListNodeDemoActor : public ::ListNodeId
    {
    public:
        ListNodeDemoActor() : m_pActor(NULL) {}
        virtual ~ListNodeDemoActor(); // 0x006E5120 slot 0x00
        // 0x006E511C slot 0x04 (deleting dtor)

        DemoActor* m_pActor; // 0x10
    };

    // the flags at +0x64
    enum Flag : u16
    {
        FLAG_STATE_0 = 1 << 0, // GetState: 0
        FLAG_STATE_1 = 1 << 1, // GetState: 1 (neither: 2)
        FLAG_UNKNOWN_2 = 1 << 2,
        FLAG_UNKNOWN_3 = 1 << 3,
    };

    DemoActor(); // 0x006E52F0
    virtual ~DemoActor(); // 0x006E535C slot 0x00 | slot vf_0x00 of oml::framework::Process
    // 0x006E533C slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
    virtual bool CanInitialize() const; // 0x006E5244 slot 0x08 | slot vf_0x08 of oml::framework::Process
    virtual void HandleInitializationResult(oml::framework::Result); // 0x00307C80 slot 0x10 | slot vf_0x10 of oml::framework::Process
    virtual bool CanFinalize() const; // 0x006E528C slot 0x14 | slot vf_0x14 of oml::framework::Process
    virtual u32 vf_0x44(); // 0x00770824 slot 0x44 | virtual slot, introduced by AcStrcCampingCar
    virtual bool vf_0x48(DemoActor* actor); // 0x0077082C slot 0x48 | virtual slot, introduced by DemoActor
    // actor is in reach and turned towards this one (and vf_0x48 agrees)
    virtual bool vf_0x4C(DemoActor* actor); // 0x00770578 slot 0x4C | virtual slot, introduced by AcStrcCampingCar
    virtual void vf_0x50(u8 message, netgame::PlayerNo player); // 0x006E5240 slot 0x50 | virtual slot, introduced by DemoActor
    // (default: vf_0x58)
    virtual const nn::math::VEC3_* vf_0x54(); // 0x007707F8 slot 0x54 | virtual slot, introduced by AcStrcCampingCar
    // the position of the actor for the reach (default: m_Position; NULL: none)
    virtual const nn::math::VEC3_* vf_0x58(); // 0x0077056C slot 0x58 | virtual slot, introduced by DemoActor
    virtual void* vf_0x5C(); // 0x0077055C slot 0x5C | virtual slot, introduced by AcStrcCampingCar
    virtual const nn::math::VEC3_* vf_0x60(); // 0x007707F0 slot 0x60 | virtual slot, introduced by AcStrcCampingCar
    virtual bool vf_0x64(u32 id); // 0x006E5238 slot 0x64 | virtual slot, introduced by AcStrcCampingCar
    virtual bool vf_0x68(u32 value); // 0x006E5050 slot 0x68 | virtual slot, introduced by AcStrcCampingCar
    virtual bool vf_0x6C(); // 0x006E5068 slot 0x6C | virtual slot, introduced by AcStrcCampingCar
    virtual bool vf_0x70(DemoActor* actor); // 0x00770554 slot 0x70 | virtual slot, introduced by AcStrcCampingCar
    virtual bool vf_0x74(); // 0x00770564 slot 0x74 | virtual slot, introduced by AcStrcCampingCar

    DECOMP_EMIT_COPY u32 GetId() const { return m_Node.m_Id; } // 0x00770834
    // (inline copies for the game) the flags
    DECOMP_EMIT_COPY bool IsFlag3() const { return (m_Flags & FLAG_UNKNOWN_3) >> 3; } // 0x007706A8
    DECOMP_EMIT_COPY bool IsFlag2() const { return (m_Flags & FLAG_UNKNOWN_2) >> 2; } // 0x007706B8
    // 0, 1 or 2 by the state flags
    DECOMP_EMIT_COPY u32 GetState() const // 0x00770804
    {
        if (m_Flags & FLAG_STATE_0) {
            return 0;
        }
        return (m_Flags & FLAG_STATE_1) ? 1 : 2;
    }
    // actor is within m_ReachDistanceSq and m_ReachHeight of this one
    DECOMP_EMIT_COPY bool IsInReach(DemoActor* actor) // 0x007706C8
    {
        if (m_ReachDistanceSq == 0.0f) {
            return false;
        }
        const nn::math::VEC3_* other = actor->vf_0x58();
        const nn::math::VEC3_* self = vf_0x58();
        if (other == NULL || self == NULL) {
            return false;
        }
        const f32 dx = other->x - self->x;
        const f32 dy = other->y - self->y;
        const f32 dz = other->z - self->z;
        if (-m_ReachHeight > dy || dy > m_ReachHeight) {
            return false;
        }
        return dx * dx + dz * dz < m_ReachDistanceSq;
    }
    // actor is turned towards this one (its angle to this one minus its rotation within min..max)
    DECOMP_EMIT_COPY bool IsTurnedTo(DemoActor* actor, s16 min, s16 max) // 0x0077077C
    {
        const nn::math::VEC3_* other = actor->vf_0x58();
        const nn::math::VEC3_* self = vf_0x58();
        if (other == NULL || self == NULL) {
            return false;
        }
        const s16 angle = CalcAngleY(other, self).value - actor->m_Rotation.y.value;
        return angle >= min && max >= angle;
    }

    void SetFlag2(); // 0x006E4FFC
    void SetIndex(u32 index); // 0x006E500C
    void ClearFlag2(); // 0x006E5058
    void ClearState(); // 0x006E5070
    void ClearFlag3(); // 0x006E5098
    void SetFlag3(); // 0x006E50A8
    void SetState1(); // 0x006E5204
    // the index without the list (the actor is not in it yet)
    void SetIndexOnly(u32 index); // 0x006E52CC

    // the id of an actor: the index (18 bits) and the process index (oml::framework::Process::m_Index) above it
    static u32 MakeId(u32 processIndex, u32 index); // 0x006E4FEC
    static void ClearList(); // 0x006E4FE0
    // the first other actor that accepts the id (vf_0x64)
    static DemoActor* FindAccepting(u32 id); // 0x006E50B8
    // the nearest actor that has actor in reach (vf_0x4C)
    static DemoActor* FindNearestInReach(DemoActor* actor); // 0x006E5124

    // the list of the living demo actors
    static ListId s_List;

    ListNodeDemoActor m_Node; // 0x48
    f32 m_ReachDistanceSq;    // 0x5C (48 * 48)
    f32 m_ReachHeight;        // 0x60 (14)
    u16 m_Flags;              // 0x64 Flag (UtlBase<DemoActor> keeps its flags behind it at 0x66)
};
ASSERT_SIZE(DemoActor, 0x68);

// the demo actor with the id (NULL: none)
DemoActor* FindDemoActor(u32 id); // 0x006E5218

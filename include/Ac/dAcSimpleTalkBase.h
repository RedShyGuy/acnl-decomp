#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Other/dDemoActor.h"
#include "Utl/dUtlBase.h"

class ObjTalkRecept;

// The base of the objects the player reads or talks to with a talk of their own (signs, boards, plates, the brochure
// ...; class name after the RTTI, all other names are ours): AcSimpleTalk<T> holds the talk (an ObjTalkRecept) as a
// member and hands it to this base. The demo of the talk starts when the player is close enough (vf_0x4C): by default
// within the reach of DemoActor and turned towards the object, or by the modes of m_Flags: both turned towards each
// other (FLAG_FACING), or the player inside a rectangle of units and turned in the direction of the object
// (FLAG_AREA).
// RTTI 16AcSimpleTalkBase @ 0x008CC190
// vtable 0x008F2120 (vptr 0x008F2128), offset_to_top 0, 37 entries
class AcSimpleTalkBase : public ::UtlBase<DemoActor>
{
public:
    // m_Flags
    enum Flag : u8
    {
        FLAG_TALKABLE = 1 << 0, // the object can be talked to (vf_0x48)
        FLAG_FACING = 1 << 1,   // the player and the object face each other (m_Facing)
        FLAG_AREA = 1 << 2,     // the player stands in a rectangle of units (m_Area)
    };

    explicit AcSimpleTalkBase(ObjTalkRecept* recept); // 0x002A8B2C
    virtual ~AcSimpleTalkBase(); // 0x002A8B6C slot 0x00
    // 0x002A8B5C slot 0x04 (deleting dtor)
    // the talk of the frame (ObjTalkRecept::Update)
    oml::framework::Result Calc() override; // 0x002A8A90 slot 0x24
    // FLAG_TALKABLE
    bool vf_0x48(DemoActor* actor) override; // 0x0071D800 slot 0x48
    // actor (the player) is close enough to start the talk (by the modes of m_Flags, see the class)
    bool vf_0x4C(DemoActor* actor) override; // 0x0071D5F0 slot 0x4C
    // the messages of the demo: the talk is told to start (1, 3, 5, 7: ObjTalkRecept::vf_0xFC; 2, 4, 6, 8: it starts
    // at the next frame) or to end (14: EndTalk)
    void vf_0x50(u8 message, netgame::PlayerNo player) override; // 0x002A8AA4 slot 0x50
    void* vf_0x5C() override; // 0x0071D5E0 slot 0x5C
    const nn::math::VEC3_* vf_0x60() override; // 0x0071D7F8 slot 0x60
    bool StartInitialize() override; // 0x002A8A70 slot 0x78
    oml::framework::Result UpdateInitialize() override; // 0x002A8A68 slot 0x7C
    // the index of the demo actor is GetActorIndex
    bool EndInitialize() override; // 0x002A8A3C slot 0x80
    bool StartFinalize() override; // 0x002A8A88 slot 0x84
    oml::framework::Result UpdateFinalize() override; // 0x002A8A80 slot 0x88
    bool EndFinalize() override; // 0x002A8A78 slot 0x8C
    // the index of the demo actor (DemoActor::SetIndexOnly; by default 0)
    virtual u16 GetActorIndex(); // 0x0071D5E8 slot 0x90

    ObjTalkRecept* m_pRecept; // 0x68 the talk (the member of AcSimpleTalk<T>)
    u8 m_Flags;               // 0x6C Flag
    union
    {
        // FLAG_FACING
        struct
        {
            f32 distance; // the reach (DemoActor::m_ReachDistanceSq is its square)
            u16 angle;    // how far the object may be turned away from the player
        } m_Facing;
        // FLAG_AREA: the corners of the rectangle (units)
        struct
        {
            u16 minX;
            u16 minZ;
            u16 maxX;
            u16 maxZ;
        } m_Area;
    }; // 0x70
};
ASSERT_SIZE(AcSimpleTalkBase, 0x78);

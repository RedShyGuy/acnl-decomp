#pragma once

#include "decomp.h"
#include "ssys/ma/dVec3.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgr_NpcForeachFunction.h"

// tests whether a NPC stands at a position (the unit in front of the door a special NPC goes into, see
// nnmfolw::Follower::CanEnterStrc; the constructor is inline there; names are ours)
// RTTI 14CheckEnterStrc @ 0x008CBC94
// vtable 0x008F0248 (vptr 0x008F0250), offset_to_top 0, 1 entries
class CheckEnterStrc : public ::BsNpcMgr::NpcForeachFunction
{
public:
    explicit CheckEnterStrc(const ssys::ma::Vec3& position) : m_Position(position), m_IsFree(true) {}
    // m_IsFree = false if the NPC is closer than half a unit to m_Position
    void Invoke(AcNpc* npc); // 0x00268C20 slot 0x00

    ssys::ma::Vec3 m_Position; // 0x04
    bool m_IsFree;             // 0x10
};
ASSERT_SIZE(CheckEnterStrc, 0x14);

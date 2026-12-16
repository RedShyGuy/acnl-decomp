#pragma once

#include "decomp.h"
#include "Ac/dAcNpcHandle.h"
#include "nn/math/math_Vector3.h"

class Actor;

// How much an insect is scared (a member of AcInsectCommon; the class and all names are ours). Each frame (Update) the
// players and NPCs near the owner raise the fear by how fast they move and how near they are; some actions of a
// player at the unit of the insect, a marked unit or a threat of SetThreat scare it at once (the fear jumps to the
// scared level plus a margin). The fear sinks again when nothing moves near it (the delta is -1 then). The insect is
// scared while the fear is at least the scared level; the threat is the position of what scared it most.
class InsectFear
{
public:
    // what Update looks at (m_Flags; AcInsectCommon::SetupInsect sets FLAG_PLAYER_ACTION_NEAR, FLAG_MARKED_UNIT and
    // FLAG_NPCS)
    enum Flag
    {
        // a player whose AcPlayer::m_Unknown870 has kind 1 or 7 at the unit of the center
        FLAG_PLAYER_ACTION_AT_UNIT = 1 << 0,
        // a player whose AcPlayer::m_Unknown870 has kind 4, 9 or 10 at a position within the radius
        FLAG_PLAYER_ACTION_NEAR = 1 << 1,
        // a player at the unit of the center
        FLAG_PLAYER_AT_UNIT = 1 << 2,
        // the unit of the owner is marked (PlayerStageWork::unitMarks)
        FLAG_MARKED_UNIT = 1 << 3,
        // the NPCs (the one of m_Npc within the radius, then the first ten of BsNpcMgr like the players)
        FLAG_NPCS = 1 << 4,
        // with FLAG_NPCS: an NPC at the unit of the center
        FLAG_NPC_AT_UNIT = 1 << 5,
    };

    // what scared it most (m_ThreatKind)
    enum ThreatKind
    {
        THREAT_NONE = 0,
        THREAT_PLAYER = 1,
        THREAT_NPC = 2,
    };

    DECOMP_NOINLINE InsectFear(); // 0x006B1F40
    DECOMP_NOINLINE ~InsectFear(); // 0x006B1F90

    // the fear of this frame (nothing without an owner)
    void Update(); // 0x006B1870
    // the radius in which the actors scare it, its owner and the levels (the scared level is at least the calm one)
    void Setup(f32 radius, const Actor* owner, s32 calmLevel, s32 scaredLevel); // 0x006B1D54
    // the actor (a player or an NPC) within the radius raises fear (the highest of the frame) by its speed (up to the
    // walking speed of the player -1 .. 0.4, then up to 4 at the running speed) and its nearness (up to twice); true
    // when it is the highest so far: it becomes the threat
    DECOMP_NOINLINE bool CheckActor(const Actor* actor, f32* fear); // 0x006B1D74
    // the units of the FLAG_*_AT_UNIT tests are those of center (else of the owner)
    void SetCenter(const nn::math::VEC3* center); // 0x006B1E94
    // the insect is scared by something at position (the fear at least the scared level plus the margin)
    DECOMP_NOINLINE void SetThreat(const nn::math::VEC3* position, u8 kind); // 0x006B1EB8

    s32 m_CalmLevel;                // 0x00
    s32 m_ScaredLevel;              // 0x04 the insect is scared from this fear on
    f32 m_Fear;                     // 0x08 (0 .. m_ScaredLevel + BsInsectFieldMgr::Func2AC59C)
    f32 m_RadiusSq;                 // 0x0C
    bool m_IsScared;                // 0x10
    u8 m_Flags;                     // 0x11 Flag
    const Actor* m_pOwner;          // 0x14
    bool m_HasCenter;               // 0x18
    nn::math::VEC3 m_Center;        // 0x1C
    nn::math::VEC3 m_ThreatPosition; // 0x28
    f32 m_ThreatDistanceSq;         // 0x34 on x / z (m_RadiusSq while nothing is near)
    u8 m_ThreatKind;                // 0x38 ThreatKind
    bool m_IsThreatSet;             // 0x39 by SetThreat (the kind stays for the next Update)
    AcNpcHandle m_Npc;              // 0x3C an NPC that scares it once (cleared by Update)
};
ASSERT_OFFSET(InsectFear, m_Center, 0x1C);
ASSERT_OFFSET(InsectFear, m_ThreatDistanceSq, 0x34);
ASSERT_OFFSET(InsectFear, m_Npc, 0x3C);
ASSERT_SIZE(InsectFear, 0x44);

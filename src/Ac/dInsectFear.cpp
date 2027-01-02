#include "Ac/dInsectFear.h"
#include "ssys/ma/dVec3.h"
#include "Ac/dAcNpc.h"
#include "Ac/dAcPlayer.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Bs/dBsNpcMgr.h"
#include "Other/dActor.h"
#include "Player/dPlayerApi.h"
#include "Player/dPlayerWork.h"
#include "field/dFdInfo.h"
#include <math.h>

namespace {

// how many NPCs of BsNpcMgr scare it
const u32 FEAR_NPC_NUM = 10;

// the square of the distance on x / z
inline f32 DistanceSqXZ(const nn::math::VEC3_& a, const nn::math::VEC3_& b)
{
    const f32 dx = a.x - b.x;
    const f32 dz = a.z - b.z;
    return dx * dx + dz * dz;
}

} // namespace

// 0x006B1870 (name is ours)
void InsectFear::Update()
{
    if (m_pOwner == NULL) {
        return;
    }

    m_ThreatDistanceSq = m_RadiusSq;
    f32 delta = -1.0f;
    u8 kind = m_IsThreatSet ? m_ThreatKind : static_cast<u8>(THREAT_NONE);
    ssys::ma::Vec3 position(m_pOwner->m_Position);

    if (m_Flags & FLAG_MARKED_UNIT) {
        s32 x, z;
        FdInfo::ToUnit(x, z, position);
        if (g_PlayerWork.stage.IsUnitMarked(x, z)) {
            SetThreat(&position, 0);
            kind = THREAT_PLAYER;
            goto done;
        }
    }

    for (u32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        AcPlayer* player = PlayerGetActorEntry(static_cast<netgame::PlayerNo>(i), false);
        if (player == NULL) {
            continue;
        }
        ssys::ma::Vec3 playerPosition(player->m_Position);

        if (m_Flags & FLAG_PLAYER_ACTION_AT_UNIT) {
            const AcPlayer::Unknown870* action = PlayerGetUnknown870(i);
            if (action != NULL && (action->unknown0 == 1 || action->unknown0 == 7)) {
                s32 actionX, actionZ;
                action->GetUnit(actionX, actionZ);
                s32 x, z;
                FdInfo::ToUnit(x, z, m_HasCenter ? m_Center : position);
                if (actionX == x && actionZ == z) {
                    SetThreat(&playerPosition, 0);
                    kind = THREAT_PLAYER;
                    goto done;
                }
            }
        }
        if (m_Flags & FLAG_PLAYER_ACTION_NEAR) {
            const AcPlayer::Unknown870* action = PlayerGetUnknown870(i);
            if (action != NULL && (action->unknown0 == 9 || action->unknown0 == 10 || action->unknown0 == 4)) {
                ssys::ma::Vec3 actionPosition = action->GetPosition();
                if (m_RadiusSq > DistanceSqXZ(actionPosition, position)) {
                    SetThreat(&actionPosition, 0);
                    kind = THREAT_PLAYER;
                    goto done;
                }
            }
        }
        if (m_Flags & FLAG_PLAYER_AT_UNIT) {
            s32 x, z;
            FdInfo::ToUnit(x, z, m_HasCenter ? m_Center : position);
            s32 playerX, playerZ;
            FdInfo::ToUnit(playerX, playerZ, playerPosition);
            if (x == playerX && z == playerZ) {
                SetThreat(&playerPosition, 0);
                kind = THREAT_PLAYER;
                goto done;
            }
        }
        if (CheckActor(player, &delta)) {
            kind = THREAT_PLAYER;
        }
    }

    if (m_Flags & FLAG_NPCS) {
        BsNpcMgr* mgr = BsNpcMgr::s_pInstance;
        if (mgr != NULL) {
            AcNpc* npc = m_Npc.m_pNpc;
            if (npc != NULL) {
                m_Npc.Clear();
                ssys::ma::Vec3 npcPosition(npc->m_Position);
                if (m_RadiusSq > DistanceSqXZ(npcPosition, position)) {
                    SetThreat(&npcPosition, 0);
                    kind = THREAT_NPC;
                    goto done;
                }
            }
            for (u32 i = 0; i < FEAR_NPC_NUM; i++) {
                AcNpc* other = mgr->m_Npcs.At(i);
                if (other == NULL) {
                    continue;
                }
                if (m_Flags & FLAG_NPC_AT_UNIT) {
                    ssys::ma::Vec3 npcPosition(other->m_Position);
                    s32 x, z;
                    FdInfo::ToUnit(x, z, m_HasCenter ? m_Center : position);
                    s32 npcX, npcZ;
                    FdInfo::ToUnit(npcX, npcZ, npcPosition);
                    if (x == npcX && z == npcZ) {
                        SetThreat(&npcPosition, 0);
                        kind = THREAT_NPC;
                        goto done;
                    }
                }
                if (CheckActor(other, &delta)) {
                    kind = THREAT_NPC;
                }
            }
        }
    }

    m_Fear += delta;

done:
    const f32 scaredLevel = static_cast<f32>(m_ScaredLevel);
    const f32 max = scaredLevel + BsInsectFieldMgr::Func2AC59C();
    f32 fear = 0.0f;
    if (m_Fear >= 0.0f) {
        fear = m_Fear > max ? max : m_Fear;
    }
    m_ThreatKind = kind;
    m_Fear = fear;
    m_IsScared = fear >= scaredLevel;
}

// 0x006B1D54 (name is ours)
void InsectFear::Setup(f32 radius, const Actor* owner, s32 calmLevel, s32 scaredLevel)
{
    m_RadiusSq = radius * radius;
    m_pOwner = owner;
    m_CalmLevel = calmLevel;
    m_ScaredLevel = scaredLevel >= calmLevel ? scaredLevel : calmLevel;
}

// 0x006B1D74 (name is ours)
bool InsectFear::CheckActor(const Actor* actor, f32* fear)
{
    m_IsThreatSet = false;
    const f32 distanceSq = DistanceSqXZ(actor->m_Position, m_pOwner->m_Position);
    if (m_RadiusSq > distanceSq) {
        const f32 speed = actor->m_Speed;
        const f32 walkSpeed = AcPlayer::Func669AA0Entry();
        f32 value;
        if (speed <= walkSpeed) {
            value = (1.4f / walkSpeed) * speed - 1.0f;
        } else {
            f32 runSpeed = AcPlayer::GetStepSoundMaxSpeedEntry();
            const f32 slope = 3.6f / (runSpeed - walkSpeed);
            if (speed <= runSpeed) {
                runSpeed = speed;
            }
            value = (0.4f - slope * walkSpeed + slope * runSpeed) * (2.0f - std::sqrt(distanceSq / m_RadiusSq));
        }
        if (*fear < value) {
            *fear = value;
            m_ThreatPosition = actor->m_Position;
            m_ThreatDistanceSq = distanceSq;
            return true;
        }
    }
    return false;
}

// 0x006B1E94 (name is ours)
void InsectFear::SetCenter(const ssys::ma::Vec3* center)
{
    m_HasCenter = true;
    m_Center = *center;
}

// 0x006B1EB8 (name is ours)
void InsectFear::SetThreat(const ssys::ma::Vec3* position, u8 kind)
{
    const f32 max = BsInsectFieldMgr::Func2AC59C() + static_cast<f32>(m_ScaredLevel);
    m_Fear = m_Fear >= max ? m_Fear : max;
    m_ThreatPosition = *position;
    m_ThreatDistanceSq = DistanceSqXZ(*position, m_pOwner->m_Position);
    m_ThreatKind = kind;
    m_IsScared = true;
    m_IsThreatSet = true;
}

// 0x006B1F40 (name is ours)
InsectFear::InsectFear()
    : m_CalmLevel(-1), m_ScaredLevel(-1), m_Fear(0.0f), m_RadiusSq(0.0f), m_IsScared(false), m_Flags(0), m_pOwner(NULL),
      m_HasCenter(false), m_ThreatDistanceSq(1.0e8f), m_ThreatKind(THREAT_NONE), m_IsThreatSet(false)
{
}

// 0x006B1F90 (name is ours)
InsectFear::~InsectFear()
{
    // (only the members are destroyed)
}

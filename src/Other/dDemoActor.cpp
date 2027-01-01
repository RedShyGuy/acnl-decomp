#include "Other/dDemoActor.h"

namespace {
// the start of the reach (48 * 48 / 14)
const f32 REACH_DISTANCE_SQ = 2304.0f;
const f32 REACH_HEIGHT = 14.0f;
// the angle within which another actor is turned towards this one (60 degrees)
const s16 TURNED_ANGLE = 0x2AAA;
// FindNearestInReach: farther than any actor
const f32 FAR_DISTANCE_SQ = 1000000.0f;
} // namespace

// 0x009AC57C
ListId DemoActor::s_List;
// (constructs s_List)
// 0x007893BC (static initializer)

// 0x006E4FE0 (name is ours)
void DemoActor::ClearList()
{
    s_List.Clear();
}

// 0x006E4FEC (name is ours)
u32 DemoActor::MakeId(u32 processIndex, u32 index)
{
    return (index << 14 >> 14) | (processIndex << 18);
}

// 0x006E4FFC (name is ours)
void DemoActor::SetFlag2()
{
    m_Flags |= FLAG_UNKNOWN_2;
}

// 0x006E500C (name is ours)
void DemoActor::SetIndex(u32 index)
{
    s_List.Erase(&m_Node);
    m_Node.m_Id = (index << 14 >> 14) | (m_Index << 18);
    s_List.Add(&m_Node);
}

// 0x006E5050 slot 0x68 | virtual slot, introduced by AcStrcCampingCar
bool DemoActor::vf_0x68(u32)
{
    return false;
}

// 0x006E5058 (name is ours)
void DemoActor::ClearFlag2()
{
    m_Flags &= ~FLAG_UNKNOWN_2;
}

// 0x006E5068 slot 0x6C | virtual slot, introduced by AcStrcCampingCar
bool DemoActor::vf_0x6C()
{
    return false;
}

// 0x006E5070 (name is ours)
void DemoActor::ClearState()
{
    m_Flags &= ~(FLAG_STATE_0 | FLAG_STATE_1);
}

// 0x006E5098 (name is ours)
void DemoActor::ClearFlag3()
{
    m_Flags &= ~FLAG_UNKNOWN_3;
}

// 0x006E50A8 (name is ours)
void DemoActor::SetFlag3()
{
    m_Flags |= FLAG_UNKNOWN_3;
}

// 0x006E50B8 (name is ours)
DemoActor* DemoActor::FindAccepting(u32 id)
{
    for (ListNodeId* node = static_cast<ListNodeId*>(s_List.GetFirst()); node != NULL;
         node = static_cast<ListNodeId*>(node->m_pNext)) {
        DemoActor* actor = static_cast<ListNodeDemoActor*>(node)->m_pActor;
        if (actor->m_Node.m_Id != id && actor->vf_0x64(id)) {
            return actor;
        }
    }
    return NULL;
}

// 0x006E5120 slot 0x00
// 0x006E511C (deleting dtor)
DemoActor::ListNodeDemoActor::~ListNodeDemoActor()
{
    // empty (in the original too)
}

// 0x006E5124 (name is ours)
DemoActor* DemoActor::FindNearestInReach(DemoActor* actor)
{
    DemoActor* nearest = NULL;
    f32 nearestDistanceSq = FAR_DISTANCE_SQ;
    for (ListNodeId* node = static_cast<ListNodeId*>(s_List.GetFirst()); node != NULL;
         node = static_cast<ListNodeId*>(node->m_pNext)) {
        DemoActor* other = static_cast<ListNodeDemoActor*>(node)->m_pActor;
        if (other == actor || !other->vf_0x4C(actor)) {
            continue;
        }
        const nn::math::VEC3_* from = actor->vf_0x58();
        const nn::math::VEC3_* to = other->vf_0x58();
        f32 distanceSq;
        if (from == NULL || to == NULL) {
            distanceSq = FAR_DISTANCE_SQ;
        } else {
            const f32 dx = from->x - to->x;
            const f32 dz = from->z - to->z;
            distanceSq = dx * dx + dz * dz;
        }
        if (nearest == NULL || nearestDistanceSq > distanceSq) {
            nearestDistanceSq = distanceSq;
            nearest = other;
        }
    }
    return nearest;
}

// 0x006E5204 (name is ours)
void DemoActor::SetState1()
{
    m_Flags = (m_Flags & ~(FLAG_STATE_0 | FLAG_STATE_1)) | FLAG_STATE_1;
}

// 0x006E5218 (name is ours)
DemoActor* FindDemoActor(u32 id)
{
    ListNodeId* node = DemoActor::s_List.Find(id);
    if (node == NULL) {
        return NULL;
    }
    return static_cast<DemoActor::ListNodeDemoActor*>(node)->m_pActor;
}

// 0x006E5238 slot 0x64 | virtual slot, introduced by AcStrcCampingCar
bool DemoActor::vf_0x64(u32)
{
    return false;
}

// 0x006E5240 slot 0x50 | virtual slot, introduced by DemoActor
void DemoActor::vf_0x50(u8, netgame::PlayerNo)
{
    // empty (in the original too)
}

// 0x006E5244 slot 0x08 | slot vf_0x08 of oml::framework::Process
bool DemoActor::CanInitialize() const
{
    if (!Actor::CanInitialize()) {
        return false;
    }
    DemoActor* self = const_cast<DemoActor*>(this);
    self->m_Node.m_Id = 0;
    self->m_Node.m_pActor = self;
    self->m_ReachDistanceSq = REACH_DISTANCE_SQ;
    self->m_ReachHeight = REACH_HEIGHT;
    self->m_Flags = FLAG_STATE_1;
    return true;
}

// 0x006E528C slot 0x14 | slot vf_0x14 of oml::framework::Process
bool DemoActor::CanFinalize() const
{
    if (!Actor::CanFinalize()) {
        return false;
    }
    DemoActor* self = const_cast<DemoActor*>(this);
    if (s_List.Contains(&self->m_Node)) {
        s_List.Erase(&self->m_Node);
    }
    return true;
}

// 0x006E52CC (name is ours)
void DemoActor::SetIndexOnly(u32 index)
{
    m_Node.m_Id = (index << 14 >> 14) | (m_Index << 18);
}

// 0x006E52F0
DemoActor::DemoActor() : m_ReachDistanceSq(0.0f), m_ReachHeight(0.0f), m_Flags(0)
{
}

// 0x006E535C slot 0x00 | slot vf_0x00 of oml::framework::Process
// 0x006E533C (deleting dtor)
DemoActor::~DemoActor()
{
    // (only the bases are destroyed)
}

// 0x00307C80 slot 0x10 | slot vf_0x10 of oml::framework::Process
void DemoActor::HandleInitializationResult(oml::framework::Result result)
{
    if (result == oml::framework::RESULT_SUCCESS) {
        s_List.Add(&m_Node);
    }
    Actor::HandleInitializationResult(result);
}

// 0x0077055C slot 0x5C | virtual slot, introduced by AcStrcCampingCar
void* DemoActor::vf_0x5C()
{
    return NULL;
}

// 0x00770554 slot 0x70 | virtual slot, introduced by AcStrcCampingCar
bool DemoActor::vf_0x70(DemoActor*)
{
    return false;
}

// 0x00770564 slot 0x74 | virtual slot, introduced by AcStrcCampingCar
bool DemoActor::vf_0x74()
{
    return false;
}

// 0x0077056C slot 0x58 | virtual slot, introduced by DemoActor
const nn::math::VEC3_* DemoActor::vf_0x58()
{
    return &m_Position;
}

// 0x00770578 slot 0x4C | virtual slot, introduced by AcStrcCampingCar
bool DemoActor::vf_0x4C(DemoActor* actor)
{
    if (!IsInReach(actor)) {
        return false;
    }
    if (!IsTurnedTo(actor, -TURNED_ANGLE, TURNED_ANGLE)) {
        return false;
    }
    return vf_0x48(actor);
}

// 0x007707F0 slot 0x60 | virtual slot, introduced by AcStrcCampingCar
const nn::math::VEC3_* DemoActor::vf_0x60()
{
    return NULL;
}

// 0x007707F8 slot 0x54 | virtual slot, introduced by AcStrcCampingCar
const nn::math::VEC3_* DemoActor::vf_0x54()
{
    return vf_0x58();
}

// 0x00770824 slot 0x44 | virtual slot, introduced by AcStrcCampingCar
u32 DemoActor::vf_0x44()
{
    return 2;
}

// 0x0077082C slot 0x48 | virtual slot, introduced by DemoActor
bool DemoActor::vf_0x48(DemoActor*)
{
    return false;
}

// 0x00770804
u32 DemoActor::GetState() const
{
    if (m_Flags & FLAG_STATE_0) {
        return 0;
    }
    return (m_Flags & FLAG_STATE_1) ? 1 : 2;
}

// 0x00770834
u32 DemoActor::GetId() const
{
    return m_Node.m_Id;
}

// 0x007706B8
bool DemoActor::IsFlag2() const
{
    return (m_Flags & FLAG_UNKNOWN_2) >> 2;
}

// 0x0077077C
bool DemoActor::IsTurnedTo(DemoActor* actor, s16 min, s16 max)
{
    const nn::math::VEC3_* other = actor->vf_0x58();
    const nn::math::VEC3_* self = vf_0x58();
    if (other == NULL || self == NULL) {
        return false;
    }
    const s16 angle = CalcAngleY(other, self).value - actor->m_Rotation.y.value;
    return angle >= min && max >= angle;
}

// 0x007706C8
bool DemoActor::IsInReach(DemoActor* actor)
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

// 0x007706A8
bool DemoActor::IsFlag3() const
{
    return (m_Flags & FLAG_UNKNOWN_3) >> 3;
}

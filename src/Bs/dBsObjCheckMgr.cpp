#include "Bs/dBsObjCheckMgr.h"
#include "collision/dShape.h"
#include "Other/dObjcBody.h"
#include "Other/dObjcBody_Functor.h"

// 0x00951308 (name is ours)
BsObjCheckMgr* BsObjCheckMgr::s_pInstance;

// 0x00225B98
oml::framework::Result BsObjCheckMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00225BA0
oml::framework::Result BsObjCheckMgr::Initialize()
{
    m_World.Clear();
    m_World.m_pCallback = CheckBodies;
    s_pInstance = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00225BD4
oml::framework::Result BsObjCheckMgr::Calc()
{
    m_World.Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x00225BE8
oml::framework::Result BsObjCheckMgr::Finalize()
{
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00225C00
BsObjCheckMgr::BsObjCheckMgr()
{
    // (only the members are constructed)
}

// 0x00225C44
// 0x00225C20 (deleting dtor)
BsObjCheckMgr::~BsObjCheckMgr()
{
    // (only the members are destroyed)
}

namespace {
// how far a body of a push kind (row) is pushed by a body of a push kind (column) in the depth of their contact
// (names are ours; kind 4 is never pushed and pushes the others fully)
// 0x00951310
f32 s_PushRatios[5][5] = {
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.5f, 0.4f, 0.2f, 1.0f},
    {0.0f, 0.6f, 0.5f, 0.3f, 1.0f},
    {0.0f, 0.8f, 0.7f, 0.5f, 1.0f},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};

// the other body touched the body: its groups are noted, the functor of the body is called
DECOMP_ALWAYS_INLINE void Touch(ObjcBody* body, ObjcBody* other)
{
    body->m_TouchedGroups |= other->m_Group;
    if (body->m_pFunctor != NULL) {
        body->m_pFunctor->Invoke(other);
    }
}

// the push of the body grows to include x, z
DECOMP_ALWAYS_INLINE void AddPush(ObjcBody* body, f32 x, f32 z)
{
    body->m_ContactNum++;
    if (body->m_BoundsMin.x >= x) {
        body->m_BoundsMin.x = x;
    }
    if (body->m_BoundsMin.z >= z) {
        body->m_BoundsMin.z = z;
    }
    if (body->m_BoundsMax.x <= x) {
        body->m_BoundsMax.x = x;
    }
    if (body->m_BoundsMax.z <= z) {
        body->m_BoundsMax.z = z;
    }
}
} // namespace

// 0x0016F18C (name is ours)
void CheckBodies(collision::World::Body* bodyA, collision::World::Body* bodyB)
{
    ObjcBody* a = static_cast<ObjcBody*>(bodyA);
    ObjcBody* b = static_cast<ObjcBody*>(bodyB);
    collision::Contact contacts[10];
    if (collision::Collide(contacts, sizeof(contacts), a->m_pShape, b->m_pShape) <= 0) {
        return;
    }
    const f32 x = contacts[0].normal.x * contacts[0].depth;
    const f32 z = contacts[0].normal.z * contacts[0].depth;
    f32 ratioA = s_PushRatios[a->m_PushKind][b->m_PushKind];
    f32 ratioB = s_PushRatios[b->m_PushKind][a->m_PushKind];
    if (b->m_PushKind != 0) {
        Touch(a, b);
    }
    if (a->m_PushKind != 0) {
        Touch(b, a);
    }
    if (a->m_PushKind == 0 && b->m_PushKind == 0) {
        Touch(a, b);
        Touch(b, a);
        ratioA = 0.0f;
        ratioB = 0.0f;
    }
    AddPush(a, x * ratioA, z * ratioA);
    AddPush(b, -(ratioB * x), -(ratioB * z));
}

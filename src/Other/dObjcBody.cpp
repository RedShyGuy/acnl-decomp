#include "Other/dObjcBody.h"
#include "Bs/dBsObjCheckMgr.h"
#include "collision/dCylinder.h"
#include "Other/dActor.h"
#include <float.h>

// 0x006AD3B8 (name is ours)
void ObjcBody::SetUnknown34(u32 value)
{
    m_Unknown34 = value;
}

// 0x006AD3C0 (name is ours)
void ObjcBody::ResetBounds()
{
    m_ContactNum = 0;
    m_BoundsMin.x = FLT_MAX;
    m_BoundsMin.z = FLT_MAX;
    m_BoundsMin.y = 0.0f;
    m_BoundsMax.x = -FLT_MAX;
    m_BoundsMax.z = -FLT_MAX;
    m_BoundsMax.y = 0.0f;
}

// 0x006AD428 (name is ours)
void ObjcBody::Update()
{
    if (m_pShape == NULL) {
        return;
    }
    m_ContactNum = 0;
    m_TouchedGroups = 0;
    m_BoundsMin.x = FLT_MAX;
    m_BoundsMin.z = FLT_MAX;
    m_BoundsMin.y = 0.0f;
    m_BoundsMax.x = -FLT_MAX;
    m_BoundsMax.z = -FLT_MAX;
    m_BoundsMax.y = 0.0f;
    if (m_pShape->m_Kind == collision::Shape::KIND_CYLINDER && m_pActor != NULL) {
        static_cast<collision::Cylinder*>(m_pShape)->m_Center = m_pActor->m_Position;
    }
    BsObjCheckMgr* mgr = BsObjCheckMgr::s_pInstance;
    if (mgr != NULL && !mgr->m_World.IsFull()) {
        mgr->m_World.Add(this);
    }
}

// 0x006AD4E8 (name is ours)
void ObjcBody::Initialize(collision::Shape* shape, u32 group, u32 mask, u32 pushKind, Actor* actor, Functor* functor)
{
    Set(shape, group, mask);
    m_PushKind = pushKind;
    m_pActor = actor;
    m_ContactNum = 0;
    m_pFunctor = functor;
    m_BoundsMin.x = FLT_MAX;
    m_BoundsMin.z = FLT_MAX;
    m_BoundsMin.y = 0.0f;
    m_BoundsMax.x = -FLT_MAX;
    m_BoundsMax.z = -FLT_MAX;
    m_BoundsMax.y = 0.0f;
    m_TouchedGroups = 0;
}

// 0x006AD550 (name is ours)
ObjcBody::ObjcBody() : m_pActor(NULL), m_ContactNum(0), m_TouchedGroups(0), m_Unknown34(0), m_pFunctor(NULL), m_PushKind(0)
{
}

// 0x006AD594 slot 0x00
// 0x006AD584 (deleting dtor)
ObjcBody::~ObjcBody()
{
    // (only the base is destroyed)
}

// 0x00767C84 (name is ours)
bool ObjcBody::IsTouching(u32 mask) const
{
    return (m_TouchedGroups & mask) != 0;
}

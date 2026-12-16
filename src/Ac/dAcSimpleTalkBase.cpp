#include "Ac/dAcSimpleTalkBase.h"
#include "field/dFdInfo.h"
#include "Other/dObjTalkRecept.h"

namespace {
// how far the player may be turned away from the object
const s16 TURNED_ANGLE = 0x2AAA;
} // namespace

// 0x002A8B2C
AcSimpleTalkBase::AcSimpleTalkBase(ObjTalkRecept* recept) : m_pRecept(recept), m_Flags(FLAG_TALKABLE)
{
}

// 0x002A8B6C slot 0x00
// 0x002A8B5C (deleting dtor)
AcSimpleTalkBase::~AcSimpleTalkBase()
{
    // empty (in the original too)
}

// 0x002A8A90 slot 0x24
oml::framework::Result AcSimpleTalkBase::Calc()
{
    m_pRecept->Update();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0071D800 slot 0x48
bool AcSimpleTalkBase::vf_0x48(DemoActor*)
{
    return m_Flags & FLAG_TALKABLE;
}

// 0x0071D5F0 slot 0x4C
bool AcSimpleTalkBase::vf_0x4C(DemoActor* actor)
{
    if (m_Flags & FLAG_FACING) {
        if (!IsInReach(actor)) {
            return false;
        }
        const nn::math::VEC3_* other = actor->vf_0x58();
        const nn::math::VEC3_* self = vf_0x58();
        if (other == NULL || self == NULL) {
            return false;
        }
        const s16 angle = CalcAngleY(other, self).value;
        s16 otherTurn = static_cast<s16>(angle - actor->m_Rotation.y.value);
        s16 selfTurn = static_cast<s16>(static_cast<s16>(angle + 0x8000) - m_Rotation.y.value);
        if (otherTurn < 0) {
            otherTurn = -otherTurn;
        }
        if (selfTurn < 0) {
            selfTurn = -selfTurn;
        }
        if (otherTurn > TURNED_ANGLE || selfTurn > m_Facing.angle) {
            return false;
        }
        return vf_0x48(actor);
    }
    if (m_Flags & FLAG_AREA) {
        if (!IsTurnedTo(actor, -TURNED_ANGLE, TURNED_ANGLE)) {
            return false;
        }
        const nn::math::VEC3_* position = actor->vf_0x58();
        if (position == NULL) {
            return false;
        }
        nn::math::VEC3 min;
        nn::math::VEC3 max;
        FdInfo::ToCenterWorld(&min, m_Area.minX, m_Area.minZ);
        FdInfo::ToCenterWorld(&max, m_Area.maxX, m_Area.maxZ);
        min.x -= FdInfo::UNIT_WORLD_SIZE_HALF_XF;
        min.z -= FdInfo::UNIT_WORLD_SIZE_HALF_XF;
        max.x += FdInfo::UNIT_WORLD_SIZE_HALF_XF;
        max.z += FdInfo::UNIT_WORLD_SIZE_HALF_XF;
        if (min.x > position->x || max.x < position->x || min.z > position->z || max.z < position->z) {
            return false;
        }
        return vf_0x48(actor);
    }
    return DemoActor::vf_0x4C(actor);
}

// 0x002A8AA4 slot 0x50
void AcSimpleTalkBase::vf_0x50(u8 message, netgame::PlayerNo)
{
    switch (message) {
    case 1:
    case 3:
    case 5:
    case 7:
        m_pRecept->vf_0xFC();
        break;
    case 2:
    case 4:
    case 6:
    case 8:
        m_pRecept->m_Flags.On(ObjTalkRecept::FLAG_TALKING);
        m_pRecept->m_Flags.On(ObjTalkRecept::FLAG_START);
        break;
    case 14:
        m_pRecept->EndTalk();
        break;
    }
}

// 0x0071D5E0 slot 0x5C
void* AcSimpleTalkBase::vf_0x5C()
{
    return NULL;
}

// 0x0071D7F8 slot 0x60
const nn::math::VEC3_* AcSimpleTalkBase::vf_0x60()
{
    return NULL;
}

// 0x002A8A70 slot 0x78
bool AcSimpleTalkBase::StartInitialize()
{
    return true;
}

// 0x002A8A68 slot 0x7C
oml::framework::Result AcSimpleTalkBase::UpdateInitialize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x002A8A3C slot 0x80
bool AcSimpleTalkBase::EndInitialize()
{
    SetIndexOnly(GetActorIndex());
    return true;
}

// 0x002A8A88 slot 0x84
bool AcSimpleTalkBase::StartFinalize()
{
    return true;
}

// 0x002A8A80 slot 0x88
oml::framework::Result AcSimpleTalkBase::UpdateFinalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x002A8A78 slot 0x8C
bool AcSimpleTalkBase::EndFinalize()
{
    return true;
}

// 0x0071D5E8 slot 0x90
u16 AcSimpleTalkBase::GetActorIndex()
{
    return 0;
}

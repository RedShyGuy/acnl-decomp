#include "Ac/dAcBrochure.h"
#include "Ac/dAcSimpleTalkBase.h"
#include "field/dFdInfo.h"
#include "Other/dProcMgr.h"

namespace {
// the reach of the message actor in units
const f32 MESSAGE_REACH_UNITS = 1.5f;
// how far the message actor may be turned away from the player
const u16 MESSAGE_FACING_ANGLE = 0x2000;
} // namespace

// 0x006E5358 slot 0x00
// 0x00313B14 (deleting dtor)
AcBrochure::~AcBrochure()
{
    // empty (in the original too)
}

// 0x00189FB8 slot 0x08
bool AcBrochure::CanInitialize() const
{
    AcBrochure* self = const_cast<AcBrochure*>(this);
    DemoActor::CanInitialize();
    self->ClearState();
    self->SetIndexOnly(m_Arg);
    return true;
}

// 0x00189F18 slot 0x10
void AcBrochure::HandleInitializationResult(oml::framework::Result)
{
    const f32 reach = FdInfo::UNIT_WORLD_SIZE_XF * MESSAGE_REACH_UNITS;
    math::Angle16Vec3 rotation;
    rotation.x.value = 0;
    rotation.y.value = 0;
    rotation.z.value = 0;
    AcSimpleTalkBase* message =
        static_cast<AcSimpleTalkBase*>(Actor::Create(PROC_AC_BROCHURE_MSG, this, 0, &m_Position, &rotation));
    if (message != NULL) {
        message->m_Flags = (message->m_Flags | AcSimpleTalkBase::FLAG_FACING) & ~AcSimpleTalkBase::FLAG_AREA;
        message->m_Facing.distance = reach;
        message->m_Facing.angle = MESSAGE_FACING_ANGLE;
        message->m_ReachDistanceSq = reach * reach;
    }
}

// 0x00189FB0 slot 0x24
oml::framework::Result AcBrochure::Calc()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x00189FA8 slot 0x30
oml::framework::Result AcBrochure::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x0070B278 slot 0x48
bool AcBrochure::vf_0x48(DemoActor*)
{
    return false;
}

// 0x007EBC90
template oml::framework::Process* oml::framework::Process::Create<AcBrochure>();

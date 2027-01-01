#include "Other/dCheckEnterStrc.h"
#include "ssys/ma/dVec3.h"
#include "Ac/dAcNpc.h"
#include "field/dFdInfo.h"
#include "sead/seadMathCalcCommon.h"
#include <math.h>

// 0x00268C20 slot 0x00
void CheckEnterStrc::Invoke(AcNpc* npc)
{
    ssys::ma::Vec3 diff;
    sead::Vector3CalcCtr<f32>::sub(diff, *reinterpret_cast<const ssys::ma::Vec3*>(&npc->m_Position), m_Position);
    if (std::sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) < FdInfo::UNIT_WORLD_SIZE_HALF_XF) {
        m_IsFree = false;
    }
}

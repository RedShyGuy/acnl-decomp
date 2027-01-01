// A test of a unit of a block for BkUnitSearchCandCb (the callback of the game code at 0x004DC5CC; what the units are
// for is open). Names are ours.
#include "Bs/dBsNpcMgrExtern.h"
#include "ssys/ma/dVec3.h"
#include "field/dFdInfo.h"
#include "field/dFieldAttribute.h"
#include "field/dFieldMath.h"
#include "field/field_Extern.h"
#include "Other/dToolBankExtern.h"
#include "field/dStrcMap.h"

namespace {
// the test position is so many quarter units south of the unit
const f32 FLOW_TEST_OFFSET_UNITS = 5.0f;
} // namespace

// 0x0016FEEC (name is ours)
bool Func16FEEC(s32 blockX, s32 blockZ, s32 unitX, s32 unitZ, u32 /* arg */)
{
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, blockX, blockZ, unitX, unitZ);
    const bool hasFlag08 = HasAttributeFlag08At(x, z, FIELD_NAME_CURRENT);
    if (!(Func51FDB8(x, z, true, true) & hasFlag08)) {
        return false;
    }
    if (GetTownStructureAt(x, z) == STRUCTURE_ISLAND_STORAGE_BIN) {
        return false;
    }
    const f32 height = FdInfo::GetUnitHeight(x, z - 2, FIELD_NAME_CURRENT);
    if (!((Func6FA0C4() + GetWaterSurfaceHeight()) * 0.5f > height)) {
        return false;
    }
    ssys::ma::Vec3 position;
    FdInfo::ToCenterWorld(&position, x, z);
    position.z += FdInfo::UNIT_WORLD_SIZE_XF * FLOW_TEST_OFFSET_UNITS * 0.25f;
    return GetAttribute95E83FAt(position, FIELD_NAME_CURRENT) != FIELD_FLOW_NONE;
}

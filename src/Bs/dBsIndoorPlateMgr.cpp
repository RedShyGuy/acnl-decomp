#include "Bs/dBsIndoorPlateMgr.h"
#include "ssys/ma/dVec3.h"
#include "Ac/dAcSimpleTalkBase.h"
#include "Bs/dBsIndoorPlateMgrExtern.h"
#include "Ac/dAcVersatileFlow.h"
#include "Ac/dAcVersatilePlate.h"
#include "Bs/dBsShadowExtern.h"
#include "event/event_Api.h"
#include "field/dFdInfo.h"
#include "Other/dActor.h"
#include "Other/dDemoActor.h"
#include "Other/dProcMgr.h"
#include "script/dNpcObjCommonLabel.h"
#include "script/dSysDoorLabel.h"
#include "Sound/sound_Extern.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"

// (the rotations are set by the static initializer 0x0079BB4C in the original, the rest is constant)
// 0x00950504
BsIndoorPlateMgr::Sign BsIndoorPlateMgr::s_MuseumSigns[1] = {
    {{304.0f, 0.0f, 208.0f}, math::Angle16(0xE000), "SYS_Door", SYS_DOOR_MUSEUM_SECOND_FLOOR_SIGN},
};
// 0x0095051C
BsIndoorPlateMgr::Sign BsIndoorPlateMgr::s_StationSigns[1] = {
    {{352.0f, 32.0f, 352.0f}, math::Angle16(0), "OBJ_Station_Board", 0},
};

namespace {

// the talk range of the signs in units
const f32 TALK_RANGE_UNITS = 1.5f;
// how far the signs may be turned away from the player (AcSimpleTalkBase::m_Facing)
const u16 SIGN_FACING_ANGLE = 0x2000;
// SvMuseumShop::unlockState while the second floor of the museum is open (the sign shows the way there)
const u8 MUSEUM_SHOP_STATE_OPEN = 1;

// a sign actor at a position, turned around y
inline AcSimpleTalkBase* CreateSign(ProcName proc, BsIndoorPlateMgr* parent, const nn::math::VEC3_& at,
                                           math::Angle16 rotationY, f32 range, f32 rangeSquare)
{
    ssys::ma::Vec3 position;
    position.x = at.x;
    position.y = at.y;
    position.z = at.z;
    math::Angle16Vec3 rotation;
    rotation.x.value = 0;
    rotation.y = rotationY;
    rotation.z.value = 0;
    AcSimpleTalkBase* sign = static_cast<AcSimpleTalkBase*>(Actor::Create(proc, parent, 0, &position, &rotation));
    if (sign != NULL) {
        sign->m_Flags = (sign->m_Flags | AcSimpleTalkBase::FLAG_FACING) & ~AcSimpleTalkBase::FLAG_AREA;
        sign->m_Facing.distance = range;
        sign->m_Facing.angle = SIGN_FACING_ANGLE;
        sign->m_ReachDistanceSq = rangeSquare;
        sign->ClearState();
    }
    return sign;
}

// the rooms with a floor guide (T.I.Y. and the T&T Emporium; their locators are in the room model)
inline bool IsStoreRoom(stage::Name stage)
{
    return stage == stage::NAME_DEPARTMENT_STORE_1F || stage == stage::NAME_DEPARTMENT_STORE_2F ||
           stage == stage::NAME_HOME_CENTER;
}

} // namespace

// 0x002AA6E4
bool BsIndoorPlateMgr::EndInitialize()
{
    const stage::Name stage = stage::GetCurrent();
    const f32 range = FdInfo::UNIT_WORLD_SIZE_XF * TALK_RANGE_UNITS;
    const f32 rangeSquare = range * range;
    if (stage == stage::NAME_MUSEUM_ENTRANCE) {
        const u8* state = &GetGardenPlus()->data.townData.shops.museumShop.unlockState;
        if (state != NULL && *state == MUSEUM_SHOP_STATE_OPEN) {
            for (u32 i = 0; i < sizeof(s_MuseumSigns) / sizeof(s_MuseumSigns[0]); i++) {
                const Sign& sign = s_MuseumSigns[i];
                AcSimpleTalkBase* plate = CreateSign(PROC_AC_VERSATILE_PLATE, this, sign.position, sign.rotationY, range,
                                              rangeSquare);
                if (plate != NULL) {
                    static_cast<AcVersatilePlate*>(plate)->SetMessage(sign.file, sign.number);
                }
            }
        }
    }
    if (IsStoreRoom(stage)) {
        void* view = Func285104();
        if (view != NULL) {
            IndoorLocator locator;
            locator.rotation.x.value = 0;
            locator.rotation.y.value = 0;
            locator.rotation.z.value = 0;
            if (Func1500E8(view, &locator, "set_floor_guide")) {
                AcSimpleTalkBase* plate = CreateSign(PROC_AC_VERSATILE_PLATE, this, locator.position, locator.rotation.y,
                                              range, rangeSquare);
                if (plate != NULL) {
                    static_cast<AcVersatilePlate*>(plate)->SetMessage("NPC_Obj_Common",
                                                                          NPC_OBJ_COMMON_DEPARTMENT_STORE_FLOOR_GUIDE);
                }
            }
            // (the sign of Leif at the fence of his garden corner)
            if (GetGardenPlus()->data.townData.townFlags.unk_0xA_6 &&
                Func1500E8(view, &locator, "set_fence")) {
                AcSimpleTalkBase* plate = CreateSign(PROC_AC_VERSATILE_PLATE, this, locator.position, locator.rotation.y,
                                              range, rangeSquare);
                if (plate != NULL) {
                    const u32 number = Func3189EC() == event::EVENT_ID_WEEDING_DAY ? SYS_DOOR_GARDEN_CORNER_CLOSED_EVENT
                                                                                    : SYS_DOOR_LEIF_OUT;
                    static_cast<AcVersatilePlate*>(plate)->SetMessage("SYS_Door", number);
                }
            }
        }
    }
    if (stage::IsKind(stage::KIND_TRAIN_STATION_ENVIRONMENT, stage::GetCurrent())) {
        for (u32 i = 0; i < sizeof(s_StationSigns) / sizeof(s_StationSigns[0]); i++) {
            const Sign& sign = s_StationSigns[i];
            AcSimpleTalkBase* board = CreateSign(PROC_AC_VERSATILE_FLOW, this, sign.position, sign.rotationY, range,
                                          rangeSquare);
            if (board != NULL) {
                static_cast<AcVersatileFlow*>(board)->SetFlow(sign.file);
            }
        }
    }
    return true;
}

// 0x002AAAB8
oml::framework::Result BsIndoorPlateMgr::UpdateInitialize()
{
    // (in the stores the room model of ModuleIndoor must be there)
    if (IsStoreRoom(stage::GetCurrent()) && Func285104() == NULL) {
        return oml::framework::RESULT_RETRY;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AAAE8
bool BsIndoorPlateMgr::StartInitialize()
{
    return true;
}

// 0x002AAAF0
bool BsIndoorPlateMgr::EndFinalize()
{
    return true;
}

// 0x002AAAF8
oml::framework::Result BsIndoorPlateMgr::UpdateFinalize()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AAB00
bool BsIndoorPlateMgr::StartFinalize()
{
    return true;
}

// 0x002AAB08
oml::framework::Result BsIndoorPlateMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AAB10
oml::framework::Result BsIndoorPlateMgr::Calc()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x002AAB18
BsIndoorPlateMgr::BsIndoorPlateMgr()
{
    // (only the base is constructed)
}

// 0x002AAB48
// 0x002AAB38 (deleting dtor)
BsIndoorPlateMgr::~BsIndoorPlateMgr()
{
    // (only the base is destroyed)
}

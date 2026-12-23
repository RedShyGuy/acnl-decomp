#include "Ac/dAcFtrBed.h"
#include "ftr/dFtrApi.h"
#include <math.h>
#include <stdlib.h>
#include "Ac/dAcFtrExtern.h"
#include "Ac/dAcPlayer.h"
#include "Audio/dAudioObjFurnitureBase.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Item/item_Api.h"
#include "Player/dPlayerApi.h"
#include "Player/player_Extern.h"
#include "Sound/dSoundLabel.h"
#include "Sv/dSvFgName.h"
#include "fgobj/fgobj_Extern.h"
#include "field/dFdInfo.h"
#include "field/dFieldAttribute.h"
#include "field/dFieldTypes.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include <float.h>

// (the object of ModuleDream for the invisible bed and couch of the Dream Suite; only the module sets it)
// 0x0094EDE8
void* g_pUnknown94EDE8;

// 0x007F3368
template oml::framework::Process* oml::framework::Process::Create<AcFtrBed>();

// 0x00631668
void AcFtrBed::UpdateLieDown()
{
    bool isWaiting = false;
    ftr::Touch::Entry* entry = ftr::g_Touch.Find(this);
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (Func5C4854() == 0.0f || entry == NULL || player == NULL) {
        m_LieDownWait = 0;
        return;
    }
    if (!ftr::CanSitOnFg()) {
        // otherwise only the furniture of kind 1 in the auto camp
        if (!stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent()) ||
            GetItem()->GetKind() != item::KIND_CLEAR_FTR) {
            m_LieDownWait = 0;
            return;
        }
    }
    if (entry->side != ftr::Touch::SIDE_BACK && entry->side != ftr::Touch::SIDE_FRONT) {
        m_LieDownWait = 0;
        return;
    }
    const FtrUnitList::Unit unit = GetNearAccessUnit(static_cast<const nn::math::VEC3*>(&player->m_Position));
    if (!IsUnitStandable(unit.x, unit.z)) {
        m_LieDownWait = 0;
        return;
    }

    // the player has to move against the bed
    const nn::math::VEC3 delta(entry->playerPosition.x - entry->position.x,
                               entry->playerPosition.y - entry->position.y,
                               entry->playerPosition.z - entry->position.z);
    if (std::sqrt(delta.x * delta.x + delta.z * delta.z) <= FdInfo::UNIT_WORLD_SIZE_XF * 0.01f) {
        m_LieDownWait = 0;
        return;
    }
    nn::math::VEC3 offset(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_ZF);
    ssys::ma::RotateY(&offset, math::Angle16::Make(static_cast<u16>(entry->angle)));
    const nn::math::VEC3 position(entry->edge.x + offset.x, 0.0f, entry->edge.z + offset.z);
    if (!IsFreeOfActors(&position, true)) {
        m_LieDownWait = 0;
        return;
    }
    if (m_LieDownWait < LIE_DOWN_WAIT_FRAMES) {
        m_LieDownWait++;
        isWaiting = true;
    }
    if (m_LieDownWait >= LIE_DOWN_WAIT_FRAMES) {
        const bool isFromBack = entry->side == ftr::Touch::SIDE_BACK;
        const SvFgName item(*GetItem());
        const nn::math::VEC3* bed = static_cast<const nn::math::VEC3*>(&entry->edge);
        if (item.IsName(SvFgName::NAME_DREAM_SUITE_BED_INVISIBLE)) {
            if (g_pUnknown94EDE8 != NULL) {
                Func150298(g_pUnknown94EDE8, bed, math::Angle16::Make(static_cast<u16>(entry->angle)), isFromBack);
            }
        } else if (item.IsName(SvFgName::NAME_DREAM_SUITE_COUCH_INVISIBLE)) {
            if (g_pUnknown94EDE8 != NULL) {
                Func1502A0(g_pUnknown94EDE8, bed, math::Angle16::Make(static_cast<u16>(entry->angle)), isFromBack);
            }
        } else {
            PlayerStartFtrBedLiedownPrepare(bed, math::Angle16::Make(static_cast<u16>(entry->angle)), isFromBack);
        }
        m_LieDownWait = 0;
    }
    if (isWaiting) {
        return;
    }
    m_LieDownWait = 0;
}

// 0x0063191C slot 0xB8
bool AcFtrBed::OnCalc()
{
    if (IsPreviewPlace()) {
        m_IsAnimKept = true;
        UpdateAnims(31, -10.0f);
    } else if (GetItem()->IsName(SvFgName::NAME_HUNTERS_CART)) {
        UpdateAnims(31, -10.0f);
    } else if (m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2 && !m_IsAnimKept &&
               GetFtrKind() == FTR_KIND_BED_36) {
        PlayAnim(0, 1, 0, 1.0f, 31);
    }
    UpdateLieDown();
    m_IsAnimKept = false;
    return true;
}

// 0x006319F8 slot 0xF8
bool AcFtrBed::PlayMoveSound(bool isPush)
{
    const SvFgName item(*GetItem());
    if (m_pAudio == NULL) {
        return false;
    }
    if (item.IsName(SvFgName::NAME_HOSPITAL_BED) || item.IsName(SvFgName::NAME_MODERN_HOSPITAL_BED) ||
        item.IsName(SvFgName::NAME_STRETCHER)) {
        // the beds with rollers
        m_pAudio->StartSound(SE_FUR_ROLLER);
        return true;
    }
    if (m_pAudio == NULL || !GetItem()->IsName(SvFgName::NAME_HUNTERS_CART)) {
        return false;
    }
    // the cart rolls forward or back after the side the player pushes or pulls from
    const ftr::Touch::Entry* entry = ftr::g_Touch.Find(this);
    if (entry == NULL) {
        return false;
    }
    const u8 kind = entry->side;
    if (kind == ftr::Touch::SIDE_LEFT) {
        if (isPush) {
            PlayAnim(0, 0, 0, 1.0f, 31);
        } else {
            PlayAnimsFromEnd(0, 0, 31, -1.0f);
        }
    } else if (kind == ftr::Touch::SIDE_RIGHT) {
        if (isPush) {
            PlayAnimsFromEnd(0, 0, 31, -1.0f);
        } else {
            PlayAnim(0, 0, 0, 1.0f, 31);
        }
    } else {
        return false;
    }
    m_pAudio->StartSound(SE_FUR_MNH_BED_ROLL);
    return true;
}

// 0x00631B98
void AcFtrBed::KeepAnim()
{
    m_IsAnimKept = true;
    UpdateAnims(31, -10.0f);
}

// 0x00631BB0 slot 0xB0
bool AcFtrBed::OnModelBuilt()
{
    SetLightOn(false, false);
    m_IsAnimKept = false;
    if (!IsSmallStage()) {
        m_IsAnimKept = true;
        return true;
    }
    if (GetFtrKind() == FTR_KIND_BED_36) {
        MatchesAnimCount(1, 31);
        BuildAnims(0, 1, 0, 1.0f, 31);
    }
    if (GetItem()->IsName(SvFgName::NAME_HUNTERS_CART)) {
        BuildAnims(0, 0, 0, 0.0f, 31);
    }
    return true;
}

// 0x00631C7C
s32 AcFtrBed::CheckGetOut(void*, const nn::math::VEC3* position, const math::Angle16* angle,
                          const nn::math::VEC3* offset, bool checkNpcs)
{
    nn::math::VEC3 target(*position);
    nn::math::VEC3 turned(offset->x, offset->y, offset->z + FdInfo::UNIT_WORLD_SIZE_HALF_ZF);
    ssys::ma::RotateY(&turned, *angle);
    target.x += turned.x;
    target.y += turned.y;
    target.z += turned.z;
    if (!IsFreeOfActors(&target, checkNpcs)) {
        return GET_OUT_FAIL;
    }
    s32 x;
    s32 z;
    FdInfo::ToUnit(x, z, target);
    AcFtr* ftr = static_cast<AcFtr*>(ftr::GetUnitMap()->GetActor(x, z, 0));
    if (ftr != NULL) {
        if (ftr == this) {
            return GET_OUT_TURN_OVER;
        }
        const FieldName field = GetFieldName(stage::GetCurrent());
        if (ftr->IsWallItem()) {
            if (!FdInfo::IsAttributeIn891666(x, z, field)) {
                return GET_OUT_FAIL;
            }
            return GET_OUT_STAND_UP;
        }
        if (ftr->IsRoomParamFlag2()) {
            return GET_OUT_STAND_UP;
        }
        // a bed next to this one with the same turn: the player turns over into it
        if (static_cast<s16>(m_Rotation.y.value) != static_cast<s16>(ftr->m_Rotation.y.value) || !ftr->IsBed()) {
            return GET_OUT_FAIL;
        }
        AcFtrBed* other = static_cast<AcFtrBed*>(ftr);
        FtrUnitList::Unit units[2];
        FtrUnitList::Unit otherUnits[2];
        const u32 num = GetBedUnits(units);
        const u32 otherNum = other->GetBedUnits(otherUnits);
        for (u32 i = 0; i < num; i++) {
            const FtrUnitList::Unit& unit = units[i & 1];
            for (u32 j = 0; j < otherNum; j++) {
                const FtrUnitList::Unit& otherUnit = otherUnits[j & 1];
                if (std::abs(unit.x - otherUnit.x) + std::abs(unit.z - otherUnit.z) == 1) {
                    return GET_OUT_TURN_OVER;
                }
            }
        }
        return GET_OUT_FAIL;
    }

    // a free unit: the floor there has to be as high as the bed
    const f32 height = FdInfo::GetUnitHeight(target, FIELD_NAME_CURRENT);
    if (std::fabs(FdInfo::GetUnitOrBgHeight(*position, FIELD_NAME_CURRENT) - height) > FLT_EPSILON) {
        return GET_OUT_FAIL;
    }
    if (GetAttribute95E740At(target, FIELD_NAME_CURRENT) != -1) {
        return GET_OUT_FAIL;
    }
    if (std::fabs(ftr::GetTopHeightAt(&target) - height) > FLT_EPSILON) {
        return GET_OUT_FAIL;
    }
    return GET_OUT_STAND_UP;
}

// 0x00631F14 slot 0x00 (falls into AcFtr::~AcFtr)
// 0x00631F04 (deleting dtor)
// 0x00772E80 (thunk 104)
// 0x00772E6C (deleting thunk 104)
// 0x007755C0 (thunk 176)
// 0x007755AC (deleting thunk 176)
// 0x00776434 (thunk 300)
// 0x00776420 (deleting thunk 300)
AcFtrBed::~AcFtrBed()
{
    // (only the bases are destroyed)
}

// 0x007607CC
u32 AcFtrBed::GetBedUnits(FtrUnitList::Unit* units)
{
    // 0x009855F8 (guard 0x0094E750)
    static const nn::math::VEC3 s_BedOffsets2X1[1] = {
        nn::math::VEC3(-FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, 0.0f),
    };
    // 0x00985604 (guard 0x0094E74C)
    static const nn::math::VEC3 s_BedOffsets2X2[2] = {
        nn::math::VEC3(-FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
        nn::math::VEC3(-FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, -FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
    };
    struct Offsets
    {
        const nn::math::VEC3* offsets;
        u32 num;
    };
    // 0x0083F6E4
    static const Offsets s_BedOffsetsOfShape[SHAPE_NUM] = {
        {NULL, 0}, {s_BedOffsets2X1, 1}, {s_BedOffsets2X2, 2}, {NULL, 0}, {NULL, 0},
    };
    const u32 shape = GetShape();
    if (shape >= SHAPE_NUM) {
        return 0;
    }
    const Offsets& entry = s_BedOffsetsOfShape[shape];
    if (entry.offsets == NULL) {
        return 0;
    }
    for (u32 i = 0; i < entry.num; i++) {
        nn::math::VEC3 world;
        MulMatrix(&world, &entry.offsets[i]);
        FtrUnitList::Unit& unit = units[i & 1];
        FdInfo::ToUnit(unit.x, unit.z, world);
    }
    return entry.num;
}

// 0x00760938
AcFtr::FtrUnitList::Unit AcFtrBed::GetNearAccessUnit(const nn::math::VEC3* position)
{
    FtrUnitList::Unit units[2];
    GetAccessUnits(units);
    nn::math::VEC3 first;
    FdInfo::ToCenterWorld(&first, units[0].x, units[0].z);
    nn::math::VEC3 second;
    FdInfo::ToCenterWorld(&second, units[1].x, units[1].z);
    nn::math::VEC3 delta(first.x - position->x, first.y - position->y, first.z - position->z);
    const f32 firstDistance = delta.x * delta.x + delta.z * delta.z;
    delta = nn::math::VEC3(second.x - position->x, second.y - position->y, second.z - position->z);
    const f32 secondDistance = delta.x * delta.x + delta.z * delta.z;
    return firstDistance < secondDistance ? units[0] : units[1];
}

// 0x007609FC
u32 AcFtrBed::GetAccessUnits(FtrUnitList::Unit* units)
{
    // 0x009855C8 (guard 0x0094E748)
    static const nn::math::VEC3 s_AccessOffsets2X1[2] = {
        nn::math::VEC3(FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, FdInfo::UNIT_WORLD_SIZE_ZF),
        nn::math::VEC3(FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f, -FdInfo::UNIT_WORLD_SIZE_ZF),
    };
    // 0x009855E0 (guard 0x0094E744)
    static const nn::math::VEC3 s_AccessOffsets2X2[2] = {
        nn::math::VEC3(FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f,
                       FdInfo::UNIT_WORLD_SIZE_ZF + FdInfo::UNIT_WORLD_SIZE_HALF_ZF),
        nn::math::VEC3(FdInfo::UNIT_WORLD_SIZE_HALF_XF, 0.0f,
                       -(FdInfo::UNIT_WORLD_SIZE_ZF + FdInfo::UNIT_WORLD_SIZE_HALF_ZF)),
    };
    // 0x0094E760
    static const nn::math::VEC3* s_AccessOffsetsOfShape[SHAPE_NUM] = {NULL, s_AccessOffsets2X1, s_AccessOffsets2X2, NULL, NULL};
    const u32 shape = GetShape();
    if (shape >= SHAPE_NUM) {
        return 0;
    }
    const nn::math::VEC3* offsets = s_AccessOffsetsOfShape[shape];
    if (offsets == NULL) {
        return 0;
    }
    for (u32 i = 0; i < 2; i++) {
        nn::math::VEC3 world;
        MulMatrix(&world, &offsets[i]);
        FtrUnitList::Unit& unit = units[i & 1];
        FdInfo::ToUnit(unit.x, unit.z, world);
    }
    return 2;
}

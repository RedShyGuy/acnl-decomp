#include "Ac/dAcFtrChair.h"
#include "ftr/dFtrApi.h"
#include <math.h>
#include "Ac/dAcPlayer_ActionPosition.h"
#include "Item/item_Api.h"
#include "Player/dPlayerApi.h"
#include "Player/player_Extern.h"
#include "Sound/dSoundLabel.h"
#include "Audio/dAudioObjFurnitureBase.h"
#include "Sv/dSvFgName.h"
#include "fgobj/fgobj_Extern.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/field_Extern.h"
#include "math/dAngle16.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"

extern const nn::math::VEC3 VEC3_ZERO;

namespace {
typedef AcPlayer::ActionFtrChairSitdown Sitdown;
} // namespace

// 0x007EBD8C
template oml::framework::Process* oml::framework::Process::Create<AcFtrChair>();

// 0x0018C9EC
void AcFtrChair::UpdateSitDown()
{
    u8 isStrc = false;
    bool isWaiting = false;
    ftr::Touch::Entry* entry = ftr::g_Touch.Find(this);
    if (entry == NULL) {
        m_SitDownWait = 0;
        return;
    }
    if (!ftr::CanSitOnFg() && GetItem()->GetKind() != item::KIND_CAN_SIT_CHAIR_IN_ALL_STAGE) {
        // otherwise only the furniture of kind 1 in the auto camp
        if (!stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent()) ||
            GetItem()->GetKind() != item::KIND_CLEAR_FTR) {
            m_SitDownWait = 0;
            return;
        }
    }

    // the side the player sits down from: after the kind of the chair and the side the player comes from
    const u8 kind = entry->side;
    u8 side = Sitdown::SIDE_NUM;
    if (IsChair11Or18()) {
        if (kind == ftr::Touch::SIDE_LEFT) {
            side = Sitdown::SIDE_LEFT;
        }
    } else if (IsChair12()) {
        if (kind == ftr::Touch::SIDE_RIGHT) {
            side = Sitdown::SIDE_RIGHT;
        }
    } else if (IsChair16Or17()) {
        if (kind == ftr::Touch::SIDE_FRONT) {
            side = Sitdown::SIDE_FRONT;
        }
    } else if (IsChair20()) {
        isStrc = true;
        side = Sitdown::SIDE_FRONT;
    } else if (IsChair15()) {
        if (kind == ftr::Touch::SIDE_LEFT || kind == ftr::Touch::SIDE_FRONT) {
            side = Sitdown::SIDE_FRONT;
        }
    } else if (IsChair13()) {
        if (kind == ftr::Touch::SIDE_FRONT) {
            side = Sitdown::SIDE_FRONT;
        } else if (kind == ftr::Touch::SIDE_LEFT) {
            side = Sitdown::SIDE_LEFT;
        }
    } else if (IsChair14()) {
        if (kind == ftr::Touch::SIDE_FRONT) {
            side = Sitdown::SIDE_FRONT;
        } else if (kind == ftr::Touch::SIDE_RIGHT) {
            side = Sitdown::SIDE_RIGHT;
        }
    } else if (IsChair22()) {
        if (kind == ftr::Touch::SIDE_FRONT || kind == ftr::Touch::SIDE_BACK) {
            side = Sitdown::SIDE_FRONT;
        } else if (kind == ftr::Touch::SIDE_RIGHT) {
            side = Sitdown::SIDE_RIGHT;
        } else if (kind == ftr::Touch::SIDE_LEFT) {
            side = Sitdown::SIDE_LEFT;
        }
    } else {
        for (u32 i = 0; i < Sitdown::SIDE_NUM; i++) {
            if (s_EntryKindOfSide[i] == kind) {
                side = static_cast<u8>(i);
                if (IsChair21()) {
                    side = Sitdown::SIDE_FRONT;
                }
                break;
            }
        }
    }
    if (Func5C4854() == 0.0f || side == Sitdown::SIDE_NUM) {
        m_SitDownWait = 0;
        return;
    }

    // the seat (other shapes: the original leaves the position unset)
    nn::math::VEC3 position;
    switch (GetShape()) {
    case SHAPE_1X1:
        position = m_Position;
        break;
    case SHAPE_2X1: {
        position = entry->target;
        nn::math::VEC3 offset(0.0f, 0.0f, entry->radius + FdInfo::UNIT_WORLD_SIZE_HALF_ZF);
        ssys::ma::RotateY(&offset, math::Angle16::Make(static_cast<u16>(entry->angle)));
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        break;
    }
    }

    // something on the seat: the player sits down at the center of the unit
    bool isOccupied = false;
    if (GetLayer() == LAYER_ON_FTR) {
        AcFtr* below = static_cast<AcFtr*>(ftr::GetFtrActors()->Get(m_ParentLink.index));
        if (below == NULL || !below->IsChair()) {
            return;
        }
        isOccupied = true;
    } else {
        Field* field = FdInfo::GetCurrentField();
        if (field == NULL) {
            return;
        }
        s32 x = 0;
        s32 z = 0;
        FdInfo::ToUnit(x, z, position);
        const SvFgName* fg = field->GetFg(x, z, LAYER_ON_FTR);
        if (fg != NULL && !fg->IsEmpty()) {
            return;
        }
        FtrUnitList units;
        math::Angle16 angle = {0};
        GetUnits(&units, NULL, &angle, NULL);
        for (u32 i = 0; i < units.num; i++) {
            const s32 unitX = units.GetUnit(i)->x;
            fg = field->GetFg(unitX, units.GetUnit(i)->z, LAYER_ON_FTR);
            if (fg != NULL && !fg->IsEmpty()) {
                isOccupied = true;
            }
        }
    }

    // the player has to move against the seat
    const nn::math::VEC3 delta(entry->playerPosition.x - entry->position.x,
                               entry->playerPosition.y - entry->position.y,
                               entry->playerPosition.z - entry->position.z);
    if (std::sqrt(delta.x * delta.x + delta.z * delta.z) <= FdInfo::UNIT_WORLD_SIZE_XF * 0.01f) {
        m_SitDownWait = 0;
        return;
    }
    if (!IsFreeOfActors(&position, true)) {
        m_SitDownWait = 0;
        return;
    }
    if (m_SitDownWait < SIT_DOWN_WAIT_FRAMES) {
        m_SitDownWait++;
        isWaiting = true;
    }
    if (m_SitDownWait >= SIT_DOWN_WAIT_FRAMES) {
        nn::math::VEC3 seat(entry->target);
        if (isOccupied) {
            nn::math::VEC3 center(VEC3_ZERO);
            FdInfo::ToCenterWorld(&center, position);
            const u16 quarterAngle = entry->angle;
            switch (GetQuarterOfAngle(&quarterAngle)) {
            case 0:
            case 2:
                seat.x = center.x;
                break;
            case 1:
            case 3:
                seat.z = center.z;
                break;
            }
        }
        PlayerStartFtrChairSitdownPrepare(&seat, math::Angle16::Make(static_cast<u16>(entry->angle)), side, isStrc);
        m_SitDownWait = 0;
    }
    if (isWaiting) {
        return;
    }
    m_SitDownWait = 0;
}

// 0x0018CF74 slot 0xB8
bool AcFtrChair::OnCalc()
{
    if (IsPreviewPlace()) {
        KeepAnim();
    } else if (m_CreateArg.placeType != BsFtrMgr::CreateFtrArg::PLACE_TYPE_DISPLAY_2 && !m_IsAnimKept) {
        PlayAnim(0, 1, 0, 1.0f, 31);
    }
    UpdateSitDown();
    m_IsAnimKept = false;
    return true;
}

// 0x0018D004 slot 0xF8
bool AcFtrChair::PlayMoveSound(bool)
{
    const SvFgName item(*GetItem());
    if (m_pAudio != NULL &&
        (item.IsName(SvFgName::NAME_TEACHERS_CHAIR) || item.IsName(SvFgName::NAME_OFFICE_CHAIR) ||
         item.IsName(SvFgName::NAME_MODERN_OFFICE_CHAIR))) {
        // the chairs with rollers
        m_pAudio->StartSound(SE_FUR_ROLLER_SMALL);
        return true;
    }
    return false;
}

// 0x0018D0A8
void AcFtrChair::KeepAnim()
{
    m_IsAnimKept = true;
    UpdateAnims(31, -10.0f);
}

// 0x0018D0C0 slot 0xB0
bool AcFtrChair::OnModelBuilt()
{
    SetLightOn(false, false);
    m_SitDownWait = 0;
    m_IsAnimKept = false;
    if (!IsSmallStage()) {
        m_IsAnimKept = true;
        return true;
    }
    if (IsChair17Or18()) {
        MatchesAnimCount(1, 31);
        BuildAnims(0, 1, 0, 1.0f, 31);
    }
    return true;
}

// 0x0018D160 slot 0x00 (falls into AcFtr::~AcFtr)
// 0x0018D150 (deleting dtor)
// 0x00771C70 (thunk 104)
// 0x00771C5C (deleting thunk 104)
// 0x0077555C (thunk 176)
// 0x00775548 (deleting thunk 176)
// 0x007763C8 (thunk 300)
// 0x007763B4 (deleting thunk 300)
AcFtrChair::~AcFtrChair()
{
    // (only the bases are destroyed)
}

#include "fgobj/fgobj_Api.h"
#include "Ac/dAcPlayer.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "Bs/dBsSvMgr.h"
#include "Bs/dBsTourMgr.h"
#include "fgobj/dObjectBase.h"
#include "fgobj/dObjectBury.h"
#include "fgobj/dObjectCoinStone.h"
#include "fgobj/dObjectDecoSwing.h"
#include "fgobj/dObjectDig.h"
#include "fgobj/dObjectFruit.h"
#include "fgobj/dObjectHanabi.h"
#include "fgobj/dObjectHoneycomb.h"
#include "fgobj/dObjectLeaf.h"
#include "fgobj/dObjectOther.h"
#include "fgobj/dObjectPresent.h"
#include "fgobj/dObjectStumpAnim.h"
#include "fgobj/dObjectSwing.h"
#include "fgobj/dObjectThrowHole.h"
#include "fgobj/dObjectTimer.h"
#include "fgobj/dPlace.h"
#include "fgobj/dProc.h"
#include "fgobj/fgobj_Exe.h"
#include "fgobj/fgobj_Extern.h"
#include "fgobj/fgobj_Globals.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "ftr/dFtrApi.h"
#include "Item/item_Api.h"
#include "netgame/netgame_Api.h"
#include "nn/math/math_Api.h"
#include "Npc/dNpcNetShareInfo.h"
#include "nw/gfx/gfx_Api.h"
#include "Other/dActor.h"
#include "Other/dSeadParticle.h"
#include "Other/dTourData.h"
#include "Other/dTourResult.h"
#include "Player/dPlayerApi.h"
#include "Player/dPlayerWork.h"
#include "script/dScriptExtern.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvInitiative.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"

namespace fgobj {
namespace {
// the hole of PlaceDig: start scale and its cylinder
const f32 DIG_START_SCALE = 0.01f;
const f32 DIG_CYLINDER_RADIUS = 1.5f;
const f32 DIG_CYLINDER_HEIGHT = 64.0f;
const u32 DIG_BODY_UNK8 = 4;
const u32 DIG_BODY_UNKC = 0x7FFFFFFF;
// the names of the field objects that can stay after a swing (ParamFgEntry::unk_0x0)
const s32 SWING_STAY_NAME_END = 254;
// the start of the objects that fall out of a tree: the height and the distance to the left or right
const f32 FALL_START_HEIGHT = 45.0f;
const f32 FALL_START_X = 24.0f;
} // namespace

// 0x0059A950 (name is ours)
bool IsGrownTreeOfSize2(const SvFgName* item)
{
    if (item->IsFg()) {
        const item::ParamFgEntry* param = item::GetParamFgEntry(*item);
        if (item->IsGrownTree() && param->size >= 2) {
            return true;
        }
    }
    return false;
}

// 0x00599D7C (name is ours)
bool GetUnitOfDirection(s32* outX, s32* outZ, s32 x, s32 z, u8 direction)
{
    u32 stepX = direction & 7;
    u32 stepZ = (direction & 0x70) >> 4;
    if (direction == 0 || stepX == 0 || stepZ == 0) {
        return false;
    }
    if (stepX >= 8 || stepZ >= 8) {
        return false;
    }
    *outX = x + s_DirectionOffsets[stepX];
    *outZ = z + s_DirectionOffsets[stepZ];
    return true;
}

// 0x0059B598 (name is ours)
bool PlaceOther(const SvFgName& item, const ssys::ma::Vec3* position, const ssys::ma::Vec3* scale, s32 id,
                f32 shadowSize,
                bool faceCameraIndoors, bool hasShadow, s16 rotateY, bool withFlag40000)
{
    if (s_pProc == NULL) {
        return false;
    }
    for (ObjectExe* object = static_cast<ObjectExe*>(s_pProc->m_ExeObjects.GetFirst()); object != NULL;
         object = static_cast<ObjectExe*>(object->m_pNext)) {
        if (object->Refresh(&item, position, scale, id)) {
            return true;
        }
    }
    ObjectOther* object =
        ObjectOther::Create(item, position, scale, id, shadowSize, faceCameraIndoors, hasShadow, rotateY,
                            withFlag40000);
    if (object == NULL) {
        return false;
    }
    s_pProc->m_ExeObjects.InsertByPriority(object);
    return true;
}

// 0x00594E64 (name is ours)
ObjectBase* TakeObjectOfArray(ObjectBase** objects, s32 id)
{
    for (u32 i = 0; i < OBJECT_ARRAY_NUM; i++) {
        if (objects[i] != NULL && objects[i]->m_Unk0x114 == id) {
            ObjectBase* object = objects[i];
            objects[i] = NULL;
            return object;
        }
    }
    return NULL;
}

// 0x00594EA8 (name is ours)
bool AddObjectToArray(ObjectBase** objects, ObjectBase* object)
{
    for (u32 i = 0; i < OBJECT_ARRAY_NUM; i++) {
        if (objects[i] == NULL) {
            objects[i] = object;
            return true;
        }
    }
    return false;
}

// 0x0059C0D8 (name is ours)
void ResetFieldBit(u8 x, u8 z)
{
    if (s_pProc == NULL) {
        return;
    }
    s_pProc->m_FieldBit.Reset(x, z);
}

// 0x0059C104 (name is ours)
FgModel* GetFgModelOf(const SvFgName* item)
{
    Proc* proc = s_pProc;
    if (!s_IsOutdoor || proc == NULL) {
        return NULL;
    }
    if (!item->IsFg()) {
        return NULL;
    }
    const u8 model = item::GetParamFgEntry(*item)->fgModel;
    if (model >= Proc::FG_MODEL_NUM || model == 0) {
        return NULL;
    }
    FgModel* models = proc->GetFgModels();
    if (models == NULL) {
        return NULL;
    }
    return &models[model];
}

// 0x0059AEDC (name is ours)
void SetFieldBit(s32 x, s32 z)
{
    if (s_pProc != NULL) {
        s_pProc->m_FieldBit.Set(x, z);
    }
}

// 0x0059BB68 (name is ours)
bool PlaceThrow(const SvFgName& item, s32 x, s32 z, bool useObjectHeight, f32 scale, const ssys::ma::Vec3* from)
{
    if (s_pProc == NULL || !FdInfo::GetCurrentField()->IsInside(x, z)) {
        return false;
    }
    ObjectThrow* object;
    if (s_IsOutdoor && item.IsName(SvFgName::NAME_FOUNTAIN_FIREWORK)) {
        ObjectHanabi* hanabi = NewObject<ObjectHanabi>(s_SmallHeaps, SMALL_HEAP_NUM);
        if (hanabi != NULL) {
            hanabi->Setup(item, x, z, useObjectHeight);
            hanabi->StartThrow(from, scale);
            hanabi->m_State = ObjectHanabi::STATE_THROW;
            hanabi->m_HoldsRequest = true;
        }
        object = hanabi;
    } else {
        object = NewObject<ObjectThrow>(s_SmallHeaps, SMALL_HEAP_NUM);
        if (object != NULL) {
            object->Setup(item, x, z, useObjectHeight);
            object->StartThrow(from, scale);
        }
    }
    if (object == NULL) {
        return false;
    }
    s_pProc->m_ExeObjects.InsertByPriority(object);
    return true;
}

// 0x0059C6A0 (name is ours)
bool PlaceThrowHole(const SvFgName& item, s32 x, s32 z, const ssys::ma::Vec3* from, f32 scale)
{
    if (s_pProc == NULL || !FdInfo::GetCurrentField()->IsInside(x, z)) {
        return false;
    }
    ObjectThrowHole* object = ObjectThrowHole::Create(item, x, z, from, scale);
    if (object == NULL) {
        return false;
    }
    s_pProc->m_ExeObjects.InsertByPriority(object);
    return true;
}

// 0x0059B494 (name is ours)
void GetObjectPosition(ssys::ma::Vec3* out, const SvFgName& item, s32 x, s32 z, bool useObjectHeight)
{
    FdInfo::ToCenterWorldWithUnitHeight(out, x, z);
    if (useObjectHeight) {
        out->y = ftr::GetTopHeightAt(x, z);
    }
    const stage::Name current = stage::GetCurrent();
    if (current == stage::NAME_RECYCLE_SHOP || stage::IsKind(stage::KIND_AUTO_CAMP, current)) {
        out->x += FdInfo::UNIT_WORLD_SIZE_HALF_X;
        return;
    }
    if (!s_IsOutdoor || item.IsBuried()) {
        return;
    }
    const u8 fgKind = item.GetFgKind();
    const item::Kind kind = item.GetKind();
    if (fgKind == SvFgName::FG_KIND_WEED || kind == item::KIND_SHELL) {
        const f32* offset = s_ScatterOffsets[z & 3][x & 3];
        out->x += offset[0];
        out->z += offset[1];
    }
}

// 0x0059C468 (name is ours)
bool PlaceStump(const SvFgName& item, s32 x, s32 z, netgame::PlayerNo player, bool isBush)
{
    if (s_pProc == NULL || !FdInfo::GetCurrentField()->IsInside(x, z)) {
        return false;
    }
    math::Angle16 angle;
    angle.value = 0;
    GetAngleFromPlayer(&angle, item, x, z, player);
    ObjectStump* stump;
    if (isBush) {
        stump = ObjectStumpAnim::Create(item, &x, &z, &angle);
    } else {
        stump = ObjectStump::Create(item, &x, &z, &angle);
    }
    if (stump == NULL) {
        return false;
    }
    Proc* proc = s_pProc;
    ObjectBase* object = static_cast<ObjectBase*>(proc->m_ExeObjects.GetFirst());
    while (object != NULL) {
        ObjectBase* next = static_cast<ObjectBase*>(object->m_pNext);
        if (object->m_X == x && object->m_Z == z) {
            proc->RemoveObject(object, false, true);
        }
        object = next;
    }
    s_pProc->m_ExeObjects.InsertByPriority(stump);
    return true;
}

// 0x0059C5BC (name is ours)
bool PlaceHoneycomb(const SvFgName& item, s32 x, s32 z, u8 fallDirection, bool isRight)
{
    if (s_pProc == NULL || !FdInfo::GetCurrentField()->IsInside(x, z)) {
        return false;
    }
    ssys::ma::Vec3 offset;
    offset.y = FALL_START_HEIGHT;
    offset.z = 0.0f;
    u8 direction;
    if (isRight) {
        offset.x = FALL_START_X;
        direction = ObjectFall::DIRECTION_X_PLUS_Z_PLUS;
    } else {
        offset.x = -FALL_START_X;
        direction = ObjectFall::DIRECTION_X_MINUS_Z_PLUS;
    }
    ObjectHoneycomb* honeycomb = ObjectHoneycomb::Create(item, x, z, &offset, direction);
    if (honeycomb == NULL) {
        return false;
    }
    honeycomb->StartFall(fallDirection);
    s_pProc->m_ExeObjects.InsertByPriority(honeycomb);
    return true;
}

// 0x0059CB78 (name is ours)
void GetAngleFromPlayer(math::Angle16* out, const SvFgName& item, s32 x, s32 z, netgame::PlayerNo player)
{
    math::Angle16 angle;
    AcPlayer* actor = PlayerGetActorEntry(player, false);
    if (actor == NULL) {
        angle.value = 0;
    } else {
        ssys::ma::Vec3 position;
        GetObjectPosition(&position, item, x, z, false);
        angle = Actor::CalcAngleY(&actor->m_Position, &position);
    }
    *out = angle;
}

// 0x0059D6CC (name is ours)
bool PlaceFall(const SvFgName& item, s32 x, s32 z, u8 fallDirection, bool isRight)
{
    if (s_pProc == NULL || !FdInfo::GetCurrentField()->IsInside(x, z)) {
        return false;
    }
    ssys::ma::Vec3 offset;
    offset.y = FALL_START_HEIGHT;
    offset.z = 0.0f;
    u8 direction;
    if (isRight) {
        offset.x = FALL_START_X;
        direction = ObjectFall::DIRECTION_X_PLUS_Z_PLUS;
    } else {
        offset.x = -FALL_START_X;
        direction = ObjectFall::DIRECTION_X_MINUS_Z_PLUS;
    }
    bool isLeaf = item.GetIconId() == 0;
    ObjectFall* object;
    if (!isLeaf) {
        object = ObjectFruit::Create(item, x, z, &offset, 0.0f, direction, false);
    } else {
        object = ObjectLeaf::Create(item, x, z, &offset, direction, fallDirection);
    }
    if (object == NULL) {
        return false;
    }
    if (!isLeaf) {
        object->StartFall(fallDirection);
    }
    s_pProc->m_ExeObjects.InsertByPriority(object);
    return true;
}

// 0x0059D80C (name is ours)
bool PlaceCoinStone(const SvFgName& item, s32 x, s32 z)
{
    if (s_pProc == NULL || !FdInfo::GetCurrentField()->IsInside(x, z)) {
        return false;
    }
    math::Angle16 angle;
    angle.value = 0;
    GetAngleFromPlayer(&angle, item, x, z, netgame::GetMyPlayerNo());
    ObjectCoinStone* stone = NewObject<ObjectCoinStone>(s_SmallHeaps, SMALL_HEAP_NUM);
    if (stone != NULL) {
        stone->Setup(item, x, z, false);
        stone->m_Direction = angle.value;
        stone->m_Phase = 0;
        stone->InitializeShadow();
    }
    if (stone == NULL) {
        return false;
    }
    s_pProc->m_ExeObjects.InsertByPriority(stone);
    s_pProc->RemoveObjectsAt(x, z, Proc::REMOVE_MODE_ALL);
    s_pProc->m_FieldBit.Set(x, z);
    return true;
}

// 0x0059A9D0 (name is ours)
bool PlaceDig(const SvFgName& item, s32 x, s32 z)
{
    if (s_pProc == NULL || !FdInfo::GetCurrentField()->IsInside(x, z)) {
        return false;
    }
    ObjectDig* dig = NewObject<ObjectDig>(s_SmallHeaps, SMALL_HEAP_NUM);
    if (dig != NULL) {
        dig->Setup(item, x, z, false);
        dig->m_Frame = 0;
        ssys::ma::Vec3 scale(DIG_START_SCALE, DIG_START_SCALE, DIG_START_SCALE);
        dig->m_Model.SetScale(scale);
        dig->m_Model.Update();
        dig->m_Cylinder.Set(&dig->m_Position, DIG_CYLINDER_RADIUS, DIG_CYLINDER_HEIGHT, DIG_BODY_UNK8, DIG_BODY_UNKC);
        bgcheck::AddBody(&dig->m_Cylinder);
    }
    if (dig == NULL) {
        return false;
    }
    s_pProc->m_ExeObjects.InsertByPriority(dig);
    return true;
}

// 0x0059ADC0 (name is ours)
bool PlaceBury(const SvFgName& item, s32 x, s32 z, u8 finishMode, u8 animation)
{
    if (s_pProc == NULL || !FdInfo::GetCurrentField()->IsInside(x, z)) {
        return false;
    }
    ObjectBury* bury = NewObject<ObjectBury>(s_SmallHeaps, SMALL_HEAP_NUM);
    if (bury != NULL) {
        bury->Setup(item, x, z, false);
        bury->m_Frame = 0;
        bury->m_FinishMode = finishMode;
        bury->m_Animation = animation;
    }
    if (bury == NULL) {
        return false;
    }
    s_pProc->m_ExeObjects.InsertByPriority(bury);
    return true;
}

// 0x0059B77C (name is ours)
bool PlaceSwing(const SvFgName& item, const SvFgName& after, s32 x, s32 z, const u8* dropOffset, u8 kind, bool isFallAll)
{
    if (s_pProc == NULL || !FdInfo::GetCurrentField()->IsInside(x, z)) {
        return false;
    }
    bool isCut = kind == ObjectSwing::KIND_CUT_LEFT || kind == ObjectSwing::KIND_CUT_RIGHT;
    ObjectSwing* swing = ObjectSwing::Create(item, x, z, kind, isFallAll);
    if (swing == NULL) {
        return false;
    }
    s_pProc->RemoveObjectsAt(x, z, Proc::REMOVE_MODE_NO_FLAG_4);
    Proc* proc = s_pProc;
    ObjectBase* object = static_cast<ObjectBase*>(proc->m_ExeObjects.GetFirst());
    while (object != NULL) {
        ObjectBase* next = static_cast<ObjectBase*>(object->m_pNext);
        if (object->m_X == x && object->m_Z == z) {
            proc->RemoveObject(object, false, true);
        }
        object = next;
    }
    s_pProc->m_ExeObjects.InsertByPriority(swing);
    SvFgName stay;
    if (!after.IsEmpty()) {
        stay = after;
    } else {
        s32 name = item::GetParamFgEntry(item)->unk_0x0;
        if (name >= SWING_STAY_NAME_END) {
            name = 0;
        }
        stay = SvFgName(static_cast<SvFgName::ID>(name));
    }
    u8 frames = swing->m_FadeFrame - 1;
    ObjectTimer* timer = NewObject<ObjectTimer>(s_SmallHeaps, SMALL_HEAP_NUM);
    if (timer != NULL) {
        timer->Setup(stay, x, z, false);
        timer->m_Timer = frames;
        timer->m_HasShadow = isCut;
        timer->m_Frame = 0;
    }
    if (timer != NULL) {
        s_pProc->m_ExeObjects.InsertByPriority(timer);
        timer->m_Flags |= ObjectBase::FLAG_GROWN_TREE;
    }
    if (item.IsName(SvFgName::NAME_CEDAR_XMAS)) {
        ObjectDecoSwing* deco = ObjectDecoSwing::Create(item, &x, &z, swing->m_Animation);
        if (deco != NULL) {
            s_pProc->m_ExeObjects.InsertByPriority(deco);
        }
    }
    if (dropOffset != NULL) {
        for (s32 i = 0; i < 3; i++) {
            if (dropOffset[i] == 0) {
                continue;
            }
            ObjectBase* hanging = static_cast<ObjectBase*>(s_pProc->m_FieldObjects.GetFirst());
            while (hanging != NULL) {
                ObjectBase* next = static_cast<ObjectBase*>(hanging->m_pNext);
                if (hanging->m_X == x && hanging->m_Z == z && (hanging->m_Flags & ObjectBase::FLAG_UNK_4) &&
                    hanging->GetFallDirection() == i) {
                    break;
                }
                hanging = next;
            }
            if (hanging != NULL) {
                Proc* current = s_pProc;
                current->m_FieldObjects.Erase(hanging);
                current->m_ExeObjects.InsertByPriority(hanging);
                hanging->StartFall(dropOffset[i]);
            } else if (dropOffset[i] != 255) {
                s32 fallX;
                s32 fallZ;
                GetUnitOfDirection(&fallX, &fallZ, x, z, dropOffset[i]);
                FinishPlaceRequest(fallX, fallZ, stage::GetCurrent());
                s_pProc->m_FieldBit.Reset(fallX, fallZ);
            }
        }
    }
    s_pProc->m_FieldBit.Set(x, z);
    return true;
}

// 0x0059F144 (name is ours)
void RefreshUnit(s32 x, s32 z, bool removeRunning)
{
    if (s_pProc == NULL) {
        return;
    }
    if (s_pProc->m_FieldBit2.IsSet(x, z)) {
        s_pProc->m_FieldBit2.Reset(x, z);
        s_pProc->m_FieldBit.Set(x, z);
        return;
    }
    s_pProc->RemoveObjectsAt(x, z, Proc::REMOVE_MODE_ALL);
    if (removeRunning) {
        Proc* proc = s_pProc;
        ObjectBase* object = static_cast<ObjectBase*>(proc->m_ExeObjects.GetFirst());
        while (object != NULL) {
            ObjectBase* next = static_cast<ObjectBase*>(object->m_pNext);
            if (object->m_X == x && object->m_Z == z) {
                proc->RemoveObject(object, false, true);
            }
            object = next;
        }
    }
    s_pProc->m_FieldBit.Reset(x, z);
}

// 0x0059A788 (name is ours)
bool ConvertForBury(SvFgName* item, SvFgName* sprite)
{
    const SvFgName original(*item);
    const item::Kind kind = item->GetKind();
    if (!Func768A60(&original, item)) {
        item->SetBuried();
    }
    u16 name;
    if (kind == item::KIND_SEED) {
        name = SvFgName::NAME_FLOWER_SEED_SPRITE;
    } else if (kind == item::KIND_FLOWER) {
        *sprite = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_FLOWER_SEED_SPRITE));
        return true;
    } else if (kind == item::KIND_SEEDLING) {
        name = original.IsName(SvFgName::NAME_SAPLING) ? SvFgName::NAME_BASIC_SAPLING_SPRITE : SvFgName::NAME_CEDAR_SAPLING_SPRITE;
    } else if (kind == item::KIND_SEEDLING_BUSH) {
        name = SvFgName::NAME_PALM_SAPLING_SPRITE;
    } else {
        return false;
    }
    *sprite = SvFgName(static_cast<SvFgName::ID>(name));
    return false;
}

// 0x0059C180 (name is ours)
const void* GetFgSkeletalAnim(const char* name, u8 animKind)
{
    if (!(s_IsOutdoor && s_pProc != NULL)) {
        return NULL;
    }
    sead::FixedSafeString<32> path;
    {
        sead::StringFormatter formatter(&path);
        formatter.append("%s_t_%s").append(name).append(ObjectSwing::s_AnimationSuffixes[animKind]).flush();
    }
    const char* cstr = path.getCString();
    return s_pProc->m_AnimLoader.m_GraphicsFile.ptr()->skeletalAnims.GetData(cstr);
}

// 0x0059C2B0 (name is ours)
bool PlacePresent(const SvFgName& item, s32 x, s32 z, const ssys::ma::Vec3* position, u8 state)
{
    if (s_pProc == NULL || !FdInfo::GetCurrentField()->IsInside(x, z)) {
        return false;
    }
    ObjectPresent* object = ObjectPresent::Create(item, x, z, position, state);
    if (object == NULL) {
        return false;
    }
    s_pProc->m_ExeObjects.InsertByPriority(object);
    return true;
}

namespace {
// the frames of the two kinds of the wobble
const u8 WOBBLE_FRAMES_SHORT = 8;
const u8 WOBBLE_FRAMES_LONG = 12;
} // namespace

// 0x0059CE4C (name is ours)
bool UpdateWobble(s16* x, s16* y, s16* z)
{
    if (s_Unk94FE62 == 0) {
        if (s_Unk94FE61 == 0) {
            return false;
        }
        s_Unk94FE60 = GetRandom(2) == 0;
        s_Unk94FE61 = 0;
        s_Unk94FE62 = s_Unk94FE60 ? WOBBLE_FRAMES_SHORT : WOBBLE_FRAMES_LONG;
        s_Unk94FE64 = GetRandom(0x222) + 0x4FA;
        s_Unk94FE78 = 1.5f + GetRandomF01() * 1.5f;
    }
    if (s_Unk94FE62 != 0) {
        s_Unk94FE62--;
    }
    if (s_Unk94FE61 != 0) {
        s_Unk94FE61--;
    }
    const u32 frame = s_Unk94FE62;
    if (frame == 0) {
        *x = 0;
        *y = 0;
        *z = 0;
        return true;
    }
    s16 swing;
    s16 turn;
    if (s_Unk94FE60) {
        swing = frame << 11;
        turn = (frame << 14) & 0xFFFF;
    } else {
        swing = frame * 0x555;
        turn = ((frame * 0x1555) << 1) & 0xFFFF;
    }
    const f32 amplitude = nn::math::SinIdx(static_cast<u16>(swing)) * static_cast<f32>(s_Unk94FE64);
    *z = static_cast<s16>(amplitude * nn::math::CosIdx(static_cast<u16>(turn)));
    if (s_Unk94FE60) {
        if (frame <= 4) {
            s_Unk94FE7C = nn::math::SinIdx(static_cast<u16>((frame << 29) >> 16)) * (s_Unk94FE78 * 0.5f);
        } else {
            s_Unk94FE7C = nn::math::SinIdx(static_cast<u16>(((frame << 28) + 0xC0000000) >> 16)) * s_Unk94FE78;
        }
    } else {
        if (frame <= 6) {
            s_Unk94FE7C = nn::math::SinIdx(static_cast<u16>(frame * 0x1555)) * (s_Unk94FE78 * 0.5f);
        } else {
            s_Unk94FE7C = nn::math::SinIdx(static_cast<u16>((frame - 6) * 0x1555)) * s_Unk94FE78;
        }
    }
    *x = 0;
    *y = 0;
    return true;
}

// 0x0059C590 (name is ours)
s32 Func59C590(s32 a, s32 b)
{
    if (s_pProc == NULL) {
        return -1;
    }
    return Func150220(s_pProc, a, b);
}

// 0x0059D290 (name is ours)
s32 Func59D290(s32 a, s32 b, s32 c)
{
    if (s_pProc == NULL) {
        return 0;
    }
    if (c == -1) {
        return 0;
    }
    return Func150228(s_pProc, a, b, c);
}

// 0x0059C34C (name is ours)
void SetUnk94FE5C()
{
    s_Unk94FE5C = 1;
}

// 0x0059C360 (name is ours)
const void* GetFgAnimModel(const char* name, bool isSpecial)
{
    if (!(s_IsOutdoor && s_pProc != NULL)) {
        return NULL;
    }
    sead::FixedSafeString<32> path;
    if (isSpecial) {
        sead::StringFormatter formatter(&path);
        formatter.append("%s_s_t").append(name).flush();
    } else {
        sead::StringFormatter formatter(&path);
        formatter.append("%s_t").append(name).flush();
    }
    const char* cstr = path.getCString();
    return nw::gfx::GetModel(reinterpret_cast<const void* const*>(&s_pProc->m_AnimLoader.m_GraphicsFile), cstr);
}

// 0x0059A99C (name is ours)
const void* GetFgModel(const char* name)
{
    if (!(s_IsOutdoor && s_pProc != NULL)) {
        return NULL;
    }
    return nw::gfx::GetModel(reinterpret_cast<const void* const*>(&s_pProc->m_FgLoader.m_GraphicsFile), name);
}
} // namespace fgobj

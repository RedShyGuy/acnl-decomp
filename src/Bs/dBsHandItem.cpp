#include "Bs/dBsHandItem.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcNpc.h"
#include "Ac/dAcPlayer.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Bs/dBsShowMgr.h"
#include "Camera/dCameraBase.h"
#include "demo/demo_Extern.h"
#include "fgobj/fgobj_Api.h"
#include "field/dFdInfo.h"
#include "Human/dHumanModel.h"
#include "Item/item_Api.h"
#include "netgame/netgame_Api.h"
#include "Other/dWorldCurve.h"
#include "sead/seadMathCalcCommon.h"
#include "Sound/sound_Extern.h"
#include "ssys/ma/ma_Math.h"

extern const nn::math::VEC3 VEC3_ZERO;

// 0x009503CC
BsHandItem* BsHandItem::s_pInstance;

namespace {

// Item::m_MoveFrames of the states
const s32 MOVE_FRAMES_APPEAR = 14;
const s32 MOVE_FRAMES_APPEAR_FISH = 1;
const s32 MOVE_FRAMES_HOLD = 3;
const s32 MOVE_FRAMES_TO = 6;
const s32 MOVE_FRAMES_VANISH = 9;
const s32 MOVE_FRAMES_VANISH_HAND = 1;
// the factor of the distance while the item is held near
const f32 DISTANCE_NEAR = 0.8f;
// the frames of ScaleUp (0 .. 14 .. 17 .. 20) with the largest and smallest scale on the way, and of ScaleDown
const s32 SCALE_UP_FRAME_1 = 14;
const s32 SCALE_UP_FRAME_2 = 17;
const s32 SCALE_UP_FRAME_3 = 20;
const f32 SCALE_UP_MAX = 1.125f;
const f32 SCALE_UP_MIN = 0.875f;
const s32 SCALE_DOWN_FRAME = 9;
// the late shrinking: its first frame and the frames
const s32 SCALE_LATE_START = 15;
const s32 SCALE_LATE_FRAMES = 18;
// a smaller item is not drawn
const f32 MIN_DRAW_SCALE = 0.05f;
// the shadow size of the drawn item
const f32 SHADOW_SIZE = 8.0f;

inline void Copy(nn::math::VEC3* out, const nn::math::VEC3& v)
{
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
}

// out goes to target by rate
inline void Lerp(nn::math::VEC3* out, const nn::math::VEC3& target, f32 rate)
{
    const nn::math::VEC3 a(out->x * (1.0f - rate), out->y * (1.0f - rate), out->z * (1.0f - rate));
    const nn::math::VEC3 b(target.x * rate, target.y * rate, target.z * rate);
    const nn::math::VEC3 sum(a.x + b.x, a.y + b.y, a.z + b.z);
    Copy(out, sum);
}

inline f32 Clamp(f32 value, f32 min, f32 max)
{
    if (value < min) {
        return min;
    }
    return value > max ? max : value;
}

// from + change * rate (the parameters are references: the product keeps its sign)
inline f32 Change(const f32& from, const f32& change, f32 rate)
{
    return from + change * rate;
}

// the item at its full size, the scaling starts again at frame
inline void RestartScale(BsHandItem::Item* item, s32 frame)
{
    item->SetScale(item->m_MaxScale);
    s32& counter = item->m_Frame;
    counter = frame;
}

// m_Offset: where the item is, from the target (vanishing)
inline void SetOffset(BsHandItem::Item* item)
{
    const nn::math::VEC3& position = item->m_Position;
    nn::math::VEC3& offset = item->m_Offset;
    sead::Vector3CalcCtr<f32>::sub(offset, position, item->m_Target);
}

inline const nn::math::VEC3* GetActorPosition(const Actor* actor)
{
    return static_cast<const nn::math::VEC3*>(&actor->m_Position);
}

inline AcPlayer* GetPlayer(u32 player)
{
    return PlayerGetActorEntry(static_cast<netgame::PlayerNo>(player & 0xFF), false);
}

// the left hand of the player / of an NPC (false: none)
inline bool GetPlayerHand(nn::math::VEC3* out, u32 player)
{
    HumanModel* model = PlayerGetHumanModel(player & 0xFF);
    return model != NULL && model->GetBonePosition(out, model->m_BoneIndices[HumanModel::BONE_L_HAND], true);
}

inline bool GetNpcHand(nn::math::VEC3* out, const AcNpc* npc)
{
    if (npc == NULL) {
        return false;
    }
    return npc->m_pModel->GetBonePosition(out, npc->m_pModel->m_BoneIndices[HumanModel::BONE_L_HAND], true);
}

// the mouth of an NPC (false: none)
inline bool GetMouth(nn::math::VEC3* out, AcNpc* npc)
{
    if (npc == NULL) {
        return false;
    }
    nn::math::MTX34 matrix;
    if (!npc->m_pModel->GetBoneMatrix(&matrix, npc->m_pModel->m_BoneIndices[HumanModel::BONE_FEEL], false)) {
        return false;
    }
    nn::math::VEC3 position;
    if (!npc->m_Action.m_Emoticon.m_Effects.GetJointPosition(&position, "mouth", 0)) {
        Copy(&position, VEC3_ZERO);
    }
    sead::Vector3CalcCtr<f32>::mul(position, matrix, position);
    Func52EA98(out, &position);
    return true;
}

// a fish or sea creature reaches the ground: target is raised by what is missing to its depth
inline void AdjustFishHeight(nn::math::VEC3* target, const BsHandItem::Item* item, const nn::math::VEC3& hand,
                                           f32 depth, f32 ground)
{
    const f32 height = hand.y - ground;
    depth = Clamp(item->m_Scale.y, 0.0f, 1.0f) * depth;
    Copy(target, item->m_Target);
    target->y += hand.y;
    if (height < depth) {
        target->y += depth - height;
    }
}

// the target of VanishNpc / VanishNpc2 (false: no NPC)
inline bool VanishIntoNpc(BsHandItem::Item* item, AcNpc* npc)
{
    nn::math::VEC3 hand;
    if (!GetNpcHand(&hand, npc)) {
        return false;
    }
    nn::math::VEC3 offset;
    if (item->m_HoldKind == BsHandItem::Item::HOLD_KIND_FISH && npc->GetHandOffset(&offset, true)) {
        ssys::ma::RotateY(&offset, npc->m_Rotation.y);
        sead::Vector3CalcCtr<f32>::add(item->m_Target, hand, offset);
    } else {
        Copy(&item->m_Target, hand);
    }
    nn::math::VEC3 target;
    sead::Vector3CalcCtr<f32>::add(target, item->m_Target, item->m_Offset);
    item->MoveTo(&target, item->m_MoveFrames);
    return true;
}

// the item of the Start functions
inline void StartItem(BsHandItem::Item* item, u32 index, const SvFgName* name, AcNpc* npc, AcNpc* npc2, AcNpc* owner,
                                    u8 state, f32 scale, u8 holdKind, BsHandItem::Drawer* drawer)
{
    item->Reset();
    item->m_Npc.Set(npc);
    if (npc2 != NULL) {
        item->m_Npc2.Set(npc2);
    }
    item->m_OwnerNpc.Set(owner);
    item->m_Item = *name;
    item->m_Wrap = BsHandItem::Item::WRAP_NONE;
    item->m_Player = index;
    item->m_pDrawer = drawer;
    item->m_HoldKind = holdKind;
    item->m_MaxScale = scale;
    item->SetState(state);
    if (!item->m_IsPlaced) {
        Copy(&item->m_Position, item->m_Target);
        item->m_IsPlaced = true;
    }
}

} // namespace

// 0x0018FC04 (name is ours)
bool BsHandItem::End(u32 index, AcNpc* npc)
{
    if (index < ITEM_NUM) {
        Item* item = &m_Items[index];
        if (item->m_Npc.GetNpc() == npc) {
            item->Reset();
            return true;
        }
    }
    return false;
}

// 0x0018FC58 (name is ours)
bool BsHandItem::SetState(u32 index, AcNpc* npc, u8 state)
{
    if (index < ITEM_NUM) {
        Item* item = &m_Items[index];
        if (item->m_Npc.GetNpc() == npc) {
            item->SetState(state);
            return true;
        }
    }
    return false;
}

// 0x0018FC94 (name is ours)
bool BsHandItem::SetWrap(u32 index, AcNpc* npc, u8 wrap)
{
    if (index < ITEM_NUM) {
        Item* item = &m_Items[index];
        if (item->m_Npc.GetNpc() == npc) {
            item->m_Wrap = wrap;
            return true;
        }
    }
    return false;
}

// 0x0018FCC4 (name is ours)
bool BsHandItem::Start(u32 index, const SvFgName* name, AcNpc* npc, u8 state, f32 scale, u8 holdKind, Drawer* drawer)
{
    if (index >= ITEM_NUM) {
        return false;
    }
    Item* item = &m_Items[index];
    StartItem(item, index, name, npc, NULL, npc, state, scale, holdKind, drawer);
    // the plane to the player, else to a place in front of the NPC
    nn::math::VEC3 position;
    const nn::math::VEC3* player = PlayerGetActorPosition(netgame::PLAYER_NO_MY_NO, true);
    if (player != NULL) {
        Copy(&position, *player);
    } else {
        Copy(&position, *GetActorPosition(npc));
        nn::math::VEC3 offset(0.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_XF * 1.5f);
        ssys::ma::RotateY(&offset, npc->m_Rotation.y);
        sead::Vector3CalcCtr<f32>::add(position, position, offset);
    }
    item->m_Plane.Set(&position, GetActorPosition(npc));
    return true;
}

// 0x0018FE50 (name is ours)
bool BsHandItem::SetPlane(u32 index, AcNpc* npc, const nn::math::VEC3* a, const nn::math::VEC3* b)
{
    if (index < ITEM_NUM) {
        Item* item = &m_Items[index];
        if (item->m_Npc.GetNpc() == npc) {
            item->m_Plane.Set(a, b);
            return true;
        }
    }
    return false;
}

// 0x0018FE98 (name is ours)
bool BsHandItem::SetHoldKind(u32 index, AcNpc* npc, u8 holdKind)
{
    if (index < ITEM_NUM) {
        Item* item = &m_Items[index];
        if (item->m_Npc.GetNpc() == npc) {
            item->m_HoldKind = holdKind;
            return true;
        }
    }
    return false;
}

// 0x0018FEC8 (name is ours)
bool BsHandItem::StartNpcToNpc(u32 index, const SvFgName* name, AcNpc* npc, AcNpc* npc2, u8 state, f32 scale, u8 holdKind,
                               Drawer* drawer)
{
    if (index >= ITEM_NUM) {
        return false;
    }
    Item* item = &m_Items[index];
    StartItem(item, index, name, npc, npc2, npc, state, scale, holdKind, drawer);
    item->m_Plane.Set(GetActorPosition(npc), GetActorPosition(npc2));
    return true;
}

// 0x0018FFC0 (name is ours)
bool BsHandItem::StartNpcToNpc(u32 index, const SvFgName* name, AcNpc* npc, AcNpc* npc2, AcNpc* owner, u8 state, f32 scale,
                               u8 holdKind, Drawer* drawer)
{
    if (index >= ITEM_NUM) {
        return false;
    }
    Item* item = &m_Items[index];
    StartItem(item, index, name, npc, npc2, owner, state, scale, holdKind, drawer);
    item->m_Plane.Set(GetActorPosition(npc), GetActorPosition(npc2));
    return true;
}

// 0x001900BC slot 0x30
oml::framework::Result BsHandItem::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x001900C4 slot 0x0C
oml::framework::Result BsHandItem::Initialize()
{
    s_pInstance = this;
    return oml::framework::RESULT_SUCCESS;
}

// 0x001900D8 slot 0x24
oml::framework::Result BsHandItem::Calc()
{
    for (Item* item = m_Items.mBuffer; item != m_Items.mBuffer + ITEM_NUM; item++) {
        if (item->m_State != Item::STATE_NONE) {
            (item->*Item::s_StateFuncs[item->m_State].update)();
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00190138 slot 0x18
oml::framework::Result BsHandItem::Finalize()
{
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x00190150 (name is ours)
bool BsHandItem::SetItem(u32 index, AcNpc* npc, const SvFgName* name, u8 wrap)
{
    if (index < ITEM_NUM) {
        Item* item = &m_Items[index];
        if (item->m_Npc.GetNpc() == npc) {
            item->m_Item = *name;
            item->m_Wrap = wrap;
            return true;
        }
    }
    return false;
}

// 0x00190198
BsHandItem::BsHandItem()
{
    // (only the items are constructed; the factory clears the object before)
}

// 0x00190204 slot 0x00
// 0x001901C8 (deleting dtor)
BsHandItem::~BsHandItem()
{
    // (only the items are destroyed)
}

// 0x001C9E38 (name is ours)
void BsHandItem::Item::SetState(u8 state)
{
    if (s_StateFuncs[state].enter != NULL) {
        (this->*s_StateFuncs[state].enter)();
    }
    m_State = state;
}

// 0x001C9E94 (name is ours)
void BsHandItem::Item::MoveMouth()
{
    nn::math::VEC3 mouth;
    if (!GetMouth(&mouth, m_Npc.GetNpc())) {
        return;
    }
    // (the mouth itself is not used)
    const nn::math::VEC3 target = m_Target;
    MoveTo(&target, m_MoveFrames);
    if (m_MoveFrames > 0) {
        m_MoveFrames--;
    }
}

// 0x001C9F5C (name is ours)
void BsHandItem::Item::MovePlayer()
{
    nn::math::VEC3 hand;
    if (!GetPlayerHand(&hand, m_Player)) {
        return;
    }
    nn::math::VEC3 target;
    switch (m_HoldKind) {
    case HOLD_KIND_HAND:
        Copy(&target, hand);
        break;
    case HOLD_KIND_FISH: {
        CalcPlayerTarget(&m_Target);
        f32 width, depth, height;
        BsShowMgr::GetFishShowSize(&width, &depth, &height, &m_Item);
        const AcPlayer* player = GetPlayer(m_Player);
        // (without the player the original goes to a target that is not set)
        if (player != NULL) {
            AdjustFishHeight(&target, this, hand, depth, player->m_Position.y);
        }
        break;
    }
    case HOLD_KIND_BODY: {
        nn::math::VEC3 offset(0.0f, 0.0f, 17.0f);
        const AcPlayer* player = GetPlayer(m_Player);
        if (player != NULL) {
            HumanModel* model = PlayerGetHumanModel(m_Player & 0xFF);
            if (model != NULL) {
                nn::math::VEC3 base;
                model->GetBonePosition(&base, model->m_BoneIndices[HumanModel::BONE_BASE], true);
                offset.y += -5.0f;
                ssys::ma::RotateY(&offset, player->m_Rotation.y);
                offset.x += base.x;
                offset.z += base.z;
                Copy(&m_Target, offset);
            }
        }
        Copy(&target, m_Target);
        target.y += hand.y;
        break;
    }
    default:
        CalcPlayerTarget(&m_Target);
        Copy(&target, m_Target);
        target.y += hand.y;
        break;
    }
    MoveTo(&target, m_MoveFrames);
    if (m_MoveFrames > 0) {
        m_MoveFrames--;
    }
}

// 0x001CA1CC (name is ours)
void BsHandItem::Item::MoveNpc2()
{
    const AcNpc* npc = m_Npc2.GetNpc();
    nn::math::VEC3 hand;
    if (!GetNpcHand(&hand, npc)) {
        return;
    }
    nn::math::VEC3 target;
    switch (m_HoldKind) {
    case HOLD_KIND_HAND:
        Copy(&target, hand);
        break;
    case HOLD_KIND_HAND_3: {
        nn::math::VEC3 offset(0.0f, -3.0f, 3.0f);
        ssys::ma::RotateY(&offset, npc->m_Rotation.y);
        Copy(&target, hand);
        target.x += offset.x;
        target.y += offset.y;
        target.z += offset.z;
        break;
    }
    case HOLD_KIND_FISH: {
        f32 width, depth, height;
        BsShowMgr::GetFishShowSize(&width, &depth, &height, &m_Item);
        AdjustFishHeight(&target, this, hand, depth, npc->m_Position.y);
        break;
    }
    default:
        Copy(&target, m_Target);
        target.y += hand.y;
        break;
    }
    MoveTo(&target, m_MoveFrames);
    if (m_MoveFrames > 0) {
        m_MoveFrames--;
    }
}

// 0x001CA394 (name is ours)
void BsHandItem::Item::UpdatePlayerHold()
{
    MovePlayer();
    Draw();
}

// 0x001CA3AC (name is ours)
bool BsHandItem::Item::Draw()
{
    AcNpc* npc = m_OwnerNpc.GetNpc();
    if (npc == NULL || !(m_Scale.x > MIN_DRAW_SCALE)) {
        return false;
    }
    if (m_pDrawer != NULL) {
        return m_pDrawer->Draw(&m_Position, &m_Scale);
    }
    if (m_Item.GetKind() == item::KIND_FISH || m_Item.GetKind() == item::KIND_DIVE_FISH) {
        // (the original returns what is left in r0; nobody reads it)
        BsShowMgr::ShowFish(&m_Item, &m_Position, &m_Scale, m_Player & 0xFF);
        return true;
    }
    SvFgName item(m_Item);
    switch (m_Wrap) {
    case WRAP_PRESENT:
        item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_PRESENT));
        break;
    case WRAP_PRESENT_FOR_OTHER:
        item = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_PRESENT_FOR_ANOTHER_VILLAGER_SPRITE));
        break;
    }
    if (item.IsEmpty()) {
        return false;
    }
    return fgobj::PlaceOther(item, &m_Position, &m_Scale, static_cast<s32>(reinterpret_cast<uptr>(npc)), SHADOW_SIZE, true, false,
                             0, false);
}

// 0x001CA544 (name is ours)
bool BsHandItem::Item::ScaleUp()
{
    const s32 frame = m_Frame;
    if (frame >= 0) {
        if (frame <= SCALE_UP_FRAME_1) {
            const f32 rate = static_cast<f32>(frame) * (1.0f / SCALE_UP_FRAME_1);
            SetScale(0.0f + m_MaxScale * SCALE_UP_MAX * rate);
        } else if (frame <= SCALE_UP_FRAME_2) {
            const f32 rate = (static_cast<f32>(frame) - SCALE_UP_FRAME_1) * (1.0f / (SCALE_UP_FRAME_2 - SCALE_UP_FRAME_1));
            const f32 from = m_MaxScale * SCALE_UP_MAX;
            SetScale(from + (m_MaxScale * SCALE_UP_MIN - from) * rate);
        } else if (frame <= SCALE_UP_FRAME_3) {
            const f32 rate = (static_cast<f32>(frame) - SCALE_UP_FRAME_2) * (1.0f / (SCALE_UP_FRAME_3 - SCALE_UP_FRAME_2));
            const f32 from = m_MaxScale * SCALE_UP_MIN;
            SetScale(from + (m_MaxScale - from) * rate);
        } else {
            SetScale(m_MaxScale);
            return true;
        }
    }
    m_Frame = frame + 1;
    return false;
}

// 0x001CA650 (name is ours)
void BsHandItem::Item::VanishNpc()
{
    if (!VanishIntoNpc(this, m_Npc.GetNpc())) {
        return;
    }
    if (m_MoveFrames > 0) {
        Lerp(&m_Offset, VEC3_ZERO, 1.0f / static_cast<f32>(m_MoveFrames));
        m_MoveFrames--;
    } else {
        Copy(&m_Offset, VEC3_ZERO);
    }
}

// 0x001CA7F4 (name is ours)
void BsHandItem::Item::EnterNpcHold()
{
    SetScale(m_MaxScale);
    CalcNpcTarget(&m_Target, 1.0f);
    m_MoveFrames = MOVE_FRAMES_HOLD;
}

// 0x001CA82C (name is ours)
void BsHandItem::Item::UpdateNpcHold()
{
    CalcNpcTarget(&m_Target, 1.0f);
    MoveNpc();
    Draw();
}

// 0x001CA858 (name is ours)
void BsHandItem::Item::EnterToNpc()
{
    CalcNpcTarget(&m_Target, 1.0f);
    m_MoveFrames = MOVE_FRAMES_TO;
}

// 0x001CA87C (name is ours)
bool BsHandItem::Item::ScaleDown()
{
    const s32 frame = m_Frame;
    if (frame >= 0) {
        if (frame > SCALE_DOWN_FRAME) {
            return true;
        }
        const f32 rate = static_cast<f32>(frame) * (1.0f / SCALE_DOWN_FRAME);
        SetScale(Change(m_MaxScale, -m_MaxScale, rate));
    }
    m_Frame = frame + 1;
    return false;
}

// 0x001CA8D0 (name is ours)
void BsHandItem::Item::UpdateToNpc()
{
    CalcNpcTarget(&m_Target, 1.0f);
    MoveNpc();
    Draw();
    if (m_MoveFrames <= 0) {
        SetState(STATE_NPC_HOLD);
    }
}

// 0x001CA918 (name is ours)
void BsHandItem::Item::VanishPlayer()
{
    if (!GetPlayerHand(&m_Target, m_Player)) {
        return;
    }
    nn::math::VEC3 target;
    sead::Vector3CalcCtr<f32>::add(target, m_Target, m_Offset);
    MoveTo(&target, m_MoveFrames);
    if (m_MoveFrames > 0) {
        Lerp(&m_Offset, VEC3_ZERO, 1.0f / static_cast<f32>(m_MoveFrames));
        m_MoveFrames--;
    } else {
        Copy(&m_Offset, VEC3_ZERO);
    }
}

// 0x001CAA58 (name is ours)
void BsHandItem::Item::VanishNpc2()
{
    if (!VanishIntoNpc(this, m_Npc2.GetNpc())) {
        return;
    }
    if (m_MoveFrames > 0) {
        Lerp(&m_Offset, VEC3_ZERO, 1.0f / static_cast<f32>(m_MoveFrames));
        m_MoveFrames--;
    }
}

// 0x001CABDC (name is ours)
void BsHandItem::Item::EnterPlayerHold()
{
    SetScale(m_MaxScale);
}

// 0x001CABF0 (name is ours)
void BsHandItem::Item::EnterNpc2Hold()
{
    SetScale(m_MaxScale);
    CalcNpc2Target(&m_Target, 1.0f);
    m_MoveFrames = MOVE_FRAMES_HOLD;
}

// 0x001CAC28 (name is ours)
void BsHandItem::Item::UpdateNpc2Hold()
{
    CalcNpc2Target(&m_Target, 1.0f);
    MoveNpc2();
    Draw();
}

// 0x001CAC54 (name is ours)
void BsHandItem::Item::EnterNpcAppear()
{
    Copy(&m_Scale, VEC3_ZERO);
    m_Frame = 0;
    GetNpcHand(&m_Position, m_Npc.GetNpc());
    CalcNpcTarget(&m_Target, 1.0f);
    if (m_HoldKind == HOLD_KIND_FISH) {
        m_MoveFrames = MOVE_FRAMES_APPEAR_FISH;
    } else {
        m_MoveFrames = MOVE_FRAMES_APPEAR;
    }
    m_IsPlaced = true;
}

// 0x001CACD8 (name is ours)
void BsHandItem::Item::EnterFree()
{
    SetScale(m_MaxScale);
}

// 0x001CACEC (name is ours)
void BsHandItem::Item::EnterNpcHoldNear()
{
    SetScale(m_MaxScale);
    m_MoveFrames = MOVE_FRAMES_HOLD;
    CalcNpcTarget(&m_Target, DISTANCE_NEAR);
}

// 0x001CAD14 (name is ours)
void BsHandItem::Item::EnterToPlayer()
{
    CalcPlayerTarget(&m_Target);
    m_MoveFrames = MOVE_FRAMES_TO;
}

// 0x001CAD30 (name is ours)
void BsHandItem::Item::EnterToNpc2()
{
    CalcNpc2Target(&m_Target, 1.0f);
    m_MoveFrames = MOVE_FRAMES_TO;
}

// 0x001CAD54 (name is ours)
void BsHandItem::Item::UpdateNpcAppear()
{
    CalcNpcTarget(&m_Target, 1.0f);
    if (ScaleUp()) {
        SetState(STATE_NPC_HOLD);
    }
    MoveNpc();
    Draw();
}

// 0x001CAD9C (name is ours)
void BsHandItem::Item::UpdateFree()
{
    const nn::math::VEC3 target = m_Target;
    MoveTo(&target, m_MoveFrames);
    if (m_MoveFrames > 0) {
        m_MoveFrames--;
    }
    Draw();
}

// 0x001CADE4 (name is ours)
void BsHandItem::Item::UpdateNpcHoldNear()
{
    CalcNpcTarget(&m_Target, DISTANCE_NEAR);
    MoveNpc();
    Draw();
}

// 0x001CAE10 (name is ours)
void BsHandItem::Item::UpdateToPlayer()
{
    MovePlayer();
    Draw();
    if (m_MoveFrames <= 0) {
        SetState(STATE_PLAYER_HOLD);
    }
}

// 0x001CAE44 (name is ours)
void BsHandItem::Item::UpdateToNpc2()
{
    CalcNpc2Target(&m_Target, 1.0f);
    MoveNpc2();
    Draw();
    if (m_MoveFrames <= 0) {
        SetState(STATE_NPC2_HOLD);
    }
}

// 0x001CAE8C (name is ours)
void BsHandItem::Item::EnterToFree()
{
    if (s_pInstance->m_HasFreePosition) {
        Copy(&m_Target, s_pInstance->m_FreePosition);
    } else {
        Copy(&m_Target, m_Position);
    }
    m_MoveFrames = MOVE_FRAMES_TO;
}

// 0x001CAEE4 (name is ours)
void BsHandItem::Item::EnterNpcVanish()
{
    RestartScale(this, 0);
    if (m_Npc.GetNpc() != NULL) {
        GetNpcHand(&m_Target, m_Npc.GetNpc());
        SetOffset(this);
        m_MoveFrames = MOVE_FRAMES_VANISH;
    }
}

// 0x001CAF40 (name is ours)
void BsHandItem::Item::EnterEnd()
{
    Copy(&m_Scale, VEC3_ZERO);
    m_Frame = 0;
}

// 0x001CAF6C (name is ours)
void BsHandItem::Item::UpdateToFree()
{
    const nn::math::VEC3 target = m_Target;
    MoveTo(&target, m_MoveFrames);
    if (m_MoveFrames > 0) {
        m_MoveFrames--;
    }
    Draw();
    if (m_MoveFrames <= 0) {
        SetState(STATE_FREE);
    }
}

// 0x001CAFD4 (name is ours)
void BsHandItem::Item::UpdateNpcVanish()
{
    if (ScaleDown()) {
        Reset();
        return;
    }
    GetNpcHand(&m_Target, m_Npc.GetNpc());
    VanishNpc();
    Draw();
}

// 0x001CB040 (name is ours)
void BsHandItem::Item::UpdateEnd()
{
    Reset();
}

// 0x001CB06C (name is ours)
void BsHandItem::Item::EnterPlayerAppear()
{
    Copy(&m_Scale, VEC3_ZERO);
    m_Frame = -1;
    GetPlayerHand(&m_Position, m_Player);
    const AcPlayer* player = GetPlayer(m_Player);
    if (player != NULL && m_HoldKind == HOLD_KIND_FISH) {
        // the fish is held on the side that the camera sees
        const BsCamera* camera = BsCamera::s_pInstance;
        nn::math::VEC3 front(0.0f, 0.0f, -1.0f);
        nn::math::VEC3 left(-1.0f, 0.0f, 0.0f);
        nn::math::VEC3 direction(0.0f, 0.0f, 1.0f);
        ssys::ma::RotateY(&direction, player->m_Rotation.y);
        if (camera != NULL) {
            const s16 angle = static_cast<s16>(camera->m_pCamera->m_Rotation[1]);
            ssys::ma::RotateY(&front, math::Angle16::Make(static_cast<u16>(angle)));
            ssys::ma::RotateY(&left, math::Angle16::Make(static_cast<u16>(angle)));
        }
        if (direction.x * front.x + direction.z * front.z < 0.0f && direction.x * left.x + direction.z * left.z > 0.0f) {
            m_Side = SIDE_RIGHT;
        } else {
            m_Side = SIDE_LEFT;
        }
    }
    CalcPlayerTarget(&m_Target);
    if (m_HoldKind == HOLD_KIND_FISH) {
        m_MoveFrames = MOVE_FRAMES_APPEAR_FISH;
    } else {
        m_MoveFrames = MOVE_FRAMES_APPEAR;
    }
    m_IsPlaced = true;
}

// 0x001CB210 (name is ours)
void BsHandItem::Item::EnterNpc2Appear()
{
    Copy(&m_Scale, VEC3_ZERO);
    m_Frame = 0;
    GetNpcHand(&m_Position, m_Npc2.GetNpc());
    CalcNpc2Target(&m_Target, 1.0f);
    if (m_HoldKind == HOLD_KIND_FISH) {
        m_MoveFrames = MOVE_FRAMES_APPEAR_FISH;
    } else {
        m_MoveFrames = MOVE_FRAMES_APPEAR;
    }
    m_IsPlaced = true;
}

// 0x001CB294 (name is ours)
void BsHandItem::Item::EnterNpc2HoldNear()
{
    SetScale(m_MaxScale);
    m_MoveFrames = MOVE_FRAMES_HOLD;
    CalcNpc2Target(&m_Target, DISTANCE_NEAR);
}

// 0x001CB2BC (name is ours)
void BsHandItem::Item::UpdatePlayerAppear()
{
    if (ScaleUp()) {
        SetState(STATE_PLAYER_HOLD);
    }
    MovePlayer();
    Draw();
}

// 0x001CB2F0 (name is ours)
void BsHandItem::Item::UpdateNpc2Appear()
{
    CalcNpc2Target(&m_Target, 1.0f);
    if (ScaleUp()) {
        SetState(STATE_NPC2_HOLD);
    }
    MoveNpc2();
    Draw();
}

// 0x001CB338 (name is ours)
void BsHandItem::Item::UpdateNpc2HoldNear()
{
    CalcNpc2Target(&m_Target, DISTANCE_NEAR);
    MoveNpc2();
    Draw();
}

// 0x001CB364 (name is ours)
void BsHandItem::Item::EnterNpcMouth()
{
    RestartScale(this, 0);
    if (m_Npc.GetNpc() != NULL) {
        CalcMouthTarget(&m_Target, 1.0f);
        m_MoveFrames = MOVE_FRAMES_VANISH;
    }
}

// 0x001CB3B0 (name is ours)
void BsHandItem::Item::EnterPlayerVanish()
{
    RestartScale(this, -1);
    if (GetPlayer(m_Player) != NULL) {
        GetPlayerHand(&m_Target, m_Player);
        SetOffset(this);
        m_MoveFrames = m_HoldKind == HOLD_KIND_HAND ? MOVE_FRAMES_VANISH_HAND : MOVE_FRAMES_VANISH;
    }
}

// 0x001CB438 (name is ours)
void BsHandItem::Item::EnterNpc2Vanish()
{
    RestartScale(this, 0);
    if (m_Npc2.GetNpc() != NULL) {
        GetNpcHand(&m_Target, m_Npc2.GetNpc());
        SetOffset(this);
        m_MoveFrames = MOVE_FRAMES_VANISH;
    }
}

// 0x001CB494 (name is ours)
void BsHandItem::Item::UpdateNpcMouth()
{
    if (m_Frame >= 0 && m_Frame >= SCALE_LATE_START) {
        const f32 rate = static_cast<f32>(m_Frame - SCALE_LATE_START) * (1.0f / SCALE_LATE_FRAMES);
        SetScale(Change(m_MaxScale, -m_MaxScale, rate));
    }
    m_Frame++;
    CalcMouthTarget(&m_Target, 1.0f);
    MoveMouth();
    Draw();
}

// 0x001CB510 (name is ours)
void BsHandItem::Item::UpdatePlayerVanish()
{
    if (ScaleDown()) {
        Reset();
        return;
    }
    GetPlayerHand(&m_Target, m_Player);
    VanishPlayer();
    Draw();
}

// 0x001CB588 (name is ours)
void BsHandItem::Item::UpdateNpc2Vanish()
{
    if (ScaleDown()) {
        Reset();
        return;
    }
    GetNpcHand(&m_Target, m_Npc2.GetNpc());
    VanishNpc2();
    Draw();
}

// 0x001CB5F4 (name is ours)
void BsHandItem::Item::EnterNpc2VanishLate()
{
    RestartScale(this, 0);
    if (m_Npc2.GetNpc() != NULL) {
        GetNpcHand(&m_Target, m_Npc2.GetNpc());
        SetOffset(this);
        m_MoveFrames = MOVE_FRAMES_VANISH;
    }
}

// 0x001CB650 (name is ours)
void BsHandItem::Item::UpdateNpc2VanishLate()
{
    if (m_Frame >= 0 && m_Frame >= SCALE_LATE_START) {
        const f32 rate = static_cast<f32>(m_Frame - SCALE_LATE_START) * (1.0f / SCALE_LATE_FRAMES);
        SetScale(Change(m_MaxScale, -m_MaxScale, rate));
    }
    m_Frame++;
    GetNpcHand(&m_Target, m_Npc2.GetNpc());
    VanishNpc2();
    Draw();
}

// 0x001CB6D4 (name is ours)
bool BsHandItem::Item::MoveTo(const nn::math::VEC3* target, s32 frames)
{
    if (frames > 0) {
        Lerp(&m_Position, *target, 1.0f / static_cast<f32>(frames));
        return false;
    }
    Copy(&m_Position, *target);
    return true;
}

// 0x001CB7B8 (name is ours)
void BsHandItem::Item::MoveNpc()
{
    const AcNpc* npc = m_Npc.GetNpc();
    nn::math::VEC3 hand;
    if (!GetNpcHand(&hand, npc)) {
        return;
    }
    nn::math::VEC3 target;
    switch (m_HoldKind) {
    case HOLD_KIND_HAND:
        Copy(&target, hand);
        break;
    case HOLD_KIND_HAND_3: {
        nn::math::VEC3 offset(0.0f, -3.0f, 3.0f);
        ssys::ma::RotateY(&offset, npc->m_Rotation.y);
        Copy(&target, hand);
        target.x += offset.x;
        target.y += offset.y;
        target.z += offset.z;
        break;
    }
    case HOLD_KIND_FISH: {
        f32 width, depth, height;
        BsShowMgr::GetFishShowSize(&width, &depth, &height, &m_Item);
        AdjustFishHeight(&target, this, hand, depth, npc->m_Position.y);
        break;
    }
    default:
        Copy(&target, m_Target);
        target.y += hand.y;
        break;
    }
    MoveTo(&target, m_MoveFrames);
    if (m_MoveFrames > 0) {
        m_MoveFrames--;
    }
}

// 0x001CB97C
BsHandItem::Item::Item()
    : m_State(STATE_NONE), m_HoldKind(HOLD_KIND_FRONT), m_Player(0), m_Frame(0), m_MoveFrames(0), m_MaxScale(1.0f),
      m_Wrap(WRAP_NONE), m_Side(SIDE_NONE), m_IsPlaced(false), m_pDrawer(NULL)
{
}

// 0x001CBA00
BsHandItem::Item::~Item()
{
    // (only the members are destroyed)
}

inline BsHandItem::Plane::Plane() : m_Normal(static_cast<const nn::math::VEC3_&>(VEC3_ZERO)), m_Distance(0.0f) {}

// 0x002B865C (name is ours)
void BsHandItem::Plane::Set(const nn::math::VEC3* a, const nn::math::VEC3* b)
{
    const BsCamera* camera = BsCamera::s_pInstance;
    nn::math::VEC3 view(0.0f, 0.0f, -1.0f);
    if (camera != NULL) {
        ssys::ma::RotateY(&view, math::Angle16::Make(static_cast<u16>(camera->m_pCamera->m_Rotation[1])));
    }
    sead::Vector3CalcCtr<f32>::sub(m_Normal, *a, *b);
    m_Normal.y = 0.0f;
    if (!ssys::ma::Normalize(&m_Normal)) {
        m_Normal.x = 0.0f;
        m_Normal.y = 0.0f;
        m_Normal.z = 1.0f;
    }
    const f32 rate = 0.5f + (m_Normal.x * view.x + m_Normal.z * view.z) * 0.1f;
    nn::math::VEC3 point;
    sead::Vector3CalcCtr<f32>::multScalar(point, *a, 1.0f - rate);
    sead::Vector3CalcCtr<f32>::multScalarAdd(point, rate, *b, point);
    m_Distance = -(m_Normal.x * point.x) - m_Normal.z * point.z;
}

// 0x0070E6C4 (name is ours)
bool BsHandItem::Item::CalcNpcTarget(nn::math::VEC3* out, f32 distance)
{
    AcNpc* npc = m_Npc.GetNpc();
    if (npc == NULL) {
        return false;
    }
    nn::math::VEC3 result(0.0f, 0.0f, 16.0f);
    nn::math::VEC3 offset;
    if (!npc->GetHandOffset(&offset, m_HoldKind == HOLD_KIND_FISH)) {
        Copy(&offset, VEC3_ZERO);
    }
    nn::math::VEC3 hand;
    if (m_HoldKind != HOLD_KIND_FRONT && GetNpcHand(&hand, m_Npc.GetNpc())) {
        if (m_HoldKind == HOLD_KIND_FISH) {
            f32 width, depth, height;
            BsShowMgr::GetFishShowSize(&width, &depth, &height, &m_Item);
            offset.z += height * Clamp(m_Scale.x, 0.5f, 1.0f);
            ssys::ma::RotateY(&offset, npc->m_Rotation.y);
            sead::Vector3CalcCtr<f32>::add(hand, hand, offset);
            result.x = hand.x;
            result.z = hand.z;
            result.y += offset.y;
        } else {
            result.x = hand.x;
            result.y = 0.0f;
            result.z = hand.z;
        }
    } else {
        result.x += offset.x;
        result.y += offset.y;
        result.z = (result.z + offset.z) * distance;
        ssys::ma::RotateY(&result, npc->m_Rotation.y);
        result.x += npc->m_Position.x;
        result.z += npc->m_Position.z;
    }
    m_Plane.Push(&result, GetActorPosition(npc));
    Copy(out, result);
    return true;
}

// 0x0070E8F0 (name is ours)
bool BsHandItem::Item::CalcMouthTarget(nn::math::VEC3* out, f32)
{
    AcNpc* npc = m_Npc.GetNpc();
    if (npc == NULL) {
        return false;
    }
    nn::math::VEC3 result(0.0f, -6.0f, 16.0f);
    nn::math::VEC3 offset = VEC3_ZERO;
    nn::math::VEC3 side(1.0f, 0.0f, 0.0f);
    nn::math::VEC3 mouth;
    if (GetMouth(&mouth, m_Npc.GetNpc())) {
        // the mouth in the middle of the NPC
        ssys::ma::RotateY(&side, npc->m_Rotation.y);
        nn::math::VEC3 difference;
        sead::Vector3CalcCtr<f32>::sub(difference, mouth, *GetActorPosition(npc));
        const f32 shift = -(difference.x * side.x) - difference.z * side.z;
        sead::Vector3CalcCtr<f32>::multScalarAdd(difference, shift, side, difference);
        sead::Vector3CalcCtr<f32>::add(mouth, difference, *GetActorPosition(npc));
        if (m_HoldKind == HOLD_KIND_FISH) {
            f32 width, depth, height;
            BsShowMgr::GetFishShowSize(&width, &depth, &height, &m_Item);
            offset.z += height;
            ssys::ma::RotateY(&offset, npc->m_Rotation.y);
            sead::Vector3CalcCtr<f32>::add(mouth, mouth, offset);
            Copy(&result, mouth);
        } else {
            ssys::ma::RotateY(&result, npc->m_Rotation.y);
            result.y *= m_Scale.y;
            result.x += npc->m_Position.x;
            result.y += mouth.y;
            result.z += npc->m_Position.z;
        }
    }
    m_Plane.Push(&result, GetActorPosition(npc));
    Copy(out, result);
    return true;
}

// 0x0070EB3C (name is ours)
bool BsHandItem::Item::CalcPlayerTarget(nn::math::VEC3* out)
{
    nn::math::VEC3 result(0.0f, 0.0f, 15.0f);
    const AcPlayer* player = GetPlayer(m_Player);
    if (player == NULL) {
        return false;
    }
    nn::math::VEC3 hand;
    if (m_HoldKind != HOLD_KIND_FRONT && GetPlayerHand(&hand, m_Player)) {
        if (m_HoldKind == HOLD_KIND_FISH) {
            f32 width, depth, height;
            BsShowMgr::GetFishShowSize(&width, &depth, &height, &m_Item);
            nn::math::VEC3 offset(m_Side == SIDE_RIGHT ? 3.0f : -3.0f, 0.0f, 3.0f);
            offset.z += height * Clamp(m_Scale.x, 0.5f, 1.0f);
            ssys::ma::RotateY(&offset, player->m_Rotation.y);
            sead::Vector3CalcCtr<f32>::add(hand, hand, offset);
            result.x = hand.x;
            result.z = hand.z;
            result.y += offset.y;
        } else {
            result.x = hand.x;
            result.y = 0.0f;
            result.z = hand.z;
        }
    } else {
        result.y += -6.5f;
        ssys::ma::RotateY(&result, player->m_Rotation.y);
        result.x += player->m_Position.x;
        result.z += player->m_Position.z;
    }
    m_Plane.Push(&result, GetActorPosition(player));
    Copy(out, result);
    return true;
}

// 0x0070ED2C (name is ours)
bool BsHandItem::Item::CalcNpc2Target(nn::math::VEC3* out, f32 distance)
{
    AcNpc* npc = m_Npc2.GetNpc();
    if (npc == NULL) {
        return false;
    }
    nn::math::VEC3 result(0.0f, 0.0f, 16.0f);
    nn::math::VEC3 offset;
    if (!npc->GetHandOffset(&offset, m_HoldKind == HOLD_KIND_FISH)) {
        Copy(&offset, VEC3_ZERO);
    }
    nn::math::VEC3 hand;
    // (the hand is that of the first NPC, also in the original)
    if (m_HoldKind != HOLD_KIND_FRONT && GetNpcHand(&hand, m_Npc.GetNpc())) {
        if (m_HoldKind == HOLD_KIND_FISH) {
            f32 width, depth, height;
            BsShowMgr::GetFishShowSize(&width, &depth, &height, &m_Item);
            offset.z += height * Clamp(m_Scale.x, 0.5f, 1.0f);
            ssys::ma::RotateY(&offset, npc->m_Rotation.y);
            sead::Vector3CalcCtr<f32>::add(hand, hand, offset);
            result.x = hand.x;
            result.z = hand.z;
            result.y += offset.y;
        } else {
            result.x = hand.x;
            result.y = 0.0f;
            result.z = hand.z;
        }
    } else {
        result.x += offset.x;
        result.y += offset.y;
        result.z = (result.z + offset.z) * distance;
        ssys::ma::RotateY(&result, npc->m_Rotation.y);
        result.x += npc->m_Position.x;
        result.z += npc->m_Position.z;
    }
    m_Plane.Push(&result, GetActorPosition(npc));
    Copy(out, result);
    return true;
}

// 0x0071DCB0 (name is ours)
void BsHandItem::Plane::Push(nn::math::VEC3* position, const nn::math::VEC3* base) const
{
    const f32 baseSide = m_Normal.x * base->x + m_Normal.z * base->z + m_Distance;
    const f32 side = m_Normal.x * position->x + m_Normal.z * position->z + m_Distance;
    if ((baseSide > 0.0f && side < 0.0f) || (baseSide < 0.0f && side > 0.0f)) {
        sead::Vector3CalcCtr<f32>::multScalarAdd(*position, -side, m_Normal, *position);
    }
}

#include "Bs/dBsShowMgr.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcObjectShow.h"
#include "Ac/dAcPlayer.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Bs/dBsInsectFieldMgr.h"
#include "field/dFdInfo.h"
#include "Human/dHumanModel.h"
#include "Item/item_Api.h"
#include "netgame/dPacketId.h"
#include "Other/dActor.h"
#include "Other/dBookParameterAccess.h"
#include "Other/dExplainBookContent.h"
#include "Other/dHeapInit.h"
#include "Other/dProcMgr.h"
#include "sead/hostio/seadNode.h"
#include "sead/seadExpHeap.h"
#include "sead/seadFileDeviceMgr.h"
#include "sead/seadNew.h"
#include "ssys/ma/dFileData.h"
#include "ssys/ma/ma_Math.h"
#include "stage/stage_Api.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPlayer.h"

// the escape of the insects of the field (Insect/InsectFieldParameter.bin at 0x888)
// 0x0094E774
const InsectEscapeParam* g_pInsectEscapeParam;
// the other parts of Insect/InsectFieldParameter.bin (set by BsShowMgr::Initialize, read by the insects; names after the
// offsets, meanings unknown)
// 0x0094E788
const u8* g_pInsectFieldParam1B8;
// 0x0094E78C
const u8* g_pInsectFieldParam3F8;
// 0x0094E790
const u8* g_pInsectFieldParam510;
// 0x0094E794
const u8* g_pInsectFieldParam4B0;
// 0x0094E798
const u8* g_pInsectFieldParam618;
// 0x0094E79C
const u8* g_pInsectFieldParam5C8;
// 0x0094E7A0
const u8* g_pInsectFieldParam1FC;
// 0x0094E7A4
const u8* g_pInsectFieldParam040;
// 0x0094E7A8
const u8* g_pInsectFieldParam028;

// 0x0095164C
BsShowMgr* BsShowMgr::s_pInstance;
// 0x00951650
BsShowMgr::ShowParamAccess* BsShowMgr::s_pShowParam;
// 0x00951654
BsShowMgr::InsectFdParamAccess* BsShowMgr::s_pInsectFdParam;

// (RTTI N12_GLOBAL__N_115ShowParamAccessE; in the anonymous namespace of the original)
// vtable 0x00855268 (vptr 0x00855270), offset_to_top 0, 3 entries
class BsShowMgr::ShowParamAccess : public sead::hostio::Node
{
public:
    ShowParamAccess() : m_pData(NULL) {}
    virtual ~ShowParamAccess(); // 0x004DD484 slot 0x04

    ssys::ma::FileData m_File; // 0x04
    const u8* m_pData;         // 0x14
};

// (RTTI N12_GLOBAL__N_119InsectFdParamAccessE; in the anonymous namespace of the original)
// vtable 0x0085527C (vptr 0x00855284), offset_to_top 0, 4 entries
class BsShowMgr::InsectFdParamAccess : public sead::hostio::Node
{
public:
    InsectFdParamAccess() {}
    virtual ~InsectFdParamAccess(); // 0x004DD554 slot 0x04
    // (slot 0x0C of the vtable: 0x0057EB0C, the default of the host I/O nodes)

    u8* m_pData; // 0x04
};

namespace {

// the size of the heap
const u32 HEAP_SIZE = 0x2800;
// the stages without the showing
const u32 NO_SHOW_STAGE_KINDS = stage::KIND_SCREEN | stage::KIND_INCLUDE_SAVE;
// ShowPacket::cmd of a shown item
const u32 SHOW_PACKET_CMD = 1;
// the scale of the positions in the packets
const u32 POSITION_SCALE = 4;
// the offsets of the tables in Insect/InsectFishShowParam.bin: the show parameters by item::ToInsectFishID, the sizes by
// Func61643C (three f32 each) and a factor of the sizes
const u32 SHOW_PARAM_OFFSET = 0x68C;
const u32 SHOW_SIZE_OFFSET = 0xEE8;
const u32 SHOW_SIZE_FACTOR_OFFSET = 0xBE8;
// the constants of GetShowSize (meanings unknown)
const f32 SHOW_SIZE_FACTOR_SCALE = 69.0f;
const f32 SHOW_SIZE_BASE = 40.0f;
const f32 SHOW_SIZE_RANGE = 20.0f;

// the show parameters of a fish or insect (other ids: the first)
DECOMP_ALWAYS_INLINE const BsShowMgr::ShowParam* GetShowParam(u32 id)
{
    if (id >= BsShowMgr::SHOW_PARAM_NUM) {
        id = 0;
    }
    return reinterpret_cast<const BsShowMgr::ShowParam*>(BsShowMgr::s_pShowParam->m_pData + SHOW_PARAM_OFFSET) + id;
}

// the table of the insects in the hand (by item::ToInsectFishID)
const u32 INSECT_PARAM_OFFSET = 0x10;
// item::ToInsectFishID of two insects
const u32 INSECT_ID_BEE = SvFgName::NAME_BEE - SvFgName::NAME_COMMON_BUTTERFLY;
const u32 INSECT_ID_FLEA = SvFgName::NAME_FLEA - SvFgName::NAME_COMMON_BUTTERFLY;

// an insect or another item that is shown like one
DECOMP_ALWAYS_INLINE bool IsInsectKind(item::Kind kind)
{
    return kind == item::KIND_INSECT || kind == item::KIND_SNOW_CRYSTAL || kind == item::KIND_FEATHER ||
           kind == item::KIND_AMULET || kind == item::KIND_SMP;
}

// (the same, the kind asked for every test)
DECOMP_ALWAYS_INLINE bool IsInsectItem(const SvFgName* item)
{
    return item->GetKind() == item::KIND_INSECT || item->GetKind() == item::KIND_SNOW_CRYSTAL ||
           item->GetKind() == item::KIND_FEATHER || item->GetKind() == item::KIND_AMULET || item->GetKind() == item::KIND_SMP;
}

// the insect of the field with the serial that may be shown (NULL: none or shown already)
DECOMP_ALWAYS_INLINE AcInsectFieldBase* FindFreeInsect(u8 serial)
{
    AcInsectFieldBase* insect = NULL;
    if (BsInsectFieldMgr::s_pInstance != NULL) {
        BsInsectFieldMgr::ListInsectEntry* entry = BsInsectFieldMgr::s_pInstance->FindEntryBySerial(serial);
        if (entry != NULL) {
            AcInsectFieldBase* actor = entry->actor;
            if (actor == NULL || actor->m_State == AcInsectFieldBase::STATE_SHOWN) {
                return NULL;
            }
            insect = actor;
        }
    }
    return insect;
}

// the insect of the field with the serial (NULL: none)
DECOMP_ALWAYS_INLINE AcInsectFieldBase* FindInsect(u8 serial)
{
    BsInsectFieldMgr::ListInsectEntry* entry = BsInsectFieldMgr::s_pInstance->FindEntryBySerial(serial);
    if (entry == NULL) {
        return NULL;
    }
    return entry->actor;
}

// the insect is shown by a player: it enters the slot of the player
DECOMP_ALWAYS_INLINE void LinkInsect(BsShowMgr* mgr, AcInsectFieldBase* insect, u32 player)
{
    AcInsectFieldBase::Link* link = &mgr->m_Links[player];
    if (link->pInsect != NULL) {
        link->pInsect->LeaveLink(link);
    }
    insect->EnterLink(link);
}

// the step of the packet; also the request of the own player
DECOMP_ALWAYS_INLINE void SetStep(BsShowMgr* mgr, BsShowMgr::InsectPacket* packet, u8 step)
{
    packet->step = step;
    if (netgame::GetMyPlayerNo() == packet->player) {
        mgr->m_Packet.step = step;
    }
}

} // namespace

// 0x002BBA6C (folded)
BsShowMgr::InsectPacket::InsectPacket()
{
    serial = 0;
    step = STEP_NONE;
    player = 0;
    _unk1_6 = 0;
}

// 0x002BBA5C (name is ours)
void BsShowMgr::InsectPacket::Clear()
{
    step = STEP_NONE;
}

// 0x002BBA20 (name is ours)
void BsShowMgr::InsectPacket::SetRequest(u32 unused, u8 serialNo)
{
    serial = serialNo;
    step = STEP_REQUEST;
    player = netgame::GetMyPlayerNo();
}

// 0x006D9C44
void Func6D9C44(const SvFgName* item)
{
    if (BsShowMgr::s_pInstance != NULL && BsShowMgr::s_pInstance->m_Shows[netgame::GetMyPlayerNo()] != NULL) {
        BsShowMgr::s_pInstance->m_Shows[netgame::GetMyPlayerNo()]->ShowInBook(item);
    }
}

// 0x006D9C98 (name is ours)
bool BsShowMgr::RequestInsect(u32 unused, u8 serial)
{
    if (s_pInstance == NULL) {
        return false;
    }
    InsectPacket* packet = &s_pInstance->m_Packet;
    if (netgame::IsMultiPlayer()) {
        if (packet->IsRequested()) {
            return false;
        }
        packet->SetRequest(unused, serial);
        s_pInstance->RequestShowInsect(packet, serial);
        if (!netgame::IsStageControl()) {
            InsectPacket copy = *packet;
            copy.step = InsectPacket::STEP_UNKNOWN_6;
            netgame::EnqueuePacket(netgame::PACKET_SHOW_INSECT, netgame::PLAYER_NO_TARGET_ALL, &copy, sizeof(copy));
        }
    } else {
        packet->SetRequest(unused, serial);
        packet->step = InsectPacket::STEP_ACCEPT;
        if (BsInsectFieldMgr::s_pInstance != NULL) {
            AcInsectFieldBase* insect = FindInsect(serial);
            AcInsectFieldBase::Link* link = &s_pInstance->m_Links[netgame::GetMyPlayerNo()];
            if (link->pInsect != NULL) {
                link->pInsect->LeaveLink(link);
            }
            if (insect != NULL) {
                insect->EnterLink(link);
            }
        }
    }
    return true;
}

// 0x006D9DBC (name is ours)
u8 BsShowMgr::GetInsectStep(u32, u8 serial)
{
    if (s_pInstance == NULL || s_pInstance->m_Packet.serial != serial) {
        return InsectPacket::STEP_REFUSE;
    }
    const u8 step = s_pInstance->m_Packet.step;
    if (step == InsectPacket::STEP_UNKNOWN_4 || step == InsectPacket::STEP_TO_HAND || step == InsectPacket::STEP_NONE) {
        return InsectPacket::STEP_REFUSE;
    }
    return step;
}

// 0x006D9DFC (name is ours)
void BsShowMgr::ShowInHand(const SvFgName* item, const nn::math::VEC3* position, const nn::math::VEC3* scale, u32 player)
{
    if (s_pInstance == NULL || s_pInstance->m_Shows[player] == NULL) {
        return;
    }
    math::Angle16 angle;
    angle.value = 0;
    nn::math::VEC3 showScale(1.0f, 1.0f, 1.0f);
    nn::math::VEC3 showPosition(position->x, position->y + 1.0f, position->z + 1.0f);
    if (stage::IsKind(stage::KIND_HOUSE_OR_GALLERY, stage::GetCurrent())) {
        nn::math::VEC3 playerPosition(0.0f, 0.0f, 0.0f);
        math::Angle16 playerAngle;
        playerAngle.value = 0;
        if (PlayerGetPositionAndAngle(&playerPosition, &playerAngle, player, true)) {
            angle = playerAngle;
        }
    }
    u32 id = item::ToInsectFishID(*item);
    const ShowParam* param;
    if (IsInsectKind(item->GetKind())) {
        if (id >= INSECT_PARAM_NUM) {
            id = 0;
        }
        param = reinterpret_cast<const ShowParam*>(s_pShowParam->m_pData + INSECT_PARAM_OFFSET) + id;
    } else {
        param = GetShowParam(id);
    }
    showScale.x = param->scale;
    showScale.y = param->scale;
    showScale.z = param->scale;
    nn::math::VEC3 offset(param->offset.x, param->offset.y, param->offset.z);
    if (static_cast<s16>(angle.value) != 0) {
        ssys::ma::RotateY(&offset, angle);
    }
    showPosition.x += offset.x;
    showPosition.y += offset.y;
    showPosition.z += offset.z;
    showScale.x *= scale->x;
    showScale.y *= scale->y;
    showScale.z *= scale->z;
    s_pInstance->m_Shows[player]->ShowAt(item, &showPosition, &showScale, param->rotationY, static_cast<s16>(angle.value), true);
}

// 0x006DA024 (name is ours)
bool BsShowMgr::Release(const SvFgName* item, const nn::math::VEC3* position, u32 player, const nn::math::VEC3* target,
                        bool isInsect)
{
    if (s_pInstance == NULL || s_pInstance->m_Shows[player] == NULL) {
        return false;
    }
    const item::Kind kind = item->GetKind();
    if (IsInsectKind(kind)) {
        const u32 id = item::ToInsectFishID(*item);
        if (id != INSECT_ID_FLEA) {
            if (id == INSECT_ID_BEE) {
                EndInsect(player);
            } else if (isInsect) {
                InsectPacket* packet = &s_pInstance->m_Packet;
                AcInsectFieldBase* insect = s_pInstance->m_Links[player].pInsect;
                if (insect != NULL) {
                    insect->HoldAt(position);
                }
                if (netgame::IsMultiPlayer()) {
                    if (netgame::GetMyPlayerNo() == player) {
                        packet->step = InsectPacket::STEP_TO_HAND;
                        netgame::EnqueuePacket(netgame::PACKET_SHOW_INSECT, netgame::PLAYER_NO_TARGET_ALL, packet,
                                               sizeof(*packet));
                    }
                } else {
                    packet->Clear();
                }
                return true;
            }
        }
        return s_pInstance->m_Shows[player]->ReleaseInsect(item, position);
    }
    if (kind != item::KIND_FISH && kind != item::KIND_DIVE_FISH && kind != item::KIND_DIVE_FISH_EGG && kind != item::KIND_FISH_EGG) {
        return false;
    }
    // (both branches of the original test the same)
    const SvFgName* shown = &s_pInstance->m_Shows[player]->m_Item;
    if (netgame::IsMultiPlayer()) {
        const bool isFishShown = shown->GetKind() == item::KIND_FISH || shown->GetKind() == item::KIND_DIVE_FISH;
        s_pInstance->m_Shows[player]->ReleaseFish(item, position, target, isFishShown);
    } else {
        const bool isFishShown = shown->GetKind() == item::KIND_FISH || shown->GetKind() == item::KIND_DIVE_FISH;
        s_pInstance->m_Shows[player]->ReleaseFish(item, position, target, isFishShown);
    }
    return true;
}

// 0x006DA210 (name is ours)
const nn::math::VEC3* BsShowMgr::GetShownPosition(u32 player, u8* value)
{
    if (s_pInstance == NULL) {
        return NULL;
    }
    AcInsectFieldBase* insect = s_pInstance->m_Links[player].pInsect;
    if (insect != NULL) {
        return static_cast<const nn::math::VEC3*>(&insect->m_Position);
    }
    return s_pInstance->m_Shows[player]->GetShownPosition(value);
}

// 0x006DA24C (name is ours)
bool BsShowMgr::IsInsectShown()
{
    return s_pInstance != NULL && s_pInstance->m_Links[netgame::GetMyPlayerNo()].pInsect != NULL;
}

// 0x006DA280 (name is ours)
u8* BsShowMgr::GetInsectFieldParam()
{
    if (s_pInsectFdParam == NULL) {
        return NULL;
    }
    return s_pInsectFdParam->m_pData;
}

// 0x006DA298 (name is ours)
bool BsShowMgr::GetFishShowSize(f32* width, f32* depth, f32* height, const SvFgName* item)
{
    const item::Kind kind = item->GetKind();
    if (kind != item::KIND_FISH && kind != item::KIND_DIVE_FISH) {
        return false;
    }
    GetShowSize(width, depth, height, *item);
    return true;
}

// 0x006DA2E0 (name is ours)
void BsShowMgr::ShowFish(const SvFgName* item, const nn::math::VEC3* position, const nn::math::VEC3* scale, u32 player)
{
    if (s_pInstance == NULL || s_pInstance->m_Shows[player] == NULL) {
        return;
    }
    nn::math::VEC3 showPosition(position->x, position->y + 1.0f, position->z + 1.0f);
    const f32 rate = GetShowSize(NULL, NULL, NULL, *item);
    nn::math::VEC3 showScale(scale->x, scale->y, scale->z);
    showScale.x *= rate;
    showScale.y *= rate;
    showScale.z *= rate;
    s_pInstance->m_Shows[player]->ShowAt(item, &showPosition, &showScale, 0, 0, false);
}

// 0x006DA3B4 (name is ours)
void BsShowMgr::EndInsect(u32 player)
{
    if (netgame::IsMultiPlayer()) {
        if (netgame::GetMyPlayerNo() == player && IsInsectItem(&s_pInstance->m_Shows[player]->m_Item)) {
            InsectPacket* packet = &s_pInstance->m_Packet;
            if (netgame::IsStageControl()) {
                AcInsectFieldBase* insect = FindInsect(packet->serial);
                if (insect != NULL) {
                    insect->Stop();
                }
            } else {
                packet->step = InsectPacket::STEP_UNKNOWN_4;
                netgame::EnqueuePacket(netgame::PACKET_SHOW_INSECT, netgame::PLAYER_NO_TARGET_ALL, packet, sizeof(*packet));
            }
        }
    } else if (IsInsectItem(&s_pInstance->m_Shows[player]->m_Item)) {
        InsectPacket* packet = &s_pInstance->m_Packet;
        AcInsectFieldBase* insect = FindInsect(packet->serial);
        if (insect != NULL) {
            insect->Stop();
        }
        packet->Clear();
    }
}

// 0x006DA544 (its code falls into the next function; name is ours)
void BsShowMgr::Hide(const AcPlayer* player)
{
    Hide(player->m_PlayerNo);
}

// 0x006DA54C (name is ours)
void BsShowMgr::Hide(u32 player)
{
    if (s_pInstance == NULL) {
        return;
    }
    AcObjectShow* show = s_pInstance->m_Shows[player];
    if (show == NULL || show->m_State == 0) {
        return;
    }
    show->m_State = 0;
    if (netgame::IsMultiPlayer() && netgame::GetMyPlayerNo() == player) {
        const u8 packet[sizeof(ShowPacket)] = {0, 0, 0, 0};
        netgame::EnqueuePacket(netgame::PACKET_SHOW, netgame::PLAYER_NO_TARGET_ALL, packet, sizeof(packet));
    }
}

// 0x006DA5C8 (its code falls into the next function; name is ours)
bool BsShowMgr::IsShowState3(const AcPlayer* player)
{
    return IsShowState3(player->m_PlayerNo);
}

// 0x006DA5D0 (name is ours)
bool BsShowMgr::IsShowState3(u32 player)
{
    if (s_pInstance == NULL) {
        return false;
    }
    AcObjectShow* show = s_pInstance->m_Shows[player];
    return show != NULL && show->m_State == 3;
}

// 0x006DA60C (name is ours)
void BsShowMgr::End(const SvFgName* item, u32 player)
{
    if (s_pInstance == NULL) {
        return;
    }
    const item::Kind kind = item->GetKind();
    if (IsInsectKind(kind)) {
        if (item::ToInsectFishID(*item) != INSECT_ID_FLEA) {
            EndInsect(player);
        }
    } else if (kind == item::KIND_FISH || kind == item::KIND_DIVE_FISH || kind == item::KIND_DIVE_FISH_EGG ||
               kind == item::KIND_FISH_EGG) {
        // (only asks for the kind of the shown item: nothing is left of what followed)
        const SvFgName* shown = &s_pInstance->m_Shows[player]->m_Item;
        if (netgame::IsMultiPlayer()) {
            if (shown->GetKind() != item::KIND_FISH) {
                shown->GetKind();
            }
        } else if (shown->GetKind() != item::KIND_FISH) {
            shown->GetKind();
        }
    }
}

// 0x006DA6E0
void BsShowMgr::InitializeFromPacket(netgame::PlayerNo sender, const ShowPacket& packet)
{
    if (s_pInstance == NULL || s_pInstance->m_Shows[sender] == NULL) {
        return;
    }
    const u32 id = packet.id;
    const SvFgName item = Func616DB8(id, 0);
    nn::math::VEC3 position;
    position.x = static_cast<f32>(packet.x * POSITION_SCALE);
    position.z = static_cast<f32>(packet.z * POSITION_SCALE);
    position.y = FdInfo::GetSurfaceHeight(position, FIELD_NAME_CURRENT);
    const ShowParam* param =
        reinterpret_cast<const ShowParam*>(s_pShowParam->m_pData + SHOW_PARAM_OFFSET) + id;
    nn::math::VEC3 offset;
    offset.x = param->offset.x;
    offset.y = param->offset.y;
    offset.z = param->offset.z;
    s_pInstance->m_Shows[sender]->Show(&item, &position, param->rotationY, param->scale, &offset);
}

// 0x006DA7FC
void BsShowMgr::Show(const SvFgName& item, const nn::math::VEC3& position)
{
    if (s_pInstance == NULL || s_pInstance->m_Shows[netgame::GetMyPlayerNo()] == NULL) {
        return;
    }
    const ShowParam* param = GetShowParam(item::ToInsectFishID(item));
    nn::math::VEC3 at = position;
    nn::math::VEC3 offset;
    offset.x = param->offset.x;
    offset.y = param->offset.y;
    offset.z = param->offset.z;
    s_pInstance->m_Shows[netgame::GetMyPlayerNo()]->Show(&item, &at, param->rotationY, param->scale, &offset);
    if (netgame::IsMultiPlayer()) {
        ShowPacket packet;
        u8* bytes = reinterpret_cast<u8*>(&packet);
        bytes[0] = 0;
        bytes[1] = 0;
        bytes[2] = 0;
        bytes[3] = 0;
        packet.cmd = SHOW_PACKET_CMD;
        packet.id = item::ToInsectFishID(item);
        packet.x = static_cast<u32>(position.x) / POSITION_SCALE;
        packet.z = static_cast<u32>(position.z) / POSITION_SCALE;
        netgame::EnqueuePacket(netgame::PACKET_SHOW, netgame::PLAYER_NO_TARGET_ALL, &packet, sizeof(packet));
    }
}

// 0x006DA988
f32 BsShowMgr::GetShowSize(f32* width, f32* depth, f32* height, const SvFgName& item)
{
    const u32 index = Func61643C(item);
    const u8* data = s_pShowParam->m_pData;
    const f32* size = reinterpret_cast<const f32*>(data + SHOW_SIZE_OFFSET) + index * 3;
    f32 scale = (reinterpret_cast<const ShowParam*>(data + SHOW_PARAM_OFFSET) + index)->scale;
    const f32 factor = *reinterpret_cast<const f32*>(data + SHOW_SIZE_FACTOR_OFFSET) * SHOW_SIZE_FACTOR_SCALE;
    const f32 sum = size[0] + size[1];
    const f32 over = sum - SHOW_SIZE_BASE;
    const f32 step = SHOW_SIZE_RANGE / (factor - SHOW_SIZE_BASE);
    // (larger items are scaled down)
    if (over > 0.0f) {
        scale *= (SHOW_SIZE_BASE + over * step) / sum;
    }
    if (width != NULL) {
        *width = size[0] * scale;
    }
    if (depth != NULL) {
        *depth = size[1] * scale;
    }
    if (height != NULL) {
        *height = size[2] * scale;
    }
    return scale;
}

// 0x006DAA88
void BsShowMgr::RequestShowInsect(InsectPacket* packet, u8 serial)
{
    if (!netgame::IsStageControl()) {
        netgame::EnqueuePacket(netgame::PACKET_SHOW_INSECT, netgame::PLAYER_NO_TARGET_STAGE_OWNER, packet,
                               sizeof(*packet));
        return;
    }
    AcInsectFieldBase* insect = FindFreeInsect(serial);
    if (insect == NULL) {
        SetStep(s_pInstance, packet, InsectPacket::STEP_REFUSE);
        return;
    }
    LinkInsect(s_pInstance, insect, netgame::GetMyPlayerNo());
    s_pInstance->AcceptShowInsect(insect, packet);
}

// 0x006DAB80
void BsShowMgr::AcceptShowInsect(AcInsectFieldBase* insect, InsectPacket* packet)
{
    insect->m_State = AcInsectFieldBase::STATE_SHOWN;
    insect->m_IsCatchable = false;
    insect->OnStateChanged();
    SetStep(this, packet, InsectPacket::STEP_ACCEPT);
    netgame::EnqueuePacket(netgame::PACKET_SHOW_INSECT, netgame::PLAYER_NO_TARGET_ALL, packet, sizeof(*packet));
    // (the net state of the insect is marked and shared)
    BsInsectFieldMgr* insectMgr = BsInsectFieldMgr::s_pInstance;
    BsInsectFieldMgr::ListInsectEntry* entry = insectMgr->FindEntryBySerial(packet->serial);
    const s32 index = entry != NULL ? entry->index : -1;
    BsInsectFieldMgr::NetInsectState* state = &insectMgr->m_NetInsectStates[index];
    if (state != NULL) {
        state->isShown = 1;
    }
    insectMgr->ShareNetState(index);
}

// 0x006DAC44
void BsShowMgr::OnInsectPacket(u8 sender, const InsectPacket* data)
{
    InsectPacket packet;
    packet = *data;
    switch (packet.step) {
    case InsectPacket::STEP_REQUEST: {
        AcInsectFieldBase* insect = FindFreeInsect(packet.serial);
        if (insect == NULL) {
            SetStep(this, &packet, InsectPacket::STEP_REFUSE);
            netgame::EnqueuePacket(netgame::PACKET_SHOW_INSECT, static_cast<netgame::PlayerNo>(sender), &packet, sizeof(packet));
            return;
        }
        LinkInsect(this, insect, packet.player);
        AcceptShowInsect(insect, &packet);
        return;
    }
    case InsectPacket::STEP_ACCEPT:
        if (BsInsectFieldMgr::s_pInstance != NULL) {
            AcInsectFieldBase* insect = FindInsect(packet.serial);
            if (insect != NULL) {
                insect->m_State = AcInsectFieldBase::STATE_SHOWN;
                insect->m_IsCatchable = false;
                insect->OnStateChanged();
                LinkInsect(this, insect, packet.player);
            }
        }
        if (netgame::GetMyPlayerNo() == packet.player && m_Packet.serial == packet.serial &&
            m_Packet.step == InsectPacket::STEP_REQUEST) {
            m_Packet.step = InsectPacket::STEP_ACCEPT;
        }
        return;
    case InsectPacket::STEP_REFUSE:
        if (netgame::GetMyPlayerNo() == packet.player && m_Packet.serial == packet.serial &&
            m_Packet.step == InsectPacket::STEP_REQUEST) {
            m_Packet.step = InsectPacket::STEP_REFUSE;
            if (BsInsectFieldMgr::s_pInstance != NULL) {
                AcInsectFieldBase* insect = FindInsect(packet.serial);
                if (insect != NULL) {
                    insect->ReleaseCatcher();
                }
            }
        }
        return;
    case InsectPacket::STEP_UNKNOWN_4:
        if (BsInsectFieldMgr::s_pInstance != NULL) {
            if (netgame::IsStageControl()) {
                AcInsectFieldBase* insect = FindInsect(packet.serial);
                if (insect != NULL) {
                    insect->Stop();
                }
            } else {
                AcInsectFieldBase* insect = FindInsect(packet.serial);
                if (insect != NULL) {
                    insect->m_State = AcInsectFieldBase::STATE_LEAVING;
                    insect->m_IsCatchable = false;
                }
            }
        }
        return;
    case InsectPacket::STEP_TO_HAND:
        if (BsInsectFieldMgr::s_pInstance != NULL) {
            AcInsectFieldBase* insect = FindInsect(packet.serial);
            if (insect != NULL) {
                nn::math::VEC3 position(0.0f, 0.0f, 0.0f);
                HumanModel* model = PlayerGetHumanModel(sender);
                if (model != NULL) {
                    model->GetBonePosition(&position, model->m_BoneIndices[HumanModel::BONE_L_HAND], true);
                }
                insect->HoldAt(&position);
            }
        }
        return;
    case InsectPacket::STEP_UNKNOWN_6:
        if (BsInsectFieldMgr::s_pInstance != NULL) {
            AcInsectFieldBase* insect = FindInsect(packet.serial);
            if (insect != NULL && insect->m_State == AcInsectFieldBase::STATE_FREE && !insect->m_IsHeld) {
                insect->m_State = AcInsectFieldBase::STATE_SHOW_REQUESTED;
                insect->m_IsCatchable = false;
            }
        }
        return;
    case InsectPacket::STEP_REQUEST_LOCAL:
        packet.step = InsectPacket::STEP_REQUEST;
        RequestShowInsect(&packet, packet.serial);
        return;
    default:
        return;
    }
}

// 0x006DAFEC
oml::framework::Result BsShowMgr::Draw()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x006DAFF4
oml::framework::Result BsShowMgr::Initialize()
{
    if (stage::IsKind(static_cast<stage::Kind>(NO_SHOW_STAGE_KINDS), stage::GetCurrent()) || s_pInstance != NULL) {
        return oml::framework::RESULT_FAIL;
    }
    s_pInstance = this;
    for (s32 i = 0; i < netgame::PLAYER_NO_MAX; i++) {
        m_Shows[i] = reinterpret_cast<AcObjectShow*>(Actor::Create(PROC_AC_OBJECT_SHOW, this, i, NULL, NULL));
    }
    m_Packet.Clear();
    m_Allocator.CreateExpHeap(HEAP_SIZE, HeapInit::s_pStageHeap, sead::SafeStringBase<char>("BsShowMgr"),
                              sead::Heap::HEAP_DIRECTION_FORWARD, false);
    // the parameters of the insects of the field
    InsectFdParamAccess* insectParam = new (m_Allocator.m_pHeap, 4) InsectFdParamAccess;
    {
        sead::FileDevice::LoadArg arg;
        arg.path = "Insect/InsectFieldParameter.bin";
        u8* data = sead::FileDeviceMgr::s_pInstance->mDefaultDevice->tryLoad(arg);
        insectParam->m_pData = data;
        g_pInsectFieldParam3F8 = data + 0x3F8;
        g_pInsectFieldParam1B8 = data + 0x1B8;
        g_pInsectFieldParam5C8 = data + 0x5C8;
        g_pInsectFieldParam510 = data + 0x510;
        g_pInsectFieldParam618 = data + 0x618;
        g_pInsectFieldParam028 = data + 0x28;
        g_pInsectFieldParam1FC = data + 0x1FC;
        g_pInsectFieldParam040 = data + 0x40;
        g_pInsectFieldParam4B0 = data + 0x4B0;
        g_pInsectEscapeParam = reinterpret_cast<const InsectEscapeParam*>(data + 0x888);
    }
    s_pInsectFdParam = insectParam;
    m_pBook = new (m_Allocator.m_pHeap, 4) BookParameterAccess;
    // the parameters of the showing
    ShowParamAccess* showParam = new (m_Allocator.m_pHeap, 4) ShowParamAccess;
    showParam->m_File.Load("Insect/InsectFishShowParam.bin", HeapInit::s_pStageHeap, 0);
    showParam->m_pData = static_cast<const u8*>(showParam->m_File.m_pData);
    s_pShowParam = showParam;
    return oml::framework::RESULT_SUCCESS;
}

// 0x006DB260
oml::framework::Result BsShowMgr::Calc()
{
    return oml::framework::RESULT_SUCCESS;
}

// 0x006DB268
oml::framework::Result BsShowMgr::Finalize()
{
    if (s_pInstance == NULL) {
        return oml::framework::RESULT_SUCCESS;
    }
    if (s_pInsectFdParam != NULL) {
        delete s_pInsectFdParam;
    }
    if (m_pBook != NULL) {
        delete m_pBook;
    }
    if (s_pShowParam != NULL) {
        delete s_pShowParam;
    }
    s_pShowParam = NULL;
    m_Allocator.DestroyHeap();
    s_pInstance = NULL;
    return oml::framework::RESULT_SUCCESS;
}

// 0x006DB2EC
BsShowMgr::BsShowMgr()
{
    // (only the members are constructed; the factory clears the object before)
}

// 0x006DB36C
// 0x006DB32C (deleting dtor)
BsShowMgr::~BsShowMgr()
{
    // (only the members are destroyed)
}

// 0x004DD484
// 0x004DD458 (deleting dtor)
BsShowMgr::ShowParamAccess::~ShowParamAccess()
{
    m_File.Unload();
}

// 0x004DD554
// 0x004DD4B0 (deleting dtor)
BsShowMgr::InsectFdParamAccess::~InsectFdParamAccess()
{
    g_pInsectFieldParam3F8 = NULL;
    g_pInsectFieldParam1B8 = NULL;
    g_pInsectFieldParam5C8 = NULL;
    g_pInsectFieldParam510 = NULL;
    g_pInsectFieldParam618 = NULL;
    g_pInsectFieldParam028 = NULL;
    g_pInsectFieldParam1FC = NULL;
    g_pInsectFieldParam040 = NULL;
    g_pInsectFieldParam4B0 = NULL;
    g_pInsectEscapeParam = NULL;
    ::operator delete(m_pData); // (the global one, not that of Process)
}

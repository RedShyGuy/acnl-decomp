#include "Ac/dAcFishFieldBase.h"
#include "Ac/dAcFsFdShadow.h"
#include "Bs/dBsFishFieldMgr.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Item/item_FishId.h"
#include "Other/dToolBank.h"
#include "Sound/dSoundObjInsectFish.h"
#include "Sound/sound_Extern.h"
#include "fgobj/dPlace.h"
#include "field/dFdInfo.h"
#include "netgame/netgame_Api.h"
#include "nw/gfx/gfx_Material.h"

// (the scales are set by the static initializer of the file)
// 0x009851EC
nn::math::VEC3 AcFishFieldBase::s_ShadowScales[8] = {
    nn::math::VEC3(0.3f, 0.3f, 0.3f),  nn::math::VEC3(0.4f, 0.4f, 0.45f), nn::math::VEC3(0.5f, 0.5f, 0.65f),
    nn::math::VEC3(0.6f, 0.6f, 0.8f),  nn::math::VEC3(0.8f, 0.7f, 1.0f),  nn::math::VEC3(0.8f, 0.7f, 1.2f),
    nn::math::VEC3(0.3f, 0.3f, 1.1f),  nn::math::VEC3(0.9f, 1.0f, 1.4f),
};
// 0x0079A638 (static initializer)

// 0x0083F1E0
const f32 AcFishFieldBase::s_ViewRadii[8] = {25.0f, 30.0f, 35.0f, 40.0f, 40.0f, 50.0f, 40.0f, 50.0f};

// 0x0083F168
const AcFishFieldBase::RodParam AcFishFieldBase::s_RodParams[ROD_KIND_NUM][ROD_LEVEL_NUM] = {
    {{1.2f, 0x1555, 8}, {1.2f, 0x1C72, 10}, {1.2f, 0x238E, 13}, {1.3f, 0x2AAB, 18}, {1.4f, 0x4000, 30}},
    {{1.4f, 0x2000, 8}, {1.4f, 0x2AAB, 10}, {1.4f, 0x3555, 13}, {1.6f, 0x4000, 18}, {1.8f, 0x4000, 30}},
    {{1.4f, 0x2000, 10}, {1.4f, 0x2AAB, 12}, {1.4f, 0x3555, 15}, {1.6f, 0x4000, 22}, {1.8f, 0x4000, 35}},
};

namespace {

// the bits of the argument of the process (AcObjectBase::MakeCreateArg)
const u32 ARG_SERIAL_SHIFT = 8;
const u32 ARG_INDEX_SHIFT = 16;
const u32 ARG_INDEX_MASK = 0xF;

// the deepest a fish swims below the surface
const f32 MAX_SWIM_DEPTH = 6.0f;

// the owner of the net state
DECOMP_ALWAYS_INLINE u32 GetOwnerOf(const BsFishFieldMgr::NetFishState* state)
{
    return state->owner;
}

// the float of player lets go of fish (when it holds it)
DECOMP_ALWAYS_INLINE void ClearFloatHandleOf(AcFishFieldBase* fish, netgame::PlayerNo player)
{
    ToolBank::FishHandle* handle = ToolBank::GetFloatHandleOfPlayer(player);
    if (handle != NULL && handle->m_pFish != NULL && handle->m_pFish == fish) {
        handle->m_pFish = NULL;
    }
}

} // namespace

// 0x0027E244 (name is ours)
AcFishFieldBase::AcFishFieldBase() : m_IsNetStateWritten(false), m_pNetState(NULL)
{
}

// (both entries call the body with the VTT argument at 0x0027E2BC, which GCC writes as the base-object destructor;
// check.py does not compare that variant)
// 0x0027E2AC slot 0x00
// 0x0027E298 slot 0x04 (deleting dtor)
// 0x00775604 (thunk)
// 0x007755EC (deleting thunk)
AcFishFieldBase::~AcFishFieldBase()
{
    // (only the members and the bases are destroyed)
}

// 0x0027D950 (name is ours)
bool AcFishFieldBase::IsMyFish() const
{
    if (netgame::IsMultiPlayerEntry() && !BsFishFieldMgr::s_pInstance->IsMyFish(m_NetIndex)) {
        return false;
    }
    return true;
}

// 0x0027D988 (name is ours)
BsFishFieldMgr::NetFishState* AcFishFieldBase::GetNetState()
{
    if (m_pNetState != NULL) {
        return m_pNetState;
    }
    m_pNetState = BsFishFieldMgr::s_pInstance->GetNetState(m_NetIndex);
    return m_pNetState;
}

// 0x0027D9BC slot 0x20
bool AcFishFieldBase::CanCalc() const
{
    if (!Actor::CanCalc()) {
        return false;
    }
    if (BsFishFieldMgr::s_pInstance->IsOthersFish(m_NetIndex, NULL)) {
        const_cast<AcFishFieldBase*>(this)->SyncNetState();
    }
    return true;
}

// 0x0027DA08 (name is ours)
bool AcFishFieldBase::CanLand() const
{
    if (m_FishId == item::FISH_ID_EMPTY_CAN || m_FishId == item::FISH_ID_BOOT || m_FishId == item::FISH_ID_OLD_TIRE) {
        if (!fgobj::CanPutItemAroundPlayer()) {
            return false;
        }
    }
    return true;
}

// 0x0027DA4C (name is ours)
void AcFishFieldBase::ReleaseHolder()
{
    if (m_HolderPlayer < netgame::PLAYER_NO_MAX) {
        ClearFloatHandleOf(this, static_cast<netgame::PlayerNo>(m_HolderPlayer));
        m_HolderPlayer = netgame::PLAYER_NO_MAX;
    }
}

// 0x0027DA98 slot 0x94
void AcFishFieldBase::SetupFish()
{
    m_IsVisible = false;
    m_Position.y = GetSwimHeight(m_Position, m_FishId);
    m_BasePosition = m_Position;
    m_TargetPosition = m_Position;
    m_GroundHeight = GetGroundHeight();
    m_StartPosition = m_Position;
    m_BasePosition = m_StartPosition;
    m_Unknown114 = 0;
    m_ItemUnique = MakeFishSize(m_FishId);
    m_BufferOption = nw::gfx::Material::BUFFER_MATERIAL_COLOR;
    m_Serial = static_cast<u8>(GetArg() >> ARG_SERIAL_SHIFT);
    m_NetIndex = static_cast<u8>((GetArg() >> ARG_INDEX_SHIFT) & ARG_INDEX_MASK);
    u8 size = GetShadowSize(m_FishId);
    if (size >= 8) {
        size = FISH_SHADOW_TINY;
    }
    m_ViewRadius = s_ViewRadii[size];
    m_ViewSphere.radius = size > FISH_SHADOW_LARGE ? 25.0f : 20.0f;
    SetupShadow();
    m_Audio.Start(&m_BasePosition, SoundObjInsectFish::KIND_FISH, GetFishSizeScale(m_ItemUnique, m_FishId));
    Func307340(&m_BlockX, &m_BlockZ, &m_Position);
}

// 0x0027DC2C slot 0xBC
void AcFishFieldBase::SetupShadow()
{
    // empty (in the original too)
}

// 0x0027DC30 slot 0x98
void AcFishFieldBase::CleanupFish()
{
    CleanupShadow();
    ReleaseHolder();
    m_Audio.Stop();
    BsFishFieldMgr::s_pInstance->RemoveFish(static_cast<AcFsFdShadow*>(this));
}

// 0x0027DCAC slot 0xC0
void AcFishFieldBase::CleanupShadow()
{
    // empty (in the original too)
}

// 0x0027DCB0 slot 0x28
void AcFishFieldBase::HandleCalcResult(oml::framework::Result result)
{
    if (BsFishFieldMgr::s_pInstance->IsMyFish(m_NetIndex)) {
        BsFishFieldMgr::s_pInstance->ShareNetState(m_NetIndex);
    }
    Actor::HandleCalcResult(result);
}

// 0x0027DCF4 slot 0x7C
void AcFishFieldBase::UpdateVisibility()
{
    m_IsVisible = IsVisible();
}

// 0x0027DD4C (name is ours)
void AcFishFieldBase::UpdateNetState(u32 state)
{
    if (BsFishFieldMgr::s_pInstance->IsMyFish(m_NetIndex)) {
        BsFishFieldMgr::NetFishState* net = GetNetState();
        net->posX = static_cast<u32>(m_TargetPosition.x) >> 2;
        net->posZ = static_cast<u32>(m_TargetPosition.z) >> 2;
        net->state = state;
        net->direction = m_NetDirection;
        m_IsNetStateWritten = true;
    }
}

// 0x0027DE4C slot 0xA8
bool AcFishFieldBase::IsAtFloat()
{
    return false;
}

// 0x0027DE54 slot 0xA0
bool AcFishFieldBase::Land()
{
    return false;
}

// 0x0027DE5C slot 0xB4
u32 AcFishFieldBase::GetInitialState()
{
    return 0;
}

// 0x0027DE64 (name is ours)
const nn::math::VEC3* AcFishFieldBase::GetShadowScale(u8 size)
{
    if (size >= 8) {
        return &s_ShadowScales[FISH_SHADOW_MEDIUM];
    }
    return &s_ShadowScales[size];
}

// 0x0027DE80 slot 0x9C
bool AcFishFieldBase::Hook()
{
    return false;
}

// 0x0027DE88 (name is ours)
f32 AcFishFieldBase::GetSwimHeight(const nn::math::VEC3& position, u8 id)
{
    f32 depth = GetShadowScale(GetShadowSize(id))->y * 1.5f;
    if (depth > 1.0f) {
        depth = 1.0f;
    }
    depth *= -MAX_SWIM_DEPTH;
    return FdInfo::GetSurfaceHeight(position, FIELD_NAME_CURRENT) + depth;
}

// 0x0027DEF8 (name is ours)
f32 AcFishFieldBase::GetShadowLength(u8 size)
{
    if (size >= 8) {
        return s_ShadowScales[FISH_SHADOW_MEDIUM].z;
    }
    return s_ShadowScales[size].z;
}

// 0x0027DF1C slot 0xB8
bool AcFishFieldBase::LoadFile(const char* /* path */)
{
    m_pResourceLoader = BsFishFieldMgr::s_pInstance->GetShadowResource(g_FishParams[m_FishId].shadowResource);
    return true;
}

// 0x0027DF64 (name is ours)
void AcFishFieldBase::RequestOwnership(netgame::PlayerNo player, u32 index)
{
    BsFishFieldMgr* mgr = BsFishFieldMgr::s_pInstance;
    if (mgr->IsMyFish(index)) {
        mgr->RequestOwnership(player, index);
    }
}

// 0x0027DFA8 (name is ours)
void AcFishFieldBase::ReleaseNetState(u32 index)
{
    BsFishFieldMgr* mgr = BsFishFieldMgr::s_pInstance;
    if (mgr->IsMyFish(index)) {
        mgr->ReleaseNetState(index);
    }
}

// 0x0027DFE0 (name is ours)
bool AcFishFieldBase::IsOthersFish() const
{
    return BsFishFieldMgr::s_pInstance->IsOthersFish(m_NetIndex, NULL);
}

// 0x0027DFFC (name is ours)
void AcFishFieldBase::ClearFloatHandle(netgame::PlayerNo player)
{
    if (player < netgame::PLAYER_NO_MAX) {
        ClearFloatHandleOf(this, player);
    }
}

// 0x0027E03C (name is ours)
void AcFishFieldBase::StopIfControlled()
{
    m_Speed = 0.0f;
    if (netgame::IsMultiPlayerEntry()) {
        if (GetOwnerOf(GetNetState()) != BsFishFieldMgr::OWNER_STAGE || !netgame::IsStageControlEntry()) {
            return;
        }
    }
    Stop();
}

// 0x0027E0C0 slot 0xAC
void AcFishFieldBase::TakeOver()
{
    // empty (in the original too)
}

// 0x0027E0C4 slot 0xB0
void AcFishFieldBase::GiveBack(u8 /* player */)
{
    // empty (in the original too)
}

// 0x0027E0C8 (name is ours)
void AcFishFieldBase::PlaceFromNet(nn::math::VEC3* /* position */, math::Angle16Vec3* rotation, u8 /* id */)
{
    rotation->x.value = 0;
    rotation->y.value = 0;
    rotation->z.value = 0;
}

// 0x0027E0DC slot 0x6C
void AcFishFieldBase::OnModelCreated()
{
    m_Model.SetScale(*GetShadowScale(GetShadowSize(m_FishId)));
}

// 0x0027E150 (name is ours)
void AcFishFieldBase::ReleaseOwnNetState()
{
    m_Speed = 0.0f;
    if (netgame::IsMultiPlayerEntry()) {
        const u32 owner = GetOwnerOf(GetNetState());
        if (owner == static_cast<u32>(netgame::GetMyPlayerNo())) {
            BsFishFieldMgr::s_pInstance->ReleaseNetState(m_NetIndex);
        }
    }
}

// 0x0027E1CC (name is ours)
s16 AcFishFieldBase::GetRodAngle(u32 rod, u32 level) const
{
    return s_RodParams[rod][level - 1].angle;
}

// 0x0027E1E8 (name is ours)
f32 AcFishFieldBase::GetRodRange(u32 rod, u32 level) const
{
    return s_RodParams[rod][level - 1].range;
}

// 0x0027E204 (name is ours)
u16 AcFishFieldBase::GetRodFrames(u32 rod, u32 level) const
{
    return s_RodParams[rod][level].frames;
}

// 0x0071B52C slot 0x68
const char* AcFishFieldBase::GetModelPath() const
{
    return NULL;
}

// 0x0071B590 slot 0xA4
SvFgName AcFishFieldBase::GetCaughtItem() const
{
    return SvFgName(SvFgName::s_Empty);
}

// (the handle of ToolBank::m_FloatHandle)

// 0x0027E220 (name is ours)
bool ToolBank::FishHandle::Hook() const
{
    if (m_pFish == NULL) {
        return false;
    }
    return m_pFish->Hook();
}

// 0x0027E23C (name is ours)
void ToolBank::FishHandle::Set(AcFishFieldBase* fish)
{
    m_pFish = fish;
}

// 0x0071B534 (name is ours)
bool ToolBank::FishHandle::Land() const
{
    if (m_pFish == NULL) {
        return false;
    }
    return m_pFish->Land();
}

// 0x0071B550 (name is ours)
u8 ToolBank::FishHandle::GetShadowSize() const
{
    if (m_pFish == NULL) {
        return FISH_SHADOW_MEDIUM;
    }
    return AcFishCommon::GetShadowSize(m_pFish->m_FishId);
}

// 0x0071B56C (name is ours)
SvFgName ToolBank::FishHandle::GetItem() const
{
    if (m_pFish == NULL) {
        return SvFgName(SvFgName::s_Empty);
    }
    return m_pFish->GetCaughtItem();
}

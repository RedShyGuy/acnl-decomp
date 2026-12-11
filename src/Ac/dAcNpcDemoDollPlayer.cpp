#include "Ac/dAcNpcDemoDollPlayer.h"
#include "Human/dHumanAnimName.h"
#include "Item/item_Api.h"
#include "Other/dFootMark.h"
#include "Player/player_Extern.h"
#include "Sv/dSvPlayer.h"

// 0x007F1590
template oml::framework::Process* oml::framework::Process::Create<AcNpcDemoDollPlayer>();

// 0x002ECC48
bool AcNpcDemoDollPlayer::EndInitialize()
{
    const bool result = AcNpcDemoDollBase::EndInitialize();
    if (m_IsSitting) {
        m_Model.PlayChairSitAnim(0.0f, 0.0f, 0.0f);
        m_Anims.waitId = HumanAnimName::CHAIR_SITDOWN_WAIT_1;
    }
    m_Action.m_MoveSpeeds[0] = 2.0f;
    m_Action.m_MoveSpeeds[1] = 3.0f;
    m_Action.m_MoveSpeeds[2] = 4.0f;
    // the foot marks and the steps of the shoes
    const SvFgName* shoes = Func71B3DC(&m_Model.m_Outfit);
    const bool hasShoes = shoes->IsUsual();
    const s32 footstep = shoes->IsUsual() ? item::GetShoesFootstep(*shoes) : 0;
    m_FootMarkKind = hasShoes;
    m_FootMarkScaleX = 1.0f;
    m_FootMarkScaleZ = 1.0f;
    m_Audio.m_Obj.m_Footstep.m_Variable = footstep;
    return result;
}

// 0x002ECD10
bool AcNpcDemoDollPlayer::LoadModel()
{
    if (m_Info.kind == stage::NpcInfo::KIND_VALUE) {
        const SvPlayer* player = reinterpret_cast<const SvPlayer*>(m_Info.value);
        if (player == NULL || !m_Model.Load(player, false, player->playerFlags.hasBeeSting, false, 4)) {
            return false;
        }
    }
    return true;
}

// 0x001D3168
bool AcNpcDemoDollPlayer::UnloadModel()
{
    return m_Model.Unload();
}

// 0x002ECDD8
// 0x002ECD80 (deleting dtor)
AcNpcDemoDollPlayer::~AcNpcDemoDollPlayer()
{
    // (only the members are destroyed)
}

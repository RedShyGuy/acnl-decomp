#include "Ac/dAcNpcBoardingDemoDollPlayer.h"
#include "Human/dHumanAnimName.h"
#include "Item/item_Api.h"
#include "Other/dFootMark.h"
#include "Player/player_Extern.h"
#include "Sv/dSvPlayer.h"

// 0x007F2C24
template oml::framework::Process* oml::framework::Process::Create<AcNpcBoardingDemoDollPlayer>();

// 0x00342CE4
bool AcNpcBoardingDemoDollPlayer::EndInitialize()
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

// 0x00342DAC
bool AcNpcBoardingDemoDollPlayer::LoadModel()
{
    if (m_Info.kind == stage::NpcInfo::KIND_VALUE) {
        const SvPlayer* player = reinterpret_cast<const SvPlayer*>(m_Info.value);
        if (player == NULL || !m_Model.Load(player, false, player->playerFlags.hasBeeSting, false, 4)) {
            return false;
        }
    }
    return true;
}

// 0x00342E1C
bool AcNpcBoardingDemoDollPlayer::UnloadModel()
{
    return m_Model.Unload();
}

// 0x00342E28 (name is ours)
void AcNpcBoardingDemoDollPlayer::Sit()
{
    m_IsSitting = true;
    if (m_State != STATE_CREATED) {
        m_Model.PlayChairSitAnim(0.0f, 0.0f, 0.0f);
        m_Anims.waitId = HumanAnimName::CHAIR_SITDOWN_WAIT_1;
    }
}

// 0x00342ED0
// 0x00342E74 (deleting dtor)
AcNpcBoardingDemoDollPlayer::~AcNpcBoardingDemoDollPlayer()
{
    // (only the members are destroyed)
}

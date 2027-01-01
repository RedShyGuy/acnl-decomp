// The villagers (AcNpcNml): the steps of the initialization are Thumb code (at the end of the file), the talk is in
// dAcNpcNml_TalkRcpt.cpp.
#include "Ac/dAcNpcNml.h"
#include "ssys/ma/dVec3.h"
#include "Player/dPlayerWork.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Ac/dAcNpcNmlExtern.h"
#include "Bs/dBsSvMgr.h"
#include "demo/demo_Extern.h"
#include "fgobj/fgobj_Extern.h"
#include "Item/item_Api.h"
#include "netgame/dNetGameMgr.h"
#include "Other/dMailLoadAdapt.h"
#include "script/dScriptExtern.h"
#include "Sound/sound_Extern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "event/event_Extern.h"
#include "field/dFdInfo.h"
#include "field/field_Extern.h"
#include "Human/dHumanAnimName.h"
#include "math/dAngle16.h"
#include "netgame/dGameFunctions.h"
#include "netgame/netgame_Api.h"
#include "Npc/dNpcAction.h"
#include "Npc/dNpcVillager.h"
#include "Npc/npc_Extern.h"
#include "Other/dSeadParticle.h"
#include "Particle/dParticleId.h"
#include "Sound/dSoundLabel.h"
#include "Sound/dSoundMgr.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvNpc.h"
#include "time/time_Api.h"
#include "time/time_Extern.h"
#include "Other/dHelpers30.h"
#include "Npc/dNpcFeeling.h"
#include "Npc/dNpcTalkRecept.h"

extern const u16 g_AcNpcDefaultAnims[4];

// 0x00843614
const u16 AcNpcNml::FeelingCtrl::s_WaitAnims[NpcFeeling::KIND_NUM] = {
    HumanAnimName::NML_WAIT_1,     HumanAnimName::NPC_HAPPY_WAIT_1, HumanAnimName::NPC_ANGRY_WAIT_1,
    HumanAnimName::NPC_SAD_WAIT_1, HumanAnimName::NPC_SAD_WAIT_1,   HumanAnimName::NPC_WORRY_WAIT_1,
    HumanAnimName::MR_ASERU_2,
};
// 0x00843622
const u16 AcNpcNml::FeelingCtrl::s_SlowAnims[NpcFeeling::KIND_NUM] = {
    HumanAnimName::NML_WALK_1,     HumanAnimName::NPC_HAPPY_WALK_1, HumanAnimName::NPC_ANGRY_WALK_1,
    HumanAnimName::NPC_SAD_WALK_1, HumanAnimName::NPC_SAD_WALK_1,   HumanAnimName::NPC_WORRY_WALK_1,
    HumanAnimName::MR_ASERU_2,
};
// 0x00843604
const AcNpcNml::FeelingCtrl::StateFunc AcNpcNml::FeelingCtrl::s_NoState = NULL;
// 0x00843630
const AcNpcNml::FeelingCtrl::StateFunc AcNpcNml::FeelingCtrl::s_StateFuncs[NpcFeeling::KIND_NUM] = {
    NULL,
    &AcNpcNml::FeelingCtrl::StateHappy,
    &AcNpcNml::FeelingCtrl::StateAngry,
    &AcNpcNml::FeelingCtrl::StateSad,
    NULL,
    &AcNpcNml::FeelingCtrl::StateAseru,
    &AcNpcNml::FeelingCtrl::StateWorry,
};
// 0x0094EABC
AcNpcNml::FeelingCtrl::CanShowCache AcNpcNml::FeelingCtrl::s_CanShow;

// (four positions in units, built by the multi-file initializer 0x7936D0 from FdInfo::UNIT_WORLD_SIZE_XF; the
//  villager picks one pair by a flag (Func6324E4/Func6324FC), the talk reads them too; meaning open)
// 0x00986380
nn::math::VEC3_ g_Unknown986380 = {FdInfo::UNIT_WORLD_SIZE_XF * -6.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_XF * -8.0f};
// 0x0098638C
nn::math::VEC3_ g_Unknown98638C = {FdInfo::UNIT_WORLD_SIZE_XF * 6.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_XF * 2.0f};
// 0x00986398
nn::math::VEC3_ g_Unknown986398 = {FdInfo::UNIT_WORLD_SIZE_XF * -8.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_XF * -10.0f};
// 0x009863A4
nn::math::VEC3_ g_Unknown9863A4 = {FdInfo::UNIT_WORLD_SIZE_XF * 8.0f, 0.0f, FdInfo::UNIT_WORLD_SIZE_XF * 4.0f};

// 0x00631F58 slot 0x120 | virtual slot, introduced by AcNpc
void AcNpcNml::vf_0x120()
{
    AcNpc::vf_0x120();
    if (m_pPartner != NULL) {
        m_pRecept->m_Partners.PushBack(m_pPartner->m_pRecept);
    }
}

// 0x00631FB4 slot 0x19C | virtual slot, introduced by AcNpcNml
void AcNpcNml::vf_0x19C()
{
    m_VillagerIndex = static_cast<s8>(m_Info.villager.netValue);
    m_pSvNpc = GetGardenData()->GetNpcData()->villagers.Func305AC0(m_VillagerIndex);
    if (m_pSvNpc != NULL) {
        m_pRecord = m_pSvNpc->FindNpcNmlRecord();
    }
}

// 0x00631FF8 (name is ours)
u8* AcNpcNml::GetRecordCounter()
{
    return m_pRecord != NULL ? &m_pRecord->counter.value : NULL;
}

// 0x0063200C (name is ours)
void AcNpcNml::ClearRecordCounter()
{
    NpcNmlRecord::Counter* counter = reinterpret_cast<NpcNmlRecord::Counter*>(GetRecordCounter());
    if (counter != NULL) {
        counter->Clear();
    }
    vf_0x1A0();
}

// 0x0063203C slot 0x15C | virtual slot, introduced by AcNpc
void AcNpcNml::vf_0x15C()
{
    if (m_pSvNpc != NULL) {
        m_pSvNpc->Func112E1C(&SvFgName::s_Empty);
        vf_0x158();
    }
}

// 0x00632078 slot 0x160 | virtual slot, introduced by AcNpc
void AcNpcNml::vf_0x160()
{
    if (m_pSvNpc != NULL) {
        m_pSvNpc->Func112E1C(&SvFgName::s_Empty);
        vf_0x158();
    }
}

// 0x006320B4 slot 0xC0 | virtual slot, introduced by AcNpc
bool AcNpcNml::OnPreview(s32 x0, s32 z0, s32 x1, s32 z1, u8 flag)
{
    AcNpc::OnPreview(x0, z0, x1, z1, flag);
    m_Feeling.ApplyRecordAnims(this, true);
    return true;
}

// 0x006320F4 slot 0x11C | virtual slot, introduced by AcNpc
void AcNpcNml::vf_0x11C()
{
    const bool flag = m_pRecept->m_Unknown20E;
    AcNpc::vf_0x11C();
    Func51E248(0);
    if (!flag) {
        m_Unknown1034 = 0xFF;
    }
    m_Feeling.ApplyRecord(this);
}

// 0x00632140 slot 0x198 | virtual slot, introduced by AcNpcNml
void AcNpcNml::vf_0x198()
{
    m_pSvNpc->Func112E1C(&SvFgName::s_Empty); // (through the veneer 0x00112E14)
}

// 0x00632154 slot 0x150 | virtual slot, introduced by AcNpc
void AcNpcNml::vf_0x150()
{
    SoundMgr::SPlayCharacterMelody(sead::SafeStringBase<char>(GetVillagerModelName(&m_Info.villager.id)));
}

// 0x00632188 slot 0x128 | virtual slot, introduced by AcNpc
void AcNpcNml::vf_0x128()
{
    const s32 delta = -3;
    if (CanChangeRecordCounter(delta)) {
        NpcNmlRecord::Counter* counter = reinterpret_cast<NpcNmlRecord::Counter*>(GetRecordCounter());
        if (counter != NULL) {
            counter->Add(delta);
            vf_0x1A0();
        }
    }
    AcNpc::vf_0x128();
}

// 0x006321E0 (name after the address)
void AcNpcNml::Func6321E0(TalkRcpt* talk)
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    // (the bits 5 and 6 of the talk, Func640CCC)
    const u8 bits = talk->m_Flags;
    const bool flag5 = (bits >> 5) & 1;
    const bool notFlag6 = !((bits >> 6) & 1);
    if (flag5 && m_pRecord != NULL) {
        if ((player->playerFlags.unk_0x5_2) || (m_pRecord->bits1E & 0xF) == 0) {
            u8 count = (m_pRecord->bits1E & 0xF) + 1;
            if (count > 11) {
                count = 11;
            }
            m_pRecord->bits1E = (m_pRecord->bits1E & ~0xF) | (count & 0xF);
        }
    }
    SvAddActivity(SV_ACTIVITY_VILLAGER_TALK, 1);
    SvNpc* npc = m_pSvNpc;
    if (npc == NULL) {
        return;
    }
    SvNpcHomeHistory* data = Func30A1C4(npc, &player->playerInfo);
    if (data != NULL) {
        data->Func30869C(player, flag5, notFlag6, NULL, NULL);
    } else {
        data = Func113008(npc, player, flag5);
        if (data == NULL) {
            goto skipHost;
        }
    }
    if (netgame::IsHost()) {
        if (!data->unk_0xBD_7) {
            data->unk_0xBD_7 = true;
            player->AddInitiativeProgress(SvInitiative::SmallTalk, 1);
        }
        if (!data->unk_0xBE_0) {
            data->unk_0xBE_0 = true;
            player->AddInitiativeProgress(SvInitiative::SmallTalk2, 1);
        }
    }
skipHost:
    if (flag5) {
        data->unk_0xBC_7 = true;
        data->Func113EE4(npc);
        if (netgame::IsHost()) {
            player->Func6BDBCC(npc->npc.villagerId);
        }
    }
    if (netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        GetSharedData()->storageBox.unk_0x14CB4.unk_0x1A0.unk_0x4C[m_VillagerIndex] = npc->npc.villagerId;
    }
    if (netgame::GetMyPlayerNo() != 0) {
        u8 packet[2];
        packet[0] = static_cast<u8>(m_VillagerIndex);
        packet[1] = (notFlag6 ? 2 : 0) | flag5;
        Func7D2088(0, packet);
    }
}

// 0x00632404 slot 0x170 | virtual slot, introduced by AcNpcNml
bool AcNpcNml::vf_0x170()
{
    return false;
}

// 0x0063240C slot 0xC4 | virtual slot, introduced by AcNpc
bool AcNpcNml::OnPreviewEnd()
{
    AcNpc::OnPreviewEnd();
    m_Feeling.ApplyRecord(this);
    return true;
}

// 0x0063242C (name is ours)
void AcNpcNml::DecreaseRecordCounter()
{
    if (CanChangeRecordCounter(-1)) {
        NpcNmlRecord::Counter* counter = reinterpret_cast<NpcNmlRecord::Counter*>(GetRecordCounter());
        if (counter != NULL) {
            counter->Halve();
            vf_0x1A0();
        }
    }
}

// 0x00632478 slot 0x154 | virtual slot, introduced by AcNpc
void AcNpcNml::vf_0x154()
{
    if (m_pSvNpc != NULL) {
        u8 packet[4];
        const SvFgName shirt(m_pSvNpc->shirt);
        if (Func335800(packet, &shirt, m_VillagerIndex)) {
            Func7D2040(4, packet);
        }
    }
}

// 0x006324D8 slot 0xFC | virtual slot, introduced by AcNpc
NpcModel* AcNpcNml::vf_0xFC()
{
    return &m_Model;
}

// 0x006324E4 (name after the address)
const nn::math::VEC3_* AcNpcNml::Func6324E4(bool flag)
{
    return flag ? &g_Unknown986380 : &g_Unknown986398;
}

// 0x006324FC (name after the address)
const nn::math::VEC3_* AcNpcNml::Func6324FC(bool flag)
{
    return flag ? &g_Unknown98638C : &g_Unknown9863A4;
}

// 0x00632514 slot 0x16C | virtual slot, introduced by AcNpcNml
void AcNpcNml::vf_0x16C()
{
    // empty (in the original too)
}

// 0x0063258C slot 0x174 | virtual slot, introduced by AcNpcNml
bool AcNpcNml::vf_0x174()
{
    return false;
}

// 0x00632594 slot 0xF4 | virtual slot, introduced by AcNpc
NpcModelBase* AcNpcNml::vf_0xF4()
{
    return &m_Model;
}

// 0x006325A0 (name after the address)
bool AcNpcNml::Func6325A0(const void* arg)
{
    if (arg != NULL) {
        nn::fnd::DateTimeParameters date = *time::GetCurrentDate();
        time::Func308EF0(&date);
        if (date.month == 12 && date.day == 24 && Func76F030(arg)) {
            return true;
        }
    }
    return false;
}

// 0x00632604 slot 0x1A0 | virtual slot, introduced by AcNpcNml
void AcNpcNml::vf_0x1A0()
{
    // empty (in the original too)
}

// 0x00632608 slot 0x158 | virtual slot, introduced by AcNpc
void AcNpcNml::vf_0x158()
{
    if (m_pSvNpc != NULL) {
        u8 packet[4];
        if (Func331AE4(packet, &m_pSvNpc->unk_0x8E6, m_VillagerIndex)) {
            Func7D1F6C(4, packet);
        }
    }
}

// 0x00632648 (name after the address)
bool AcNpcNml::Func632648(const SvPlayerOutfit* outfit)
{
    if (outfit == NULL || !Func309C6C(16, time::GetCurrentDate())) {
        return false;
    }
    const SvFgName* item = outfit->GetHat();
    const SvFgName red(static_cast<SvFgName::ID>(SvFgName::NAME_RED_OGRE_MASK));
    if (Func2FE704(item, &red)) {
        return true;
    }
    const SvFgName blue(static_cast<SvFgName::ID>(SvFgName::NAME_BLUE_OGRE_MASK));
    return Func2FE704(item, &blue);
}

// 0x00632704 slot 0xD8 | virtual slot, introduced by AcNpc
void AcNpcNml::OnPlayerStartEmoticon(u8 emoticon)
{
    if (m_pRecord == NULL || m_pRecord->feeling.GetKind() == NpcFeeling::KIND_NORMAL) {
        AcNpc::OnPlayerStartEmoticon(emoticon);
    }
}

// 0x00632744 slot 0x30 | slot vf_0x30 of oml::framework::Process
oml::framework::Result AcNpcNml::Draw()
{
    if (IsFlag(FLAG_DRAWN)) {
        if (m_pRecord != NULL) {
            m_pRecord->stage = stage::GetCurrent();
        }
    } else {
        static_cast<NpcModelBase&>(m_Model).vf_0x4C();
    }
    return AcNpc::Draw();
}

// 0x00632798 (name is ours)
bool AcNpcNml::FeelingCtrl::IsFeelingAnim(AcNpcNml* npc, u32 kind)
{
    const u16 anim = npc->m_pModel->m_AnimIds[0];
    if (kind >= NpcFeeling::KIND_NUM) {
        for (s32 i = 0; i < NpcFeeling::KIND_NUM; i++) {
            if (i != 0 && (s_WaitAnims[i] == anim || s_SlowAnims[i] == anim)) {
                return true;
            }
        }
        return false;
    }
    if (kind == 0) {
        return false;
    }
    return s_WaitAnims[kind] == anim || s_SlowAnims[kind] == anim;
}

// 0x00632834 (name is ours)
void AcNpcNml::FeelingCtrl::ApplyRecord(AcNpcNml* npc)
{
    if (npc->m_pRecord == NULL) {
        return;
    }
    const u8 kind = npc->m_pRecord->feeling.GetKind();
    if (kind == NpcFeeling::KIND_NORMAL) {
        return;
    }
    ApplyAnims(npc, kind);
    if (kind < NpcFeeling::KIND_NUM && s_StateFuncs[kind] != NULL) {
        m_pStateFunc = s_StateFuncs[kind];
        m_IsLooped = false;
    }
}

// 0x006328BC (name is ours)
void AcNpcNml::FeelingCtrl::ChangeState(AcNpcNml* npc, u32 kind)
{
    if (m_State != kind && m_State != NpcFeeling::KIND_NUM) {
        m_pStateFunc = s_NoState;
        m_State = NpcFeeling::KIND_NUM;
        StopEffect(false);
    } else if (m_pStateFunc == NULL) {
        NpcAction* action = &npc->m_Action;
        u32 state = NpcFeeling::KIND_NUM;
        switch (npc->m_pModel->m_AnimIds[0]) {
        case HumanAnimName::NPC_HAPPY_WALK_1:
            if (kind != NpcFeeling::KIND_HAPPY) {
                goto end;
            }
            state = NpcFeeling::KIND_HAPPY;
            goto copy;
        case HumanAnimName::NPC_ANGRY_WAIT_1:
        case HumanAnimName::NPC_ANGRY_WALK_1:
            if (kind != NpcFeeling::KIND_ANGRY && kind != NpcFeeling::KIND_UNKNOWN_4) {
                goto end;
            }
            state = NpcFeeling::KIND_ANGRY;
            goto copy;
        case HumanAnimName::NPC_HAPPY_WAIT_1:
            if (kind != NpcFeeling::KIND_HAPPY) {
                goto end;
            }
            state = NpcFeeling::KIND_HAPPY;
            goto copy;
        case HumanAnimName::NPC_SAD_WAIT_1:
        case HumanAnimName::NPC_SAD_WALK_1:
            if (kind != NpcFeeling::KIND_SAD && kind != NpcFeeling::KIND_UNKNOWN_4) {
                goto end;
            }
            state = NpcFeeling::KIND_SAD;
            if (action->m_Unknown524 < 4) {
                const NpcMoveSpeeds& speeds = g_UnknownA843E4[action->m_Unknown524];
                action->m_MoveSpeeds[0] = speeds.speeds[0] * 0.5f;
                action->m_MoveSpeeds[1] = speeds.speeds[1] * 0.5f;
                action->m_MoveSpeeds[2] = speeds.speeds[2] * 0.5f;
                action->m_MoveSpeeds[3] = g_Unknown881B40;
                action->m_MoveSpeeds[4] = g_Unknown881B44;
            }
            goto set;
        case HumanAnimName::NPC_WORRY_WAIT_1:
        case HumanAnimName::NPC_WORRY_WALK_1:
            if (kind != NpcFeeling::KIND_WORRY) {
                goto end;
            }
            state = NpcFeeling::KIND_WORRY;
            goto copy;
        case HumanAnimName::MR_ASERU_2:
            if (kind != NpcFeeling::KIND_ASERU) {
                goto end;
            }
            state = NpcFeeling::KIND_ASERU;
            goto copy;
        default:
            goto end;
        }
    copy:
        if (action->m_Unknown524 < 4) {
            const NpcMoveSpeeds& speeds = g_UnknownA843E4[action->m_Unknown524];
            action->m_MoveSpeeds[0] = speeds.speeds[0];
            action->m_MoveSpeeds[1] = speeds.speeds[1];
            action->m_MoveSpeeds[2] = speeds.speeds[2];
            action->m_MoveSpeeds[3] = g_Unknown881B40;
            action->m_MoveSpeeds[4] = g_Unknown881B44;
        }
        if (state >= NpcFeeling::KIND_NUM) {
            goto end;
        }
    set:
        if (s_StateFuncs[state] != NULL) {
            m_pStateFunc = s_StateFuncs[state];
            m_IsLooped = false;
            m_State = static_cast<u8>(kind);
        }
    }
end:
    if (!npc->IsFlag(AcNpc::FLAG_UNKNOWN_6)) {
        StopEffect(false);
        return;
    }
    if (m_pStateFunc != NULL) {
        (this->*m_pStateFunc)(npc);
    }
}

// 0x00632B1C (name is ours)
void AcNpcNml::FeelingCtrl::StateSad(AcNpcNml* npc)
{
    if (!IsFeelingAnim(npc, NpcFeeling::KIND_SAD) || !m_IsEffectOn) {
        StopEffect(false);
        return;
    }
    StartEffect(npc, PARTICLE_CG_MP_NSAD);
    if (m_Effect.GetEmitterSet() != NULL && m_Effect.GetEmitCnt(0) == 0) {
        npc->m_Audio.StartSound(SE_ACT_FEEL_SAD);
    }
}

// 0x00632BB0 (name is ours)
void AcNpcNml::FeelingCtrl::StateHappy(AcNpcNml* npc)
{
    if (!IsFeelingAnim(npc, NpcFeeling::KIND_HAPPY) || !m_IsEffectOn) {
        StopEffect(false);
        return;
    }
    if (!npc->m_Audio.RequestHum()) {
        return;
    }
    // the note to the left or to the right of the head (after the angle of the villager)
    const u32 effectId =
        static_cast<s16>(npc->m_Rotation.y.value - 1) >= 0 ? PARTICLE_CG_MP_UKI_R : PARTICLE_CG_MP_UKI_L;
    if (m_Effect.GetEmitterSet() != NULL) {
        StopEffect(false);
        return;
    }
    ssys::ma::Vec3 position;
    if (npc->m_pModel->GetBonePosition(&position, npc->m_pModel->m_BoneIndices[HumanModel::BONE_FEEL], true)) {
        SeadParticle::Start(effectId, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
    }
}

// 0x00632CE4 (name is ours)
void AcNpcNml::FeelingCtrl::StateAngry(AcNpcNml* npc)
{
    if (!IsFeelingAnim(npc, NpcFeeling::KIND_ANGRY) || !m_IsEffectOn) {
        StopEffect(false);
        return;
    }
    StartEffect(npc, PARTICLE_CG_MP_NPUN);
    if (m_Effect.GetEmitterSet() != NULL && m_Effect.GetEmitCnt(0) == 0) {
        npc->m_Audio.StartSound(SE_ACT_FEEL_MAD);
    }
}

// 0x00632D78 (name is ours)
void AcNpcNml::FeelingCtrl::EndSleep()
{
    if (m_IsSleeping) {
        StopEffect(false);
    }
    m_IsSleeping = false;
}

// 0x00632DA4 (name is ours)
void AcNpcNml::FeelingCtrl::StateAseru(AcNpcNml* npc)
{
    if (!IsFeelingAnim(npc, NpcFeeling::KIND_ASERU) || !m_IsEffectOn) {
        StopEffect(false);
        return;
    }
    if (npc->m_pModel->m_AnimIds[0] == HumanAnimName::MR_ASERU_2) {
        StartEffect(npc, PARTICLE_CG_MP_ASE);
        npc->m_Audio.HoldSound(SE_MR_13_ASERU_LV);
    }
}

// 0x00632E1C (name is ours)
void AcNpcNml::FeelingCtrl::StateWorry(AcNpcNml* npc)
{
    if (!IsFeelingAnim(npc, NpcFeeling::KIND_WORRY) || !m_IsEffectOn ||
        npc->m_pModel->m_AnimIds[0] != HumanAnimName::NPC_WORRY_WAIT_1) {
        StopEffect(false);
        return;
    }
    StartEffect(npc, PARTICLE_CG_MP_MU);
    if (npc->m_pModel->IsAnimFramePassed(0.0f, 0)) {
        npc->m_Audio.StartSound(SE_ACT_FEEL_MU);
    }
}

// 0x00632EB0 (name is ours)
void AcNpcNml::FeelingCtrl::Start(u8 kind, u16 minutes, s8 keep)
{
    if (!CanShow()) {
        kind = NpcFeeling::KIND_NORMAL;
    }
    Set(kind, static_cast<u16>(minutes * 1800), keep);
    m_IsStarted = true;
}

// 0x00632F00 (name is ours)
void AcNpcNml::FeelingCtrl::StopEffect(bool kill)
{
    if (kill) {
        if (m_Effect.GetEmitterSet() != NULL) {
            m_Effect.Kill();
        }
    } else if (!m_Effect.IsFading()) {
        m_Effect.Fade();
    }
    m_EffectId = -1;
}

// 0x00632F60 (name is ours)
bool AcNpcNml::FeelingCtrl::CanShow()
{
    if (s_CanShow.isValid) {
        return s_CanShow.value;
    }
    s_CanShow.isValid = true;
    s_CanShow.value = false;
    if (m_IsBlocked || netgame::IsMultiplePlayer() || netgame::GetNetgameType() == netgame::TYPE_DREAM) {
        return false;
    }
    SvPlayer* player = PlayerGetOwnSvPlayer();
    if (player != NULL) {
        // the villager of the house of the stage (in its house the feeling is always shown)
        const s32 villager = Func31336C(stage::GetCurrent());
        SvGardenPlus* plus = GetGardenPlus();
        void* npc = event::Func300928(&plus->data.npcData.villagers.npcs, villager);
        if (npc == NULL || !static_cast<SvNpc*>(npc)->Func11A3A8()) {
            const SvPlayerUnk8F77& unk = player->unk_0x8F77;
            const bool isSame = unk.unk_0x11_6 && !unk.unk_0x11_7 && villager == unk.unk_0x11_2;
            if (!isSame && !player->playerFlags.unk_0x5_2 && npc != NULL && Func11A7F6(npc, netgame::GetDefaultSaveNo(4))) {
                return false;
            }
        }
    }
    s_CanShow.value = true;
    return true;
}

// 0x0063306C (name is ours)
void AcNpcNml::FeelingCtrl::StartEffect(AcNpcNml* npc, u32 effectId)
{
    ssys::ma::Vec3 position;
    if (!npc->m_pModel->GetBonePosition(&position, npc->m_pModel->m_BoneIndices[HumanModel::BONE_FEEL], true)) {
        return;
    }
    if (m_Effect.GetEmitterSet() != NULL && m_EffectId == static_cast<s32>(effectId)) {
        m_Effect.SetTransform(&position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true);
        return;
    }
    SeadParticle::Start(&m_Effect, effectId, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
    m_EffectId = effectId;
}

// 0x00633120 (name is ours)
void AcNpcNml::FeelingCtrl::ApplyRecordAnims(AcNpcNml* npc, bool kill)
{
    if (npc->m_pRecord != NULL && npc->m_pRecord->feeling.GetKind() != NpcFeeling::KIND_NORMAL) {
        ApplyAnims(npc, NpcFeeling::KIND_NORMAL);
        StopEffect(kill);
    }
}

// 0x00633178 (name is ours)
void AcNpcNml::FeelingCtrl::End(AcNpcNml* npc)
{
    StopEffect(false);
    npc->m_pRecord->feeling.Clear();
}

// 0x006331A0 (name is ours)
bool AcNpcNml::FeelingCtrl::Update(AcNpcNml* npc)
{
    s_CanShow.isValid = false;
    if (m_IsSleeping) {
        if (npc->IsFlag(AcNpc::FLAG_UNKNOWN_6)) {
            nn::math::MTX34 matrix;
            npc->m_pModel->GetBoneMatrix(&matrix, npc->m_pModel->m_BoneIndices[HumanModel::BONE_FEEL], false);
            if (m_Effect.GetEmitterSet() != NULL && m_EffectId == PARTICLE_CG_NPC_SLEEP) {
                m_Effect.SetMatrixRT(&matrix);
            } else {
                SeadParticle::StartMatrix(&m_Effect, PARTICLE_CG_NPC_SLEEP, &matrix, 0);
                m_EffectId = PARTICLE_CG_NPC_SLEEP;
            }
            return true;
        }
    } else if (CanShow()) {
        if (npc->m_pRecord == NULL) {
            return false;
        }
        NpcFeeling* record = &npc->m_pRecord->feeling;
        record->GetKind();
        const u16 anim = npc->m_pModel->m_AnimIds[0];
        NpcAction* action = &npc->m_Action;
        if (m_IsStarted) {
            if (GetKind() < NpcFeeling::KIND_NUM) {
                record->Set(*this);
            }
            m_IsStarted = false;
            Reset();
        }
        record->Update();
        const u8 kind = record->GetKind();
        ApplyAnims(npc, kind);
        if (AcNpc::Anims::Get(&npc->m_Anims.waitId, g_AcNpcDefaultAnims[0]) != anim && !action->HasRequest()) {
            u32 i;
            for (i = 0; i < NpcFeeling::KIND_NUM; i++) {
                if (s_WaitAnims[i] == npc->m_pModel->m_AnimIds[0]) {
                    break;
                }
            }
            if (i < NpcFeeling::KIND_NUM) {
                if (action->m_State == 27) {
                    action->RequestState27(action->m_Priority);
                } else {
                    action->RequestState0(action->m_Priority, g_Unknown8816A4);
                }
            }
        }
        ChangeState(npc, kind);
        return true;
    }
    StopEffect(false);
    m_IsStarted = false;
    Reset();
    return false;
}

// 0x006333DC (name is ours)
void AcNpcNml::FeelingCtrl::ApplyAnims(AcNpcNml* npc, u32 kind)
{
    if (kind < NpcFeeling::KIND_NUM && CanShow()) {
        if (kind == NpcFeeling::KIND_UNKNOWN_4) {
            const u32 personality = GetVillagerPersonality(&npc->m_Info.villager.id);
            kind = (personality == 0 || personality == 4) ? NpcFeeling::KIND_SAD : NpcFeeling::KIND_ANGRY;
        }
    } else {
        kind = NpcFeeling::KIND_NORMAL;
    }
    AcNpc::Anims* anims = &npc->m_Anims;
    for (s32 i = 0; i < NpcFeeling::KIND_NUM; i++) {
        if (s_WaitAnims[i] == anims->waitId) {
            anims->waitId = s_WaitAnims[kind];
            break;
        }
    }
    for (s32 i = 0; i < NpcFeeling::KIND_NUM; i++) {
        if (s_SlowAnims[i] == anims->moveIds[0]) {
            anims->SetSlow(s_SlowAnims[kind]);
            break;
        }
    }
    HumanModel::FaceCtrl* face = npc->m_pModel->GetFaceCtrl();
    if (face != NULL) {
        switch (anims->waitId) {
        case HumanAnimName::NML_WAIT_1:
        case HumanAnimName::NPC_HAPPY_WAIT_1:
            face->m_AnimId10 = HumanAnimName::ANIM_FA;
            face->m_AnimId12 = HumanAnimName::ANIM_FB;
            break;
        case HumanAnimName::NPC_ANGRY_WAIT_1:
        case HumanAnimName::NPC_SAD_WAIT_1:
            face->m_AnimId10 = HumanAnimName::ANIM_FC;
            face->m_AnimId12 = HumanAnimName::ANIM_FD;
            break;
        }
    }
}

// 0x0063351C (name is ours)
AcNpcNml::FeelingCtrl::FeelingCtrl()
    : m_State(NpcFeeling::KIND_NUM), m_pStateFunc(s_NoState), m_EffectId(-1), m_IsLooped(false), m_IsStarted(false),
      m_IsEffectOn(false), m_IsBlocked(false), m_IsSleeping(false)
{
    Reset();
    s_CanShow.isValid = false;
    s_CanShow.value = false;
}

// 0x0051E6C4 (name is ours)
AcNpcNml::FeelingCtrl::~FeelingCtrl()
{
    // (only the members are destroyed)
}

// 0x0064CE58 slot 0x168 | virtual slot, introduced by AcNpcNml
void AcNpcNml::vf_0x168()
{
    // empty (in the original too)
}

// 0x0064CE5C slot 0x50 | virtual slot, introduced by DemoActor
void AcNpcNml::vf_0x50(u8 message, netgame::PlayerNo player)
{
    AcNpc::vf_0x50(message, player);
    if (message == 2 || message == 4 || message == 8) {
        static_cast<TalkRcpt*>(m_pRecept)->Func63644C();
        m_Item1020 = SvFgName::s_Empty;
    }
}

// 0x0064CEA8
AcNpcNml::AcNpcNml(NpcTalkRecept* recept, HumanModel* model)
    : AcNpc(recept, model), m_Model(true, true, true), m_Item1020(SvFgName::s_Empty), m_pPartner(NULL), m_pSvNpc(NULL),
      m_pRecord(NULL), m_VillagerIndex(-1), m_Unknown1034(0xFF), m_IsTalkBlocked(false), m_Unknown1036(0)
{
}

// 0x0064CF28 slot 0x00 | slot vf_0x00 of oml::framework::Process
// 0x0064CF18 slot 0x04 | slot vf_0x04 of oml::framework::Process (deleting dtor)
AcNpcNml::~AcNpcNml()
{
    if (m_pRecord != NULL) {
        m_pRecord->feeling.m_Keep = 0;
    }
}

// 0x00760B7C slot 0x17C | virtual slot, introduced by AcNpcNml
bool AcNpcNml::vf_0x17C()
{
    return false;
}

// 0x00760B84 slot 0x178 | virtual slot, introduced by AcNpcNml
bool AcNpcNml::vf_0x178()
{
    return false;
}

// 0x00760B8C slot 0x18C | virtual slot, introduced by AcNpcNml
bool AcNpcNml::vf_0x18C()
{
    return false;
}

// 0x00760B94 slot 0x164 | virtual slot, introduced by AcNpcNml
const SvFgName* AcNpcNml::vf_0x164()
{
    return &SvFgName::s_Empty;
}

// 0x00760BA0 slot 0x188 | virtual slot, introduced by AcNpcNml
bool AcNpcNml::vf_0x188()
{
    return false;
}

// 0x00760BA8 slot 0x194 | virtual slot, introduced by AcNpcNml
bool AcNpcNml::vf_0x194()
{
    return true;
}

// 0x00761118 slot 0x100 | virtual slot, introduced by AcNpc
void* AcNpcNml::vf_0x100()
{
    return &m_Model;
}

// 0x0076155C slot 0xF8 | virtual slot, introduced by AcNpc
void* AcNpcNml::vf_0xF8()
{
    return &m_Model;
}

// 0x0076164C slot 0x184 | virtual slot, introduced by AcNpcNml
bool AcNpcNml::vf_0x184()
{
    return false;
}

// 0x00762FDC slot 0xB0 | virtual slot, introduced by AcNpc
s32 AcNpcNml::vf_0xB0()
{
    if (m_pSvNpc == NULL) {
        return 8;
    }
    return Func2FE510(m_pSvNpc);
}

// 0x00762FF8 slot 0x48 | virtual slot, introduced by DemoActor
bool AcNpcNml::vf_0x48(DemoActor* actor)
{
    if (!AcNpc::vf_0x48(actor)) {
        return false;
    }
    if (m_IsTalkBlocked) {
        return false;
    }
    if (reinterpret_cast<DemoActor*>(PlayerGetActorEntry(netgame::PLAYER_NO_INVALID, false)) == actor) {
        const SvFgName item = PlayerGetHeldTool();
        if (item.GetKind() == item::KIND_HAMMER) {
            return false;
        }
    }
    return true;
}

// 0x00763080 slot 0x180 | virtual slot, introduced by AcNpcNml
bool AcNpcNml::vf_0x180()
{
    return false;
}

// 0x00763088 slot 0x190 | virtual slot, introduced by AcNpcNml
bool AcNpcNml::vf_0x190()
{
    return false;
}

// The Thumb part of AcNpcNml (the steps of the initialization and finalization).
#pragma thumb

// 0x00116F4D
bool AcNpcNml::EndInitialize()
{
    if (!AcNpc::EndInitialize()) {
        return false;
    }
    const u16 villager = m_Info.villager.id;
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(villager);
    if (entry == NULL) {
        return false;
    }
    // (a female personality)
    m_pRecept->SetUnknown208((entry->kinds >> 4) > 3);
    m_Audio.SetNpc(villager);
    m_Flags.Set(34, true);
    return true;
}

// 0x00116FB1
oml::framework::Result AcNpcNml::UpdateInitialize()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return oml::framework::RESULT_RETRY;
    }
    const oml::framework::Result result = AcNpc::UpdateInitialize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (m_pSvNpc != NULL) {
        m_Action.m_pPendingTops = &m_pSvNpc->shirt;
        m_Model.SetItem37C(m_pSvNpc->shirt);
    }
    NpcNmlRecord* record = m_pRecord;
    if (record != NULL) {
        u8* bits = &record->bits1E;
        NpcNmlRecord::Func1AF1BC(bits, 0);
        NpcNmlRecord::Func1AF204(bits, false);
        NpcNmlRecord::Func1AF1D4(bits, false);
        NpcNmlRecord::Func1AF1EC(bits, false);
        NpcNmlRecord::Func309828(record, 0, false);
        record->feeling.UpdateEnd();
    }
    if (!m_Unknown1036) {
        vf_0x16C();
        m_Unknown1036 = true;
    }
    if (!m_Model.UpdateItems()) {
        return oml::framework::RESULT_RETRY;
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x00117065
bool AcNpcNml::StartInitialize()
{
    if (!AcNpc::StartInitialize()) {
        return false;
    }
    vf_0x19C();
    return true;
}

// 0x00117081
oml::framework::Result AcNpcNml::UpdateFinalize()
{
    const oml::framework::Result result = AcNpc::UpdateFinalize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (!m_Model.vf_0x2C()) {
        return oml::framework::RESULT_RETRY;
    }
    return oml::framework::RESULT_SUCCESS;
}

#pragma arm

// Mr. Resetti (AcNpcSpResetsan): the steps of the initialization are Thumb code (at the end of the file), the
// talk is in dAcNpcSpResetsan_TalkRecept.cpp.
#include "Ac/dAcNpcSpResetsan.h"
#include "Player/dPlayerWork.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcNpcSpResetsanExtern.h"
#include "Ac/dAcNpcSpResetsanInline.h"
#include "Audio/bgm/dBgmMgr.h"
#include "Bs/dBsMenuMgrExtern.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Bs/dBsStrcMgr.h"
#include "demo/demo_Api.h"
#include "field/dFdInfo.h"
#include "Human/dHumanAnimName.h"
#include "Other/dDemoActor.h"
#include "Other/dSeadParticle.h"
#include "Particle/dParticleId.h"
#include "resetsan/dAcNpcSpResetsanHioNode.h"
#include "script/dScriptExtern.h"
#include "Sound/dSoundLabel.h"
#include "Sound/sound_Extern.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvPlayer.h"

// 0x0094ECC8
AcNpcSpResetsan::StateFuncs AcNpcSpResetsan::s_States[STATE_NUM] = {
    {&AcNpcSpResetsan::BeginStatePlSelect, &AcNpcSpResetsan::UpdateStatePlSelect},
    {&AcNpcSpResetsan::BeginStateTalk, &AcNpcSpResetsan::UpdateStateTalk},
    {&AcNpcSpResetsan::BeginStateWait, &AcNpcSpResetsan::UpdateStateWait},
    {&AcNpcSpResetsan::BeginStateEnd, &AcNpcSpResetsan::UpdateStateEnd},
};

// 0x0084369C
const u8 AcNpcSpResetsan::s_HouseStructures[4] = {
    STRUCTURE_PLAYER_1_HOUSE,
    STRUCTURE_PLAYER_2_HOUSE,
    STRUCTURE_PLAYER_3_HOUSE,
    STRUCTURE_PLAYER_4_HOUSE,
};

namespace {
// 0x0094ECC4
resetsan::AcNpcSpResetsanHioNode s_ResetsanHioNode;
} // namespace

// the flows of Resetti and their events and branches (the original builds the tables in its static initializer)
// 0x0098647C
AcNpcSpResetsan::TalkRecept::FlowEntry<AcNpcSpResetsan::TalkRecept::EventFunc>
    AcNpcSpResetsan::TalkRecept::s_EventEntries[2] = {
        {"NPC_Reset_Greet", sizeof("NPC_Reset_Greet"), &AcNpcSpResetsan::TalkRecept::EventGreet},
        {"NPC_Reset", sizeof("NPC_Reset"), &AcNpcSpResetsan::TalkRecept::EventReset},
};
// 0x0098649C
AcNpcSpResetsan::TalkRecept::FlowTable<AcNpcSpResetsan::TalkRecept::EventFunc> AcNpcSpResetsan::TalkRecept::s_EventTable =
    {AcNpcSpResetsan::TalkRecept::s_EventEntries, 2, NULL};
// 0x009864AC
AcNpcSpResetsan::TalkRecept::FlowEntry<AcNpcSpResetsan::TalkRecept::BranchFunc>
    AcNpcSpResetsan::TalkRecept::s_BranchEntries[1] = {
        {"NPC_Reset_Greet", sizeof("NPC_Reset_Greet"), &AcNpcSpResetsan::TalkRecept::BranchGreet},
};
// 0x009864BC
AcNpcSpResetsan::TalkRecept::FlowTable<AcNpcSpResetsan::TalkRecept::BranchFunc>
    AcNpcSpResetsan::TalkRecept::s_BranchTable = {AcNpcSpResetsan::TalkRecept::s_BranchEntries, 1, NULL};
// 0x009864CC
NpcTalkRecept::ExeHookFunc<AcNpcSpResetsan::TalkRecept> AcNpcSpResetsan::TalkRecept::s_PressHook(
    &AcNpcSpResetsan::TalkRecept::UpdatePressCount);

// 0x007CB7A0 slot 0x00
template bool NpcTalkRecept::ExeHookFunc<AcNpcSpResetsan::TalkRecept>::Execute(NpcTalkRecept* recept);

// the node of the host I/O, the tables of the flows and the hook
// 0x0079A760 (static initializer)

// 0x00281F34
AcNpcSpResetsan::AcNpcSpResetsan()
    : AcNpcSp(&m_Recept, &m_Model), m_Recept(this), m_SaveDelegate(this, &AcNpcSpResetsan::OnMenuSave),
      m_TabDelegate(this, &AcNpcSpResetsan::OnMenuTab), m_pPlSelectNpc(NULL), m_PlSelectFade(0),
      m_IsSaveDelegateSet(false), m_IsTabDelegateSet(false), m_IsPlayerFlagSet(false), m_IsDemoFlagSet(false),
      m_IsPlSelectFadeIn(false), m_IsTurnedAway(false)
{
}

// 0x0028217C
// 0x0028206C (deleting dtor)
AcNpcSpResetsan::~AcNpcSpResetsan()
{
    // (only the members are destroyed)
}

// 0x00281DC0
oml::framework::Result AcNpcSpResetsan::Calc()
{
    const oml::framework::Result result = AcNpcSp::Calc();
    if (m_IsPlayerSelect) {
        void* object = g_pModulePlSelectObject;
        if (object != NULL) {
            if (m_IsPlSelectFadeIn) {
                if (m_PlSelectFade < s_PlSelectFadeFrames) {
                    m_PlSelectFade++;
                    const f32 alpha = 1.0f / s_PlSelectFadeFrames * m_PlSelectFade;
                    m_Model.SetAmbientAndDiffuse(alpha);
                    Func150060(object, static_cast<u32>(alpha * 255.0f));
                    if (m_PlSelectFade == s_PlSelectFadeFrames) {
                        Appear();
                        audio::bgm::GetFieldMusic()->StartFieldBgm();
                    }
                }
            } else if (m_PlSelectFade > 0) {
                m_PlSelectFade--;
                const f32 alpha = 1.0f / s_PlSelectFadeFrames * m_PlSelectFade;
                m_Model.SetAmbientAndDiffuse(alpha);
                Func150060(object, static_cast<u32>(alpha * 255.0f));
            }
        }
    }
    return result;
}

// 0x0071B5D4
bool AcNpcSpResetsan::vf_0x4C(DemoActor* actor)
{
    return DemoActor::vf_0x4C(actor);
}

// 0x00280F2C
bool AcNpcSpResetsan::EndInitialize()
{
    if (!AcNpcSp::EndInitialize()) {
        return false;
    }
    m_Anims.Set(HumanAnimName::MOL_WAIT_1, 13, 14, 15);
    m_Flags.Set(FLAG_DRAW, false);
    m_Flags.Set(FLAG_UNKNOWN_2, false);
    m_IsAppeared = false;
    m_IsGone = false;
    if (stage::GetCurrent() != stage::NAME_PLAYER_SELECT) {
        m_pRecept->m_TalkCtrl.m_IsCameraKept = true;
        m_pRecept->m_TalkCtrl.m_IsCameraKeptAtEnd = false;
        m_IsPlayerSelect = false;
        m_Flags.Set(FLAG_UNKNOWN_5, true);
        m_HeadCtrl.m_Unknown8C = 1;
        m_HeadCtrl.LookAtNothing(1);
        ChangeState(STATE_WAIT);
        if (PlayerGetOwnSvPlayer() != NULL && !PlayerGetOwnSvPlayer()->playerFlags.unk_0x6_0) {
            // (the player has not met him yet)
            m_Recept.m_Name = NAME_UNKNOWN;
        }
        Func2D4BC0(&GetGardenData()->townData.unk_0x1DABC, &m_Info);
    } else {
        m_Flags.Set(FLAG_UNKNOWN_2, false);
        m_Flags.Set(FLAG_UNKNOWN_1, false);
        m_Flags.Set(FLAG_UNKNOWN_4, false);
        m_Position.y = 0.0f;
        m_Flags.Set(FLAG_FIXED_HEIGHT, true);
        m_IsPlayerSelect = true;
        ChangeState(STATE_PL_SELECT);
    }
    return true;
}

// 0x00281AD8
void AcNpcSpResetsan::vf_0x11C()
{
    AcNpc::vf_0x11C();
    m_Recept.m_Unknown275 = false;
    m_Action.RequestState27(0);
    ChangeState(STATE_END);
}

// 0x00281820
void AcNpcSpResetsan::vf_0x120()
{
    AcNpc::vf_0x120();
}

// 0x002818F8
void AcNpcSpResetsan::vf_0x124()
{
    AcNpc::vf_0x124();
    if (!m_IsPlayerSelect) {
        m_pRecept->m_Flags.m_Bits[0] &= ~(1 << NpcTalkRecept::FLAG_UNKNOWN_2);
        m_pRecept->m_Flags.m_Bits[0] &= ~(1 << NpcTalkRecept::FLAG_UNKNOWN_1);
    }
}

// 0x00281824
bool AcNpcSpResetsan::vf_0x144()
{
    (this->*s_States[m_State].update)();
    return true;
}

void AcNpcSpResetsan::SetFade(s32 fade)
{
    m_Fade = fade;
    m_ShadowRadiusX = m_ShadowRadiusZ * (m_Fade * (1.0f / FADE_FRAMES));
}

// 0x00281110 (name is ours)
void AcNpcSpResetsan::Appear()
{
    m_Flags.Set(FLAG_DRAW, true);
    if (!m_IsPlayerSelect) {
        const ssys::ma::Vec3* player = PlayerGetActorPosition(4, true);
        if (player != NULL) {
            if (player->x - m_HousePosition.x > 0.0f) {
                m_Position.x = m_HousePosition.x - FdInfo::UNIT_WORLD_SIZE_XF;
            } else {
                m_Position.x = m_HousePosition.x + FdInfo::UNIT_WORLD_SIZE_XF;
            }
            const math::Angle16 angle = GetAngleToPlayer(4);
            m_Rotation.y = angle;
            m_PrevRotation.y = angle;
            if (m_IsTurnedAway) {
                m_Rotation.y.value += 0x8000;
                m_HeadCtrl.LookAtNothing(1);
                m_IsTurnedAway = false;
            }
        }
        m_Flags.Set(FLAG_UNKNOWN_2, true);
        m_Flags.Set(FLAG_UNKNOWN_1, true);
        m_pRecept->m_Flags.m_Bits[0] |= 1 << NpcTalkRecept::FLAG_UNKNOWN_2;
        m_pRecept->m_Flags.m_Bits[0] |= 1 << NpcTalkRecept::FLAG_UNKNOWN_1;
        // (the original sets the jump name through m_pRecept here)
        m_Recept.LoadName();
        m_pRecept->SetJumpName();
        audio::bgm::GetFieldMusic()->StartFieldBgm2();
    } else if (g_pModulePlSelectObject != NULL) {
        Func150058(g_pModulePlSelectObject);
    }
    m_Action.RequestState13(0, HumanAnimName::MOL_APP_1, 0.0f, 0.0f, 2, 0);
    SeadParticle::Start(PARTICLE_CG_NPC_RESETAPPEAR, reinterpret_cast<const ssys::ma::Vec3*>(&m_Position),
                        &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
    m_Audio.StartSound(SE_ACT_RESET_APPEAR);
    m_Model.PlayObjAnim("obj_mol_0");
    m_Fade = 0;
}

// 0x0028145C (name is ours)
void AcNpcSpResetsan::UpdateAppear()
{
    if (m_IsPlayerSelect == true && !IsFlag(FLAG_DRAW)) {
        return;
    }
    if (m_Fade < FADE_FRAMES) {
        SetFade(m_Fade + 1);
        if (m_IsPlayerSelect) {
            m_Model.SetAmbientAndDiffuse(m_Fade * (1.0f / FADE_FRAMES));
        }
    }
    if (m_Action.m_State == 13 && m_Action.m_IsInterruptible) {
        m_IsAppeared = true;
        if (!m_IsPlayerSelect) {
            m_pRecept->StartCamera(true);
        }
        m_Action.RequestState0(0, g_Unknown8816A4);
    }
}

// 0x00281940 (name is ours)
void AcNpcSpResetsan::UpdateExit()
{
    if (m_Fade > 0) {
        SetFade(m_Fade - 1);
    }
    if (++m_MusicTimer == EXIT_MUSIC_FRAME) {
        if (m_IsPlayerSelect) {
            audio::bgm::GetFieldMusic()->FadeFieldBgm2();
        } else {
            audio::bgm::GetFieldMusic()->FadeFieldBgmMix(EXIT_MUSIC_MIX);
        }
    }
    if (m_Action.m_State == 13 && m_Action.m_IsInterruptible) {
        m_Action.RequestState0(0, g_Unknown8816A4);
        m_Flags.Set(FLAG_DRAW, false);
        m_Flags.Set(FLAG_UNKNOWN_2, false);
        m_Flags.Set(FLAG_UNKNOWN_1, false);
        if (m_IsPlayerSelect) {
            m_IsPlSelectFadeIn = false;
            audio::bgm::GetFieldMusic()->RemoveFieldBgm();
            if (m_pPlSelectNpc != NULL) {
                m_pPlSelectNpc->m_HeadCtrl.LookAtNothing(1);
            }
        }
    }
    if (!IsFlag(FLAG_DRAW) && ++m_ExitTimer > EXIT_FRAMES) {
        m_IsGone = true;
    }
}

// 0x00281548 (name is ours)
void AcNpcSpResetsan::UpdateDive()
{
    switch (m_DiveStep) {
    case DIVE_STEP_EXIT:
        if (m_Fade > 0) {
            SetFade(m_Fade - 1);
        }
        if (++m_MusicTimer == EXIT_MUSIC_FRAME) {
            audio::bgm::GetFieldMusic()->FadeFieldBgm();
        }
        if (m_Action.m_State == 13 && m_Action.m_IsInterruptible) {
            m_Action.RequestState0(0, g_Unknown8816A4);
            m_Flags.Set(FLAG_DRAW, false);
        }
        if (!IsFlag(FLAG_DRAW) && ++m_ExitTimer > EXIT_FRAMES) {
            m_Fade = DIVE_WAIT_FRAMES;
            m_DiveStep++;
        }
        break;
    case DIVE_STEP_WAIT:
        if (m_Fade > 0) {
            m_Fade--;
        }
        if (m_Fade == 0) {
            m_DiveStep = DIVE_STEP_APPEAR;
        }
        break;
    case DIVE_STEP_APPEAR:
        m_Flags.Set(FLAG_DRAW, true);
        m_Flags.Set(FLAG_UNKNOWN_2, true);
        m_Flags.Set(FLAG_UNKNOWN_1, true);
        audio::bgm::GetFieldMusic()->RestartFieldBgm();
        m_Action.RequestState13(0, HumanAnimName::MOL_APP_1, 0.0f, 0.0f, 2, 0);
        SeadParticle::Start(PARTICLE_CG_NPC_RESETAPPEAR, reinterpret_cast<const ssys::ma::Vec3*>(&m_Position),
                            &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
        m_Audio.StartSound(SE_ACT_RESET_APPEAR);
        m_Model.PlayObjAnim("obj_mol_0");
        m_Fade = 0;
        m_DiveStep++;
        // fall through
    case DIVE_STEP_UP:
        if (m_Fade < FADE_FRAMES) {
            SetFade(m_Fade + 1);
            if (m_IsPlayerSelect) {
                m_Model.SetAmbientAndDiffuse(m_Fade * (1.0f / FADE_FRAMES));
            }
        }
        if (m_Action.m_State == 13 && m_Action.m_IsInterruptible) {
            m_IsDiveDone = true;
            m_Action.RequestState0(0, g_Unknown8816A4);
        }
        break;
    }
}

// 0x00281EFC
void AcNpcSpResetsan::BeginStatePlSelect()
{
    m_Action.RequestState0(0, g_Unknown8816A4);
    m_Recept.m_Unknown275 = false;
}

// 0x00281F30
void AcNpcSpResetsan::UpdateStatePlSelect()
{
    // empty (in the original too)
}

// 0x00281448
void AcNpcSpResetsan::BeginStateTalk()
{
    m_Recept.m_Unknown275 = true;
}

// 0x0028181C
void AcNpcSpResetsan::UpdateStateTalk()
{
    OrderTalk();
}

// 0x00281B3C
void AcNpcSpResetsan::BeginStateWait()
{
    g_pUnknown950D9C = &m_SaveDelegate;
    m_IsSaveDelegateSet = true;
    g_pUnknown950D98 = &m_TabDelegate;
    m_IsTabDelegateSet = true;
    Func5C1EB0();
    m_IsPlayerFlagSet = true;
    if (BsStrcMgr::s_pInstance != NULL) {
        BsStrcMgr::s_pInstance->m_Unknown6ACD = 1;
        m_IsStrcFlagSet = true;
    }
    m_IsDemoFlagSet = true;
    demo::SetFlag2();
    m_Flags.Set(FLAG_UNKNOWN_2, false);
    m_Flags.Set(FLAG_UNKNOWN_1, false);
    m_BodyUnknown = 4;
    if (BsNpcMgr::s_Unknown951180 == NULL) {
        BsNpcMgr::s_Unknown951180 = this;
    }
    const u32 saveNo = SvGetPlayerSaveNo(netgame::PLAYER_NO_MY_NO);
    GetStructurePosition(&m_HousePosition, saveNo < 4 ? s_HouseStructures[saveNo] : 0);
    m_HousePosition.z += FdInfo::UNIT_WORLD_SIZE_XF * 1.5f;
}

// 0x00281C68
void AcNpcSpResetsan::UpdateStateWait()
{
    const ssys::ma::Vec3* player = PlayerGetActorPosition(4, true);
    if (player == NULL) {
        return;
    }
    const f32 dx = player->x - m_HousePosition.x;
    const f32 dz = player->z - m_HousePosition.z;
    if (dx >= FdInfo::UNIT_WORLD_SIZE_HALF_XF || dx <= -FdInfo::UNIT_WORLD_SIZE_HALF_XF ||
        dz >= FdInfo::UNIT_WORLD_SIZE_XF) {
        ChangeState(STATE_TALK);
    }
}

// 0x00281354
void AcNpcSpResetsan::BeginStateEnd()
{
    if (m_IsSaveDelegateSet) {
        g_pUnknown950D9C = NULL;
        m_IsSaveDelegateSet = false;
    }
    if (m_IsTabDelegateSet) {
        g_pUnknown950D98 = NULL;
        m_IsTabDelegateSet = false;
    }
    ClearPlayerFlag();
    ClearStrcFlag();
    ClearDemoFlag();
    BsNpcMgr::ClearUnknown951180(this);
}

// 0x00281544
void AcNpcSpResetsan::UpdateStateEnd()
{
    // empty (in the original too)
}

// 0x0028193C (name is ours)
void AcNpcSpResetsan::OnMenuSave()
{
    // empty (in the original too)
}

// 0x00281938 (name is ours)
void AcNpcSpResetsan::OnMenuTab()
{
    // empty (in the original too)
}

// 0x00281D5C (name is ours)
void AcNpcSpResetsan::ClearSaveDelegate()
{
    if (m_IsSaveDelegateSet) {
        g_pUnknown950D9C = NULL;
        m_IsSaveDelegateSet = false;
    }
}

// 0x00281D28 (name is ours)
void AcNpcSpResetsan::ClearTabDelegate()
{
    if (m_IsTabDelegateSet) {
        g_pUnknown950D98 = NULL;
        m_IsTabDelegateSet = false;
    }
}

// 0x00281D90 (name is ours)
void AcNpcSpResetsan::ClearPlayerFlag()
{
    if (m_IsPlayerFlagSet == true) {
        Func5C31E8();
        m_IsPlayerFlagSet = false;
    }
}

// 0x0028186C (name is ours)
void AcNpcSpResetsan::ClearStrcFlag()
{
    BsStrcMgr* strcMgr = BsStrcMgr::s_InitState == BsStrcMgr::INIT_STATE_READY ? BsStrcMgr::s_pInstance : NULL;
    if (m_IsStrcFlagSet == true && strcMgr != NULL) {
        strcMgr->m_Unknown6ACD = 0;
        m_IsStrcFlagSet = false;
    }
}

// 0x002818C8 (name is ours)
void AcNpcSpResetsan::ClearDemoFlag()
{
    if (m_IsDemoFlagSet == true) {
        demo::ClearFlag2();
        m_IsDemoFlagSet = false;
    }
}

// The Thumb part of AcNpcSpResetsan (Mr. Resetti): the steps of the initialization and the finalization.
#pragma thumb

// (read only by Calc; a constant of the read-only data of the original that GCC would fold in the same file)
// 0x008822A0
const s32 AcNpcSpResetsan::s_PlSelectFadeFrames = 15;

// 0x0010B071
bool AcNpcSpResetsan::StartInitialize()
{
    if (!AcNpcSp::StartInitialize()) {
        return false;
    }
    m_Recept.m_Unknown27D = BsNpcMgr::s_Unknown951142;
    return true;
}

// 0x0010B045
oml::framework::Result AcNpcSpResetsan::UpdateInitialize()
{
    if (!m_Model.Prepare(&m_Info, 0)) {
        return oml::framework::RESULT_RETRY;
    }
    return AcNpc::UpdateInitialize();
}

// 0x0010B091
oml::framework::Result AcNpcSpResetsan::UpdateFinalize()
{
    const oml::framework::Result result = AcNpc::UpdateFinalize();
    if (result != oml::framework::RESULT_SUCCESS) {
        return result;
    }
    if (!m_Model.vf_0x2C()) {
        return oml::framework::RESULT_RETRY;
    }
    ClearSaveDelegate();
    ClearTabDelegate();
    ClearPlayerFlag();
    ClearStrcFlag();
    ClearDemoFlag();
    BsNpcMgr::ClearUnknown951180(this);
    return oml::framework::RESULT_SUCCESS;
}

#pragma arm

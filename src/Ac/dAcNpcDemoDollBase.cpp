#include "Ac/dAcNpcDemoDollBase.h"
#include "Bs/dBsNpcMgr.h"
#include "Bs/dBsSvMgr.h"
#include "Npc/dNpcDemoDollTalkRecept.h"
#include "stage/stage_Api.h"

// 0x0094E93C
AcNpcDemoDollBase::Sequence AcNpcDemoDollBase::s_Sequence;

// 0x002C5068
void AcNpcDemoDollBase::vf_0x120()
{
    AcNpc::vf_0x120();
    NpcDemoDollTalkRecept* recept = s_Sequence.pRecept;
    if (m_pRecept == recept) {
        recept->vf_0x144();
    }
}

// 0x002C50A0 (name is ours)
void AcNpcDemoDollBase::ResetDemoIndex()
{
    s_Sequence.nextDemoIndex = 0;
}

// 0x002C50B4 (name is ours)
void AcNpcDemoDollBase::UpdateSequence()
{
    NpcDemoDollTalkRecept* recept = s_Sequence.pRecept;
    if (recept == NULL) {
        return;
    }
    switch (m_SequenceStep) {
    case SEQUENCE_STEP_WAIT:
        if (!Func566AD0()) {
            break;
        }
        if (m_UnknownB20) {
            if (!m_UnknownB21) {
                Func579CAC();
                m_UnknownB21 = true;
                break;
            }
            if (!Func57BABC()) {
                break;
            }
            m_UnknownB21 = false;
        }
        recept->m_TalkCtrl.StartTalk(true);
        recept->vf_0xFC();
        m_SequenceStep++;
        break;
    case SEQUENCE_STEP_TALK:
        if (!recept->m_Unknown20D && !recept->m_TalkCtrl.IsActive()) {
            m_SequenceStep++;
        }
        break;
    }
    recept->Calc();
}

// 0x002C51A8
void* AcNpcDemoDollBase::vf_0x10C()
{
    return m_pRecept;
}

// 0x002C51B0 (name is ours)
void AcNpcDemoDollBase::OnNpcsCreated()
{
    if (stage::GetCurrent() != stage::NAME_AMIIBO_CAMERA) {
        NpcDemoDollTalkRecept* recept = s_Sequence.pRecept;
        if (recept != NULL && BsNpcMgr::s_pInstance != NULL) {
            recept->SetNpcs(&BsNpcMgr::s_pInstance->m_Npcs);
        }
    }
    s_Sequence.nextDemoIndex = 0;
}

// 0x002C5204
oml::framework::Result AcNpcDemoDollBase::Calc()
{
    if (m_HasSequence) {
        UpdateSequence();
    }
    AcNpc::Calc();
    return oml::framework::RESULT_SUCCESS;
}

// 0x002C522C
AcNpcDemoDollBase::AcNpcDemoDollBase(HumanModel* model, NpcTalkRecept* recept)
    : AcNpc(s_Sequence.isRequested && s_Sequence.createRecept != NULL ? s_Sequence.createRecept(this) : recept, model),
      m_SequenceStep(SEQUENCE_STEP_WAIT), m_HasSequence(s_Sequence.isRequested), m_IsSitting(false), m_IsState27(false),
      m_IsTurnedToPlayer(false), m_IsLookingAtNothing(false), m_IsHeadHalfPitch(false), m_UnknownB20(false),
      m_UnknownB21(false)
{
    if (m_HasSequence) {
        s_Sequence.isRequested = false;
        s_Sequence.createRecept = NULL;
    }
    OnFlag(FLAG_UNKNOWN_35);
}

// 0x002C52D8
// 0x002C52C8 (deleting dtor)
DECOMP_NOINLINE DECOMP_NOIPA AcNpcDemoDollBase::~AcNpcDemoDollBase()
{
    if (m_HasSequence && s_Sequence.pRecept != NULL) {
        delete s_Sequence.pRecept;
        s_Sequence.pRecept = NULL;
    }
}

// 0x0071F900
void* AcNpcDemoDollBase::vf_0x110()
{
    return m_pRecept;
}

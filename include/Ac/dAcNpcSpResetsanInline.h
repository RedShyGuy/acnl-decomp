#pragma once

// the inline helpers of AcNpcSpResetsan that both of its files use (ARMCC inlines them into the actor and the recept)
#include "Ac/dAcNpcSpResetsan.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Human/dHumanAnimName.h"
#include "Npc/dNpcAction.h"
#include "Other/dSeadParticle.h"
#include "Particle/dParticleId.h"
#include "Sound/dSoundLabel.h"
#include "stage/stage_Extern.h"

inline void AcNpcSpResetsan::TalkRecept::LoadName()
{
    const UnknownA8513C::Entry* entry = g_UnknownA8513C.Find(m_pNpc->m_Info.model);
    if (entry != NULL) {
        m_Name = entry->replyNumber;
    }
}

inline void AcNpcSpResetsan::TalkRecept::SetName()
{
    LoadName();
    SetJumpName();
}

inline void AcNpcSpResetsan::BeginExit()
{
    m_Action.RequestState13(0, HumanAnimName::MOL_GND_1, 2, 0.0f, g_Unknown8816A4, 0);
    SeadParticle::Start(PARTICLE_CG_NPC_RESETLEAVE, reinterpret_cast<const nn::math::VEC3*>(&m_Position),
                        &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
    m_Audio.StartSound(SE_ACT_RESET_EXIT);
}

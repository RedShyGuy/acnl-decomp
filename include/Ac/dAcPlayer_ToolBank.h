#pragma once

#include "decomp.h"
#include "ssys/ma/dVec3.h"
#include "Ac/dAcFishFieldBase.h"
#include "Ac/dAcPlayer.h"
#include "Other/dToolBank.h"
#include "Other/dToolBankExtern.h"
#include "ssys/ma/ma_Math.h"

// the inline functions of AcPlayer that need the tool bank (in a header of their own)

inline bool AcPlayer::IsFloatHooked()
{
    return m_Model.GetToolBank()->m_FloatHandle.m_pFish != NULL;
}

inline bool AcPlayer::IsFloatHeld()
{
    return m_Model.GetToolBank()->m_FloatState == ToolBank::FLOAT_STATE_HOLD;
}

inline ssys::ma::Vec3 AcPlayer::GetFloatTargetPosition()
{
    ToolBank* bank = m_Model.GetToolBank();
    if (bank != NULL) {
        const Actor* actor = bank->m_FloatHandle.m_pFish;
        if (actor != NULL) {
            return actor->m_Position;
        }
    }
    return m_Position;
}

inline ssys::ma::Vec3 AcPlayer::GetToolEffectPosition(bool* isFound)
{
    bool found;
    if (isFound == NULL) {
        isFound = &found;
    }
    ToolBank* bank = m_Model.GetToolBank();
    ssys::ma::Vec3 position;
    if (bank != NULL && bank->GetBonePosition(&position, bank->m_EffectBoneIndex, true)) {
        *isFound = true;
        return position;
    }
    *isFound = false;
    return m_RightHandPosition;
}

inline bool AcPlayer::TryLandFish()
{
    ToolBank* bank = m_Model.GetToolBank();
    if (bank == NULL) {
        return true;
    }
    return bank->m_FloatHandle.Land();
}

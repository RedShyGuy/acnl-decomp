#pragma once

#include "decomp.h"
#include "Ac/dAcPlayer.h"
#include "Other/dToolBank.h"
#include "Other/dToolBankExtern.h"
#include "ssys/ma/ma_Math.h"

// the inline functions of AcPlayer that need the tool bank (in a header of their own)

inline bool AcPlayer::IsFloatHooked()
{
    return m_Model.GetToolBank()->m_FloatHandle.m_Value != 0;
}

inline bool AcPlayer::IsFloatHeld()
{
    return m_Model.GetToolBank()->m_FloatState == ToolBank::FLOAT_STATE_HOLD;
}

inline nn::math::VEC3 AcPlayer::GetFloatTargetPosition()
{
    ToolBank* bank = m_Model.GetToolBank();
    if (bank != NULL) {
        const Actor* actor = reinterpret_cast<const Actor*>(bank->m_FloatHandle.m_Value);
        if (actor != NULL) {
            return nn::math::VEC3(actor->m_Position);
        }
    }
    return nn::math::VEC3(m_Position);
}

inline nn::math::VEC3 AcPlayer::GetToolEffectPosition(bool* isFound)
{
    bool found;
    if (isFound == NULL) {
        isFound = &found;
    }
    ToolBank* bank = m_Model.GetToolBank();
    nn::math::VEC3 position;
    if (bank != NULL && bank->GetBonePosition(&position, bank->m_EffectBoneIndex, true)) {
        *isFound = true;
        return position;
    }
    *isFound = false;
    nn::math::VEC3 result;
    ssys::ma::CopyVec3(&result, &m_RightHandPosition);
    return result;
}

inline bool AcPlayer::Func766B30()
{
    ToolBank* bank = m_Model.GetToolBank();
    if (bank == NULL) {
        return true;
    }
    return Func71B534(&bank->m_FloatHandle.m_Value);
}

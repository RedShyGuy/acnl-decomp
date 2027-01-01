#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "Other/dBoardingExtern.h"
#include "Player/dPlayerModel.h"

// The model of a player on a boat or another carrier, like NpcBoardingSimpleModel (class name after the RTTI, the members
// are ours).
// RTTI 19PlayerBoardingModel @ 0x008CCA2C
// vtable 0x008F50DC (vptr 0x008F50E4), offset_to_top 0, 11 entries
class PlayerBoardingModel : public ::PlayerModel
{
public:
    // (inline; the seat and the actor are not set)
    PlayerBoardingModel() { ClearCarrier(); }
    // 0x002FABA4 (deleting dtor)
    virtual ~PlayerBoardingModel() // 0x002FABB4 slot 0x1C
    {
        // (only the base is destroyed)
    }
    // (inline, name is ours) neither a boat nor a carrier
    void ClearCarrier()
    {
        m_pBoat = NULL;
        m_pCarrier = NULL;
    }
    // the model sits at m_Offset on the boat or the carrier (none: at mtx)
    void SetMtx(const nn::math::MTX34* mtx); // 0x002FAA24 slot 0x24

    nn::math::VEC3 m_Offset;     // 0x270 the seat
    Actor* m_pActor;             // 0x27C the actor of the model
    Actor* m_pBoat;              // 0x280 (NULL: none)
    BoardingCarrier* m_pCarrier; // 0x284 (NULL: none)
};
ASSERT_OFFSET(PlayerBoardingModel, m_Offset, 0x270);
ASSERT_SIZE(PlayerBoardingModel, 0x288);

#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "Npc/dNpcSimpleModel.h"
#include "Other/dBoardingExtern.h"

extern const nn::math::VEC3 VEC3_ZERO;

// The model of a special character on a boat or another carrier: the matrix of the carrier moves the model and the actor
// (class name after the RTTI, the members are ours).
// RTTI 22NpcBoardingSimpleModel @ 0x008CCE24
// vtable 0x008F6BE4 (vptr 0x008F6BEC), offset_to_top 0, 20 entries
class NpcBoardingSimpleModel : public ::NpcSimpleModel
{
public:
    // (inline)
    NpcBoardingSimpleModel()
        : m_Offset(VEC3_ZERO), m_pActor(NULL), m_pBoat(NULL), m_pCarrier(NULL), m_BoatAngle(0), m_IsTurning(false)
    {
    }
    // 0x00331D84 (deleting dtor)
    virtual ~NpcBoardingSimpleModel() // 0x00331D94 slot 0x1C
    {
        // (only the base is destroyed)
    }
    // the model sits at m_Offset on the boat or the carrier (none: at mtx)
    void SetMtx(const nn::math::MTX34* mtx); // 0x00331B84 slot 0x24

    // from now on the actor may turn on the boat (before, it has the angle of the boat)
    void StartTurning(); // 0x00331D64

    nn::math::VEC3 m_Offset;     // 0x4D4 the seat
    Actor* m_pActor;             // 0x4E0 the actor of the model
    Actor* m_pBoat;              // 0x4E4 (NULL: none)
    BoardingCarrier* m_pCarrier; // 0x4E8 (NULL: none)
    s16 m_BoatAngle;             // 0x4EC the angle of the boat at StartTurning
    bool m_IsTurning;            // 0x4EE
    u8 _4EF;
};
ASSERT_OFFSET(NpcBoardingSimpleModel, m_Offset, 0x4D4);
ASSERT_SIZE(NpcBoardingSimpleModel, 0x4F0);

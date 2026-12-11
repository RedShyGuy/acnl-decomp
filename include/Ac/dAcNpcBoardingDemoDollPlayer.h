#pragma once

#include "decomp.h"
#include "Ac/dAcNpcDemoDollBase.h"
#include "Npc/dNpcDemoDollTalkRecept.h"
#include "Player/dPlayerBoardingModel.h"

// A player on board (the boat) as a doll of a demo (class name after the RTTI).
// RTTI 27AcNpcBoardingDemoDollPlayer @ 0x008CD0D4
// vtable 0x008F7EE8 (vptr 0x008F7EF0), offset_to_top 0, 91 entries
class AcNpcBoardingDemoDollPlayer : public ::AcNpcDemoDollBase
{
public:
    // (inline)
    AcNpcBoardingDemoDollPlayer() : AcNpcDemoDollBase(&m_Model, &m_Recept), m_Recept(this) {}
    virtual ~AcNpcBoardingDemoDollPlayer(); // 0x00342ED0 slot 0x00
    // 0x00342E74 slot 0x04 (deleting dtor)
    bool EndInitialize() override; // 0x00342CE4 slot 0x80
    bool LoadModel() override; // 0x00342DAC slot 0x164
    bool UnloadModel() override; // 0x00342E1C slot 0x168

    // the doll sits (at once when it is initialized already; ModuleEventDemo calls it)
    void Sit(); // 0x00342E28

    PlayerBoardingModel m_Model;    // 0xB24
    NpcDemoDollTalkRecept m_Recept; // 0xDAC
};
ASSERT_OFFSET(AcNpcBoardingDemoDollPlayer, m_Model, 0xB24);
ASSERT_OFFSET(AcNpcBoardingDemoDollPlayer, m_Recept, 0xDAC);
ASSERT_SIZE(AcNpcBoardingDemoDollPlayer, 0x1040);

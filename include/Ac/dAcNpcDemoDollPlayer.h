#pragma once

#include "decomp.h"
#include "Ac/dAcNpcDemoDollBase.h"
#include "Npc/dNpcDemoDollTalkRecept.h"
#include "Player/dPlayerModel.h"

// A player as a doll of a demo (class name after the RTTI): the value of the info is the SvPlayer.
// RTTI 19AcNpcDemoDollPlayer @ 0x008CC928
// vtable 0x008F4BF4 (vptr 0x008F4BFC), offset_to_top 0, 91 entries
class AcNpcDemoDollPlayer : public ::AcNpcDemoDollBase
{
public:
    // (inline)
    AcNpcDemoDollPlayer() : AcNpcDemoDollBase(&m_Model, &m_Recept), m_Recept(this) {}
    virtual ~AcNpcDemoDollPlayer(); // 0x002ECDD8 slot 0x00
    // 0x002ECD80 slot 0x04 (deleting dtor)
    bool EndInitialize() override; // 0x002ECC48 slot 0x80
    bool LoadModel() override; // 0x002ECD10 slot 0x164
    bool UnloadModel() override; // 0x001D3168 slot 0x168

    PlayerModel m_Model;            // 0xB24
    NpcDemoDollTalkRecept m_Recept; // 0xD94
};
ASSERT_OFFSET(AcNpcDemoDollPlayer, m_Model, 0xB24);
ASSERT_OFFSET(AcNpcDemoDollPlayer, m_Recept, 0xD94);
ASSERT_SIZE(AcNpcDemoDollPlayer, 0x1028);

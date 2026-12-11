#pragma once

#include "decomp.h"
#include "Ac/dAcNpcDemoDollBase.h"
#include "Npc/dNpcDemoDollTalkRecept.h"
#include "Npc/dNpcModel.h"

// A villager as a doll of a demo, in its own clothes when it lives in the town (class name after the RTTI).
// RTTI 13AcNpcDemoDoll @ 0x008CB85C
// vtable 0x008EE93C (vptr 0x008EE944), offset_to_top 0, 91 entries
class AcNpcDemoDoll : public ::AcNpcDemoDollBase
{
public:
    // (inline)
    AcNpcDemoDoll() : AcNpcDemoDollBase(&m_Model, &m_Recept), m_Model(true, true, true), m_Recept(this) {}
    virtual ~AcNpcDemoDoll(); // 0x0020ECB8 slot 0x00
    // 0x0020EBB8 slot 0x04 (deleting dtor)
    bool EndInitialize() override; // 0x0020E9D0 slot 0x80
    virtual NpcModelBase* vf_0xF4(); // 0x0020EBAC slot 0xF4
    virtual void* vf_0xF8(); // 0x00713F14 slot 0xF8
    virtual NpcModel* vf_0xFC(); // 0x0020EBA0 slot 0xFC
    virtual void* vf_0x100(); // 0x00713F08 slot 0x100
    bool LoadModel() override; // 0x0020EA5C slot 0x164
    bool UnloadModel() override; // 0x00304254 slot 0x168

    NpcModel m_Model;               // 0xB24
    NpcDemoDollTalkRecept m_Recept; // 0xFF8
};
ASSERT_OFFSET(AcNpcDemoDoll, m_Model, 0xB24);
ASSERT_OFFSET(AcNpcDemoDoll, m_Recept, 0xFF8);
ASSERT_SIZE(AcNpcDemoDoll, 0x128C);

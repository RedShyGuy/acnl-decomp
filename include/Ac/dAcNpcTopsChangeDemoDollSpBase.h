#pragma once

#include "decomp.h"
#include "Ac/dAcNpcDemoDollBase.h"
#include "Npc/dNpcDemoDollTalkRecept.h"
#include "Npc/dNpcModel.h"

// A special character whose clothes can change, as a doll of a demo: the model belongs to the derived class (class name
// after the RTTI).
// RTTI 29AcNpcTopsChangeDemoDollSpBase @ 0x008CD124
// vtable 0x008F8138 (vptr 0x008F8140), offset_to_top 0, 91 entries
class AcNpcTopsChangeDemoDollSpBase : public ::AcNpcDemoDollBase
{
public:
    // (inline)
    explicit AcNpcTopsChangeDemoDollSpBase(NpcModel* model)
        : AcNpcDemoDollBase(model, &m_Recept), m_pNpcModel(model), m_Recept(this)
    {
    }
    virtual ~AcNpcTopsChangeDemoDollSpBase(); // 0x00343C98 slot 0x00
    // 0x00343C4C slot 0x04 (deleting dtor)
    bool EndInitialize() override; // 0x00343B88 slot 0x80
    // the dolls of the demo are numbered
    virtual bool vf_0xA8(u16* index); // 0x00726818 slot 0xA8
    virtual NpcModelBase* vf_0xF4(); // 0x00343C44 slot 0xF4
    virtual void* vf_0xF8(); // 0x00726840 slot 0xF8
    virtual NpcModel* vf_0xFC(); // 0x00343C3C slot 0xFC
    virtual void* vf_0x100(); // 0x00726838 slot 0x100
    bool LoadModel() override; // 0x00343C04 slot 0x164
    bool UnloadModel() override; // 0x00343C2C slot 0x168

    NpcModel* m_pNpcModel;          // 0xB24
    NpcDemoDollTalkRecept m_Recept; // 0xB28
};
ASSERT_OFFSET(AcNpcTopsChangeDemoDollSpBase, m_pNpcModel, 0xB24);
ASSERT_SIZE(AcNpcTopsChangeDemoDollSpBase, 0xDBC);

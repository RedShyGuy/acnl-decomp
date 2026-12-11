#pragma once

#include "decomp.h"
#include "Ac/dAcNpcDemoDollBase.h"
#include "Npc/dNpcDemoDollTalkRecept.h"
#include "Npc/dNpcSimpleModel.h"

// A special character as a doll of a demo (class name after the RTTI).
// RTTI 15AcNpcDemoDollSp @ 0x008CBE78
// vtable 0x008F0B88 (vptr 0x008F0B90), offset_to_top 0, 91 entries
class AcNpcDemoDollSp : public ::AcNpcDemoDollBase
{
public:
    // (inline)
    AcNpcDemoDollSp() : AcNpcDemoDollBase(&m_Model, &m_Recept), m_Recept(this) {}
    virtual ~AcNpcDemoDollSp(); // 0x0027E54C slot 0x00
    // 0x0027E448 slot 0x04 (deleting dtor)
    bool EndInitialize() override; // 0x0027E334 slot 0x80
    // the dolls of the demo are numbered
    virtual bool vf_0xA8(u16* index); // 0x0071B59C slot 0xA8
    virtual NpcModelBase* vf_0xF4(); // 0x0027E43C slot 0xF4
    virtual void* vf_0xF8(); // 0x0071B5C8 slot 0xF8
    virtual NpcModel* vf_0xFC(); // 0x0027E430 slot 0xFC
    virtual void* vf_0x100(); // 0x0071B5BC slot 0x100
    bool LoadModel() override; // 0x0027E3B4 slot 0x164
    bool UnloadModel() override; // 0x0027E424 slot 0x168

    NpcSimpleModel m_Model;         // 0xB24
    NpcDemoDollTalkRecept m_Recept; // 0xFF8
};
ASSERT_OFFSET(AcNpcDemoDollSp, m_Model, 0xB24);
ASSERT_SIZE(AcNpcDemoDollSp, 0x128C);

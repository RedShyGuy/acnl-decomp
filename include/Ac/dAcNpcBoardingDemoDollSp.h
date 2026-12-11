#pragma once

#include "decomp.h"
#include "Ac/dAcNpcDemoDollBase.h"
#include "Npc/dNpcBoardingSimpleModel.h"
#include "Npc/dNpcDemoDollTalkRecept.h"

// A special character on board (the boat) as a doll of a demo (class name after the RTTI).
// RTTI 23AcNpcBoardingDemoDollSp @ 0x008CCE74
// vtable 0x008F6CF4 (vptr 0x008F6CFC), offset_to_top 0, 91 entries
class AcNpcBoardingDemoDollSp : public ::AcNpcDemoDollBase
{
public:
    // (inline)
    AcNpcBoardingDemoDollSp() : AcNpcDemoDollBase(&m_Model, &m_Recept), m_Recept(this) {}
    virtual ~AcNpcBoardingDemoDollSp(); // 0x00333334 slot 0x00
    // 0x00333238 slot 0x04 (deleting dtor)
    bool EndInitialize() override; // 0x0033316C slot 0x80
    // the dolls of the demo are numbered
    virtual bool vf_0xA8(u16* index); // 0x00726530 slot 0xA8
    virtual NpcModelBase* vf_0xF4(); // 0x0033322C slot 0xF4
    virtual void* vf_0xF8(); // 0x0072655C slot 0xF8
    virtual NpcModel* vf_0xFC(); // 0x00333220 slot 0xFC
    virtual void* vf_0x100(); // 0x00726550 slot 0x100
    bool LoadModel() override; // 0x003331EC slot 0x164
    bool UnloadModel() override; // 0x00333214 slot 0x168

    NpcBoardingSimpleModel m_Model; // 0xB24
    NpcDemoDollTalkRecept m_Recept; // 0x1014
};
ASSERT_OFFSET(AcNpcBoardingDemoDollSp, m_Model, 0xB24);
ASSERT_OFFSET(AcNpcBoardingDemoDollSp, m_Recept, 0x1014);
ASSERT_SIZE(AcNpcBoardingDemoDollSp, 0x12A8);

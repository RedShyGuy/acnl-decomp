#pragma once

#include "decomp.h"
#include "Ac/dAcNpcTopsChangeDemoDollSpBase.h"
#include "Npc/dNpcTopsChangeModel.h"

// A special character whose clothes can change as a doll of a demo (class name after the RTTI).
// RTTI 25AcNpcTopsChangeDemoDollSp @ 0x008CD03C
// vtable 0x008F7AB0 (vptr 0x008F7AB8), offset_to_top 0, 91 entries
class AcNpcTopsChangeDemoDollSp : public ::AcNpcTopsChangeDemoDollSpBase
{
public:
    // (inline)
    AcNpcTopsChangeDemoDollSp() : AcNpcTopsChangeDemoDollSpBase(&m_Model) {}
    virtual ~AcNpcTopsChangeDemoDollSp(); // 0x0033F06C slot 0x00
    // 0x0033F00C slot 0x04 (deleting dtor)

    NpcTopsChangeModel m_Model; // 0xDBC
};
ASSERT_OFFSET(AcNpcTopsChangeDemoDollSp, m_Model, 0xDBC);
ASSERT_SIZE(AcNpcTopsChangeDemoDollSp, 0x1290);

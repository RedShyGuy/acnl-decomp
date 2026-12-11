#pragma once

#include "decomp.h"
#include "Ac/dAcNpcTopsChangeDemoDollSpBase.h"
#include "Npc/dNpcKotobukiModel.h"

// Tortimer (Kotobuki), who holds his stick, as a doll of a demo (class name after the RTTI).
// RTTI 23AcNpcKotobukiDemoDollSp @ 0x008CCE80
// vtable 0x008F6E68 (vptr 0x008F6E70), offset_to_top 0, 91 entries
class AcNpcKotobukiDemoDollSp : public ::AcNpcTopsChangeDemoDollSpBase
{
public:
    // (inline)
    AcNpcKotobukiDemoDollSp() : AcNpcTopsChangeDemoDollSpBase(&m_Model) {}
    virtual ~AcNpcKotobukiDemoDollSp(); // 0x0033348C slot 0x00
    // 0x0033342C slot 0x04 (deleting dtor)

    NpcKotobukiModel m_Model; // 0xDBC
};
ASSERT_OFFSET(AcNpcKotobukiDemoDollSp, m_Model, 0xDBC);
ASSERT_SIZE(AcNpcKotobukiDemoDollSp, 0x1290);

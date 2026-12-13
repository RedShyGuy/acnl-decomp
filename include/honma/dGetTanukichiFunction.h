#pragma once

#include "decomp.h"
#include "Bs/dBsNpcMgr.h"

class AcNpcSpHonma;

namespace honma {
// finds Tom Nook (the NPC of the kind stage::NpcInfo::KIND_MODEL with the model "rci") for Lyle (AcNpcSpHonma::vf_0x120)
// RTTI N5honma20GetTanukichiFunctionE @ 0x008D2A68
// vtable 0x00908E88 (vptr 0x00908E90), offset_to_top 0, 1 entries
class GetTanukichiFunction : public ::BsNpcMgr::NpcForeachFunction
{
public:
    explicit GetTanukichiFunction(AcNpcSpHonma* owner) : m_pOwner(owner) {}
    void Invoke(AcNpc* npc) override; // 0x005A4224 slot 0x00

    AcNpcSpHonma* m_pOwner; // 0x4 (its m_pTanukichi is set)
};
} // namespace honma

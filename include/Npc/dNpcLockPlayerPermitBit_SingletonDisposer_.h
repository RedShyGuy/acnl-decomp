#pragma once

#include "decomp.h"
#include "Npc/dNpcLockPlayerPermitBit.h"
#include "sead/seadIDisposer.h"

// RTTI N22NpcLockPlayerPermitBit18SingletonDisposer_E @ 0x008CDB8C
// vtable 0x008FBBA4 (vptr 0x008FBBAC), offset_to_top 0, 2 entries
class NpcLockPlayerPermitBit::SingletonDisposer_ : public ::sead::IDisposer
{
public:
    explicit SingletonDisposer_(sead::Heap* heap) : IDisposer(heap, sead::IDisposer::HEAP_NULL_OPTION_CURRENT_HEAP) {}
    virtual ~SingletonDisposer_(); // 0x00331FA0 slot 0x00
    // 0x00331F5C slot 0x04 (deleting dtor)
};

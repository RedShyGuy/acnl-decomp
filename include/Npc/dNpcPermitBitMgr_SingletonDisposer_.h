#pragma once

#include "decomp.h"
#include "Npc/dNpcPermitBitMgr.h"
#include "sead/seadIDisposer.h"

// RTTI N15NpcPermitBitMgr18SingletonDisposer_E @ 0x008CDAA8
// vtable 0x008FBA20 (vptr 0x008FBA28), offset_to_top 0, 2 entries
class NpcPermitBitMgr::SingletonDisposer_ : public ::sead::IDisposer
{
public:
    explicit SingletonDisposer_(sead::Heap* heap) : IDisposer(heap, sead::IDisposer::HEAP_NULL_OPTION_CURRENT_HEAP) {}
    virtual ~SingletonDisposer_(); // 0x0029D6D8 slot 0x00
    // 0x0029D694 slot 0x04 (deleting dtor)
};

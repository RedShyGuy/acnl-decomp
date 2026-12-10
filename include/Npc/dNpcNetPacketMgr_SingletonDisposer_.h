#pragma once

#include "decomp.h"
#include "Npc/dNpcNetPacketMgr.h"
#include "sead/seadIDisposer.h"

// RTTI N15NpcNetPacketMgr18SingletonDisposer_E @ 0x008CDA90
// vtable 0x008FBA00 (vptr 0x008FBA08), offset_to_top 0, 2 entries
class NpcNetPacketMgr::SingletonDisposer_ : public ::sead::IDisposer
{
public:
    explicit SingletonDisposer_(sead::Heap* heap) : IDisposer(heap, sead::IDisposer::HEAP_NULL_OPTION_CURRENT_HEAP) {}
    virtual ~SingletonDisposer_(); // 0x0029D204 slot 0x00
    // 0x0029D1C0 slot 0x04 (deleting dtor)
};

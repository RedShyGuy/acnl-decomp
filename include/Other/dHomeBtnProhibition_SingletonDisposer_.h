#pragma once

#include "decomp.h"
#include "Other/dHomeBtnProhibition.h"
#include "sead/seadIDisposer.h"

// RTTI N18HomeBtnProhibition18SingletonDisposer_E @ 0x008CDB38
// vtable 0x008FBAD8 (vptr 0x008FBAE0), offset_to_top 0, 2 entries
class HomeBtnProhibition::SingletonDisposer_ : public ::sead::IDisposer
{
public:
    explicit SingletonDisposer_(sead::Heap* heap) : IDisposer(heap, sead::IDisposer::HEAP_NULL_OPTION_CURRENT_HEAP) {}
    virtual ~SingletonDisposer_();
};

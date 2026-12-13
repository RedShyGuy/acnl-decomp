#pragma once

#include "decomp.h"

namespace sead {
class Heap;
} // namespace sead

// The tours of the island (a singleton with sead::IDisposer; class name after the RTTI of its SingletonDisposer_, not
// decompiled yet: the instance is lyt::g_pUnknown95D734).
class TourList
{
public:
    class SingletonDisposer_;

    static TourList* createInstance(sead::Heap* heap); // 0x006C5D34
    static void deleteInstance(); // 0x00126974
};

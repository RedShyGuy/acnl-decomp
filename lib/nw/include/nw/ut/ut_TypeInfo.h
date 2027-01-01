#pragma once

#include "decomp.h"

namespace nw {
namespace ut {
// The runtime type of an object: GetRuntimeTypeInfo of a class returns the address of a static object, which points to
// the one of the base class (the root: NULL). Each file sets its objects in its static initializer. Names are ours.
struct TypeInfo
{
    explicit TypeInfo(const TypeInfo* parent) : pParent(parent) {}

    // (inline) the type is pTarget or derives from it
    bool IsDerivedFrom(const TypeInfo* pTarget) const
    {
        const TypeInfo* pTypeInfo = this;
        do {
            if (pTypeInfo == pTarget) {
                return true;
            }
            pTypeInfo = pTypeInfo->pParent;
        } while (pTypeInfo != NULL);
        return false;
    }

    const TypeInfo* pParent; // 0x0
};
} // namespace ut
} // namespace nw

#pragma once

#include "decomp.h"

namespace nw {
namespace ut {
namespace internal {
// The container of a NW_UT_FOREACH loop, evaluated once (false: so that it can be declared in an if; names are ours).
template <typename T>
struct ForeachContainer
{
    explicit ForeachContainer(T& other) : container(other) {}
    operator bool() const { return false; }

    T& container;
};
} // namespace internal
} // namespace ut
} // namespace nw

// for each element of the container: VARIABLE (a declaration) is the element; break and continue work as in any loop.
// The code of the loops over the children of a scene node shows a macro of this kind (two loops in each other, the inner
// one runs once); its name is ours.
#define NW_UT_FOREACH(VARIABLE, CONTAINER) \
    if (bool isForeachBroken = false) { \
    } else if (const ::nw::ut::internal::ForeachContainer<__typeof__(CONTAINER)>& foreachContainer = \
                   ::nw::ut::internal::ForeachContainer<__typeof__(CONTAINER)>(CONTAINER)) { \
    } else \
        for (__typeof__((CONTAINER).begin()) foreachIter = foreachContainer.container.begin(), \
                                             foreachEnd = foreachContainer.container.end(); \
             !isForeachBroken && foreachIter != foreachEnd; isForeachBroken ? (void)0 : (void)++foreachIter) \
            if (isForeachBroken = true, false) { \
            } else \
                for (VARIABLE = *foreachIter; isForeachBroken; isForeachBroken = false)

// The destructors of the type_info classes with a base class (see clib/clib_TypeInfo.h).

#include "clib/clib_TypeInfo.h"
#include "clib/clib_Thumb.h"

namespace __cxxabiv1 {
// 0x00106BF8 (name after the RTTI)
// 0x00106BF0 (deleting dtor)
__si_class_type_info::~__si_class_type_info()
{
    // (only the base is destroyed)
}

// 0x00106C08 (name after the RTTI)
// 0x00106C00 (deleting dtor)
__vmi_class_type_info::~__vmi_class_type_info()
{
    // (only the base is destroyed)
}
} // namespace __cxxabiv1

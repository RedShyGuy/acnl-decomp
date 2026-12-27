// The destructor of __class_type_info (see clib/clib_TypeInfo.h).

#include "clib/clib_TypeInfo.h"
#include "clib/clib_Thumb.h"

namespace __cxxabiv1 {
// 0x00300748 (name after the RTTI)
// 0x00106BE8 (deleting dtor)
__class_type_info::~__class_type_info()
{
    // (only the base is destroyed)
}
} // namespace __cxxabiv1

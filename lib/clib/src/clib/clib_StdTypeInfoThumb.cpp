// The destructor of std::type_info (see clib/clib_TypeInfo.h): empty; armlink removed its calls (the nop in
// ~__class_type_info 0x00300748) and the function itself, so it has no address.

#include "clib/clib_TypeInfo.h"
#include "clib/clib_Thumb.h"

namespace std {
type_info::~type_info()
{
    // empty (in the original too)
}
} // namespace std

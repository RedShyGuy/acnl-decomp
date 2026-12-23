#pragma once

// The standard types the C library uses. The library defines the functions of ARMCC's standard headers, so it turns
// off the using-declarations that bring them from namespace std into the global namespace (__<HEADER>_NO_EXPORTS,
// see CMakeLists.txt); only the types are taken from std here.

#include <wchar.h>

using std::mbstate_t;

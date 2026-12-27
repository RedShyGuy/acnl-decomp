#pragma once

// The type_info classes of the C++ run-time (Thumb code in the original): the RTTI of the program only uses their
// vtables, which hold nothing but the destructors (the program has neither exceptions nor dynamic_cast). The deleting
// destructors free nothing. Class names from the RTTI of the binary. Not for use together with GCC's C++ headers.
// Each destructor is in a file of its own: ~__class_type_info calls ~type_info (armlink removed the call of the empty
// function), the destructors of the derived classes call ~__class_type_info.

#include "decomp.h"

namespace std {
class type_info
{
public:
    virtual ~type_info();
    static void operator delete(void*) {}

protected:
    const char* __name;
};
} // namespace std

namespace __cxxabiv1 {
class __class_type_info : public std::type_info
{
public:
    virtual ~__class_type_info();
};

class __si_class_type_info : public __class_type_info
{
public:
    virtual ~__si_class_type_info();

private:
    const __class_type_info* __base_type;
};

class __vmi_class_type_info : public __class_type_info
{
public:
    virtual ~__vmi_class_type_info();

private:
    unsigned int __flags;
    unsigned int __base_count;
};
} // namespace __cxxabiv1

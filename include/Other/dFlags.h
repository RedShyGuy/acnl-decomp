#pragma once

#include "decomp.h"

// Flags in an integer; the operators are inline functions like in the original (no RTTI; template and names are ours).
template <typename T>
struct Flags
{
    Flags() {}
    Flags(const T& value) : m_Value(value) {}

    Flags& operator=(T value)
    {
        m_Value = value;
        return *this;
    }
    Flags& operator|=(u32 bits)
    {
        m_Value |= bits;
        return *this;
    }
    Flags& operator&=(u32 bits)
    {
        m_Value &= bits;
        return *this;
    }
    Flags& operator^=(u32 bits)
    {
        m_Value ^= bits;
        return *this;
    }
    operator T() const { return m_Value; }

    T m_Value;
};

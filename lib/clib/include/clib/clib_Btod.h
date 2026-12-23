#pragma once

// The extended precision numbers of the decimal conversions of the C library (printf and scanf, "btod"): a word with
// the sign and the exponent (bias 0x3FFF) and a 64 bit mantissa with its leading one. All names are ours.

#include "types.h"

namespace clib {
struct Extended
{
    u32 m_SignExponent;
    u32 m_MantissaHigh;
    u32 m_MantissaLow;
};

// a double as two words (the Thumb code of the library has no VFP)
struct DoubleWords
{
    u32 m_Low;
    u32 m_High;
};

// the double that __btod_mult and __btod_div return: the high word in r0
struct BtodDouble
{
    u32 m_High;
    u32 m_Low;
};

extern const DoubleWords s_Infinity;
} // namespace clib

extern "C" {
// (the assembly of clib_BtodAsm.s; the results come back in r0-r2, rounding: 0 to nearest, 1 up, -1 down)
// a double (as its two words) as an extended number
__value_in_regs clib::Extended __btod_d2e(u32 high, u32 low);
// a * b and a / b as extended numbers
__value_in_regs clib::Extended __btod_emul(const clib::Extended* pA, const clib::Extended* pB, int rounding);
__value_in_regs clib::Extended __btod_ediv(const clib::Extended* pA, const clib::Extended* pB, int rounding);
// a * b and a / b as a double
__value_in_regs clib::BtodDouble __btod_mult(const clib::Extended* pA, const clib::Extended* pB, int rounding);
__value_in_regs clib::BtodDouble __btod_div(const clib::Extended* pA, const clib::Extended* pB, int rounding);
// result = 10^exponent (rounding: 0 to nearest, 1 up, -1 down)
void _btod_etento(clib::Extended* pResult, int exponent, int rounding);
}

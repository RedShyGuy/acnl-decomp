#pragma once

// nn::Result - the 32 bit result code returned by system calls and IPC commands.
// The class name is from the binary. Bit layout from 3dbrew ("Error codes"):
//   bits  0- 9  description
//   bits 10-17  module
//   bits 21-26  summary
//   bits 27-31  level (negative values = failure)
//
// Only "types.h" may be included here: include/forward.h includes this header.

#include "types.h"

namespace nn {

class Result
{
public:
    Result() : mValue(0) {}
    Result(bit32 value) : mValue(value) {}

    bool IsFailure() const { return (mValue & FAILURE_BIT) != 0; }
    bool IsSuccess() const { return !IsFailure(); }

    // the fields are masked and then shifted: a comparison then compares the masked value
    bit32 GetDescription() const { return mValue & DESCRIPTION_MASK; }
    bit32 GetModule() const { return (mValue & MODULE_MASK) >> MODULE_SHIFT; }
    bit32 GetSummary() const { return (mValue & SUMMARY_MASK) >> SUMMARY_SHIFT; }
    bit32 GetLevel() const { return (mValue & LEVEL_MASK) >> LEVEL_SHIFT; }

    bit32 GetPrintableBits() const { return mValue; }

    bool operator==(const Result& rhs) const { return mValue == rhs.mValue; }
    bool operator!=(const Result& rhs) const { return mValue != rhs.mValue; }

    // A group of results: one module and a range of descriptions (level and summary are not
    // compared). The template is from the symbols ("ConstRange<-5,6,97,600,600,600>::Includes");
    // the parameter names are ours, the meaning of the last one is not known.
    template <int Level, int Summary, int Module, int DescriptionBegin, int DescriptionEnd, int Description>
    class ConstRange
    {
    public:
        static __attribute__((noinline)) bool Includes(Result result)
        {
            const bit32 module = result.GetModule();
            return module == static_cast<bit32>(Module) &&
                   DescriptionBegin <= static_cast<int>(result.GetDescription()) &&
                   static_cast<int>(result.GetDescription()) <= DescriptionEnd;
        }
    };

private:
    static const bit32 FAILURE_BIT = 0x80000000;  // the sign bit of the level
    // the fields (3dbrew "Error codes"; names are ours)
    static const bit32 DESCRIPTION_MASK = 0x000003FF;
    static const int MODULE_SHIFT = 10;
    static const bit32 MODULE_MASK = 0x0003FC00;
    static const int SUMMARY_SHIFT = 21;
    static const bit32 SUMMARY_MASK = 0x07E00000;
    static const int LEVEL_SHIFT = 27;
    static const bit32 LEVEL_MASK = 0xF8000000;

    bit32 mValue;
};

static const bit32 RESULT_SUCCESS = 0;

// a success as a type of its own (name is ours): passed as an argument, ARMCC builds its 0 anew
// ("mov r1, #0") instead of reusing a register that holds 0, as with Result() (pia SignalSuccess)
class SuccessResult : public Result
{
public:
    SuccessResult() : Result(RESULT_SUCCESS) {}
};

// the tests as functions: the code of the tests by them differs from that of the members (names are ours)
inline bool IsFailure(Result result) { return result.IsFailure(); }
inline bool IsSuccess(Result result) { return !IsFailure(result); }

} // namespace nn

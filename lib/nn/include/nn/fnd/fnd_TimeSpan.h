#pragma once

#include "decomp.h"

namespace nn {
namespace fnd {
class TimeSpan
{
public:
    TimeSpan() {}
    explicit TimeSpan(s64 nanoSeconds) : mNanoSeconds(nanoSeconds) {}

    // the nanoseconds divided by a constant: multiplied by its reciprocal (2^(64 + shift) / divisor)
    s64 DivideNanoSeconds(long long reciprocal, int shift) const; // 0x00134718 | fefates:bytes [tier B]

    s64 GetNanoSeconds() const { return mNanoSeconds; }
    // inline (e.g. nw::snd::internal::driver::SoundThread; name is ours)
    s64 GetMicroSeconds() const { return mNanoSeconds / 1000; }
    // inline (name is ours): nanoseconds / 1000000
    s64 GetMilliSeconds() const { return DivideNanoSeconds(0x431BDE82D7B634DBLL, 18); }

    // inline (names are ours)
    static TimeSpan FromNanoSeconds(s64 nanoSeconds) { return TimeSpan(nanoSeconds); }
    static TimeSpan FromMicroSeconds(s64 microSeconds) { return FromNanoSeconds(microSeconds * 1000); }
    static TimeSpan FromMilliSeconds(s64 milliSeconds) { return FromNanoSeconds(milliSeconds * 1000000); }
    // inline (names are ours): nanoseconds / 10^9
    s64 GetSeconds() const { return DivideNanoSeconds(0x112E0BE826D694B3LL, 26); }

    friend TimeSpan operator+(const TimeSpan& lhs, const TimeSpan& rhs)
    {
        return FromNanoSeconds(lhs.mNanoSeconds + rhs.mNanoSeconds);
    }
    friend TimeSpan operator-(const TimeSpan& lhs, const TimeSpan& rhs)
    {
        return FromNanoSeconds(lhs.mNanoSeconds - rhs.mNanoSeconds);
    }

private:
    s64 mNanoSeconds;
};
ASSERT_SIZE(TimeSpan, 8);
} // namespace fnd
} // namespace nn

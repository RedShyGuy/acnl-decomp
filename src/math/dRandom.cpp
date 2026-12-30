#include "math/dRandom.h"

namespace math {
// (the static initializer 0x007A04C4 seeds it with 100; in the original the word is 0 in .data until then, GCC
// builds it at compile time)
// 0x00976408
Random g_Random(100);

// 0x005666D4 (name is ours)
u32 GetRandomState()
{
    return g_Random.m_State;
}

// 0x005666F4
f32 GetRandomF32(f32 max)
{
    return g_Random.GetF32() * max;
}

/// 0x00314B70 (name is ours)
void Random::Init(u32 seed)
{
    m_State = seed;
}

// 0x00566964 (name is ours)
void SetRandomSeed(u32 seed)
{
    g_Random.Init(seed);
}

// 0x00566974
u32 math::Random::GetU32()
{
    Step();
    return m_State;
}

// 0x005669B0
s32 math::Random::GetS32(s32 max)
{
    return static_cast<s32>(GetF32() * static_cast<f32>(max));
}

// 0x0013C938
f32 math::Random::GetF32()
{
    Step();
    u32 bits = 0x3F800000 | (m_State >> 9);
    f32 value;
    memcpy(&value, &bits, sizeof(value));
    return value - 1.0f;
}

// 0x005669D4
math::Random::Random(u32 seed) : m_State(seed)
{
}
} // namespace math

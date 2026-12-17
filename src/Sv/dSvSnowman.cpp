#include "Sv/dSvTown.h"

#include "time/time_Extern.h"

// The snowmen of the town (all names are ours).

namespace {
// (inline in the original) the size of a snowball as a byte: minus 0.5, clamped to 0..0.75, scaled to 0..255
DECOMP_ALWAYS_INLINE u8 ToSnowBallSize(f32 size)
{
    const f32 MIN_SIZE = 0.5f;
    const f32 RANGE = 0.75f;
    f32 value = size - MIN_SIZE;
    if (value < 0.0f) {
        value = 0.0f;
    } else if (value > RANGE) {
        value = RANGE;
    }
    return static_cast<u32>(value * 255.0f * (4.0f / 3.0f));
}
} // namespace

// 0x006F5DC8 (name is ours)
void SvSnowman::Build(f32 size0, f32 size1)
{
    time::SvTimeSetNow(&dayOfDeath);
    bingoNumberOfTheDay = ToSnowBallSize(size0);
    unk_0x9 = ToSnowBallSize(size1);
    topSnowBallSize = SNOWMAN_FLAG_BUILT | SNOWMAN_FLAG_UNKNOWN_3;
}

// 0x006F5E8C (name is ours)
SvSnowman::SvSnowman() : bingoNumberOfTheDay(0), unk_0x9(0), topSnowBallSize(0), bottomSnowBallSize(0)
{
}

// (a copy in the shared code)
// 0x007719D0 (name is ours)
bool SvSnowman::Func7719D0() const
{
    const f32 range = s_SizeRange[1] - s_SizeRange[0];
    const f32 size1 = s_SizeRange[0] + range * unk_0x9 * (1.0f / 255.0f);
    if (!(size1 > 0.85f && size1 <= 1.0f)) {
        return false;
    }
    const f32 size0 = s_SizeRange[0] + range * bingoNumberOfTheDay * (1.0f / 255.0f);
    const f32 ratio = size0 / size1;
    return ratio >= 0.7f && ratio <= 1.0f;
}

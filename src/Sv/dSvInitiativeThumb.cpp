// The update of the initiatives of a player is Thumb code (built with -mthumb -mfloat-abi=softfp, see CMakeLists.txt).
asm(".eabi_attribute Tag_ABI_VFP_args, 3");

#include "Sv/dSvPlayer.h"

// 0x001187CC (name is ours)
void SvPlayer::UpdateInitiative(const nn::fnd::DateTimeParameters* date, u8 townSlot)
{
    initiative.Update(this, date, townSlot);
}

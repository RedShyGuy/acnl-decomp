// Club LOL of the town (SvClubLol, Sv/dSvTown.h; names are ours). The Thumb part (built with -mthumb -mfloat-
// abi=softfp, see CMakeLists.txt).
asm(".eabi_attribute Tag_ABI_VFP_args, 3");

#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Item/item_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvCensus.h"
#include "Sv/dSvPlayer.h"
#include "event/event_Api.h"
#include "time/time_Api.h"
#include <cstddef>

// (reached from SvTownShops::SetupNewTown through the veneer 0x0010A2F4)
// 0x0010A2FC (Thumb) (name is ours)
void SvClubLol::SetupNewTownGyroids()
{
    // 0x0095D398 (guard 0x0095D394)
    static const SvFgName s_ClubLolBuzzoid(static_cast<SvFgName::ID>(SvFgName::NAME_BUZZOID));
    // 0x0095D39C (guard 0x0095D390)
    static const SvFgName s_ClubLolMegaPlinkoid(static_cast<SvFgName::ID>(SvFgName::NAME_MEGA_PLINKOID));
    // 0x0095D3A0 (guard 0x0095D38C)
    static const SvFgName s_ClubLolMiniDekkoid(static_cast<SvFgName::ID>(SvFgName::NAME_MINI_DEKKOID));
    // 0x0095D3A4 (guard 0x0095D388)
    static const SvFgName s_ClubLolTallStrumboid(static_cast<SvFgName::ID>(SvFgName::NAME_TALL_STRUMBOID));
    gyroids[0] = s_ClubLolBuzzoid;
    gyroids[1] = s_ClubLolMegaPlinkoid;
    gyroids[2] = s_ClubLolMiniDekkoid;
    gyroids[3] = s_ClubLolTallStrumboid;
}

// 0x0010A3FC (Thumb)
void SvClubLol::Clear()
{
    std::memset(this, 0, sizeof(*this));
    SetUnlockState(0);
    Func24E3A8();
    isPetitionHandedIn = 0;
    for (s32 i = 0; i < 4; i++) {
        gyroids[i] = SvFgName::s_Empty;
    }
}

// 0x0010A448 (Thumb) (name is ours)
void SvClubLol::Func10A448(s32 days)
{
    if (days == 0) {
        return;
    }
    switch (unlockState) {
    case 0:
        if (isPetitionHandedIn) {
            SetUnlockState(1);
        }
        break;
    case 1:
        // (unk_0x1 is read as a signed byte)
        if (days > 0 && static_cast<s8>(this->unk_0x1) > 0) {
            const s8 left = static_cast<s8>(this->unk_0x1 - days);
            this->unk_0x1 = left;
            if (left <= 0) {
                this->unk_0x1 = 0;
                if (event::IsEventDay(*time::GetCurrentDate(), true)) {
                    this->unk_0x1 = 1;
                } else {
                    SetUnlockState(2);
                }
            }
        }
        break;
    }
}

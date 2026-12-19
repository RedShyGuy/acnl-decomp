// The update of the initiatives of a player is Thumb code (built with -mthumb -mfloat-abi=softfp, see CMakeLists.txt).
asm(".eabi_attribute Tag_ABI_VFP_args, 3");

#include "Sv/dSvPlayer.h"
#include "Sv/dSvTown.h"
#include "event/event_Extern.h"
#include "script/dWordPtrSv.h"
#include <cstring>

// ---- the messages of the bulletin board (SvBulletinBoardMessage; the original builds the words with copies of the
// WordPtrSv constructors for 9 (0x00318378) and 193 (0x0081FDA0) characters) ----

// 0x001186E4
void SvBulletinBoardMessage::Func1186E4(const script::IWord* town)
{
    script::WordPtrSv word(townName);
    if (town != NULL) {
        static_cast<script::IWord&>(word).Copy(*town);
    } else {
        static_cast<script::IWord&>(word).Clear();
    }
}

// 0x00118714
void SvBulletinBoardMessage::Func118714(const script::IWord* name)
{
    script::WordPtrSv word(playerName);
    if (name != NULL) {
        static_cast<script::IWord&>(word).Copy(*name);
    } else {
        static_cast<script::IWord&>(word).Clear();
    }
}

// 0x00118742
void SvBulletinBoardMessage::Func118742()
{
    SetBits16(&usedFlag, 0x40);
}

// 0x00118750
void SvBulletinBoardMessage::Func118750(const nn::fnd::DateTimeParameters* date)
{
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
    usedFlag = 1;
    event::Func30F6DC(&messageDate, date);
}

// 0x00118774
void SvBulletinBoardMessage::Func118774()
{
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
}

// (the bits 2 << saveNo of the four players)
// 0x00118788
void SvBulletinBoardMessage::Func118788(u32 saveNo)
{
    const u16 bit = 2 << saveNo;
    if (bit == 2 || bit == 4 || bit == 8 || bit == 16) {
        SetBits16(&usedFlag, bit);
    }
}

// 0x001187AA
script::WordPtrSv SvBulletinBoardMessage::GetMessage()
{
    return script::WordPtrSv(message, 0xC1);
}

// 0x001187BC
void SvBulletinBoardMessage::Func1187BC()
{
    SetBits16(&usedFlag, 0x20);
}

// 0x001187CC (name is ours)
void SvPlayer::UpdateInitiative(const nn::fnd::DateTimeParameters* date, u8 townSlot)
{
    initiative.Update(this, date, townSlot);
}

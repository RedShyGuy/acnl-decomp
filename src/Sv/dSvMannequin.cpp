// The mannequins of the players (SvMannequin, SvPlayerMannequins; names are ours).

#include "Ac/dAcFtrExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Item/item_Api.h"
#include "Other/dAddressBook.h"
#include "Other/dDayHelpers.h"
#include "Other/dHelpers31.h"
#include "Player/dPlayerWork.h"
#include "Sv/dMailItemWord.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvMail.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvPlayerInventory.h"
#include "Sv/dSvShared.h"
#include "event/dEventBase.h"
#include "field/field_Extern.h"
#include "netgame/netgame_Api.h"
#include "script/dScriptExtern.h"

namespace {
const u32 MANNEQUIN_NUM = 4;

// 0x0095D024 (name is ours) the mannequins the museum sends
const u16 s_MuseumMannequins[MANNEQUIN_NUM] = {
    SvFgName::NAME_MANNEQUIN_2, SvFgName::NAME_MANNEQUIN_1, SvFgName::NAME_MANNEQUIN_4, SvFgName::NAME_MANNEQUIN_3,
};
} // namespace

// 0x002A7720 (name is ours)
SvMannequin* GetHostMannequin(u32 index)
{
    SvPlayer* player = netgame::IsMultiplePlayer() ? SvGetNetPlayer(netgame::PLAYER_NO_HOST) : SvGetCurrentPlayer();
    return player->mannequins.Get(index);
}

// 0x002A775C (name is ours)
// 0x0071CDDC (copy)
SvMannequin* SvPlayerMannequins::Get(u32 index)
{
    return index < MANNEQUIN_NUM ? &items[index] : &items[0];
}

// 0x002A776C (name is ours)
void SvPlayerMannequins::Func2A776C()
{
    for (u32 i = 0; i < MANNEQUIN_NUM; i++) {
        // empty (in the original too)
    }
}

// 0x002A7780 (name is ours)
void SvPlayerMannequins::Clear()
{
    for (u32 i = 0; i < MANNEQUIN_NUM; i++) {
        items[i].Clear();
    }
    letterFlags = 0;
}

// 0x002A783C (name is ours)
void SendMannequinLetters(SvPlayerMannequins* mannequins)
{
    u8* flags = &mannequins->letterFlags;
    for (u32 i = 0; i < MANNEQUIN_NUM; i++) {
        const u8 bit = 1 << i;
        if ((*flags & bit) == 0) {
            continue;
        }
        SvPlayer* player = GetGardenData()->players.Get(0);
        SvMail mail;
        SvFgName paper(static_cast<SvFgName::ID>(SvFgName::NAME_MUSEUM_PAPER));
        if (!mail.LoadPlayer("Mail_SP_Museum", 1, &player->playerInfo, &paper, 10, SetFirstPlayerTownWord)) {
            continue;
        }
        SvFgName gift(static_cast<SvFgName::ID>(s_MuseumMannequins[i]));
        mail.Func769154(gift, 0);
        if (!mail.Func2FF418(3, 2, NULL)) {
            continue;
        }
        *flags &= ~bit;
    }
}

// 0x002A7988 (name is ours)
void SvPlayer::FindLostMannequins(void* rooms)
{
    u8* flags = &mannequins.letterFlags;
    for (u32 i = 0; i < MANNEQUIN_NUM; i++) {
        bool isReceived;
        if (i == 0) {
            isReceived = playerFlags.unk_0x11_1;
        } else if (i == 1) {
            isReceived = playerFlags.unk_0x16_3;
        } else if (i == 2) {
            isReceived = playerFlags.unk_0x16_1;
        } else if (i == 3) {
            isReceived = playerFlags.unk_0x16_2;
        } else {
            continue;
        }
        if (!isReceived) {
            continue;
        }
        const u16 name = s_MuseumMannequins[i];
        u32 slot;
        for (slot = 0; slot < 16; slot++) {
            if (inventory.GetItem(slot)->IsName(name)) {
                goto owned;
            }
        }
        for (slot = 0; slot < 40; slot++) {
            if (Func720E88(islandBox, slot)->IsName(name)) {
                goto owned;
            }
        }
        for (u32 a = 0; a < 3; a++) {
            for (u32 b = 0; b < 6; b++) {
                for (u32 c = 0; c < 10; c++) {
                    if (Func76FEE0(dressers, a, b, c)->IsName(name)) {
                        goto owned;
                    }
                }
            }
        }
        for (u32 room = 0; room < 6; room++) {
            void* entry = Func30521C(rooms, static_cast<u8>(room));
            if (!Func305240(entry)) {
                continue;
            }
            for (s32 x = 0; x < 10; x++) {
                for (s32 z = 0; z < 10; z++) {
                    if (static_cast<const SvRoom*>(entry)->Func721010(x, z, 0)->IsName(name)) {
                        goto owned;
                    }
                }
            }
        }
        *flags |= 1 << i;
    owned:;
    }
}

// 0x00302F04 (name is ours)
void SvMannequin::Clear()
{
    hat = SvFgName::s_Empty;
    accessory = SvFgName::s_Empty;
    topWear = SvFgName::s_Empty;
    bottomWear = SvFgName::s_Empty;
    socks = SvFgName::s_Empty;
    shoes = SvFgName::s_Empty;
}

// 0x0030313C (name is ours)
const SvFgName* SvMannequin::GetTops() const
{
    return GetItemClothesPart(&topWear) == item::CLOTHES_PART_TOPS ? &topWear : &SvFgName::s_Empty;
}

// 0x00303160 (name is ours)
const SvFgName* SvMannequin::GetBottom() const
{
    return GetItemClothesPart(&bottomWear) == item::CLOTHES_PART_BOTTOMS ? &bottomWear : &SvFgName::s_Empty;
}

// 0x003031F4 (name is ours)
const SvFgName* SvMannequin::GetAccessory() const
{
    return GetItemClothesPart(&accessory) == item::CLOTHES_PART_ACCESSORY ? &accessory : &SvFgName::s_Empty;
}

// 0x00303218 (name is ours)
const SvFgName* SvMannequin::GetHat() const
{
    return GetItemClothesPart(&hat) == item::CLOTHES_PART_HAT ? &hat : &SvFgName::s_Empty;
}

// 0x0070FB60 (name is ours)
const SvFgName* SvMannequin::GetShoes() const
{
    return GetItemClothesPart(&shoes) == item::CLOTHES_PART_SHOES ? &shoes : &SvFgName::s_Empty;
}

// 0x0070FB84 (name is ours)
const SvFgName* SvMannequin::GetSocks() const
{
    return GetItemClothesPart(&socks) == item::CLOTHES_PART_SOCKS ? &socks : &SvFgName::s_Empty;
}

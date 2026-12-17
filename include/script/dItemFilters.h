#pragma once

#include "decomp.h"
#include "Sv/dSvFgName.h"

// The filters of the inventory slots of the menus (IFlowRecept::InventoryFilter, BsMenuMgr::InventoryFilter): they get
// the item of a pocket slot and its appearance (SvPlayerInventory::ItemAppearance) and return true for the slots the
// menu disables, false for the slots it accepts. The names say what the filter accepts (names are ours).

// the menus of the flow event 17 (IFlowRecept::s_Menus)
bool FilterFish(const SvFgName* item, u32 appearance); // 0x001769F8
// (open) usual, not wrapped items with Func76D4F4
bool Func176A44(const SvFgName* item, u32 appearance); // 0x00176A44
bool FilterBeforeFossil(const SvFgName* item, u32 appearance); // 0x00179AA8
bool FilterEatable(const SvFgName* item, u32 appearance); // 0x00179AE0
bool FilterMuseumDonation(const SvFgName* item, u32 appearance); // 0x0017A280
bool FilterInsect(const SvFgName* item, u32 appearance); // 0x0017A360
bool FilterFtr(const SvFgName* item, u32 appearance); // 0x0017A398
bool FilterFortunePaper(const SvFgName* item, u32 appearance); // 0x0017C528
// (open) the items Func3105F8 accepts
bool Func17C560(const SvFgName* item, u32 appearance); // 0x0017C560
bool FilterSignatureSheet(const SvFgName* item, u32 appearance); // 0x0017D6B0
bool FilterMusicFtr(const SvFgName* item, u32 appearance); // 0x0018069C
bool FilterShellFtr(const SvFgName* item, u32 appearance); // 0x001806E4
bool FilterSellable(const SvFgName* item, u32 appearance); // 0x00180A9C
bool FilterShell(const SvFgName* item, u32 appearance); // 0x001811A0
bool FilterTsunekichiPaper(const SvFgName* item, u32 appearance); // 0x00181C6C

// the menus of the event 17 of the villagers by the name of the flow (AcNpcNml::TalkRcpt)
bool FilterHarvestFood(const SvFgName* item, u32 appearance); // 0x0017D6D0
bool FilterNpcBirthdayPresent(const SvFgName* item, u32 appearance); // 0x0017EFE4
bool FilterCandy(const SvFgName* item, u32 appearance); // 0x0017F244
bool FilterQ01RequestedItem(const SvFgName* item, u32 appearance); // 0x001733AC
bool FilterQ02Give(const SvFgName* item, u32 appearance); // 0x001734B4
bool FilterQ05Give(const SvFgName* item, u32 appearance); // 0x00173554
bool FilterQ06TalkItem(const SvFgName* item, u32 appearance); // 0x0018072C
bool FilterLostQuest(const SvFgName* item, u32 appearance); // 0x0017C570
bool FilterMedicine(const SvFgName* item, u32 appearance); // 0x0017C588
bool FilterSignatureQuest(const SvFgName* item, u32 appearance); // 0x00180CF4

// the menu of the game code at 0x0020E9A8 (BsMenuMgr::GetPocketSlotMask; what it is for is open): not a golden or
// silver tool, Func76A83C, not a present or a letter, not wrapped
bool Func17F168(const SvFgName* item, u32 appearance); // 0x0017F168

/// the menu 31 that ftr::OpenHaniwaMenu 0x001BA3C4 opens
bool FilterHaniwa(const SvFgName* item, u32 appearance); // 0x0017C78C

// (game code the filters call, not decompiled yet; names are ours)
// (open) not wrapped, not a rental item (IsRentalItem) and bit 5 of KindParamEntry::flags2
bool Func76D4F4(const SvFgName* item); // 0x0076D4F4
// the real piece of a fake painting or statue (the picture / sculpture with the same entry byte 0x13); other items
// stay themselves
SvFgName GetGenuineArt(const SvFgName& item); // 0x0076C64C
// (open) a test of an item and its appearance (fossils/creatures excluded, uses the player of the console)
bool Func3105F8(const SvFgName* item, u8 appearance); // 0x003105F8
// (open) the item can be sold: not wrapped, not ParamItemEntry byte 0x1C bit 7, a sale value (GetItemPrice / 5, more
// with a town flag) above 0, not a rental item, and bit 4 of KindParamEntry::flags2
bool Func76A0F8(const SvFgName* item); // 0x0076A0F8
// (open) the item has no KindParamEntry, or bit 6 of its KindParamEntry::flags2
bool Func76A83C(const SvFgName* item); // 0x0076A83C

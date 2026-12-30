#pragma once

#include "decomp.h"
#include "Sv/dSvFgName.h"

struct SvPlayer;

// A set of item names to pick from at random: one bit per item index (SvFgName::GetIndex), like SvPlayerUnlockedItems
// (the purpose of the kinds of sets is unknown; all names are ours). The filters pick a random item of the set first
// and keep it when the filter would leave the set empty.
struct SvFgNameSet
{
    // the number of bits the bit functions accept (index <= 0x172B; one more than SvFgName::USUAL_COUNT)
    static const u32 BIT_NUM = 0x172C;
    static const u32 WORD_NUM = 0xBA;

    SvFgNameSet(); // 0x002FC318
    // (empty and out of line: the functions with a local set call it, armlink replaced the calls by nops; its
    // address is unknown)
    ~SvFgNameSet();
    // all bits are cleared (the code of SvPlayerUnlockedItems::Clear; armlink folded them)
    void Clear(); // 0x0024ABA8 (folded)
    // the bit of the item is cleared (false: not an item of the set; the code of SvPlayerUnlockedItems::Reset, armlink
    // folded them)
    bool Reset(const SvFgName& item); // 0x0024ABF8 (folded)

    // (inline in the original) the number of items in the set
    inline u32 Count() const
    {
        u32 num = 0;
        for (u32 i = 0; i < WORD_NUM; i++) {
            for (u32 bits = this->bits[i]; bits != 0; bits >>= 1) {
                if (bits & 1) {
                    num++;
                }
            }
        }
        return num;
    }
    // (inline in the original) the bit of an item index is set / cleared
    inline void SetBit(u32 index)
    {
        if (index < BIT_NUM) {
            bits[index >> 5] |= 1u << (index & 31);
        }
    }
    inline void ResetBit(u32 index)
    {
        if (index < BIT_NUM) {
            bits[index >> 5] &= ~(1u << (index & 31));
        }
    }
    // (game code, a copy in the shared code; name is ours) the index of the nth set bit (-1: none)
    s32 GetNthBit(u32 n) const; // 0x007713FC
    // (game code, a copy in the shared code; name is ours) the item is in the set
    bool IsSet(const SvFgName& item) const; // 0x00771454
    // (inline in the original) the index of a random item of the set (-1: the set is empty)
    inline s32 PickRandomIndex() const;
    // (inline in the original) true when the set has items; otherwise the item of the index is put back
    inline bool KeepIfEmpty(s32 index)
    {
        if (Count() != 0) {
            return true;
        }
        SetBit(index);
        return false;
    }

    // only the items the player has unlocked stay (NULL: the current player; false when none of them is unlocked and
    // a random item of the set was kept, or when there is no current player)
    bool KeepUnlocked(const SvPlayer* player); // 0x006F10C8
    // only the items the player has not unlocked stay (the same otherwise)
    bool RemoveUnlocked(const SvPlayer* player); // 0x006F128C
    // the furniture (item::KIND_DUMMY_FTR) whose ParamItemEntry::type (low four bits; 14 and more count as 0) is the
    // value is added; outside of a Japanese town without the items with bit 0 of ParamItemEntry::unk_0x1B[0]
    void AddFurnitureOfType(u32 type); // 0x006F1450
    // the items whose field object (Func768A60) has another SvFgName::FgKind are removed (items without one stay;
    // false when a random item of the set was kept)
    bool KeepFgKind(u32 fgKind); // 0x006F1524

    // How the Add* functions with a "pick" choose the items of the four groups item::GROUP_TOWN_0..3 that each town
    // ranks (SvTownDataUnkEE28; names are ours). Other values are an item::Group itself.
    enum Pick {
        PICK_BY_SHARE = 1,              // every item of the four groups with the share of its group in percent
        PICK_BY_SHARE_NOT_RAREST = 2,   // the same without the group of rank 3
        PICK_RANDOM_RANK_0_TO_2 = 3,    // (AddOfKind) the group of rank 0, 1 or 2 at random
        PICK_RANK_0_TO_2 = 4,           // (AddOfKind) the groups of ranks 0, 1 and 2
        PICK_RANK_0 = 5,                // the group of rank 0 (the most common one)
        PICK_RANK_1 = 6,
        PICK_RANK_2 = 7,
        PICK_RANK_3 = 8,                // the group of rank 3 (the rarest one)
    };

    // The filters and fillers of the code from 0x006F1658 (all names are ours). "Keep" functions remove the items
    // without the value and keep a random item when the set would become empty (then false); "Add" functions add the
    // items of all names (item::ParamItemEntry, the usual names 0x2000..0x372A) or of a kind. Outside of a Japanese town
    // (the high four bits of SvTownData::region) they skip the items with bit 0 of ParamItemEntry::unk_0x1B[0] (the
    // items only for Japan, such as the Kintaro wig and the tokonoma), unless isAnyRegion is set.

    // only the items with a price (GetPriceOfEntry) of at least / below price stay
    bool KeepPriceAtLeast(u32 price); // 0x006F1658
    bool KeepPriceBelow(u32 price); // 0x006F266C
    // the furniture (item::KIND_DUMMY_FTR) of the town groups after pick whose Func7491EC is isFunc7491EC; without
    // items of the pick the most common group, then the first piece of furniture
    void AddFurnitureOfTownGroup(u32 pick); // 0x006F178C (a nop entry that falls into the next one)
    void AddFurnitureOfTownGroup(u32 pick, bool isFunc7491EC); // 0x006F1794
    // the insects (kind item::KIND_INSECT) or else the fish that appear today (BsInsectFieldMgr::IsInsectOfToday,
    // BsFishFieldMgr::IsFishOfToday)
    void AddCreaturesOfToday(u32 kind); // 0x006F2000
    // the items of a kind after pick (AddOfKind; true: items of the shares were found, otherwise the most common group
    // and the first item were tried); the second one without the items of Func749288
    bool AddOfKindByShare(u32 kind, u32 pick, bool isAnyRegion); // 0x006F2114
    bool AddOfKindByShareWithoutFunc749288(u32 kind, u32 pick, bool isAnyRegion); // 0x006F376C
    // the clothes of a type: the high four bits of byte 0x16 of the item parameters (values 0..14; after the items in
    // romfs Item/Param/Item.bin 1 shirts, 2 dresses, 3 glasses, 4 shades, 5 boots, 6 hats, 7 shorts, 8 pants, 9 skirts,
    // 11 helmets, 12 caps, 13 knit hats, 14 New Year's hats); the second one also of a group (not the groups below 9
    // and not the town groups)
    void AddOfClothesType(u32 type); // 0x006F2798
    void AddOfClothesTypeAndGroup(u32 type, u32 group); // 0x006F2F64
    // the fish (item::KIND_FISH) that appear today of a group (Func76A30C: 0..2; 3 all of them) / the insects of a
    // group (Func76ABE0: 0..5; 6 all of them); true: the set is not empty
    bool AddFishOfToday(u32 group); // 0x006F284C
    bool AddInsectsOfToday(u32 group); // 0x006F2CC8
    // the clothes of a sex: the low two bits of ParamItemEntry::inventoryActionFlags (values 0..2; after the items 0 the
    // female, 1 the male clothes (FEMALE_/MALE_VEST_UNUSED), 2 the others) / only those stay
    void AddOfClothesSex(u32 sex); // 0x006F29B0
    bool KeepClothesSex(u32 sex); // 0x006F2ADC
    // the furniture, walls and carpets of a pick (AddOfKind with isAnyRegion false)
    void AddInteriorOfPick(u32 pick, bool isWithoutFunc749288, bool isFurniture, bool isWall, bool isCarpet); // 0x006F2A64
    // the clothes of a pattern: the low four bits of byte 0x16 of the item parameters (values 0..9; after the items
    // 1 fruit, 2 animals, 3 and 4 bars and stripes, 5 dots, 6 numbers, 7 checks, 8 argyle, 9 tie-dye and other prints)
    // / only those stay
    void AddOfClothesPattern(u32 pattern); // 0x006F2C14
    bool KeepClothesPattern(u32 pattern); // 0x006F2E2C
    // only the items with (isRemove false) / without (true) Func749288 stay
    bool KeepFunc749288(bool isRemove); // 0x006F3054
    // the items of a category: the high four bits of ParamItemEntry::shape (values 0..12; after the items 1 furniture,
    // 2 carpets, 3 walls, 4 appliances, 5 instruments, 6 plants, 7 shirts, 8 dolls, 9 toys, 10 food, 11 lamps,
    // 12 umbrellas; meaning unknown) / of all categories 1..12
    void AddOfCategory(u32 category); // 0x006F31C4
    void AddAllCategories(); // 0x006F33A8
    // only the items with bit 4 and without bit 7 of ParamItemEntry::unk_0x1B[1] stay
    bool KeepFlag4WithoutFlag7(); // 0x006F3278
    // the items of a kind of the group after pick (PICK_*: by the ranks of the town, otherwise the group itself);
    // isWithoutFunc749288: without the items of Func749288
    // (recursive; the original calls itself)
    void AddOfKind(u32 kind, u32 pick, bool isWithoutFunc749288, bool isAnyRegion); // 0x006F3458
    // the same without isWithoutFunc749288 (the treasure hunt adds kind 5 of the groups 20..23)
    void AddOfKind(u32 kind, u32 pick, bool isAnyRegion); // 0x002FECF8
    // only the items of a kind / of a value of the low four bits of byte 0x15 of the item parameters (values 0..10;
    // meaning unknown) / of a color (the high four bits of ParamItemEntry::unk_0x18, values 0..14; after the feathers
    // 1 yellow, 2 red, 4 green, 5 blue, 6 white, 8 purple, 10 pink, 12 rainbow) / of an item::ParamKind stay
    bool KeepKind(u32 kind); // 0x006F3C60
    bool KeepByte15(u32 value); // 0x006F3D94
    bool KeepColor(u32 color); // 0x006F3ECC
    bool KeepParamKind(u32 paramKind); // 0x006F40B4
    // the items of a furniture series (ParamItemEntry::series; 14 the mush series) / only those stay
    void AddSeries(u32 series); // 0x006F4004
    bool KeepSeries(u32 series); // 0x006F41E8

    u32 bits[WORD_NUM];

private:
    // (inline in the original) the item name is added (the usual names up to 0x372A)
    inline void AddName(u32 name)
    {
        if (name < SvFgName::USUAL_BEGIN + SvFgName::USUAL_COUNT) {
            const u32 index = name - SvFgName::USUAL_BEGIN;
            bits[index >> 5] |= 1u << (index & 31);
        }
    }
    // (inline in the original) a name of a town group (item::GROUP_TOWN_0..3) is added with the share of its group in
    // percent (GetRandom(100) below it); other groups are not added
    inline void AddNameByShare(u32 group, u32 name, u32 share0, u32 share1, u32 share2, u32 share3);

public:
    // (name is ours) furniture (item::KIND_DUMMY_FTR) of a ParamItemEntry::type (low four bits) is added to the set by the
    // item groups of the town (SvTownDataUnkEE28; outside of a Japanese town without the Japan-only items): mode 1 each
    // item of the groups GROUP_TOWN_0..3 by the share of its group in percent, without the group of the rarest rank;
    // 2 the same with all four groups; 3 one of the modes 5..7 at random; 4 the modes 5, 6 and 7; 5..8 all items of the
    // group of the rank 0..3; other modes all items of the group with the number of the mode. When the set stays empty,
    // mode 5 is tried (modes 1 and 2), then the first item of the type (of the group). The modes 3..8 are the values of
    // SvFgNameSet::Pick, but 1 and 2 are swapped against PICK_BY_SHARE / PICK_BY_SHARE_NOT_RAREST (checked against
    // SvFgNameSet::AddOfKindByShare 0x006F376C, where 2 leaves out the rarest group)
    void AddTownFurniture(u32 type, u32 mode); // 0x0031A1D4
    void Func2FC32C(); // 0x002FC32C
    // all items of an item kind are added to the set (the item name range of the kind)
    void Func302978(u8 kind); // 0x00302978
    bool Func302A90(u32 pick); // 0x00302A90 (the flower picking passes 74; meaning unknown)
    // an item is added to the set / one of the set at random (the random number scaled to the items in it)
    void Func302F80(const SvFgName* item); // 0x00302F80
    u32 Func302FC0() const; // 0x00302FC0
    // only the items of the set whose value of the high four bits of byte 0x15 of the item parameters (values 0..6) is
    // value stay (isWith4: also those of the value 4); false when none stays (then a random item of the set is kept)
    bool KeepByte15High(u32 value, bool isWith4); // 0x00304B2C
    SvFgName PickFgName(); // 0x002FED5C
    // the item leaves the set unless it is its last one (false: not removed)
    bool RemoveFgName(const SvFgName* name); // 0x002FED0C
    // (SvFgNameSet, a set of item names to pick from at random, is in Sv/dSvFgNameSet.h)
    void SetupFgNameSet(s32 group); // 0x002FC334 (item::Group)

};
ASSERT_SIZE(SvFgNameSet, 0x2E8);

namespace item {
struct ParamItemEntry;
} // namespace item

// (game code, an inline copy in the shared code; not decompiled yet) a test of the item parameters: true without an
// entry of the kind in Item/Param/Kind.bin, bit 3 of ParamItemEntry::unk_0x1B[1] for the kinds with bit 7 of byte 1
// of their entry, otherwise false (the items with the bit are among others the Cabana, Snowman, Gracie and Princess
// series; meaning unknown)
bool Func749288(const item::ParamItemEntry* entry); // 0x00749288
// (values of an item: the fish by their index 0..41 / 42..71 / others, the insects in six groups)
u32 Func76A30C(const SvFgName* item); // 0x0076A30C
u32 Func76ABE0(const SvFgName* item); // 0x0076ABE0

// a random number in [0, max) (the declaration with the address is in script/dScriptExtern.h)
u32 GetRandom(u32 max);

inline s32 SvFgNameSet::PickRandomIndex() const
{
    return GetNthBit(GetRandom(Count()));
}

#pragma once

// SvFgName - an item / field object ("Fg" = foreground of the field) as stored in the
// save data: a 16 bit item ID plus 16 bits of flags (4 bytes in total).
//
// Class name, the nested Name / ID types and the methods are from the binary.

#include <string.h>
#include "decomp.h"
#include "Item/item_Api.h"
#include "script/dWordFix.h"

class SvFgName
{
public:
    // Item ID. The game has this enumeration (it uses (SvFgName::Name)32766, the empty item, as template argument of
    // ExchangeBankKeywordFgNameEx; the save constructors fill empty slots with it), the binary has no identifiers: the
    // enumerators come from the item list of the project (Sv/dSvFgNameList.inc).
    enum Name {
#include "Sv/dSvFgNameList.inc"
    };

    // an item ID as the game passes it to the constructor (bit 15 is dropped). The enumerators are unknown; the
    // range covers bit 15 (with an empty enumeration ARMCC assumes a small range and drops the constructor's
    // `& ~0x8000`, the original keeps it: 0x002FCC14; name is ours)
    enum ID {
        ID_MAX = 0xFFFF
    };

    // the usual items: GetIndex counts from USUAL_BEGIN (names are ours)
    static const u16 USUAL_BEGIN = 0x2000;
    static const u16 USUAL_COUNT = 0x172B;
    // the field objects: the names up to FG_LAST have a FgKind (name is ours)
    static const u16 FG_LAST = 0xFD;

    // Result of GetFgKind(). Enumerator names are descriptive (research), not from the binary.
    enum FgKind {
        FG_KIND_HOLE_OR_BROKEN = 0,   // hole, seed, broken flowers / holes
        FG_KIND_WILTED_PLANT,         // wilted bush, trees, cedar, palm, bamboo
        FG_KIND_STUMP_OR_CUT_TREE,    // cut trees / cedars / palms / bamboo regrowing + all stumps
        FG_KIND_TREE_SAPLING,         // normal / fruit / money tree, growth stage 1
        FG_KIND_TREE,                 // normal / fruit / money tree, growth stage 2-4 + fully grown
        FG_KIND_PALM_SAPLING,         // coconut / banana palm, growth stage 1
        FG_KIND_PALM_TREE,            // coconut / banana palm, growth stage 2-4 + fully grown
        FG_KIND_CEDAR_SAPLING,        // cedar, growth stage 1
        FG_KIND_CEDAR_TREE,           // cedar, growth stage 2-4 + fully grown
        FG_KIND_WEED,
        FG_KIND_ROCK,
        FG_KIND_TULIP,
        FG_KIND_PANSY,
        FG_KIND_COSMOS,
        FG_KIND_ROSE,
        FG_KIND_GOLD_ROSE,
        FG_KIND_CARNATION,
        FG_KIND_JACOBS_LADDER,
        FG_KIND_RAFFLESIA,            // incl. wilted rafflesia
        FG_KIND_WILTED_FLOWER,        // all wilted flowers except rafflesia
        FG_KIND_DANDELION,            // dandelions + dandelion puffs
        FG_KIND_CLOVER,               // lucky clovers + clover weeds
        FG_KIND_BUSH_SAPLING,         // all bushes, growth stage 1
        FG_KIND_BUSH,                 // all bushes, growth stage 2 + fully grown
        FG_KIND_PATTERN,
        FG_KIND_BAMBOO,               // bamboo growth stage 2-3 + fully grown
        FG_KIND_BAMBOO_SHOOT,         // bamboo growth stage 1
        FG_KIND_LILY,
        FG_KIND_VIOLET,
        FG_KIND_INVALID,
    };

    // the empty item (the original calls it; defined in the .cpp)
    SvFgName(); // 0x002FC18C
    explicit SvFgName(SvFgName::ID); // 0x002FCC14 | libgarden [tier A]
    SvFgName(const SvFgName& other); // 0x002FC9C4
    // empty; the original calls it (armlink replaced most calls by nop, arrays pass it to __aeabi_vec_ctor/dtor)
    ~SvFgName(); // 0x002F776C
    SvFgName& operator=(const SvFgName& other); // 0x002FC978
    // a copy of the item as a result (armlink folded it with the copy constructor: the same code; its callers do not
    // take the object from r0 as behind a constructor; name is ours)
    SvFgName Copy() const; // 0x002FC9C4
    // the item as one word (name in the low, flags in the high half) and back: the action data of the players keep
    // items as words (names are ours; a load / store of the word in the original)
    u32 GetWord() const
    {
        u32 word;
        memcpy(&word, this, sizeof(word));
        return word;
    }
    void SetWord(u32 word) { memcpy(static_cast<void*>(this), &word, sizeof(word)); }

    // the item (without the flag 0x8000) is NAME_DIVING_MASK or NAME_SPACE_HELMET (name is ours)
    bool IsDivingMaskOrSpaceHelmet() const; // 0x0076A5CC
    // the item (without the flag 0x8000) is NAME_GOGGLES or NAME_SNORKEL_MASK (name is ours)
    bool IsGogglesOrSnorkelMask() const; // 0x0076A89C
    bool IsEmpty() const; // 0x002FCB84 | libgarden [tier A]
    bool IsUsual() const; // 0x002FCBA0 | libgarden [tier A]
    // the kind of the item (KIND_END without parameters)
    item::Kind GetKind() const; // 0x002FCBC4 (name after libgarden's SvFgName header)
    // the name without bit 15 is the given one
    bool IsName(u16 name) const; // 0x002FCBE8 (name is ours)
    // bit 15 of the flags (name after libgarden's SvFgName::Flags)
    bool IsBuried() const; // 0x002FCC00
    // a field object: one of the names that have a FgKind
    bool IsFg() const; // 0x002FCCB8 (name is ours)
    u8 GetFgKind() const; // 0x002FCCD0 | libgarden [tier A]
    // the word of the name (armlink folded it with the constructor script::WordFix<33>(item, myDesign))
    script::WordFix<33> GetName(void* myDesign) const;
    const char* GetIconName() const; // 0x005367DC | libgarden [tier A]
    s32 GetIndex() const; // 0x00769DBC | libgarden [tier A]
    // whether SvPlayerInventory::GetItem returns the item (names 0x4000..0x5FFF or the flag of its kind)
    bool CanBeInInventory() const; // 0x0076A85C (name is ours)
    // bit 0 of the flags (meaning unknown; SvPlayerInventory::SetItem counts money with it as earned bells)
    bool GetUnkFlag0() const; // 0x0076D690 (name is ours)
    void ClearUnkFlag0(); // 0x006BA464 (name is ours)
    // prepares the item for the inventory (clears the flag bits 14 and 15, converts field objects); false if it
    // cannot go there
    bool PrepareForInventory(); // 0x006BAC68 (name is ours)

    // The flags (after libgarden's SvFgName::Flags): bits 0..13 depend on the item ("unique"; for the fruit trees the
    // growth of the fruit 0..2, a perfect fruit 3, its decay 4..6 and the place of a perfect fruit 7..9), bits 14..15
    // are common to all items (the orientation inside, bit 15 buried outside).
    static const u16 FLAGS_COMMON = 0xC000;

    // the item from the name in the low and the flags in the high half (after libgarden's SvFgName)
    explicit SvFgName(u32 data); // 0x006BC564
    // the name of the item of a kind at an index (the empty name if the index is too large) (name is ours)
    static u16 GetNameOfKind(u8 kind, u32 index); // 0x006BA680
    // the item of a kind gets the name of another kind at the same index (true if it was of the kind) (name is ours)
    bool ChangeKind(u8 from, u8 to); // 0x006BA3A8
    // the flag bits of the item / the common flag bits are cleared / the item bits get a value (names are ours, after
    // libgarden's Flags::unique and Flags::common)
    void ClearUnique(); // 0x006BA454
    void ClearCommon(); // 0x006BA474
    void SetUnique(u16 value); // 0x006BA89C
    // the name (bit 15 is kept; name is ours)
    void SetName(u16 name); // 0x002FCFF4

    // (names are ours) the kinds PICTURE_WALL, FAKE_PICTURE_WALL, MUSIC_WALL, TOPS_WALL and ONE_PIECE_WALL become
    // PICTURE, FAKE_PICTURE, MUSIC, TOPS and ONE_PIECE_OUTFIT; true if the item changed
    bool ConvertFromWallKind(); // 0x006BA2E8
    // after a harvest: the money tree becomes a tree, the other fruit trees get the fruit growth 3 and lose the place
    // of a perfect fruit
    void ResetFruitAfterHarvest(); // 0x006BA484
    // a flower field object (tulip, pansy, cosmos, rose, carnation, lily, violet) from the genes of two flowers; true
    // if a is such a flower
    bool BreedFlower(const SvFgName& a, const SvFgName& b); // 0x006BA4D8
    // the item of a flower field object (the flowers 159.. of FgKind 11..17 and 20, and the lucky clover, become the
    // items of KIND_FLOWER with the same flags), the other field objects give the empty item, the others themselves
    SvFgName GetPickedItem() const; // 0x006BA584
    // bit 15 of the flags is cleared
    void ClearBuried(); // 0x006BA6AC
    // a turnip of KIND_KABU (not the first) becomes the turnip before it; true if it changed
    bool ToSmallerTurnipStack(); // 0x006BA6C8
    // bamboo: the bits 0..2 go down by count (2 if they would go below 0); true if they are 2 then
    bool Func6BA788(u32 count); // 0x006BA788
    // the mushroom furniture: the item of the same index in the set of item names 14
    SvFgName Func6BA7E8() const; // 0x006BA7E8
    // the item bits get the value with bit 11 / bit 10 / the value 0x200
    void Func6BA864(u16 value); // 0x006BA864
    void Func6BA880(u16 value); // 0x006BA880
    void Func6BA8B4(); // 0x006BA8B4
    // a FgKind of a sapling (tree, palm, cedar, bush, bamboo shoot) / of a bush
    static bool IsSaplingFgKind(u8 fgKind); // 0x006BA8C8
    static bool IsBushFgKind(u8 fgKind); // 0x006BA938
    // the orientation (bits 14..15) of an item (none if it is 4 or more)
    static void SetOrientation(SvFgName* item, u32 orientation); // 0x006BA8F4
    // the orientation is cleared when the item is furniture (Func749394: the furniture byte 0x11 of the parameters)
    void ClearOrientationIfFurniture(); // 0x006BA948
    // the fruit of a fruit tree grows (the growth goes down by count; at 0 a perfect fruit decays, or for the fruit of
    // the town a perfect fruit may appear, mode 0..2 choose the chances)
    void GrowFruit(u32 count, u32 mode); // 0x006BA978
    // with Func7694C0: the item bits become low + (high << 10); true if they changed
    bool Func6BAC1C(u32 high, u32 low); // 0x006BAC1C
    // (a second copy of ClearUnique)
    void Func6BAC58(); // 0x006BAC58
    // an index of the design of the item (KIND_TOPS: index + 8, KIND_ONE_PIECE_OUTFIT: index + 701, KIND_MY_DESIGN_TEXTURE
    // by its bits; -1: none)
    s32 Func6BADE4() const; // 0x006BADE4
    // a giant clam shell and a song become the music box of the song; true if they did
    bool MakeMusicBox(const SvFgName& shell, const SvFgName& song); // 0x006BAF54
    // the reverse of ConvertFromWallKind, and four clocks / TVs become the next name; true if the item changed
    bool ConvertToWall(); // 0x006BB018
    // ConvertFromWallKind, and the four clocks / TVs become the name before; true if the item changed
    bool Func6BB17C(); // 0x006BB17C
    // the item of KIND_REMAKE_FOSSIL whose parameter byte 0x12 is value; true if found
    bool Func6BB2C8(u32 value); // 0x006BB2C8
    // KIND_GOOD_FRUIT becomes KIND_BAD_FRUIT / the five fruits 0x2001..0x2005 become KIND_BAD_FRUIT / KIND_GOOD_FRUIT /
    // KIND_GOOD_FRUIT becomes KIND_FRUIT
    bool SpoilPerfectFruit(); // 0x006BB3D8
    bool SpoilFruit(); // 0x006BB62C
    bool ToPerfectFruit(); // 0x006BB8F0
    bool ToNormalFruit(); // 0x006BB840
    // the item is wrapped as a present: it moves to the names 0x4000.. (bits 13..14 = 2) unless it cannot be wrapped (bugs,
    // fish, sea creatures, turnips, wrapping paper, present boxes, mannequins, ...) / unwrapped (back to 0x2000..); true
    // if it changed
    bool Wrap(); // 0x006BB488
    bool Unwrap(); // 0x006BB5B4
    // the place of a perfect fruit (bits 7..9 = 1 << place) of the five fruit trees, unless the fruit is perfect
    void SetPerfectFruitPlace(u32 place); // 0x006BB5DC
    // the axes that break (the axe and the silver axe; not the rental or the golden axe): the bits 4..7 count up (unless a random number of 8 - bits 4..7 is 0, then bits 0..3
    // count up and bits 4..7 start again); true when bits 0..3 reach 8
    bool UseBreakableAxe(); // 0x006BB6F4
    // (a second copy of SetUnique)
    void Func6BB828(u16 value); // 0x006BB828
    // a flower item of KIND_FLOWER without genes gets the genes of its field object
    void InitFlowerGenes(); // 0x006BB9B8
    // a number 1..9 of a value 0..14
    static u32 Func6BBA4C(u32 value); // 0x006BBA4C
    // with Func7694C0: bits 10.. become value (the low ten bits stay)
    bool Func6BBB90(u32 value); // 0x006BBB90
    // the four clocks / TVs become the next name; true if the item changed
    bool Func6BBCF0(); // 0x006BBCF0
    // KIND_PAPER: the item bits become count - 1 (count up to 4); true if they changed
    bool SetPaperCount(u32 count); // 0x006BBD80
    // the gold and silver nugget and the four gems (other) give the bits 10.. of this item the value 8..13
    bool Func6BBDDC(const SvFgName& other); // 0x006BBDDC
    // with Func7694C0: the low bits become value (bits 10..13 stay) / the value of Func6BADE4 of other
    bool Func6BBEA8(u32 value); // 0x006BBEA8
    bool Func6BBF0C(const SvFgName& other); // 0x006BBF0C
    // KIND_MT_FRUIT / KIND_GOOD_MT_FRUIT: the item bits become count - 1 (count 2..9); count 1 calls MtFruitToFruit
    bool SetMtFruitCount(u32 count); // 0x006BBF88
    // KIND_MT_FRUIT / KIND_GOOD_MT_FRUIT become KIND_FRUIT / KIND_GOOD_FRUIT (always false)
    bool MtFruitToFruit(); // 0x006BC000
    // the wall versions of the custom designs (pattern wall canvas, the seven ..._WALL clothes) become the normal ones
    // (pattern easel, the clothes); true if the item changed
    bool ConvertCustomDesignFromWall(); // 0x006BC114
    // a drink (item::PARAM_KIND_DRINK): the sips taken (the item bits) count up; the new value, 0 for other items
    // (name is ours)
    s32 AddDrinkSip(); // 0x006BC23C
    // KIND_PAPER: the count (item bits + 1) goes down by one; the new count, 0 for other items
    s32 DecreasePaperCount(); // 0x006BC2BC
    // KIND_MT_FRUIT / KIND_GOOD_MT_FRUIT: the count (item bits + 1) goes down by one (always false)
    bool DecreaseMtFruitCount(); // 0x006BC35C
    // KIND_PICTURE, FAKE_PICTURE, SCULPTURE, FAKE_SCULPTURE: the item bits become value
    bool Func6BC410(u16 value); // 0x006BC410
    // Func304EA0 with the save number of the current player (0 if it is 8 or more)
    void Func6BC46C(u32 value); // 0x006BC46C
    // KIND_FORTUNE_COOKIE (value < 57) / KIND_FORTUNE_TSUNEKICHI (value < 9): the item bits become value
    bool SetFortuneCookieValue(u32 value); // 0x006BC4B4
    bool SetFortuneTsunekichiValue(u32 value); // 0x006BC50C
    // the money item (100 .. 99,000 Bells) for an amount: roundUp the smallest at least the amount, otherwise the largest
    // at most it; the rest goes to rest (the empty item if there is none)
    static SvFgName Func6BC580(u32 amount, bool roundUp, u32* rest); // 0x006BC580
    // the item of a kind at an index (with the default flags of its group); a constructor: the original returns
    // this
    SvFgName(u8 kind, u32 index); // 0x006BC8A4 (name is ours)
    // bit 14 of the flags is cleared
    void Func6BC70C(); // 0x006BC70C
    // a Mii mask (NAME_MII_MASK) of the Mii in the item bits
    void MakeMiiMask(u16 value); // 0x006BC728
    // bit 0 of the flags is set
    void SetUnkFlag0(); // 0x006BC764
    // the name 0x2000 becomes the empty item, KIND_SANTA_SACK becomes KIND_SANTA_SACK_DUST, the others call Func76C010
    void Func6BC820(u32 value); // 0x006BC820

    // (copies of inline functions of the item code; names are ours) the fruit trees (incl. palms and the money tree) /
    // the apple, orange, pear, peach and cherry trees / further tests and values of the parameters
    bool IsFruitTree() const; // 0x0076B388
    bool Func76BFA4() const; // 0x0076BFA4
    // the perfect fruits of a fruit tree: 3 with all perfect (flag bit 3), 1 with a place of a perfect fruit (bits 7..9),
    // else 0; 0 for trees without fruit (Func76BFA4)
    s32 GetPerfectFruitCount() const; // 0x002FE724
    bool Func7694C0() const; // 0x007694C0
    // the model of the item on the field (item::MODEL_ID_DEFAULT without parameters or with a model out of range)
    item::ModelID GetModelID() const; // 0x0076D644
    // Func7694C0 and item bits / and item bits and Func76CB50 is 8
    bool Func76D664() const; // 0x0076D664
    bool Func3132A8() const; // 0x003132A8
    // (game code, not decompiled yet; names are ours) for items with Func76CB50 8: a value below 40 is a design of a
    // player (isPlayer 1, player value / 10, slot value % 10), 40..47 another design (isPlayer 0, slot value - 40)
    bool Func76D2A4(u8* isPlayer, u32* player, u32* slot) const; // 0x0076D2A4
    // the name is NAME_PATTERN
    bool IsPattern() const; // 0x00769C44
    // the stumps and further field objects (with checkRock also FG_KIND_ROCK; not when TourData::GetCurrentTourType is TOUR_TYPE_MINING)
    bool Func769DE0(bool checkRock) const; // 0x00769DE0
    // bit 14 of the flags (the low bit of the orientation inside): a flower was watered (fgobj::WaterFlowers sets it;
    // names are ours) / it is set / the FgKind is a flower (IsFlower) or FG_KIND_WILTED_FLOWER
    bool IsWatered() const; // 0x002FCF6C
    void SetWatered(); // 0x002FE44C
    bool IsFlowerOrWilted() const; // 0x0076A938
    // (names are ours) the rocks (FG_KIND_ROCK): the save number of the player whose coin stone it is (bit 11, the low two
    // bits; -1 for other rocks) / a rock that breaks into an ore (bit 10) and its index (the low three bits, 0 for other
    // rocks) / a rock with a stone egg (bit 9)
    s32 GetCoinStonePlayer() const; // 0x0076AA90
    bool IsOreRock() const; // 0x007695E0
    u32 GetOreIndex() const; // 0x0076B268
    bool IsEggRock() const; // 0x002FE90C
    // a field object (up to 253) with bit 3 of ParamFgEntry::unk_0xF (meaning unknown; such units cannot be passed by
    // the follower of the special NPCs, nnmfolw::FollowerSearch::IsStraightWayFree)
    bool Func2FE8D8() const; // 0x002FE8D8
    // the decay of the perfect fruit of a perfect tree (bits 4..6 of the flags; -1 for other trees; name is ours)
    s32 GetPerfectFruitDecay() const; // 0x0076BD40
    // the FgKinds of the grown trees (tree, palm, cedar, bamboo) / of the flowers (tulip, pansy, cosmos, rose, gold rose,
    // carnation, Jacob's ladder, dandelion, lily, violet)
    static bool IsGrownTreeFgKind(u8 fgKind); // 0x002FCD48
    // the FgKind is FG_KIND_TREE, FG_KIND_PALM_TREE, FG_KIND_CEDAR_TREE or FG_KIND_BAMBOO
    bool IsGrownTree() const; // 0x002FE930
    // the FgKind is FG_KIND_BUSH
    bool IsBush() const; // 0x0076A8C0
    // a grown tree (IsGrownTree) of a size (ParamFgEntry::size) of at least 1 (see fgobj::IsGrownTreeOfSize2)
    bool IsGrownTreeOfSize1() const; // 0x007692D0 (name is ours)
    // an axe that breaks (UseBreakableAxe) with its uses at 8: it breaks at the next swing
    bool IsWornOutAxe() const; // 0x0076BCF4 (name is ours)
    // an item of item::KIND_INSECT, KIND_FISH or KIND_DIVE_FISH
    bool IsInsectOrFish() const; // 0x0076D548 (name is ours)
    // NAME_WEED_A..D (the wrapping bit 0x8000 ignored; name is ours)
    bool IsWeed() const; // 0x0076D580
    // (copies in the common area, names are ours) a money tree (NAME_MONEY_TREE_GROWING_1..NAME_MONEY_TREE) / a stump
    // with a pattern (tree stumps 11..16, cedar stumps 21..26) / one of the 18 flowers of the table 0x88F62A (the red,
    // white and yellow tulips, pansies, cosmos, roses and lilies, the purple, white and yellow violets) / a tree with a
    // perfect fruit (bit 3 or one of the places of the bits 7..9 of the flags; the wrapping bit 0x8000 is ignored by all)
    bool IsMoneyTree() const; // 0x007693E8
    bool IsPatternedStump() const; // 0x0076941C
    bool IsBaseColorFlower() const; // 0x0076AFD4
    bool HasPerfectFruit() const; // 0x0076B4C8
    // ParamFgEntry::unk_0x8 of the field object (strcbld compares it with NAME_EMPTY and the town fruit; meaning
    // unknown)
    u16 Func76A2FC() const; // 0x0076A2FC
    // (names are ours) the FgKind is a flower (as IsFlowerFgKind) / a fruit tree with ripe fruit (fruit growth 0) / the fruit
    // of a fruit tree (false for other items or a fruit that is not a usual item) / an apple, orange, pear, peach or cherry
    // tree with a perfect fruit at the place index (0..2) or a perfect tree / bit 15 of the flags is set (buried outside)
    bool IsFlower() const; // 0x00769BC4
    bool IsFruitRipe() const; // 0x002FF060
    bool GetFruit(SvFgName* out) const; // 0x002FE670
    bool HasPerfectFruitAt(u32 index) const; // 0x0076BB98
    void SetBuried(); // 0x002FF668
    // the icon of the item (ParamItemEntry::iconID below the 507 icons; 0: none)
    u16 GetIconId() const; // 0x007692A8
    // (game code, not decompiled; names after the addresses) a kind test / the numbers on the icons of the mountain
    // fruit and of the papers (the bits 0..13 of the flags)
    bool Func76CD48() const; // 0x0076CD48
    u32 Func76C9CC() const; // 0x0076C9CC
    u32 Func76C290() const; // 0x0076C290
    static bool IsFlowerFgKind(u8 fgKind); // 0x002FCEBC
    s32 Func76CAE0() const; // 0x0076CAE0
    // a value of the item bits 4..7 / 8..11 (fgobj: for patterns the design is Func76CAE0() + Func76C1FC() * 10)
    u32 Func76C1FC() const; // 0x0076C1FC
    // the kind of the fabric of the item (the low ten bits with Func7694C0; ftr::FabricKind: 1..7, 8..700, 701..975,
    // 976..1023; 0: none)
    u32 Func76CB50() const; // 0x0076CB50
    // the index of the fabric within its kind (Func76CB50): 1..7 as they are, the others from 0 (minus 8, 701, 976);
    // 0 without a fabric (name is ours)
    u32 GetFabricIndex() const; // 0x0076D1C0
    SvFgName Func76C010(u32 value) const; // 0x0076C010
    // a My Design object (item::KIND_MY_DESIGN_OBJECT) or NAME_PATTERN as NAME_CUSTOM_SHIRT with the same wrapping bit
    // and flags; s_Empty for other items (name is ours)
    SvFgName ToCustomShirt() const; // 0x0076C8E0

    // the empty item
    static SvFgName s_Empty; // (name after libgarden)
    // the marker of the other units of a furniture item that covers more than one unit (name is ours)
    static SvFgName s_MultispaceFurniture;
    // the flowers of IsBaseColorFlower (in their own file, otherwise GCC folds them into the copy; name is ours)
    static const u32 BASE_COLOR_FLOWER_NUM = 18;
    static const u16 s_BaseColorFlowers[BASE_COLOR_FLOWER_NUM];

    // the item is furniture (Func30B658) of one of the kinds KIND_DUMMY_FTR, KIND_TOPS, KIND_CAP, KIND_ACCE, KIND_UMBRELLA,
    // KIND_INSECT, KIND_FISH, KIND_FOSSIL, KIND_HANIWA, KIND_FRUIT, KIND_SHELL, KIND_FLOWER, KIND_PICTURE, KIND_FAKE_PICTURE,
    // KIND_SCULPTURE, KIND_FAKE_SCULPTURE (meaning of the group unknown)
    bool Func1126A0() const; // 0x001126A0 (Thumb)
    // tests of the item that the item window makes before it is put on or used (meaning unknown)
    bool Func303238() const; // 0x00303238
    // the item hangs on a wall (it becomes the sold-out sign for walls) / a check before the item is replaced on the field
    bool Func303BD4() const; // 0x00303BD4
    // sets a value of the flags of an item from the player data (the value of GetDefaultSaveNo or 0)
    bool Func304EA0(u32 a, u32 saveNo, u32 b); // 0x00304EA0
    // (meaning unknown) a value 0..2 of an item (BranchQ05Give: the kinds of the request of unk_0x8D6C)
    u32 Func3054B8() const; // 0x003054B8
    bool Func30B658() const; // 0x0030B658
    bool Func30BB68() const; // 0x0030BB68
    bool Func30F704() const; // 0x0030F704
    bool Func3107F4() const; // 0x003107F4
    // item takes over source with the orientation of the usual items (bits 14..15 of the flags)
    void Func311860(SvFgName source, u32 orientation); // 0x00311860
    // an item with a furniture actor of the type 1 of Func7493C4 that is no seat (IsSeatFurniture; meaning of the type unknown)
    bool Func3196E0() const; // 0x003196E0
    // places item (the value of Func319750) at unit x/z of layer of the stage (a camping car, CampingCarA/B)
    u32 Func319750() const; // 0x00319750
    // (meaning unknown) a test of an item
    bool Func31B2A0() const; // 0x0031B2A0
    bool Func769190() const; // 0x00769190
    // (game code, not decompiled yet; calls GetItemPrice) a value of the item (negative: the item is excluded by Func3105F8)
    s32 Func76A6D0(u32 value) const; // 0x0076A6D0
    bool Func76BFD8() const; // 0x0076BFD8
    // the value of byte 0x13 of the item parameters (values 0..33, else 0) of an item with Func749394 (0 for others)
    u32 GetByte13OfFunc749394Item() const; // 0x00305414
    // the low two bits of ParamItemEntry::inventoryActionFlags (3 gives 0; 2 without an entry; meaning unknown,
    // PlayerModel::Func70F240 tests it for 0)
    u32 GetClothesSex() const; // 0x00302F58
    u16 GetFgNameId() const; // 0x0030B6BC
    // (name is ours) the shape of a furniture item (the low four bits of ParamItemEntry::shape, 0..4; 5 without
    // parameters); the last places are sorted by it and a flag
    u32 GetFtrShape() const; // 0x00302EDC
    // the furniture type of the item (ParamItemEntry::type, low four bits; 14 and more count as 0); 13 for an item without
    // Func749394
    u32 GetFurnitureType() const; // 0x0030B678
    // (in src/Other/dDayHelpers2.cpp) how the item is eaten: 0 not at all, 1 MENU_EAT_1, 2 MENU_EAT_2 (bits 2..3 of
    // ParamItemEntry::inventoryActionFlags)
    u32 GetItemEatKind() const; // 0x00768FF8
    // the price of an item (item::GetPrice falls into it with a nop; OrderList::vf_0x2C gives it * 1.2; name is ours)
    s32 GetItemPrice() const; // 0x003055C8
    // the museum room in which the item is shown (stage::NAME_MUSEUM_FISH_0..NAME_MUSEUM_PICTURE_1; NAME_NONE for others)
    stage::Name GetMuseumRoomOfItem() const; // 0x0076CCA0 (name is ours)
    // the item is furniture (Func30B658) of the furniture type type (GetFurnitureType; never for the type 13)
    bool IsFurnitureOfType(u32 type) const; // 0x00111F84 (Thumb)
    // the item (without bit 15) is one of the ten grown fruit trees (apple .. persimmon)
    bool IsGrownFruitTree() const; // 0x002FF5E8
    // whether the item is neither a dress (item::PARAM_KIND_DRESS_*) nor bottoms (PANTS/SHORTS/SKIRT); a dress put on as
    // a costume takes off the bottoms (name is ours)
    bool IsNotDressOrBottoms() const; // 0x00303184
    // the orientation (bits 14..15) of an item with a furniture actor of its own (Func749394) is set (cleared for 4 or
    // more; name is ours)
    void SetFtrOrientation(u32 orientation); // 0x00305544

    /* 0x0 */ u16 id;    // SvFgName::Name
    /* 0x2 */ u16 flags;

private:
    // set the default flags of a new field object or item (names are ours)
    void InitFgFlags(); // 0x006BBBF0
    void InitItemFlags(); // 0x006BBAE4

    // the flag initialization per group of names (bits 13 and 14: 0 field objects, 1 items)
    typedef void (SvFgName::*InitFlagsFunction)();
    static const InitFlagsFunction s_InitFlagsFunctions[2]; // (name is ours)
};
ASSERT_SIZE(SvFgName, 0x4);

// (name after the address until more is known) the two names are equal without bit 15
bool Func2FE704(const SvFgName* a, const SvFgName* b); // 0x002FE704
// the field object of the item item (out; false when there is none; the purpose of the other conversions is unknown)
bool Func768A60(const SvFgName* item, SvFgName* out); // 0x00768A60

// (game code, not decompiled; names after the addresses) whether two items are the same (ID and flags without bit 15 /
// the top two bits), and whether an item is a My Design texture (kind KIND_MY_DESIGN_TEXTURE)
bool Func76BA20(const SvFgName* a, const SvFgName* b); // 0x0076BA20
bool Func76BBF0(const SvFgName* item); // 0x0076BBF0
// whether the item is the Mii Mask (NAME_MII_MASK; name is ours)
bool IsMiiMask(const SvFgName* item); // 0x0076D45C
// the Mii of a Mii mask (the item bits; 0 for other items; name is ours)
u32 GetMiiMaskMii(const SvFgName* item); // 0x0076BE38
// the kind of the item within its item kind (ParamItemEntry::paramKind; PARAM_KIND_NONE without parameters or for a
// value from item::PARAM_KIND_NUM on; name is ours)
item::ParamKind GetItemParamKind(const SvFgName* item); // 0x00311840
// the part of the outfit the item is worn as (item::ClothesPart; name is ours)
item::ClothesPart GetItemClothesPart(const SvFgName* item); // 0x0076BB44
// the parameters of the item have the kind 30 (the clothes that cover the bottoms; name after the address)
bool Func76B014(const SvFgName* item); // 0x0076B014
bool Func76B29C(const SvFgName* item); // 0x0076B29C
bool Func76B4D8(const SvFgName* item); // 0x0076B4D8
bool Func76B814(const SvFgName* item); // 0x0076B814
bool Func76BD8C(const SvFgName* item); // 0x0076BD8C
bool Func76BEB0(const SvFgName* item); // 0x0076BEB0

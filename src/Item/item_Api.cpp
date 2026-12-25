#include "Item/item_Api.h"
#include "Sv/dSvFgName.h"
#include "fgobj/fgobj_Api.h"
#include "ssys/ma/dFileData.h"
#include "Other/dDayHelpers.h"
#include "Ac/dAcFtrExtern.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Other/dAddressBook.h"
#include "Other/dCatalogList.h"
#include "Other/dDayHelpers2.h"
#include "Sv/dSvPlayer.h"
#include "Ac/dAcFtr.h"

namespace item {
// 0x0076A3B8 (name is ours)
s32 GetFgIndex(const SvFgName& item)
{
    u32 index = item.id & ~0x8000;
    if (index > FG_NUM - 1) {
        return -1;
    }
    return index;
}

// 0x002FCFB4 (name is ours)
const ParamFgEntry* GetParamFgEntry(const SvFgName& item)
{
    if (fgobj::s_pFgParam != NULL) {
        u32 index = GetFgIndex(item);
        const ParamFgEntry* entries = reinterpret_cast<const ParamFgEntry*>(fgobj::s_pFgParam->m_pData);
        if (entries != NULL && index < FG_NUM) {
            return &entries[index];
        }
    }
    return NULL;
}

// 0x006D9BA8 (name after libgarden)
u32 ToInsectFishID(const SvFgName& item)
{
    u32 id = GetIndex(item);
    switch (item.GetKind()) {
    case KIND_INSECT:
    case KIND_FISH:
        return id;
    case KIND_FEATHER:
        return id + 73;
    case KIND_SNOW_CRYSTAL:
    case KIND_DUST:
        return id + 72;
    case KIND_DIVE_FISH:
        return id + 76;
    case KIND_FISH_EGG:
        return id + 75;
    case KIND_DIVE_FISH_EGG:
        return id + 106;
    case KIND_AMULET:
        return id + 81;
    case KIND_SMP:
        return id + 82;
    default:
        return 0;
    }
}
// 0x0076B9F8 (name is ours)
u32 GetShoesFootstep(const SvFgName& shoes)
{
    const ParamItemEntry* entry = GetParamItemEntry(shoes);
    if (entry == NULL) {
        return 0;
    }
    const u32 footstep = entry->unk_0x12[2] >> 4;
    return footstep < 3 ? footstep : 0;
}

} // namespace item

// the kinds of items (Func5360A8; the ids without a name in Sv/dSvFgNameList.inc are numbers)
// 0x00878778
const ItemNameRange s_ItemKindInfos[item::KIND_NUM] = {
    {SvFgName::NAME_MII_MASK, SvFgName::NAME_MII_MASK, 1, "Mii"}, // item::KIND_DEFAULT
    {SvFgName::NAME_UNI_DIRECTIONAL_CHAIR_INVISIBLE, SvFgName::NAME_DJ_KK_TABLE, 20, "ClearFtr"}, // item::KIND_CLEAR_FTR
    {SvFgName::NAME_100_BELLS, SvFgName::NAME_99_000_BELLS, 108, "Money"}, // item::KIND_MONEY
    {SvFgName::NAME_EXOTIC_WALL, SvFgName::NAME_POLKA_DOT_WALL, 159, "Wall"}, // item::KIND_DUMMY_WALL
    {SvFgName::NAME_EXOTIC_RUG, SvFgName::NAME_OBSERVATORY_FLOOR, 168, "Carpet"}, // item::KIND_CARPET
    {SvFgName::NAME_EXOTIC_BED, SvFgName::NAME_INSTRUCTION_MANUAL, 1773, "Ftr"}, // item::KIND_DUMMY_FTR
    {SvFgName::NAME_ONE_BALL_TEE, 0x2681, 493, "Tops"}, // item::KIND_TOPS
    {SvFgName::NAME_FESTIVE_DRESS, SvFgName::NAME_FLOWER_FAIRY_DRESS, 107, "OnePiece"}, // item::KIND_ONE_PIECE_OUTFIT
    {SvFgName::NAME_RENTAL_WET_SUIT, SvFgName::NAME_BLUE_WET_SUIT, 9, "TopsWetSuit"}, // item::KIND_TOPS_WET_SUIT
    {SvFgName::NAME_JUNGLE_CAMO_SHORTS, SvFgName::NAME_SHEIK_PANTS, 127, "Bottoms"}, // item::KIND_BOTTOMS
    {SvFgName::NAME_CROCHETED_TIGHTS, SvFgName::NAME_RED_STRIPED_SOCKS, 40, "Socks"}, // item::KIND_SOCKS
    {SvFgName::NAME_BLUE_SNEAKERS, SvFgName::NAME_FLOWER_FAIRY_BOOTS, 71, "Shoes"}, // item::KIND_SHOES
    {SvFgName::NAME_RED_CAP, 0x28F4, 234, "Cap"}, // item::KIND_CAP
    {SvFgName::NAME_BLUE_FRAMES, SvFgName::NAME_OVAL_SHADES, 58, "Acce"}, // item::KIND_ACCE
    {SvFgName::NAME_RENTAL_AXE, SvFgName::NAME_GOLDEN_AXE, 4, "Axe"}, // item::KIND_AXE
    {SvFgName::NAME_RENTAL_NET, SvFgName::NAME_GOLDEN_NET, 4, "Net"}, // item::KIND_NET
    {SvFgName::NAME_RENTAL_ROD, SvFgName::NAME_GOLDEN_ROD, 4, "FishingRod"}, // item::KIND_ROD
    {SvFgName::NAME_RENTAL_SHOVEL, SvFgName::NAME_GOLDEN_SHOVEL, 4, "Scoop"}, // item::KIND_SHOVEL
    {SvFgName::NAME_RENTAL_SLINGSHOT, SvFgName::NAME_GOLDEN_SLINGSHOT, 4, "Pachinko"}, // item::KIND_SLINGSHOT
    {SvFgName::NAME_RENTAL_CAN, SvFgName::NAME_GOLDEN_CAN, 4, "Watering"}, // item::KIND_WATERING_CAN
    {SvFgName::NAME_RENTAL_TOY_HAMMER, SvFgName::NAME_TOY_HAMMER, 2, "PicoPicoHammer"}, // item::KIND_HAMMER
    {SvFgName::NAME_MEGAPHONE, SvFgName::NAME_MEGAPHONE, 1, "Megaphone"}, // item::KIND_MEGAPHONE
    {SvFgName::NAME_TIMER, SvFgName::NAME_TIMER, 1, "Timer"}, // item::KIND_TIMER
    {SvFgName::NAME_SPARKLER, SvFgName::NAME_ROMAN_CANDLE, 2, "Firework"}, // item::KIND_FIREWORK
    {SvFgName::NAME_FOUNTAIN_FIREWORK, SvFgName::NAME_FOUNTAIN_FIREWORK, 1, "PutHanabi"}, // item::KIND_PUT_HANABI
    {SvFgName::NAME_GELATO_UMBRELLA, SvFgName::NAME_FRUIT_PANEL_UMBRELLA, 37, "Umbrella"}, // item::KIND_UMBRELLA
    {SvFgName::NAME_PARTY_POPPER, SvFgName::NAME_PARTY_POPPER, 1, "Cracker"}, // item::KIND_CRACKER
    {SvFgName::NAME_BUBBLE_WAND, SvFgName::NAME_BUBBLE_WAND, 1, "SoapBubble"}, // item::KIND_SOAP_BUBBLE
    {SvFgName::NAME_BUNNY_R_BALLOON, SvFgName::NAME_HEART_P_BALLOON, 24, "Balloon"}, // item::KIND_BALLOON
    {SvFgName::NAME_RED_PINWHEEL, SvFgName::NAME_PINK_PINWHEEL, 8, "Windmill"}, // item::KIND_WINDMILL
    {SvFgName::NAME_BEANS, SvFgName::NAME_BEANS, 1, "Beans"}, // item::KIND_BEANS
    {SvFgName::NAME_GOOD_LUCK_ROLL, SvFgName::NAME_GOOD_LUCK_ROLL, 1, "RiceRoll"}, // item::KIND_RICE_ROLL
    {SvFgName::NAME_VANILLA_SOFT_SERVE, SvFgName::NAME_SWIRL_SOFT_SERVE, 4, "SoftCream"}, // item::KIND_SOFT_CREAM
    {SvFgName::NAME_VANILLA_ICE_CREAM, SvFgName::NAME_MINT_DOUBLE_SCOOP, 4, "CandyCane"}, // item::KIND_CANDY_CANE
    {SvFgName::NAME_BLUE_GLOW_WAND, SvFgName::NAME_KIKI_AND_LALA_WAND, 6, "GlowStick"}, // item::KIND_GLOW_STICK
    {SvFgName::NAME_TWEETER, SvFgName::NAME_TWEETER, 1, "BlowRollItem"}, // item::KIND_BLOW_ROLL_ITEM
    {SvFgName::NAME_COMMON_BUTTERFLY, SvFgName::NAME_SCORPION, 72, "Insect"}, // item::KIND_INSECT
    {SvFgName::NAME_RED_FEATHER, SvFgName::NAME_RAINBOW_FEATHER, 8, "Feather"}, // item::KIND_FEATHER
    {SvFgName::NAME_SNOWFLAKE, SvFgName::NAME_SNOWFLAKE, 1, "SnowCrystal"}, // item::KIND_SNOW_CRYSTAL
    {SvFgName::NAME_BITTERLING, SvFgName::NAME_COELACANTH, 72, "Fish"}, // item::KIND_FISH
    {SvFgName::NAME_SEAWEED, SvFgName::NAME_GIANT_ISOPOD, 30, "DiveFish"}, // item::KIND_DIVE_FISH
    {SvFgName::NAME_BUTTERFLY_PAPER, SvFgName::NAME_NINTENDO_PAPER, 67, "Paper"}, // item::KIND_PAPER
    {SvFgName::NAME_MELODY_PAPER, SvFgName::NAME_MELODY_PAPER, 1, "MelodyPaper"}, // item::KIND_MELODY_PAPER
    {SvFgName::NAME_FOSSIL, SvFgName::NAME_FOSSIL, 1, "BeforeFossil"}, // item::KIND_BEFORE_FOSSIL
    {SvFgName::NAME_AMBER, SvFgName::NAME_ARCHELON_TORSO, 67, "Fossil"}, // item::KIND_FOSSIL
    {SvFgName::NAME_T_REX_MODEL, SvFgName::NAME_ARCHELON_MODEL, 20, "RemakeFossil"}, // item::KIND_REMAKE_FOSSIL
    {SvFgName::NAME_MEGA_CLANKOID, SvFgName::NAME_BREWSTOID, 131, "Haniwa"}, // item::KIND_HANIWA
    {SvFgName::NAME_KK_CHORALE, SvFgName::NAME_KK_BIRTHDAY, 91, "Music"}, // item::KIND_MUSIC
    {0x2186, 0x2188, 3, "MusicMiss"}, // item::KIND_MUSIC_MISS
    {SvFgName::NAME_KK_CHORALE_WALL, SvFgName::NAME_KK_BIRTHDAY_WALL, 91, "MusicWall"}, // item::KIND_MUSIC_WALL
    {SvFgName::NAME_KK_CHORALE_MUSIC_BOX, SvFgName::NAME_KK_BIRTHDAY_MUSIC_BOX, 91, "Orgel"}, // item::KIND_ORGEL
    {SvFgName::NAME_APPLE, SvFgName::NAME_BAMBOO_SHOOT, 13, "Fruit"}, // item::KIND_FRUIT
    {SvFgName::NAME_PERFECT_APPLE, SvFgName::NAME_PERFECT_CHERRY, 5, "GoodFruit"}, // item::KIND_GOOD_FRUIT
    {SvFgName::NAME_ROTTEN_APPLE, SvFgName::NAME_ROTTEN_CHERRY, 5, "BadFruit"}, // item::KIND_BAD_FRUIT
    {SvFgName::NAME_RED_TULIP_BAG, SvFgName::NAME_YELLOW_VIOLET_BAG, 41, "Seed"}, // item::KIND_SEED
    {SvFgName::NAME_SAPLING, SvFgName::NAME_CEDAR_SAPLING, 2, "Seedling"}, // item::KIND_SEEDLING
    {SvFgName::NAME_HOLLY_SHOOT, SvFgName::NAME_SWEET_OLIVE_SHOOT, 8, "SeedlingBush"}, // item::KIND_SEEDLING_BUSH
    {SvFgName::NAME_10_TURNIPS, SvFgName::NAME_100_TURNIPS, 10, "Kabu"}, // item::KIND_KABU
    {SvFgName::NAME_SPOILED_TURNIPS, SvFgName::NAME_SPOILED_TURNIPS, 1, "BadKabu"}, // item::KIND_BAD_KABU
    {SvFgName::NAME_GENERAL_SOLD_OUT_SIGN, SvFgName::NAME_GRACIE_SOLD_OUT_SIGN, 2, "SoldOut"}, // item::KIND_SOLD_OUT
    {SvFgName::NAME_PEARL_OYSTER_SHELL, SvFgName::NAME_OYSTER_SHELL, 10, "Shell"}, // item::KIND_SHELL
    {SvFgName::NAME_EMPTY_CAN, SvFgName::NAME_OLD_TIRE, 3, "Dust"}, // item::KIND_DUST
    {SvFgName::NAME_ELEGANT_MUSHROOM, SvFgName::NAME_FAMOUS_MUSHROOM, 6, "Mushroom"}, // item::KIND_MUSHROOM
    {SvFgName::NAME_FOREST_WALL_MUSHROOMIZED, SvFgName::NAME_MUSH_HANGER_MUSHROOMIZED, 13, "MushFtr"}, // item::KIND_MUSH_FTR
    {SvFgName::NAME_RED_TULIPS_292F, SvFgName::NAME_DANDELION_PUFFS_295B, 45, "Flower"}, // item::KIND_FLOWER
    {SvFgName::NAME_PITFALL_SEED, SvFgName::NAME_TRICKY_PITFALL_SEED, 2, "PitfallSeed"}, // item::KIND_PITFALL_SEED
    {SvFgName::NAME_GOLD_NUGGET, SvFgName::NAME_SILVER_NUGGET, 2, "Ore"}, // item::KIND_ORE
    {SvFgName::NAME_RUBY, SvFgName::NAME_AMETHYST, 4, "RudeOre"}, // item::KIND_RUDE_ORE
    {SvFgName::NAME_BUTTER, SvFgName::NAME_SUGAR, 5, "Foodstuff"}, // item::KIND_FOODSTUFF
    {SvFgName::NAME_BEEHIVE, SvFgName::NAME_BEEHIVE, 1, "Honeycomb"}, // item::KIND_HONEYCOMB
    {SvFgName::NAME_FERTILIZER, SvFgName::NAME_FERTILIZER, 1, "Manure"}, // item::KIND_MANURE
    {SvFgName::NAME_CUSTOM_SHIRT, SvFgName::NAME_CUSTOM_SHIRT, 1, "MyDesignTexture"}, // item::KIND_MY_DESIGN_TEXTURE
    {SvFgName::NAME_PATTERN_EASEL, SvFgName::NAME_CUSTOM_DESIGN_LONG_SLEEVE_DRESS_WALL, 20, "MyDesignObject"}, // item::KIND_MY_DESIGN_OBJECT
    {SvFgName::NAME_WRAPPING_PAPER, SvFgName::NAME_WRAPPING_PAPER, 1, "WrappingPaper"}, // item::KIND_WRAPPING_PAPER
    {SvFgName::NAME_MEDICINE, SvFgName::NAME_MEDICINE, 1, "Medicine"}, // item::KIND_MEDICINE
    {SvFgName::NAME_SIGNATURE_SHEET, SvFgName::NAME_SIGNATURE_SHEET, 1, "SignatureSisyo"}, // item::KIND_SIGNATURE_SISYO
    {SvFgName::NAME_PETITION_FORM, SvFgName::NAME_PETITION_FORM, 1, "SignatureQuest"}, // item::KIND_SIGNATURE_QUEST
    {SvFgName::NAME_PAPER_SCRAP, SvFgName::NAME_PAPER_SCRAP, 1, "SignatureQuestDust"}, // item::KIND_SIGNATURE_QUEST_DUST
    {SvFgName::NAME_LOST_ITEM_BOOK, SvFgName::NAME_LOST_ITEM_PAPER_BAG, 4, "LostQuest"}, // item::KIND_LOST_QUEST
    {SvFgName::NAME_BOOK, SvFgName::NAME_PAPER_BAG, 4, "LostQuestDust"}, // item::KIND_LOST_QUEST_DUST
    {SvFgName::NAME_SANTA_BAG, SvFgName::NAME_SANTA_BAG, 1, "SantaSack"}, // item::KIND_SANTA_SACK
    {SvFgName::NAME_MYSTERY_BAG, SvFgName::NAME_MYSTERY_BAG, 1, "SantaSackDust"}, // item::KIND_SANTA_SACK_DUST
    {SvFgName::NAME_CANDY, SvFgName::NAME_CANDY, 1, "Candy"}, // item::KIND_CANDY
    {SvFgName::NAME_LOLLIPOP, SvFgName::NAME_LOLLIPOP, 1, "Lollipop"}, // item::KIND_LOLLIPOP
    {SvFgName::NAME_DYNAMIC_PAINTING, SvFgName::NAME_GRACEFUL_PAINTING, 25, "Picture"}, // item::KIND_PICTURE
    {SvFgName::NAME_DYNAMIC_PAINTING_FAKE, SvFgName::NAME_GRACEFUL_PAINTING_FAKE, 14, "FakePicture"}, // item::KIND_FAKE_PICTURE
    {SvFgName::NAME_DYNAMIC_PAINTING_WALL, SvFgName::NAME_GRACEFUL_PAINTING_WALL, 25, "PictureWall"}, // item::KIND_PICTURE_WALL
    {SvFgName::NAME_DYNAMIC_PAINTING_FAKE_WALL, SvFgName::NAME_GRACEFUL_PAINTING_FAKE_WALL, 14, "FakePictureWall"}, // item::KIND_FAKE_PICTURE_WALL
    {SvFgName::NAME_BEAUTIFUL_STATUE, SvFgName::NAME_MOTHERLY_STATUE, 8, "Sculpture"}, // item::KIND_SCULPTURE
    {SvFgName::NAME_BEAUTIFUL_STATUE_FAKE, SvFgName::NAME_MOTHERLY_STATUE_FAKE, 8, "FakeSculpture"}, // item::KIND_FAKE_SCULPTURE
    {SvFgName::NAME_FORTUNE_COOKIE, SvFgName::NAME_FORTUNE_COOKIE, 1, "FortuneCookie"}, // item::KIND_FORTUNE_COOKIE
    {SvFgName::NAME_FORTUNE_1, SvFgName::NAME_FORTUNE_57, 57, "PaperFortune"}, // item::KIND_PAPER_FORTUNE
    {SvFgName::NAME_BRONZE_BADGE_SPRITE, SvFgName::NAME_GOLD_BADGE_SPRITE, 3, "Badge"}, // item::KIND_BADGE
    {SvFgName::NAME_RED_MAILBOX, SvFgName::NAME_SWEETS_MAILBOX, 22, "HousePost"}, // item::KIND_HOUSE_POST
    {SvFgName::NAME_ARCHED_CIRCLE_DOOR, SvFgName::NAME_ARCHED_GOLDEN_DOOR, 22, "HouseCircleDoor"}, // item::KIND_HOUSE_CIRCLE_DOOR
    {SvFgName::NAME_BASIC_DOOR, SvFgName::NAME_BAMBOO_DOOR, 21, "HouseRectangleDoor"}, // item::KIND_HOUSE_RECTANGLE_DOOR
    {SvFgName::NAME_RED_ROOF, SvFgName::NAME_GREEN_ROOF, 35, "HouseRoof"}, // item::KIND_HOUSE_ROOF
    {SvFgName::NAME_ROPE_FENCE, SvFgName::NAME_GOLDEN_FENCE, 23, "HouseFence"}, // item::KIND_HOUSE_FENCE
    {SvFgName::NAME_BRICK_EXTERIOR, SvFgName::NAME_GOLDEN_EXTERIOR, 32, "HouseWall"}, // item::KIND_HOUSE_WALL
    {SvFgName::NAME_COLORFUL_GRAVEL, SvFgName::NAME_BROWN_PAVEMENT, 9, "HouseMat"}, // item::KIND_HOUSE_MAT
    {SvFgName::NAME_MANSION, SvFgName::NAME_MODERN_HOUSE, 4, "HouseModel"}, // item::KIND_HOUSE_MODEL
    {SvFgName::NAME_WATER_EGG, SvFgName::NAME_WATER_EGG, 1, "FishEgg"}, // item::KIND_FISH_EGG
    {SvFgName::NAME_DEEP_SEA_EGG, SvFgName::NAME_DEEP_SEA_EGG, 1, "DiveFishEgg"}, // item::KIND_DIVE_FISH_EGG
    {SvFgName::NAME_EARTH_EGG, SvFgName::NAME_EARTH_EGG, 1, "BuryEgg"}, // item::KIND_BURY_EGG
    {SvFgName::NAME_TREE_EGG_2119, SvFgName::NAME_TREE_EGG_2119, 1, "TreeEgg"}, // item::KIND_TREE_EGG
    {SvFgName::NAME_STONE_EGG, SvFgName::NAME_STONE_EGG, 1, "RockEgg"}, // item::KIND_ROCK_EGG
    {SvFgName::NAME_SKY_EGG, SvFgName::NAME_SKY_EGG, 1, "BalloonEgg"}, // item::KIND_BALLOON_EGG
    {SvFgName::NAME_WINNING_TICKET, SvFgName::NAME_WINNING_TICKET, 1, "PrizeTicket"}, // item::KIND_PRIZE_TICKET
    {SvFgName::NAME_GRAND_PRIZE_TICKET, SvFgName::NAME_GRAND_PRIZE_TICKET, 1, "BigPrizeTicket"}, // item::KIND_BIG_PRIZE_TICKET
    {SvFgName::NAME_PRESENT, SvFgName::NAME_PRESENT, 1, "PresentBox"}, // item::KIND_PRESENT_BOX
    {SvFgName::NAME_MAP_SPRITE, SvFgName::NAME_MAP_SPRITE, 1, "Map"}, // item::KIND_MAP
    {SvFgName::NAME_GOLD_TROPHY_SPRITE, SvFgName::NAME_BRONZE_TROPHY_SPRITE, 3, "DummyTrophy"}, // item::KIND_DUMMY_TROPHY
    {SvFgName::NAME_USED_FIREWORK, SvFgName::NAME_USED_FIREWORK, 1, "PutHanabiAfter"}, // item::KIND_PUT_HANABI_AFTER
    {SvFgName::NAME_NORMAL_COFFEE_BEANS, SvFgName::NAME_SUPERB_COFFEE_BEANS, 3, "CoffeeBeans"}, // item::KIND_COFFEE_BEANS
    {SvFgName::NAME_CHOCOLATE_COIN, SvFgName::NAME_CHOCOLATE_COIN, 1, "CoinChoco"}, // item::KIND_COIN_CHOCO
    {SvFgName::NAME_COFFEE, SvFgName::NAME_COFFEE, 1, "Coffee"}, // item::KIND_COFFEE
    {SvFgName::NAME_FIZZY_APPLE_JUICE, SvFgName::NAME_FIZZY_APPLE_JUICE, 1, "SparklingSoda"}, // item::KIND_SPARKLING_SODA
    {SvFgName::NAME_APPLES, SvFgName::NAME_BAMBOO_SHOOTS, 13, "MtFruit"}, // item::KIND_MT_FRUIT
    {SvFgName::NAME_PERFECT_APPLES, SvFgName::NAME_PERFECT_CHERRIES, 5, "GoodMtFruit"}, // item::KIND_GOOD_MT_FRUIT
    {SvFgName::NAME_MOVING_BOXES, SvFgName::NAME_MOVING_BOXES_LARGE, 3, "Cardboard"}, // item::KIND_CARDBOARD
    {SvFgName::NAME_BINGO_CARD, SvFgName::NAME_BINGO_CARD, 1, "BingoCard"}, // item::KIND_BINGO_CARD
    {SvFgName::NAME_EXPIRED_BINGO_CARD, SvFgName::NAME_EXPIRED_BINGO_CARD, 1, "BingoCardDust"}, // item::KIND_BINGO_CARD_DUST
    {SvFgName::NAME_TIME_CAPSULE, SvFgName::NAME_TIME_CAPSULE, 1, "TimeCapsule"}, // item::KIND_TIME_CAPSULE
    {SvFgName::NAME_MANNEQUIN_1, SvFgName::NAME_MANNEQUIN_4, 4, "Mannequin"}, // item::KIND_MANNEQUIN
    {SvFgName::NAME_RETAIL_SOLD_OUT_SIGN, SvFgName::NAME_RETAIL_SOLD_OUT_SIGN, 1, "SoldOutRecycle"}, // item::KIND_SOLD_OUT_RECYCLE
    {SvFgName::NAME_TPC_SPRITE, SvFgName::NAME_TPC_SPRITE, 1, "SoPaCa"}, // item::KIND_SO_PA_CA
    {SvFgName::NAME_TRAIN_STATION_LOCKER, SvFgName::NAME_MUSEUM_LOCKER, 2, "DummyLocker"}, // item::KIND_DUMMY_LOCKER
    {SvFgName::NAME_RETAIL_CHAIR_INVISIBLE, SvFgName::NAME_HARVEYS_CHAIR_INVISIBLE, 3, "CanSitChairInAllStage"}, // item::KIND_CAN_SIT_CHAIR_IN_ALL_STAGE
    {SvFgName::NAME_RED_FLOWERS_SPRITE, SvFgName::NAME_ROSES_SPRITE, 7, "TourFlowerDummy"}, // item::KIND_TOUR_FLOWER_DUMMY
    {SvFgName::NAME_TOWEL, SvFgName::NAME_TOWEL, 1, "Towel"}, // item::KIND_TOWEL
    {SvFgName::NAME_MALE_VEST_UNUSED, SvFgName::NAME_FEMALE_VEST_UNUSED, 2, "TopsDefault"}, // item::KIND_TOPS_DEFAULT
    {SvFgName::NAME_NO_BOTTOMS_MALE, SvFgName::NAME_NO_BOTTOMS_FEMALE, 2, "BottomsDefault"}, // item::KIND_BOTTOMS_DEFAULT
    {SvFgName::NAME_PIC_OF_CYRANO, SvFgName::NAME_PIC_OF_LOTTIE, 453, "Bromide"}, // item::KIND_BROMIDE
    {SvFgName::NAME_NOOKLINGS_SOLD_OUT_SIGN_WALL, SvFgName::NAME_GRACIE_SOLD_OUT_SIGN_WALL, 2, "SoldOutWall"}, // item::KIND_SOLD_OUT_WALL
    {SvFgName::NAME_LOST_BOOK_SPRITE, SvFgName::NAME_LOST_BOOK_SPRITE, 1, "Netacho"}, // item::KIND_NETACHO
    {SvFgName::NAME_CHOCOLATE_HEART, SvFgName::NAME_CHOCOLATE_HEART, 1, "Chocolate"}, // item::KIND_CHOCOLATE
    {SvFgName::NAME_SCAVENGER_HUNT_LIST, SvFgName::NAME_SCAVENGER_HUNT_LIST, 1, "RentalList"}, // item::KIND_RENTAL_LIST
    {SvFgName::NAME_MAIL_SPRITE, SvFgName::NAME_MAIL_SPRITE, 1, "HandLetter"}, // item::KIND_HAND_LETTER
    {SvFgName::NAME_PRESENT_FOR_ANOTHER_VILLAGER_SPRITE, SvFgName::NAME_PRESENT_FOR_ANOTHER_VILLAGER_SPRITE, 1, "PresentBoxQuest"}, // item::KIND_PRESENT_BOX_QUEST
    {SvFgName::NAME_REDD_SOLD_OUT_SIGN, SvFgName::NAME_REDD_SOLD_OUT_SIGN, 1, "SoldOutTsunekichi"}, // item::KIND_SOLD_OUT_TSUNEKICHI
    {SvFgName::NAME_1X1_SHOPS_ITEM_HANGUP, SvFgName::NAME_1X2_SHOPS_ITEM_HANGUP, 2, "DummyWall"}, // item::KIND_DUMMY_WALL_2
    {SvFgName::NAME_REDDS_COOKIE, SvFgName::NAME_REDDS_COOKIE, 1, "FortuneTsunekichi"}, // item::KIND_FORTUNE_TSUNEKICHI
    {SvFgName::NAME_DUD_TICKET, SvFgName::NAME_POP_TICKET, 9, "PaperTsunekichi"}, // item::KIND_PAPER_TSUNEKICHI
    {SvFgName::NAME_1X1_MUSEUM_ITEM_PODIUM_FOSSILS, SvFgName::NAME_UNKNOWN_WALLPAPER, 4, "DummyFtr"}, // item::KIND_DUMMY_FTR_2
    {SvFgName::NAME_CLUB_TORTIMER_FORM_SPRITE, SvFgName::NAME_CLUB_TORTIMER_FORM_SPRITE, 1, "RandomTicket"}, // item::KIND_RANDOM_TICKET
    {SvFgName::NAME_GRACIE_DISPLAY_MANNEQUIN_1, SvFgName::NAME_GRACIE_DISPLAY_MANNEQUIN_2, 2, "MannequinGrace"}, // item::KIND_MANNEQUIN_GRACE
    {SvFgName::NAME_FLOWER_SEED_SPRITE, SvFgName::NAME_PALM_SAPLING_SPRITE, 4, "Plant"}, // item::KIND_PLANT
    {SvFgName::NAME_ONE_BALL_TEE_WALL, 0x36BA, 493, "TopsWall"}, // item::KIND_TOPS_WALL
    {SvFgName::NAME_FESTIVE_DRESS_WALL, SvFgName::NAME_FLOWER_FAIRY_DRESS_WALL, 107, "OnePieceWall"}, // item::KIND_ONE_PIECE_WALL
    {SvFgName::NAME_MAGIC_LAMP, SvFgName::NAME_MAGIC_LAMP, 1, "YutaroLamp"}, // item::KIND_YUTARO_LAMP
    {SvFgName::NAME_RETAIL_CUSTOMISE_GIANT_ITEM_SIGN, SvFgName::NAME_RETAIL_CUSTOMISE_GIANT_ITEM_BOX, 2, "RemakeLargeFtr"}, // item::KIND_REMAKE_LARGE_FTR
    {SvFgName::NAME_FRYING_PAN_3729, SvFgName::NAME_FRYING_PAN_3729, 1, "FryingPan"}, // item::KIND_FRYING_PAN
    {SvFgName::NAME_GOOD_LUCK_CHARM, SvFgName::NAME_GOOD_LUCK_CHARM, 1, "Amulet"}, // item::KIND_AMULET
    {SvFgName::NAME_IKADA_TROPHY, SvFgName::NAME_IKADA_TROPHY, 1, "Trophy"}, // item::KIND_TROPHY
    {0x22E0, 0x22E0, 1, "Smp"}, // item::KIND_SMP
};

// (for a kind from item::KIND_NUM on)
// 0x0087A184
const ItemNameRange s_NoItemKindInfo = {SvFgName::NAME_MII_MASK, SvFgName::NAME_IKADA_TROPHY, 0, NULL};

// 0x005360A8
const ItemNameRange* Func5360A8(u8 kind)
{
    return kind < item::KIND_NUM ? &s_ItemKindInfos[kind] : &s_NoItemKindInfo;
}

// 0x00749194
bool IsSeatFurniture(const item::ParamItemEntry* entry)
{
    const u8 kind = entry->ftr;
    if (kind >= AcFtr::FTR_KIND_NUM) {
        return false;
    }
    return kind == AcFtr::FTR_KIND_CHAIR_11 || kind == AcFtr::FTR_KIND_CHAIR_12 || kind == AcFtr::FTR_KIND_CHAIR_13 ||
           kind == AcFtr::FTR_KIND_CHAIR_14 || kind == AcFtr::FTR_KIND_CHAIR_15 || kind == AcFtr::FTR_KIND_CHAIR_16 ||
           kind == AcFtr::FTR_KIND_CHAIR_17 || kind == AcFtr::FTR_KIND_CHAIR_19 || kind == AcFtr::FTR_KIND_CHAIR_20 ||
           kind == AcFtr::FTR_KIND_CHAIR_21;
}

// (bit 0 of the byte 0x1D of the parameters)
// 0x00749260
bool Func749260(const item::ParamItemEntry* entry)
{
    return entry->unk_0x1B[2] & 1;
}

// (Func749394 and the type of Func7493C4 is at most 2)
// 0x00749310
bool Func749310(const item::ParamItemEntry* entry)
{
    return Func749394(entry) && Func7493C4(entry) <= 2;
}

// (Func749394 and the type of Func7493C4 is 2 or 3: it can carry items on top)
// 0x00749354
bool Func749354(const item::ParamItemEntry* entry)
{
    if (!Func749394(entry)) {
        return false;
    }
    const u8 type = Func7493C4(entry);
    return type == 2 || type == 3;
}

// (the furniture kind of the item is not FTR_KIND_DEFAULT)
// 0x00749394
bool Func749394(const item::ParamItemEntry* entry)
{
    const u8 kind = entry->ftr;
    if (kind >= AcFtr::FTR_KIND_NUM) {
        return false;
    }
    return kind != AcFtr::FTR_KIND_DEFAULT;
}

// (AcFtr::FtrType: the high four bits of ParamItemEntry::type, 0 for 6 or more)
// 0x007493C4
u8 Func7493C4(const item::ParamItemEntry* entry)
{
    const u32 type = entry->type >> 4;
    return type < 6 ? type : 0;
}

namespace item {
// 0x00536114 (name is ours)
const OutfitParam* GetOutfitParam(const SvFgName* item)
{
    const ParamItemEntry* entry = GetParamItemEntry(*item);
    if (entry == NULL) {
        return NULL;
    }
    u32 kind = entry->paramKind;
    if (kind >= PARAM_KIND_NUM) {
        kind = 0;
    }
    const OutfitParam* params = reinterpret_cast<const OutfitParam*>(g_OutfitParamFile.m_pData);
    if (params != NULL && kind < PARAM_KIND_NUM) {
        return &params[kind];
    }
    return NULL;
}
} // namespace item

namespace item {
// 0x00536854 (name after libgarden's item header)
const ParamItemEntry* GetParamItemEntry(const SvFgName& item)
{
    const s32 index = item.GetIndex();
    if (index >= 0) {
        const ParamItemEntry* entries = reinterpret_cast<const ParamItemEntry*>(g_ItemParamFile.m_pData);
        if (entries != NULL && static_cast<u32>(index) < PARAM_ITEM_NUM) {
            return &entries[index];
        }
    }
    return NULL;
}
} // namespace item

namespace item {
// 0x005368C0 (name is ours)
const KindParamEntry* GetKindParamEntry(const SvFgName& item)
{
    const ParamItemEntry* entry = GetParamItemEntry(item);
    if (entry == NULL) {
        return NULL;
    }
    u32 kind = entry->kind;
    if (kind >= KIND_NUM) {
        kind = 0;
    }
    const KindParamEntry* params = reinterpret_cast<const KindParamEntry*>(g_KindParamFile.m_pData);
    if (params != NULL && kind < KIND_NUM) {
        return &params[kind];
    }
    return NULL;
}
} // namespace item

namespace item {
// (armlink made the body a nop that falls into SvFgName::GetItemPrice)
// 0x003055C4 (name is ours)
s32 GetPrice(const SvFgName& item)
{
    return item.GetItemPrice();
}
} // namespace item

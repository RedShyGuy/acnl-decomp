#pragma once

#include "decomp.h"

class SvFgName;
namespace script {
class WordPtr;
} // namespace script

namespace item {
// the kind of an item (names and values after libgarden's item::Kind)
enum Kind : u8
{
    KIND_DEFAULT = 0,
    KIND_MII = 0,
    KIND_CLEAR_FTR = 1,
    KIND_MONEY = 2,
    KIND_DUMMY_WALL = 3,
    KIND_CARPET = 4,
    KIND_DUMMY_FTR = 5,
    KIND_TOPS = 6,
    KIND_ONE_PIECE_OUTFIT = 7,
    KIND_TOPS_WET_SUIT = 8,
    KIND_BOTTOMS = 9,
    KIND_SOCKS = 10,
    KIND_SHOES = 11,
    KIND_CAP = 12,
    KIND_ACCE = 13,
    KIND_AXE = 14,
    KIND_NET = 15,
    KIND_ROD = 16,
    KIND_SHOVEL = 17,
    KIND_SLINGSHOT = 18,
    KIND_WATERING_CAN = 19,
    KIND_HAMMER = 20,
    KIND_MEGAPHONE = 21,
    KIND_TIMER = 22,
    KIND_FIREWORK = 23,
    KIND_PUT_HANABI = 24,
    KIND_UMBRELLA = 25,
    KIND_CRACKER = 26,
    KIND_SOAP_BUBBLE = 27,
    KIND_BALLOON = 28,
    KIND_WINDMILL = 29,
    KIND_BEANS = 30,
    KIND_RICE_ROLL = 31,
    KIND_SOFT_CREAM = 32,
    KIND_CANDY_CANE = 33,
    KIND_GLOW_STICK = 34,
    KIND_BLOW_ROLL_ITEM = 35,
    KIND_INSECT = 36,
    KIND_FEATHER = 37,
    KIND_SNOW_CRYSTAL = 38,
    KIND_FISH = 39,
    KIND_DIVE_FISH = 40,
    KIND_PAPER = 41,
    KIND_MELODY_PAPER = 42,
    KIND_BEFORE_FOSSIL = 43,
    KIND_FOSSIL = 44,
    KIND_REMAKE_FOSSIL = 45,
    KIND_HANIWA = 46,             // gyroids (the English name in the game)
    KIND_MUSIC = 47,
    KIND_MUSIC_MISS = 48,
    KIND_MUSIC_WALL = 49,
    KIND_ORGEL = 50,
    KIND_FRUIT = 51,
    KIND_GOOD_FRUIT = 52,
    KIND_BAD_FRUIT = 53,
    KIND_SEED = 54,
    KIND_SEEDLING = 55,
    KIND_SEEDLING_BUSH = 56,
    KIND_KABU = 57,
    KIND_BAD_KABU = 58,
    KIND_SOLD_OUT = 59,
    KIND_SHELL = 60,
    KIND_DUST = 61,
    KIND_MUSHROOM = 62,
    KIND_MUSH_FTR = 63,
    KIND_FLOWER = 64,
    KIND_PITFALL_SEED = 65,
    KIND_ORE = 66,
    KIND_RUDE_ORE = 67,
    KIND_FOODSTUFF = 68,
    KIND_HONEYCOMB = 69,
    KIND_MANURE = 70,
    KIND_MY_DESIGN_TEXTURE = 71,
    KIND_MY_DESIGN_OBJECT = 72,
    KIND_WRAPPING_PAPER = 73,
    KIND_MEDICINE = 74,
    KIND_SIGNATURE_SISYO = 75,
    KIND_SIGNATURE_QUEST = 76,
    KIND_SIGNATURE_QUEST_DUST = 77,
    KIND_LOST_QUEST = 78,
    KIND_LOST_QUEST_DUST = 79,
    KIND_SANTA_SACK = 80,
    KIND_SANTA_SACK_DUST = 81,
    KIND_CANDY = 82,
    KIND_LOLLIPOP = 83,
    KIND_PICTURE = 84,
    KIND_FAKE_PICTURE = 85,
    KIND_PICTURE_WALL = 86,
    KIND_FAKE_PICTURE_WALL = 87,
    KIND_SCULPTURE = 88,
    KIND_FAKE_SCULPTURE = 89,
    KIND_FORTUNE_COOKIE = 90,
    KIND_PAPER_FORTUNE = 91,
    KIND_BADGE = 92,
    KIND_HOUSE_POST = 93,
    KIND_HOUSE_CIRCLE_DOOR = 94,
    KIND_HOUSE_RECTANGLE_DOOR = 95,
    KIND_HOUSE_ROOF = 96,
    KIND_HOUSE_FENCE = 97,
    KIND_HOUSE_WALL = 98,
    KIND_HOUSE_MAT = 99,
    KIND_HOUSE_MODEL = 100,
    KIND_FISH_EGG = 101,
    KIND_DIVE_FISH_EGG = 102,
    KIND_BURY_EGG = 103,
    KIND_TREE_EGG = 104,
    KIND_ROCK_EGG = 105,
    KIND_BALLOON_EGG = 106,
    KIND_PRIZE_TICKET = 107,
    KIND_BIG_PRIZE_TICKET = 108,
    KIND_PRESENT_BOX = 109,
    KIND_MAP = 110,
    KIND_DUMMY_TROPHY = 111,
    KIND_PUT_HANABI_AFTER = 112,
    KIND_COFFEE_BEANS = 113,
    KIND_COIN_CHOCO = 114,
    KIND_COFFEE = 115,
    KIND_SPARKLING_SODA = 116,
    KIND_MT_FRUIT = 117,
    KIND_GOOD_MT_FRUIT = 118,
    KIND_CARDBOARD = 119,
    KIND_BINGO_CARD = 120,
    KIND_BINGO_CARD_DUST = 121,
    KIND_TIME_CAPSULE = 122,
    KIND_MANNEQUIN = 123,
    KIND_SOLD_OUT_RECYCLE = 124,
    KIND_SO_PA_CA = 125,
    KIND_DUMMY_LOCKER = 126,
    KIND_CAN_SIT_CHAIR_IN_ALL_STAGE = 127,
    KIND_TOUR_FLOWER_DUMMY = 128,
    KIND_TOWEL = 129,
    KIND_TOPS_DEFAULT = 130,
    KIND_BOTTOMS_DEFAULT = 131,
    KIND_BROMIDE = 132,
    KIND_SOLD_OUT_WALL = 133,
    KIND_NETACHO = 134,
    KIND_CHOCOLATE = 135,
    KIND_RENTAL_LIST = 136,
    KIND_HAND_LETTER = 137,
    KIND_PRESENT_BOX_QUEST = 138,
    KIND_SOLD_OUT_TSUNEKICHI = 139,
    KIND_DUMMY_WALL_2 = 140,
    KIND_FORTUNE_TSUNEKICHI = 141,
    KIND_PAPER_TSUNEKICHI = 142,
    KIND_DUMMY_FTR_2 = 143,
    KIND_RANDOM_TICKET = 144,
    KIND_MANNEQUIN_GRACE = 145,
    KIND_PLANT = 146,
    KIND_TOPS_WALL = 147,
    KIND_ONE_PIECE_WALL = 148,
    KIND_YUTARO_LAMP = 149,
    KIND_REMAKE_LARGE_FTR = 150,
    KIND_FRYING_PAN = 151,
    KIND_AMULET = 152,
    KIND_TROPHY = 153,
    KIND_SMP = 154,
    KIND_END = 155,
};

// the parameters of an item (layout and names after libgarden's item::ParamItemEntry)
// The model of an item on the field (ParamItemEntry::modelID; the index of fgobj::s_ModelInfos). libgarden names DEFAULT,
// APPLE, ORANGE and COUNT; the other enumerators are ours, after the names of the models in fgobj::s_ModelInfos (only those
// the decompiled code uses).
enum ModelID : u8
{
    MODEL_ID_DEFAULT = 0,
    MODEL_ID_APPLE = 1,
    MODEL_ID_ORANGE = 2,
    MODEL_ID_LEAF_R = 8,            // fg_leaf_R
    MODEL_ID_LEAF_M = 9,            // fg_leaf_R_out / fg_leaf_M
    MODEL_ID_MONEYBAG = 44,         // fg_moneybag
    MODEL_ID_COIN = 45,             // fg_coin
    MODEL_ID_CAN = 47,              // fg_can
    MODEL_ID_4LEAF_CLOVER = 163,    // fg_4leaf_clover_out / fg_leaf
    MODEL_ID_COUNT = 0xAA,
};

struct ParamItemEntry
{
    u16 iconID;                 // 0x00
    u16 price;                  // 0x02
    u8 roomOrientation[2];      // 0x04
    u16 remakeIndex;            // 0x06 the entry of the item in Ftr/Remake/Param/Remake.bin (ftr::GetRemakeParam; name is ours)
    u16 ftrSoundKind;           // 0x08 the sound of the furniture (SoundObjFurniture::Kind; 0x0069075C; name is ours)
    u8 kind;                    // 0x0A Kind
    u8 modelID;                 // 0x0B
    u8 series;                  // 0x0C the furniture series (below SERIES_NUM: 0 Exotic, 1 Ranch, ..., 14 Mush, after
                                //      the items in romfs Item/Param/Item.bin; GetSeriesOfEntry; name is ours)
    u8 group;                   // 0x0D Group: the group of the item for the random item sets (name is ours)
    s8 priceMultiplier;         // 0x0E
    u8 paramKind;               // 0x0F ParamKind (read through GetItemParamKind)
    u8 unk_0x10;                // 0x10
    u8 ftr;                     // 0x11
    u8 unk_0x12[5];             // 0x12 (0x14: the high four bits are the footsteps of shoes, GetShoesFootstep;
                                //      0x15/0x16: values of SvFgNameSet, see there)
    u8 shape;                   // 0x17 the shape of the furniture (low 4 bits; BsFtrMgr::FindPlace; name is ours);
                                //      high 4 bits: a category 1..12 (SvFgNameSet::AddOfCategory)
    u8 unk_0x18;                // 0x18 (high 4 bits: a color below 15, SvFgNameSet::KeepColor)
    u8 type;                    // 0x19
    u8 inventoryActionFlags;    // 0x1A (low 2 bits: the sex of clothes, SvFgNameSet::AddOfClothesSex)
    u8 unk_0x1B[3];             // 0x1B ([0] bit 0: an item only for Japan, see SvFgNameSet; [0] high two bits: the
                                //      room of the museum gallery, GetMuseumRoomOfItem; [2] bit 0: Func749260; the
                                //      other bits by the users of unk_0x1B; kept as bytes, the code tests masks)
};
ASSERT_SIZE(ParamItemEntry, 0x1E);

// The groups of the items for the random item sets (ParamItemEntry::group; SetupFgNameSet and SvFgNameSet::AddOfKind take them).
// The game has no names for them: the enumerators are ours, after the items of the group in romfs Item/Param/Item.bin;
// only the groups that the decompiled code uses are listed so far.
enum Group : u8 {
    // (1..8 are no groups: SvFgNameSet::AddOfKind reads them as SvFgNameSet::PICK_*)
    GROUP_FEATURED_FURNITURE = 9,                // covered wagon, moon, garden gnome, king, queen, ... (the featured item
                                                 // of the Nooklings)
    GROUP_CLOTHES = 10,                          // tops, one-piece outfits and bottoms (one-ball tee, two-ball tee, ...)
    GROUP_GYROIDS = 12,                          // the gyroids (mega clankoid .. mini rustoid; buried after rain,
                                                 // BuryRandomGroupItem)
    // the four groups of walls, carpets and furniture that each town ranks (SvTownDataUnkEE28; the item sets pick
    // from them by shares of 55, 30, 13 and 2 percent, SvFgNameSet::Pick)
    GROUP_TOWN_0 = 20,
    GROUP_TOWN_1 = 21,
    GROUP_TOWN_2 = 22,
    GROUP_TOWN_3 = 23,
    GROUP_SHELLS = 24,                           // the shells of the beach (pearl oyster .. oyster shell, coral, sand
                                                 // dollar; PlaceShell)
    GROUP_STATIONERY = 25,                       // the mail papers
    GROUP_MELODY_PAPER = 26,
    GROUP_MEDICINE = 27,
    GROUP_UNKNOWN_28 = 28, // (with GROUP_FEATURED_FURNITURE in PickInteriorItemForHistory)
    GROUP_WRAPPING_PAPER = 29,
    GROUP_PARTY_POPPER_AND_GLOW_WANDS = 30,
    GROUP_BEANS_AND_GOOD_LUCK_ROLL = 31,
    GROUP_CANDY = 32,
    GROUP_FORTUNE_COOKIE = 34,
    GROUP_JINGLE_SERIES = 35,
    GROUP_SPOOKY_SERIES = 36,
    GROUP_HARVEST_SERIES = 37,
    GROUP_HINANINGYO_AND_BLOSSOM_LANTERN = 38,
    GROUP_CARP_BANNER = 39,
    GROUP_KICKS = 40,                            // the shoes and socks of Kicks (UpdateKicksStock; crocheted tights,
                                                 // black stockings, ..., blue sneakers, purple pumps, ...)
    GROUP_FLOWER_BAGS = 41,                      // the bags of the first flower colors (red/white/yellow tulip bag, ...)
    GROUP_NET_ROD_SHOVEL = 42,                   // net, fishing rod, shovel
    GROUP_SLINGSHOT_MEGAPHONE_TIMER = 43,        // slingshot, megaphone, timer
    GROUP_AXE_AND_WATERING_CAN = 44,             // axe, watering can (sold by Leif, Func10B20C)
    GROUP_UNKNOWN_45 = 45,                       // most umbrellas and many hats and accessories (213 items; the lost and
                                                 // found picks its umbrellas from it)
    GROUP_MUSEUM_SHOP = 48,                      // the furniture of the museum shop (Func10ACB4; display stand, glass
                                                 // display case, museum chair, arrow sign, rope partition, ...)
    GROUP_ART = 49,                              // the real paintings and statues (Redd, Func10A4B4)
    GROUP_FAKE_ART = 50,                         // the fake paintings and statues (Redd, Func10A4B4)
    GROUP_WALL_FURNITURE = 51,                   // wall shelves, wall clocks, wall lamps, ...
    GROUP_SAHARAH = 54,                          // the wallpapers and carpets of Saharah (Western Vista, Lunar
                                                 // Horizon, ..., Western Desert, Lunar Surface, ...)
    GROUP_SNOWMAN_SERIES = 62,                   // the snowman series (snowman wall, carpet, head, bed, ...)
    GROUP_NEW_YEARS_HATS = 63,                   // the hats of the New Year
    GROUP_KK_SONGS_1 = 64,                       // K.K. March, K.K. Samba, K.K. Calypso, ...
    GROUP_KK_SONGS_2 = 65,                       // K.K. Tango, Lucky K.K., K.K. Steppe, ...
    GROUP_KK_SONGS_3 = 66,                       // K.K. Swing, K.K. Jazz, K.K. Fusion, ...
    GROUP_KK_SONGS_4 = 67,                       // K.K. Chorale, K.K. Waltz, K.K. Etude, ...
    GROUP_KK_SONGS_5 = 68,                       // K.K. Folk, K.K. Gumbo, The K. Funk, ...
    GROUP_FLOWERS = 74,                          // red, white, yellow tulips/pansies/cosmos/..., the first colors
    // the house parts of Nook's Homes (Func10B540; one group per item::Kind of the parts)
    GROUP_NOOKS_HOMES_POSTS = 75,                // red mailbox, metal mailbox, ...
    GROUP_NOOKS_HOMES_RECTANGLE_DOORS = 76,      // basic door, fish door, astro door, ...
    GROUP_NOOKS_HOMES_CIRCLE_DOORS = 77,         // arched circle door, arched fish door, ...
    GROUP_NOOKS_HOMES_ROOFS = 78,                // red roof, green tile roof, ...
    GROUP_NOOKS_HOMES_FENCES = 79,               // rope fence, picket fence, hedge, ...
    GROUP_NOOKS_HOMES_WALLS = 80,                // brick exterior, exotic exterior, ...
    GROUP_NOOKS_HOMES_MATS = 81,                 // colorful gravel, stone pavement, ...
    GROUP_NOOKS_HOMES_MODELS = 82,               // mansion, zen castle, castle, modern house
    // the items of Gracie's shop by the season of the month (UpdateGracieStock): the series of the season with its
    // walls, carpets and clothes; the group of the season + 5 is one more furniture item
    GROUP_GRACIE_SPRING = 83,                    // princess wall, princess carpet, ... (March to May)
    GROUP_GRACIE_SUMMER = 84,                    // Gracie wallpaper, Gracie carpet, ... (June to August)
    GROUP_GRACIE_AUTUMN = 85,                    // sweets wall, sweets floor, ... (September to November)
    GROUP_GRACIE_WINTER = 86,                    // gorgeous wall, gorgeous floor, ... (December to February)
    GROUP_CARD_SERIES = 87,                      // the card series (card wall, card carpet, card bed, ...), wedding
                                                 // cake, ringmaster coats, party dresses, elegant umbrella, ...
    GROUP_PRINCESS_CLOCK = 88,                   // (GROUP_GRACIE_SPRING + 5)
    GROUP_GRACIE_WALL_CLOCK = 89,                // (GROUP_GRACIE_SUMMER + 5)
    GROUP_SWEETS_LAMP = 90,                      // (GROUP_GRACIE_AUTUMN + 5)
    GROUP_GORGEOUS_WALL_CLOCK = 91,              // (GROUP_GRACIE_WINTER + 5)
    GROUP_CARD_WALL_CLOCK = 92,                  // (Gracie's shop, UpdateGracieStock)
    // the items of the island shop (Func20D450): the first place gets one furniture item, the other three places the
    // other items; the rare groups with 10 percent, the extra groups with 20 percent when the second argument is set
    GROUP_ISLAND_SHOP_RARE_ITEMS = 93,           // cabana wall, tropical vista, kappa costume, silver axe, toy hammer, ...
    GROUP_ISLAND_SHOP_ITEMS = 94,                // hibiscus shoots, mermaid wall, aloha tees, wet suits, hats, ...
    GROUP_ISLAND_SHOP_EXTRA_ITEMS = 95,          // muumuu, wet suits, hibiscus hairpin
    GROUP_ISLAND_SHOP_RARE_FURNITURE = 96,       // beach chair, beach table, treasure chest, kitchen island, sanshin
    GROUP_ISLAND_SHOP_FURNITURE = 97,            // the cabana and mermaid series, wave breaker, Diver Dan, life ring, ...
    GROUP_ISLAND_SHOP_EXTRA_FURNITURE = 98,      // ukulele, box of chocolates, bottled ship, sand castle, ...
    // the flowers to pick of the Gardening Tour (KIND_TOUR_FLOWER_DUMMY; TourData::Params::SetupFlowerPicking)
    GROUP_TOUR_FLOWER_COLORS = 111,              // red, white, yellow flowers
    GROUP_TOUR_FLOWER_SPECIES = 112,             // tulips, pansies, cosmos, roses
    // the groups of the happy item bonus (hha::GetHappyKind)
    GROUP_VILLAGER_PICTURES = 114,               // the pictures of the villagers
    GROUP_HALLOWEEN_MASKS = 115,
    GROUP_BUTTERFLIES = 117,                     // common, yellow and tiger butterfly
    GROUP_CICADAS = 118,
    GROUP_RED_DRAGONFLY = 119,
    GROUP_MOLE_CRICKET_BAGWORM_DUNG_BEETLE = 120,
    GROUP_LOACH = 121,
    GROUP_SNAKEHEAD_SWEETFISH_NAPOLEONFISH = 122,
    GROUP_SALMON = 123,                          // salmon, king salmon
    GROUP_BITTERLING_TO_TUNA = 124,              // bitterling, pond smelt, sea butterfly, football fish, tuna
    GROUP_BIRTHDAY_ITEMS = 125,
    GROUP_FEATHERS = 127,
    GROUP_PIC_OF_BLANCA = 128,
    GROUP_PINK_CARNATIONS = 129,
    GROUP_RED_CARNATIONS = 130,
    GROUP_FIREWORKS = 131,                       // sparkler, roman candle, fountain firework
    GROUP_MUSHROOMS = 132,
    GROUP_SANTA_OUTFIT = 133,
    GROUP_CHOCOLATE_HEART = 170,
    GROUP_BUSH_SHOOTS = 173,                     // holly, azalea, hydrangea and sweet olive shoots (sold by Leif,
                                                 // Func10B20C)
    GROUP_KK_SONGS_6 = 155,                      // K.K. Groove, Bubblegum K.K., K.K. Disco
    GROUP_KK_SONGS_7 = 156,                      // K.K. Adventure, K.K. Bazaar, K.K. Jongara, K.K. Flamenco
    GROUP_KK_SONGS_8 = 157,                      // K.K. Moody, K.K. Synth
    GROUP_KK_SONGS_9 = 158,                      // K.K. Milonga
    GROUP_KK_SONGS_10 = 159,                     // Space K.K., K.K. Oasis
    GROUP_HAPPY_HOME_DESIGNER = 178,             // the furniture of the Happy Home Designer tab of the furniture
                                                 // catalog (FtrList takumi; massive cake, candy house, UFO, ...)
    GROUP_CAMPGROUND = 180,                      // the furniture of the shop of the campground (UpdateCampgroundDay;
                                                 // wooden bucket, coconut juice, ramen cup, firewood, ...)
};
// the number of groups (the code clamps larger values to 0)
const u32 GROUP_NUM = 185;
// the categories of the furniture (the low four bits of ParamItemEntry::type; larger values count as 0; the category
// rule of the Happy Home Academy, hha::EvaluateCategories; names are ours, after the items)
enum FtrCategory : u8 {
    FTR_CATEGORY_SEATS = 0,
    FTR_CATEGORY_DRESSERS = 1,
    FTR_CATEGORY_WARDROBES = 2,
    FTR_CATEGORY_TABLES = 3,
    FTR_CATEGORY_BEDS = 4,
    FTR_CATEGORY_INSTRUMENTS = 5,
    FTR_CATEGORY_PAINTINGS = 6,
    FTR_CATEGORY_MODELS = 7,
    FTR_CATEGORY_PLANTS = 8,
    FTR_CATEGORY_DOLLS = 9,
    FTR_CATEGORY_CLOCKS = 10,
    FTR_CATEGORY_STEREOS = 11,
    FTR_CATEGORY_LAMPS = 12,
    FTR_CATEGORY_OTHERS = 13,
    FTR_CATEGORY_NUM = 14,
};
// the number of furniture series (ParamItemEntry::series; larger values count as 0)
const u32 SERIES_NUM = 103;
// furniture series (ParamItemEntry::series; names after the items, only the ones the decompiled code uses)
enum Series : u8 {
    SERIES_EXOTIC = 0,
    SERIES_RANCH = 1,
    SERIES_CLASSIC = 2,
    SERIES_MUSH = 14,     // the mush series with the forest wall and the forest floor
};
// the sex of clothes (the low two bits of ParamItemEntry::inventoryActionFlags; names after the items: 0 female
// (FEMALE_VEST_UNUSED, daisy tee, ...), 1 male (MALE_VEST_UNUSED, skull tee, ...), 2 all other items)
enum ClothesSex : u8 {
    CLOTHES_SEX_FEMALE = 0,
    CLOTHES_SEX_MALE = 1,
    CLOTHES_SEX_ANY = 2,
};

// The kinds of the items within their item kind: byte 0x0F of the item parameters (ParamItemEntry::paramKind;
// GetItemParamKind 0x00311840 returns 0 for values from PARAM_KIND_NUM on). One value set for all items: the
// enumerators are ours, after the items of a value in romfs Item/Param/Item.bin and the code that tests them (the tools
// after ToolBank, the animations of HumanAnimName in brackets).
enum ParamKind : u8
{
    PARAM_KIND_NONE = 0,
    PARAM_KIND_ACCESSORY = 1,          // glasses, frames, mustaches ... (the accessories PlayerAcceBank loads)
    PARAM_KIND_AXE = 2,                // the axes (a visibility animation: the damage of the axe, GetVisibilityFrame)
    PARAM_KIND_FISHING_ROD = 3,        // the fishing rods (TF_POLE_*; model 1 of the file is the float)
    PARAM_KIND_NET = 4,                // the nets (TF_NET_*)
    PARAM_KIND_SHOVEL = 5,             // the shovels (TF_NPC_SCOOP_*)
    PARAM_KIND_WATERING_CAN = 6,       // the watering cans
    PARAM_KIND_DANDELION_PUFFS = 7,    // (TF_DANDELION_*)
    PARAM_KIND_UMBRELLA = 8,           // the umbrellas and parasols (TF_UMB_*)
    PARAM_KIND_TOY_HAMMER = 9,         // (TS_HUMMER_*)
    PARAM_KIND_SLINGSHOT = 10,         // the slingshots (TF_SLING_*; three more models: the shots)
    PARAM_KIND_SPARKLER = 11,          // sparkler, roman candle (TF_FIRE_*)
    PARAM_KIND_PARTY_POPPER = 12,
    PARAM_KIND_BUBBLE_WAND = 13,
    PARAM_KIND_BALLOON = 14,           // the balloons (a BalloonString)
    PARAM_KIND_MEGAPHONE = 15,         // (TF_MEGAPHONE_*)
    PARAM_KIND_DRINK = 16,             // coffee, fizzy apple juice (TS_TAKEOUTCOFFEE_*)
    PARAM_KIND_PINWHEEL = 17,          // the pinwheels (TF_WINDMILL_*; bone 1 turns, a material frame per color)
    PARAM_KIND_BEANS = 18,
    PARAM_KIND_ICE_CREAM = 19,         // good-luck roll, soft serves, ice creams
    PARAM_KIND_TWEETER = 20,           // (TF_BLOWOUTS_*)
    PARAM_KIND_BAG = 21,               // Santa bag, mystery bag (TS_SANTA_BAG_*)
    PARAM_KIND_WAND = 22,              // the glow wands, flower fairy wand, Kiki and Lala wand
    PARAM_KIND_FRYING_PAN = 23,        // (TF_SKILLET_*)
    // the dresses and the tops in three variants each, after the items long sleeves (coats, uniforms, shirts), short
    // sleeves (party dresses, tees) and sleeveless (tank dresses, tanks; the player sneezes in them in the snow)
    PARAM_KIND_DRESS_LONG_SLEEVES = 24,
    PARAM_KIND_DRESS_SHORT_SLEEVES = 25,
    PARAM_KIND_DRESS_SLEEVELESS = 26,
    PARAM_KIND_TOPS_LONG_SLEEVES = 27,
    PARAM_KIND_TOPS_SHORT_SLEEVES = 28,
    PARAM_KIND_TOPS_SLEEVELESS = 29,
    PARAM_KIND_WET_SUIT = 30,          // the wet suits (they take off the bottoms; no Pro Design tops over them)
    PARAM_KIND_MY_DESIGN_TOPS = 31,    // the custom design tops
    PARAM_KIND_PANTS = 32,             // the long pants
    PARAM_KIND_SHORTS = 33,
    PARAM_KIND_SKIRT = 34,
    PARAM_KIND_SHOES_LOW = 35,         // sneakers, pumps, sandals
    PARAM_KIND_SHOES_ANKLE = 36,       // ankle-high shoes and boots (high-tops, hiking boots)
    PARAM_KIND_SHOES_HIGH = 37,        // high boots (Santa boots, rain boots)
    PARAM_KIND_TIGHTS = 38,            // tights, stockings, leggings
    PARAM_KIND_SOCKS = 39,
    PARAM_KIND_ANKLE_SOCKS = 40,
    // the headwear (the head model of PlayerHeadBank after it)
    PARAM_KIND_HEADWEAR_MODEL_B = 41,  // caps and hats: the variant b of the head model
    PARAM_KIND_HEADWEAR_ORNAMENT = 42, // feathers, ribbons, bows (the normal head model)
    PARAM_KIND_HEADWEAR_NO_HEAD = 43,  // head masks (diving mask, pumpkin heads): no head model
    PARAM_KIND_HEADWEAR_BALD_EAR_0 = 44, // warbonnet, wigs: the bald head model with ears
    PARAM_KIND_HEADWEAR_BALD_EAR_1 = 45, // Roman helmet, Toad hat, veils: the bald head model with ears
    PARAM_KIND_HEADWEAR_BALD_0 = 46,   // knit caps, hoods, wigs: the bald head model
    PARAM_KIND_HEADWEAR_BALD_1 = 47,   // helmets, ski mask: the bald head model
    PARAM_KIND_HEADWEAR_UNKNOWN_48 = 48, // ogre masks, Majora's Mask, birthday shades (the normal head model)
    PARAM_KIND_NUM = 50,
};

// The part of the outfit an item is worn as (the high four bits of byte 0x0D of the entry of its ParamKind in romfs
// Item/Param/Outfit.bin; GetItemClothesPart returns CLOTHES_PART_NONE from CLOTHES_PART_NUM on; names are ours)
enum ClothesPart : u8
{
    CLOTHES_PART_NONE = 0,
    CLOTHES_PART_HAT = 1,       // PARAM_KIND_HEADWEAR_*
    CLOTHES_PART_ACCESSORY = 2, // PARAM_KIND_ACCESSORY
    CLOTHES_PART_TOPS = 3,      // the dresses, tops, wet suits and custom design tops
    CLOTHES_PART_BOTTOMS = 4,   // pants, shorts, skirts
    CLOTHES_PART_SOCKS = 5,     // tights, socks, ankle socks
    CLOTHES_PART_SHOES = 6,
    CLOTHES_PART_TOOL = 7,      // the tools (held in the hand)
    CLOTHES_PART_NUM = 8,
};

// The entry of an item::ParamKind in romfs Item/Param/Outfit.bin (50 entries of 14 bytes; names are ours)
struct OutfitParam
{
    u16 toolAnim;   // 0x0 the tool animation of the players (Func6E61CC)
    u16 unk_0x2;
    char modelName[9]; // 0x4 the model name of the clothes ("onpL", "shtH_nml", "pntL", "Common" ...), empty for the rest
    u8 flags : 4;   // 0xD bit 2: ToolBank::HasKindFlag (rods and nets)
    u8 part : 4;    // 0xD item::ClothesPart (GetItemClothesPart, AcPlayer::CanKeepHeldItemAt)
};
ASSERT_SIZE(OutfitParam, 0xE);

// the parameters of a kind of item (names are ours)
struct KindParamEntry
{
    u8 unk_0x0;
    u8 flags1;  // 0x1 bit 4: the item may be in the inventory (SvFgName::CanBeInInventory)
    u8 flags2;  // 0x2 bit 7: the item goes into the inventory as a letter (SvPlayerInventory::SetItem)
};
ASSERT_SIZE(KindParamEntry, 0x3);

// the parameters of a field object (names are ours; only the kind is known)
struct ParamFgEntry
{
    s16 unk_0x0;    // 0x0 the field object that stays after a shake or cut (fgobj::PlaceSwing; 254 and more: the empty one)
    u16 unk_0x2;    // 0x2 for the fruit trees the name of their fruit (SvFgName::GrowFruit)
    s16 nextFg;     // 0x4 the field object it becomes when a flower wilts / a wilted flower revives (254 and more: the
                    //     empty one; dFieldGrowthThumb.cpp; name is ours)
    u8 unk_0x6[2];
    u16 unk_0x8;    // 0x8 an item name (SvFgName::Func76A2FC; NAME_EMPTY or a fruit for the trees)
    u8 fgKind;      // 0xA SvFgName::FgKind
    u8 unk_0xB;
    u8 fgModel;     // 0xC the index of the model of the field object in the table of the fgobj::Proc (fgobj::FgModel)
    s8 size;        // 0xD the size of trees and bushes (tables of fgobj::ObjectSwing by it; cutting needs 3, a bush is 1 or 2)
    s8 wiltChance;  // 0xE the chance in percent per day that a flower wilts (into nextFg; name is ours)
    u8 unk_0xF;     // 0xF bit 2: drawn with the texture setting 1 (fgobj::ObjectBase::InitializeDrawFunc)
};
ASSERT_SIZE(ParamFgEntry, 0x10);

// (the original calls it out of line, also in its own file)
DECOMP_NOINLINE const ParamItemEntry* GetParamItemEntry(const SvFgName& item); // 0x00536854 (name after libgarden's item header)
// the entry of the kind of the item (NULL if it has none)
const KindParamEntry* GetKindParamEntry(const SvFgName& item); // 0x005368C0 (name is ours)
// the entry of the item::ParamKind of the item in Item/Param/Outfit.bin (NULL: no parameters, a kind from PARAM_KIND_NUM
// on or the file is not loaded)
const OutfitParam* GetOutfitParam(const SvFgName* item); // 0x00536114 (name is ours)
// the model name of the outfit parameters (terminated in place; NULL: no parameters or an empty name; copy in the
// common area; name is ours)
const char* GetOutfitModelName(const SvFgName* item); // 0x0076C9A0
// the entry of a field object (the names up to 0xFD)
const ParamFgEntry* GetParamFgEntry(const SvFgName& item); // 0x002FCFB4 (name is ours)
// the index of the field object (the 254 field objects; -1 for other items; a copy of an inline function; name is ours)
DECOMP_NOINLINE s32 GetFgIndex(const SvFgName& item); // 0x0076A3B8
// the number of field objects (entries of Fg/Param/Fg.bin; name is ours)
const u32 FG_NUM = 254;
void GetName(script::WordPtr* out, const SvFgName& item, void* myDesign); // 0x0056E93C (name after libgarden's item header)
// whether the item is of KIND_MONEY
bool IsMoney(const SvFgName& item); // 0x002FE6CC (name is ours)
// the price of the item (ParamItemEntry::price times priceMultiplier, with special cases for fruit)
s32 GetPrice(const SvFgName& item); // 0x003055C4 (name is ours)
// the offset of the icon of an item of KIND_AXE (0 for other kinds)
f32 GetIconOffset(const SvFgName& item); // 0x006BFCDC (name is ours)
// the index of the item among the items of its kind (-1: no item; not decompiled yet)
s32 GetIndex(const SvFgName& item); // 0x002FF76C (name after libgarden's item header)
// the id of a creature in the list of the insects and fish (insects, fish, dive fish, and the kinds counted with them;
// 0: other kinds)
u32 ToInsectFishID(const SvFgName& item); // 0x006D9BA8 | libgarden
// the kind of the footsteps of shoes (0..2; 0 for an item without an entry)
u32 GetShoesFootstep(const SvFgName& shoes); // 0x0076B9F8 (name is ours)
// the price of an item entry (price times priceMultiplier; a copy in the shared code; name is ours)
s32 GetPriceOfEntry(const ParamItemEntry* entry); // 0x007493B4
// the furniture series of an item entry (0 for values from SERIES_NUM on; a copy in the shared code; name is ours)
u32 GetSeriesOfEntry(const ParamItemEntry* entry); // 0x007493DC
} // namespace item

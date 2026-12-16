// The place functions of the insects by item::InsectId (the functions of the classes in the modules point to the
// unresolved-import stub 0x007B2C88 in the binary until the module is loaded; the last entry is for
// INSECT_ID_INVALID)
#include "Ac/dAcInsectCommon.h"
#include "Ac/dAcInsectFieldBase.h"
#include "Bs/dBsInsectFieldMgrExtern.h"
#include "Ac/dAcIsFdAnt.h"
#include "Ac/dAcIsFdBeetle.h"
#include "Ac/dAcIsFdButterfly.h"
#include "Ac/dAcIsFdCastOffSkin.h"
#include "Ac/dAcIsFdCicada.h"
#include "Ac/dAcIsFdDragonfly.h"
#include "Ac/dAcIsFdFeather.h"
#include "Ac/dAcIsFdFirefly.h"
#include "Ac/dAcIsFdFlea.h"
#include "Ac/dAcIsFdFlower.h"
#include "Ac/dAcIsFdFly.h"
#include "Ac/dAcIsFdHermitCrab.h"
#include "Ac/dAcIsFdHoneyBee.h"
#include "Ac/dAcIsFdHornet.h"
#include "Ac/dAcIsFdLeaf.h"
#include "Ac/dAcIsFdLocust.h"
#include "Ac/dAcIsFdMoleCricket.h"
#include "Ac/dAcIsFdMosquito.h"
#include "Ac/dAcIsFdMoth.h"
#include "Ac/dAcIsFdPillBug.h"
#include "Ac/dAcIsFdScorpion.h"
#include "Ac/dAcIsFdSeaSlater.h"
#include "Ac/dAcIsFdSnowCrystal.h"
#include "Ac/dAcIsFdSpider.h"
#include "Ac/dAcIsFdStump.h"
#include "Ac/dAcIsFdTigerBeetle.h"
#include "Ac/dAcIsFdTumblebug.h"
#include "Ac/dAcIsFdWaterBeetle.h"
#include "Ac/dAcIsFdWaterStrider.h"
#include "Ac/dAcIsMuAnt.h"
#include "Ac/dAcIsMuBeetle.h"
#include "Ac/dAcIsMuButterfly.h"
#include "Ac/dAcIsMuCastOffSkin.h"
#include "Ac/dAcIsMuCicada.h"
#include "Ac/dAcIsMuDragonfly.h"
#include "Ac/dAcIsMuFeather.h"
#include "Ac/dAcIsMuFirefly.h"
#include "Ac/dAcIsMuFlea.h"
#include "Ac/dAcIsMuFlower.h"
#include "Ac/dAcIsMuFly.h"
#include "Ac/dAcIsMuHermitCrab.h"
#include "Ac/dAcIsMuHoneyBee.h"
#include "Ac/dAcIsMuHornet.h"
#include "Ac/dAcIsMuLeaf.h"
#include "Ac/dAcIsMuLocust.h"
#include "Ac/dAcIsMuMoleCricket.h"
#include "Ac/dAcIsMuMosquito.h"
#include "Ac/dAcIsMuMoth.h"
#include "Ac/dAcIsMuPillBug.h"
#include "Ac/dAcIsMuScorpion.h"
#include "Ac/dAcIsMuSeaSlater.h"
#include "Ac/dAcIsMuSnowCrystal.h"
#include "Ac/dAcIsMuSpider.h"
#include "Ac/dAcIsMuStump.h"
#include "Ac/dAcIsMuTigerBeetle.h"
#include "Ac/dAcIsMuTumblebug.h"
#include "Ac/dAcIsMuWaterBeetle.h"
#include "Ac/dAcIsMuWaterStrider.h"

// 0x008694A0
InsectPlaceFunc* const g_InsectPlaceFuncs[item::INSECT_ID_NUM + 1] = {
    &AcIsFdButterfly::Place, // item::INSECT_ID_COMMON_BUTTERFLY
    &AcIsFdButterfly::Place, // item::INSECT_ID_YELLOW_BUTTERFLY
    &AcIsFdButterfly::Place, // item::INSECT_ID_TIGER_BUTTERFLY
    &AcIsFdButterfly::Place, // item::INSECT_ID_PEACOCK_BUTTERFLY
    &AcIsFdButterfly::Place, // item::INSECT_ID_MONARCH_BUTTERFLY
    &AcIsFdButterfly::Place, // item::INSECT_ID_EMPEROR_BUTTERFLY
    &AcIsFdButterfly::Place, // item::INSECT_ID_AGRIAS_BUTTERFLY
    &AcIsFdButterfly::Place, // item::INSECT_ID_RAJA_B_BUTTERFLY
    &AcIsFdButterfly::Place, // item::INSECT_ID_BIRDWING_BUTTERFLY
    &AcIsFdMoth::Place, // item::INSECT_ID_MOTH
    &AcIsFdBeetle::Place, // item::INSECT_ID_OAK_SILK_MOTH
    &AcIsFdHoneyBee::Place, // item::INSECT_ID_HONEYBEE
    &AcIsFdHornet::Place, // item::INSECT_ID_BEE
    &AcIsFdLocust::Place, // item::INSECT_ID_LONG_LOCUST
    &AcIsFdLocust::Place, // item::INSECT_ID_MIGRATORY_LOCUST
    &AcIsFdLocust::Place, // item::INSECT_ID_RICE_GRASSHOPPER
    &AcIsFdFlower::Place, // item::INSECT_ID_MANTIS
    &AcIsFdFlower::Place, // item::INSECT_ID_ORCHID_MANTIS
    &AcIsFdCicada::Place, // item::INSECT_ID_BROWN_CICADA
    &AcIsFdCicada::Place, // item::INSECT_ID_ROBUST_CICADA
    &AcIsFdCicada::Place, // item::INSECT_ID_GIANT_CICADA
    &AcIsFdCicada::Place, // item::INSECT_ID_WALKER_CICADA
    &AcIsFdCicada::Place, // item::INSECT_ID_EVENING_CICADA
    &AcIsFdCastOffSkin::Place, // item::INSECT_ID_CICADA_SHELL
    &AcIsFdCicada::Place, // item::INSECT_ID_LANTERN_FLY
    &AcIsFdDragonfly::Place, // item::INSECT_ID_RED_DRAGONFLY
    &AcIsFdDragonfly::Place, // item::INSECT_ID_DARNER_DRAGONFLY
    &AcIsFdDragonfly::Place, // item::INSECT_ID_BANDED_DRAGONFLY
    &AcIsFdDragonfly::Place, // item::INSECT_ID_PETALTAIL_DRAGONFLY
    &AcIsFdAnt::Place, // item::INSECT_ID_ANT
    &AcIsFdWaterStrider::Place, // item::INSECT_ID_PONDSKATER
    &AcIsFdWaterBeetle::Place, // item::INSECT_ID_DIVING_BEETLE
    &AcIsFdBeetle::Place, // item::INSECT_ID_STINKBUG
    &AcIsFdFlower::Place, // item::INSECT_ID_SNAIL
    &AcIsFdLocust::Place, // item::INSECT_ID_CRICKET
    &AcIsFdLocust::Place, // item::INSECT_ID_BELL_CRICKET
    &AcIsFdLocust::Place, // item::INSECT_ID_GRASSHOPPER
    &AcIsFdMoleCricket::Place, // item::INSECT_ID_MOLE_CRICKET
    &AcIsFdLeaf::Place, // item::INSECT_ID_WALKING_LEAF
    &AcIsFdBeetle::Place, // item::INSECT_ID_WALKING_STICK
    &AcIsFdSpider::Place, // item::INSECT_ID_BAGWORM
    &AcIsFdFlower::Place, // item::INSECT_ID_LADYBUG
    &AcIsFdStump::Place, // item::INSECT_ID_VIOLIN_BEETLE
    &AcIsFdStump::Place, // item::INSECT_ID_LONGHORN_BEETLE
    &AcIsFdTigerBeetle::Place, // item::INSECT_ID_TIGER_BEETLE
    &AcIsFdTumblebug::Place, // item::INSECT_ID_DUNG_BEETLE
    &AcIsFdSeaSlater::Place, // item::INSECT_ID_WHARF_ROACH
    &AcIsFdHermitCrab::Place, // item::INSECT_ID_HERMIT_CRAB
    &AcIsFdFirefly::Place, // item::INSECT_ID_FIREFLY
    &AcIsFdBeetle::Place, // item::INSECT_ID_FRUIT_BEETLE
    &AcIsFdBeetle::Place, // item::INSECT_ID_SCARAB_BEETLE
    &AcIsFdBeetle::Place, // item::INSECT_ID_JEWEL_BEETLE
    &AcIsFdBeetle::Place, // item::INSECT_ID_MIYAMA_STAG
    &AcIsFdBeetle::Place, // item::INSECT_ID_SAW_STAG
    &AcIsFdBeetle::Place, // item::INSECT_ID_GIANT_STAG
    &AcIsFdBeetle::Place, // item::INSECT_ID_RAINBOW_STAG
    &AcIsFdBeetle::Place, // item::INSECT_ID_CYCLOMMATUS_STAG
    &AcIsFdBeetle::Place, // item::INSECT_ID_GOLDEN_STAG
    &AcIsFdBeetle::Place, // item::INSECT_ID_HORNED_DYNASTID
    &AcIsFdBeetle::Place, // item::INSECT_ID_HORNED_ATLAS
    &AcIsFdBeetle::Place, // item::INSECT_ID_HORNED_ELEPHANT
    &AcIsFdBeetle::Place, // item::INSECT_ID_HORNED_HERCULES
    &AcIsFdBeetle::Place, // item::INSECT_ID_GOLIATH_BEETLE
    &AcIsFdFlea::Place, // item::INSECT_ID_FLEA
    &AcIsFdPillBug::Place, // item::INSECT_ID_PILL_BUG
    &AcIsFdMosquito::Place, // item::INSECT_ID_MOSQUITO
    &AcIsFdFly::Place, // item::INSECT_ID_FLY
    &AcIsFdPillBug::Place, // item::INSECT_ID_HOUSE_CENTIPEDE
    &AcIsFdPillBug::Place, // item::INSECT_ID_CENTIPEDE
    &AcIsFdSpider::Place, // item::INSECT_ID_SPIDER
    &AcIsFdScorpion::Place, // item::INSECT_ID_TARANTULA
    &AcIsFdScorpion::Place, // item::INSECT_ID_SCORPION
    &AcIsFdSnowCrystal::Place, // item::INSECT_ID_SNOWFLAKE
    &AcIsFdFeather::Place, // item::INSECT_ID_RED_FEATHER
    &AcIsFdFeather::Place, // item::INSECT_ID_BLUE_FEATHER
    &AcIsFdFeather::Place, // item::INSECT_ID_GREEN_FEATHER
    &AcIsFdFeather::Place, // item::INSECT_ID_YELLOW_FEATHER
    &AcIsFdFeather::Place, // item::INSECT_ID_PURPLE_FEATHER
    &AcIsFdFeather::Place, // item::INSECT_ID_WHITE_FEATHER
    &AcIsFdFeather::Place, // item::INSECT_ID_PINK_FEATHER
    &AcIsFdFeather::Place, // item::INSECT_ID_RAINBOW_FEATHER
    &AcIsFdSnowCrystal::Place, // item::INSECT_ID_GOOD_LUCK_CHARM
    &AcIsFdSnowCrystal::Place, // item::INSECT_ID_UNKNOWN_82
    &AcInsectCommon::PlaceAtZero, // item::INSECT_ID_NUM
};

// 0x008695F0
InsectNetPlaceFunc* const g_InsectNetPlaceFuncs[item::INSECT_ID_NUM + 1] = {
    &AcIsFdButterfly::PlaceFromNet, // item::INSECT_ID_COMMON_BUTTERFLY
    &AcIsFdButterfly::PlaceFromNet, // item::INSECT_ID_YELLOW_BUTTERFLY
    &AcIsFdButterfly::PlaceFromNet, // item::INSECT_ID_TIGER_BUTTERFLY
    &AcIsFdButterfly::PlaceFromNet, // item::INSECT_ID_PEACOCK_BUTTERFLY
    &AcIsFdButterfly::PlaceFromNet, // item::INSECT_ID_MONARCH_BUTTERFLY
    &AcIsFdButterfly::PlaceFromNet, // item::INSECT_ID_EMPEROR_BUTTERFLY
    &AcIsFdButterfly::PlaceFromNet, // item::INSECT_ID_AGRIAS_BUTTERFLY
    &AcIsFdButterfly::PlaceFromNet, // item::INSECT_ID_RAJA_B_BUTTERFLY
    &AcIsFdButterfly::PlaceFromNet, // item::INSECT_ID_BIRDWING_BUTTERFLY
    &AcIsFdMoth::PlaceFromNet, // item::INSECT_ID_MOTH
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_OAK_SILK_MOTH
    &AcIsFdHoneyBee::PlaceFromNet, // item::INSECT_ID_HONEYBEE
    &AcIsFdHornet::PlaceFromNet, // item::INSECT_ID_BEE
    &AcIsFdLocust::PlaceFromNet, // item::INSECT_ID_LONG_LOCUST
    &AcIsFdLocust::PlaceFromNet, // item::INSECT_ID_MIGRATORY_LOCUST
    &AcIsFdLocust::PlaceFromNet, // item::INSECT_ID_RICE_GRASSHOPPER
    &AcIsFdFlower::PlaceFromNet, // item::INSECT_ID_MANTIS
    &AcIsFdFlower::PlaceFromNet, // item::INSECT_ID_ORCHID_MANTIS
    &AcIsFdCicada::PlaceFromNet, // item::INSECT_ID_BROWN_CICADA
    &AcIsFdCicada::PlaceFromNet, // item::INSECT_ID_ROBUST_CICADA
    &AcIsFdCicada::PlaceFromNet, // item::INSECT_ID_GIANT_CICADA
    &AcIsFdCicada::PlaceFromNet, // item::INSECT_ID_WALKER_CICADA
    &AcIsFdCicada::PlaceFromNet, // item::INSECT_ID_EVENING_CICADA
    &AcIsFdCastOffSkin::PlaceFromNet, // item::INSECT_ID_CICADA_SHELL
    &AcIsFdCicada::PlaceFromNet, // item::INSECT_ID_LANTERN_FLY
    &AcIsFdDragonfly::PlaceFromNet, // item::INSECT_ID_RED_DRAGONFLY
    &AcIsFdDragonfly::PlaceFromNet, // item::INSECT_ID_DARNER_DRAGONFLY
    &AcIsFdDragonfly::PlaceFromNet, // item::INSECT_ID_BANDED_DRAGONFLY
    &AcIsFdDragonfly::PlaceFromNet, // item::INSECT_ID_PETALTAIL_DRAGONFLY
    &AcIsFdAnt::PlaceFromNet, // item::INSECT_ID_ANT
    &AcIsFdWaterStrider::PlaceFromNet, // item::INSECT_ID_PONDSKATER
    &AcIsFdWaterBeetle::PlaceFromNet, // item::INSECT_ID_DIVING_BEETLE
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_STINKBUG
    &AcIsFdFlower::PlaceFromNet, // item::INSECT_ID_SNAIL
    &AcIsFdLocust::PlaceFromNet, // item::INSECT_ID_CRICKET
    &AcIsFdLocust::PlaceFromNet, // item::INSECT_ID_BELL_CRICKET
    &AcIsFdLocust::PlaceFromNet, // item::INSECT_ID_GRASSHOPPER
    &AcIsFdMoleCricket::PlaceFromNet, // item::INSECT_ID_MOLE_CRICKET
    &AcIsFdLeaf::PlaceFromNet, // item::INSECT_ID_WALKING_LEAF
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_WALKING_STICK
    &AcIsFdSpider::PlaceFromNet, // item::INSECT_ID_BAGWORM
    &AcIsFdFlower::PlaceFromNet, // item::INSECT_ID_LADYBUG
    &AcIsFdStump::PlaceFromNet, // item::INSECT_ID_VIOLIN_BEETLE
    &AcIsFdStump::PlaceFromNet, // item::INSECT_ID_LONGHORN_BEETLE
    &AcIsFdTigerBeetle::PlaceFromNet, // item::INSECT_ID_TIGER_BEETLE
    &AcIsFdTumblebug::PlaceFromNet, // item::INSECT_ID_DUNG_BEETLE
    &AcIsFdSeaSlater::PlaceFromNet, // item::INSECT_ID_WHARF_ROACH
    &AcIsFdHermitCrab::PlaceFromNet, // item::INSECT_ID_HERMIT_CRAB
    &AcIsFdFirefly::PlaceFromNet, // item::INSECT_ID_FIREFLY
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_FRUIT_BEETLE
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_SCARAB_BEETLE
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_JEWEL_BEETLE
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_MIYAMA_STAG
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_SAW_STAG
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_GIANT_STAG
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_RAINBOW_STAG
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_CYCLOMMATUS_STAG
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_GOLDEN_STAG
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_HORNED_DYNASTID
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_HORNED_ATLAS
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_HORNED_ELEPHANT
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_HORNED_HERCULES
    &AcIsFdBeetle::PlaceFromNet, // item::INSECT_ID_GOLIATH_BEETLE
    &AcIsFdFlea::PlaceFromNet, // item::INSECT_ID_FLEA
    &AcIsFdPillBug::PlaceFromNet, // item::INSECT_ID_PILL_BUG
    &AcIsFdMosquito::PlaceFromNet, // item::INSECT_ID_MOSQUITO
    &AcIsFdFly::PlaceFromNet, // item::INSECT_ID_FLY
    &AcIsFdPillBug::PlaceFromNet, // item::INSECT_ID_HOUSE_CENTIPEDE
    &AcIsFdPillBug::PlaceFromNet, // item::INSECT_ID_CENTIPEDE
    &AcIsFdSpider::PlaceFromNet, // item::INSECT_ID_SPIDER
    &AcIsFdScorpion::PlaceFromNet, // item::INSECT_ID_TARANTULA
    &AcIsFdScorpion::PlaceFromNet, // item::INSECT_ID_SCORPION
    &AcIsFdSnowCrystal::PlaceFromNet, // item::INSECT_ID_SNOWFLAKE
    &AcIsFdFeather::PlaceFromNet, // item::INSECT_ID_RED_FEATHER
    &AcIsFdFeather::PlaceFromNet, // item::INSECT_ID_BLUE_FEATHER
    &AcIsFdFeather::PlaceFromNet, // item::INSECT_ID_GREEN_FEATHER
    &AcIsFdFeather::PlaceFromNet, // item::INSECT_ID_YELLOW_FEATHER
    &AcIsFdFeather::PlaceFromNet, // item::INSECT_ID_PURPLE_FEATHER
    &AcIsFdFeather::PlaceFromNet, // item::INSECT_ID_WHITE_FEATHER
    &AcIsFdFeather::PlaceFromNet, // item::INSECT_ID_PINK_FEATHER
    &AcIsFdFeather::PlaceFromNet, // item::INSECT_ID_RAINBOW_FEATHER
    &AcIsFdSnowCrystal::PlaceFromNet, // item::INSECT_ID_GOOD_LUCK_CHARM
    &AcIsFdSnowCrystal::PlaceFromNet, // item::INSECT_ID_UNKNOWN_82
    &AcInsectFieldBase::PlaceAtNetPosition, // item::INSECT_ID_NUM
};

// 0x00869740
InsectPlaceFunc* const g_InsectMuseumPlaceFuncs[item::INSECT_ID_NUM + 1] = {
    &AcIsMuButterfly::Place, // item::INSECT_ID_COMMON_BUTTERFLY
    &AcIsMuButterfly::Place, // item::INSECT_ID_YELLOW_BUTTERFLY
    &AcIsMuButterfly::Place, // item::INSECT_ID_TIGER_BUTTERFLY
    &AcIsMuButterfly::Place, // item::INSECT_ID_PEACOCK_BUTTERFLY
    &AcIsMuButterfly::Place, // item::INSECT_ID_MONARCH_BUTTERFLY
    &AcIsMuButterfly::Place, // item::INSECT_ID_EMPEROR_BUTTERFLY
    &AcIsMuButterfly::Place, // item::INSECT_ID_AGRIAS_BUTTERFLY
    &AcIsMuButterfly::Place, // item::INSECT_ID_RAJA_B_BUTTERFLY
    &AcIsMuButterfly::Place, // item::INSECT_ID_BIRDWING_BUTTERFLY
    &AcIsMuMoth::Place, // item::INSECT_ID_MOTH
    &AcIsMuBeetle::Place, // item::INSECT_ID_OAK_SILK_MOTH
    &AcIsMuHoneyBee::Place, // item::INSECT_ID_HONEYBEE
    &AcIsMuHornet::Place, // item::INSECT_ID_BEE
    &AcIsMuLocust::Place, // item::INSECT_ID_LONG_LOCUST
    &AcIsMuLocust::Place, // item::INSECT_ID_MIGRATORY_LOCUST
    &AcIsMuLocust::Place, // item::INSECT_ID_RICE_GRASSHOPPER
    &AcIsMuFlower::Place, // item::INSECT_ID_MANTIS
    &AcIsMuFlower::Place, // item::INSECT_ID_ORCHID_MANTIS
    &AcIsMuCicada::Place, // item::INSECT_ID_BROWN_CICADA
    &AcIsMuCicada::Place, // item::INSECT_ID_ROBUST_CICADA
    &AcIsMuCicada::Place, // item::INSECT_ID_GIANT_CICADA
    &AcIsMuCicada::Place, // item::INSECT_ID_WALKER_CICADA
    &AcIsMuCicada::Place, // item::INSECT_ID_EVENING_CICADA
    &AcIsMuCastOffSkin::Place, // item::INSECT_ID_CICADA_SHELL
    &AcIsMuCicada::Place, // item::INSECT_ID_LANTERN_FLY
    &AcIsMuDragonfly::Place, // item::INSECT_ID_RED_DRAGONFLY
    &AcIsMuDragonfly::Place, // item::INSECT_ID_DARNER_DRAGONFLY
    &AcIsMuDragonfly::Place, // item::INSECT_ID_BANDED_DRAGONFLY
    &AcIsMuDragonfly::Place, // item::INSECT_ID_PETALTAIL_DRAGONFLY
    &AcIsMuAnt::Place, // item::INSECT_ID_ANT
    &AcIsMuWaterStrider::Place, // item::INSECT_ID_PONDSKATER
    &AcIsMuWaterBeetle::Place, // item::INSECT_ID_DIVING_BEETLE
    &AcIsMuBeetle::Place, // item::INSECT_ID_STINKBUG
    &AcIsMuFlower::Place, // item::INSECT_ID_SNAIL
    &AcIsMuLocust::Place, // item::INSECT_ID_CRICKET
    &AcIsMuLocust::Place, // item::INSECT_ID_BELL_CRICKET
    &AcIsMuLocust::Place, // item::INSECT_ID_GRASSHOPPER
    &AcIsMuMoleCricket::Place, // item::INSECT_ID_MOLE_CRICKET
    &AcIsMuLeaf::Place, // item::INSECT_ID_WALKING_LEAF
    &AcIsMuBeetle::Place, // item::INSECT_ID_WALKING_STICK
    &AcIsMuSpider::Place, // item::INSECT_ID_BAGWORM
    &AcIsMuFlower::Place, // item::INSECT_ID_LADYBUG
    &AcIsMuStump::Place, // item::INSECT_ID_VIOLIN_BEETLE
    &AcIsMuStump::Place, // item::INSECT_ID_LONGHORN_BEETLE
    &AcIsMuTigerBeetle::Place, // item::INSECT_ID_TIGER_BEETLE
    &AcIsMuTumblebug::Place, // item::INSECT_ID_DUNG_BEETLE
    &AcIsMuSeaSlater::Place, // item::INSECT_ID_WHARF_ROACH
    &AcIsMuHermitCrab::Place, // item::INSECT_ID_HERMIT_CRAB
    &AcIsMuFirefly::Place, // item::INSECT_ID_FIREFLY
    &AcIsMuBeetle::Place, // item::INSECT_ID_FRUIT_BEETLE
    &AcIsMuBeetle::Place, // item::INSECT_ID_SCARAB_BEETLE
    &AcIsMuBeetle::Place, // item::INSECT_ID_JEWEL_BEETLE
    &AcIsMuBeetle::Place, // item::INSECT_ID_MIYAMA_STAG
    &AcIsMuBeetle::Place, // item::INSECT_ID_SAW_STAG
    &AcIsMuBeetle::Place, // item::INSECT_ID_GIANT_STAG
    &AcIsMuBeetle::Place, // item::INSECT_ID_RAINBOW_STAG
    &AcIsMuBeetle::Place, // item::INSECT_ID_CYCLOMMATUS_STAG
    &AcIsMuBeetle::Place, // item::INSECT_ID_GOLDEN_STAG
    &AcIsMuBeetle::Place, // item::INSECT_ID_HORNED_DYNASTID
    &AcIsMuBeetle::Place, // item::INSECT_ID_HORNED_ATLAS
    &AcIsMuBeetle::Place, // item::INSECT_ID_HORNED_ELEPHANT
    &AcIsMuBeetle::Place, // item::INSECT_ID_HORNED_HERCULES
    &AcIsMuBeetle::Place, // item::INSECT_ID_GOLIATH_BEETLE
    &AcIsMuFlea::Place, // item::INSECT_ID_FLEA
    &AcIsMuPillBug::Place, // item::INSECT_ID_PILL_BUG
    &AcIsMuMosquito::Place, // item::INSECT_ID_MOSQUITO
    &AcIsMuFly::Place, // item::INSECT_ID_FLY
    &AcIsMuPillBug::Place, // item::INSECT_ID_HOUSE_CENTIPEDE
    &AcIsMuPillBug::Place, // item::INSECT_ID_CENTIPEDE
    &AcIsMuSpider::Place, // item::INSECT_ID_SPIDER
    &AcIsMuScorpion::Place, // item::INSECT_ID_TARANTULA
    &AcIsMuScorpion::Place, // item::INSECT_ID_SCORPION
    &AcIsMuSnowCrystal::Place, // item::INSECT_ID_SNOWFLAKE
    &AcIsMuFeather::Place, // item::INSECT_ID_RED_FEATHER
    &AcIsMuFeather::Place, // item::INSECT_ID_BLUE_FEATHER
    &AcIsMuFeather::Place, // item::INSECT_ID_GREEN_FEATHER
    &AcIsMuFeather::Place, // item::INSECT_ID_YELLOW_FEATHER
    &AcIsMuFeather::Place, // item::INSECT_ID_PURPLE_FEATHER
    &AcIsMuFeather::Place, // item::INSECT_ID_WHITE_FEATHER
    &AcIsMuFeather::Place, // item::INSECT_ID_PINK_FEATHER
    &AcIsMuFeather::Place, // item::INSECT_ID_RAINBOW_FEATHER
    &AcIsMuSnowCrystal::Place, // item::INSECT_ID_GOOD_LUCK_CHARM
    &AcIsMuSnowCrystal::Place, // item::INSECT_ID_UNKNOWN_82
    &AcInsectCommon::PlaceAtZero, // item::INSECT_ID_NUM
};

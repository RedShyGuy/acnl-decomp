// The place functions of the fish by item::FishId (the last entry is for FISH_ID_INVALID; the functions of the
// classes in ModuleMusFish point to the unresolved-import stub 0x007B2C88 in the binary until the module is loaded)
#include "Ac/dAcFishCommon.h"
#include "Ac/dAcFishFieldBase.h"
#include "Ac/dAcFsFdShadow.h"
#include "Bs/dBsFishFieldMgrExtern.h"
#include "Ac/dAcFishMuseumBase.h"
#include "Ac/dAcFsMuBaseMove.h"
#include "Ac/dAcFsMuBaseMoveSea.h"
#include "Ac/dAcFsMuCarp.h"
#include "Ac/dAcFsMuCylinder.h"
#include "Ac/dAcFsMuEel.h"
#include "Ac/dAcFsMuFast.h"
#include "Ac/dAcFsMuFlatfish.h"
#include "Ac/dAcFsMuFloat.h"
#include "Ac/dAcFsMuFrog.h"
#include "Ac/dAcFsMuKeepSwimming.h"
#include "Ac/dAcFsMuMoray.h"
#include "Ac/dAcFsMuOarfish.h"
#include "Ac/dAcFsMuPiranha.h"
#include "Ac/dAcFsMuPufferfish.h"
#include "Ac/dAcFsMuRay.h"
#include "Ac/dAcFsMuSeaConger.h"
#include "Ac/dAcFsMuSeaCrab.h"
#include "Ac/dAcFsMuSeaCrabSp.h"
#include "Ac/dAcFsMuSeaLobster.h"
#include "Ac/dAcFsMuSeaMollusc.h"
#include "Ac/dAcFsMuSeaScallop.h"
#include "Ac/dAcFsMuSeaShrimp.h"
#include "Ac/dAcFsMuSeaSimple.h"
#include "Ac/dAcFsMuShark.h"
#include "Ac/dAcFsMuSoftShelledTurtle.h"
#include "Ac/dAcFsMuSquid.h"
#include "Ac/dAcFsMuSunfish.h"
#include "Ac/dAcFsMuWander.h"

// 0x00860A3C
FishPlaceFunc* const g_FishPlaceFuncs[item::FISH_ID_NUM + 1] = {
    &AcFsFdShadow::Place, // item::FISH_ID_BITTERLING
    &AcFsFdShadow::Place, // item::FISH_ID_PALE_CHUB
    &AcFsFdShadow::Place, // item::FISH_ID_CRUCIAN_CARP
    &AcFsFdShadow::Place, // item::FISH_ID_DACE
    &AcFsFdShadow::Place, // item::FISH_ID_BARBEL_STEED
    &AcFsFdShadow::Place, // item::FISH_ID_CARP
    &AcFsFdShadow::Place, // item::FISH_ID_KOI
    &AcFsFdShadow::Place, // item::FISH_ID_GOLDFISH
    &AcFsFdShadow::Place, // item::FISH_ID_POP_EYED_GOLDFISH
    &AcFsFdShadow::Place, // item::FISH_ID_KILLIFISH
    &AcFsFdShadow::Place, // item::FISH_ID_CRAWFISH
    &AcFsFdShadow::Place, // item::FISH_ID_SOFT_SHELLED_TURTLE
    &AcFsFdShadow::Place, // item::FISH_ID_TADPOLE
    &AcFsFdShadow::Place, // item::FISH_ID_FROG
    &AcFsFdShadow::Place, // item::FISH_ID_FRESHWATER_GOBY
    &AcFsFdShadow::Place, // item::FISH_ID_LOACH
    &AcFsFdShadow::Place, // item::FISH_ID_CATFISH
    &AcFsFdShadow::Place, // item::FISH_ID_EEL
    &AcFsFdShadow::Place, // item::FISH_ID_GIANT_SNAKEHEAD
    &AcFsFdShadow::Place, // item::FISH_ID_BLUEGILL
    &AcFsFdShadow::Place, // item::FISH_ID_YELLOW_PERCH
    &AcFsFdShadow::Place, // item::FISH_ID_BLACK_BASS
    &AcFsFdShadow::Place, // item::FISH_ID_PIKE
    &AcFsFdShadow::Place, // item::FISH_ID_POND_SMELT
    &AcFsFdShadow::Place, // item::FISH_ID_SWEETFISH
    &AcFsFdShadow::Place, // item::FISH_ID_CHERRY_SALMON
    &AcFsFdShadow::Place, // item::FISH_ID_CHAR
    &AcFsFdShadow::Place, // item::FISH_ID_RAINBOW_TROUT
    &AcFsFdShadow::Place, // item::FISH_ID_STRINGFISH
    &AcFsFdShadow::Place, // item::FISH_ID_SALMON
    &AcFsFdShadow::Place, // item::FISH_ID_KING_SALMON
    &AcFsFdShadow::Place, // item::FISH_ID_MITTEN_CRAB
    &AcFsFdShadow::Place, // item::FISH_ID_GUPPY
    &AcFsFdShadow::Place, // item::FISH_ID_NIBBLE_FISH
    &AcFsFdShadow::Place, // item::FISH_ID_ANGELFISH
    &AcFsFdShadow::Place, // item::FISH_ID_NEON_TETRA
    &AcFsFdShadow::Place, // item::FISH_ID_PIRANHA
    &AcFsFdShadow::Place, // item::FISH_ID_AROWANA
    &AcFsFdShadow::Place, // item::FISH_ID_DORADO
    &AcFsFdShadow::Place, // item::FISH_ID_GAR
    &AcFsFdShadow::Place, // item::FISH_ID_ARAPAIMA
    &AcFsFdShadow::Place, // item::FISH_ID_SADDLED_BICHIR
    &AcFsFdShadow::Place, // item::FISH_ID_SEA_BUTTERFLY
    &AcFsFdShadow::Place, // item::FISH_ID_SEA_HORSE
    &AcFsFdShadow::Place, // item::FISH_ID_CLOWN_FISH
    &AcFsFdShadow::Place, // item::FISH_ID_SURGEONFISH
    &AcFsFdShadow::Place, // item::FISH_ID_BUTTERFLY_FISH
    &AcFsFdShadow::Place, // item::FISH_ID_NAPOLEONFISH
    &AcFsFdShadow::Place, // item::FISH_ID_ZEBRA_TURKEYFISH
    &AcFsFdShadow::Place, // item::FISH_ID_BLOWFISH
    &AcFsFdShadow::Place, // item::FISH_ID_PUFFER_FISH
    &AcFsFdShadow::Place, // item::FISH_ID_HORSE_MACKEREL
    &AcFsFdShadow::Place, // item::FISH_ID_BARRED_KNIFEJAW
    &AcFsFdShadow::Place, // item::FISH_ID_SEA_BASS
    &AcFsFdShadow::Place, // item::FISH_ID_RED_SNAPPER
    &AcFsFdShadow::Place, // item::FISH_ID_DAB
    &AcFsFdShadow::Place, // item::FISH_ID_OLIVE_FLOUNDER
    &AcFsFdShadow::Place, // item::FISH_ID_SQUID
    &AcFsFdShadow::Place, // item::FISH_ID_MORAY_EEL
    &AcFsFdShadow::Place, // item::FISH_ID_RIBBON_EEL
    &AcFsFdShadow::Place, // item::FISH_ID_FOOTBALL_FISH
    &AcFsFdShadow::Place, // item::FISH_ID_TUNA
    &AcFsFdShadow::Place, // item::FISH_ID_BLUE_MARLIN
    &AcFsFdShadow::Place, // item::FISH_ID_GIANT_TREVALLY
    &AcFsFdShadow::Place, // item::FISH_ID_RAY
    &AcFsFdShadow::Place, // item::FISH_ID_OCEAN_SUNFISH
    &AcFsFdShadow::Place, // item::FISH_ID_HAMMERHEAD_SHARK
    &AcFsFdShadow::Place, // item::FISH_ID_SHARK
    &AcFsFdShadow::Place, // item::FISH_ID_SAW_SHARK
    &AcFsFdShadow::Place, // item::FISH_ID_WHALE_SHARK
    &AcFsFdShadow::Place, // item::FISH_ID_OARFISH
    &AcFsFdShadow::Place, // item::FISH_ID_COELACANTH
    &AcFsFdShadow::Place, // item::FISH_ID_EMPTY_CAN
    &AcFsFdShadow::Place, // item::FISH_ID_BOOT
    &AcFsFdShadow::Place, // item::FISH_ID_OLD_TIRE
    &AcFsFdShadow::Place, // item::FISH_ID_WATER_EGG
    &AcFsFdShadow::Place, // item::FISH_ID_SEAWEED
    &AcFsFdShadow::Place, // item::FISH_ID_SEA_GRAPES
    &AcFsFdShadow::Place, // item::FISH_ID_SEA_URCHIN
    &AcFsFdShadow::Place, // item::FISH_ID_ACORN_BARNACLE
    &AcFsFdShadow::Place, // item::FISH_ID_OYSTER
    &AcFsFdShadow::Place, // item::FISH_ID_TURBAN_SHELL
    &AcFsFdShadow::Place, // item::FISH_ID_ABALONE
    &AcFsFdShadow::Place, // item::FISH_ID_EAR_SHELL
    &AcFsFdShadow::Place, // item::FISH_ID_CLAM
    &AcFsFdShadow::Place, // item::FISH_ID_PEARL_OYSTER
    &AcFsFdShadow::Place, // item::FISH_ID_SCALLOP
    &AcFsFdShadow::Place, // item::FISH_ID_SEA_ANEMONE
    &AcFsFdShadow::Place, // item::FISH_ID_SEA_STAR
    &AcFsFdShadow::Place, // item::FISH_ID_SEA_CUCUMBER
    &AcFsFdShadow::Place, // item::FISH_ID_SEA_SLUG
    &AcFsFdShadow::Place, // item::FISH_ID_FLATWORM
    &AcFsFdShadow::Place, // item::FISH_ID_MANTIS_SHRIMP
    &AcFsFdShadow::Place, // item::FISH_ID_SWEET_SHRIMP
    &AcFsFdShadow::Place, // item::FISH_ID_TIGER_PRAWN
    &AcFsFdShadow::Place, // item::FISH_ID_SPINY_LOBSTER
    &AcFsFdShadow::Place, // item::FISH_ID_LOBSTER
    &AcFsFdShadow::Place, // item::FISH_ID_SNOW_CRAB
    &AcFsFdShadow::Place, // item::FISH_ID_HORSEHAIR_CRAB
    &AcFsFdShadow::Place, // item::FISH_ID_RED_KING_CRAB
    &AcFsFdShadow::Place, // item::FISH_ID_SPIDER_CRAB
    &AcFsFdShadow::Place, // item::FISH_ID_OCTOPUS
    &AcFsFdShadow::Place, // item::FISH_ID_SPOTTED_GARDEN_EEL
    &AcFsFdShadow::Place, // item::FISH_ID_CHAMBERED_NAUTILUS
    &AcFsFdShadow::Place, // item::FISH_ID_HORSESHOE_CRAB
    &AcFsFdShadow::Place, // item::FISH_ID_GIANT_ISOPOD
    &AcFsFdShadow::Place, // item::FISH_ID_DEEP_SEA_EGG
    &AcFishCommon::PlaceNone, // item::FISH_ID_NUM
};

// 0x00860BEC
FishNetPlaceFunc* const g_FishPlaceFuncs2[item::FISH_ID_NUM + 1] = {
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_BITTERLING
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_PALE_CHUB
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_CRUCIAN_CARP
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_DACE
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_BARBEL_STEED
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_CARP
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_KOI
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_GOLDFISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_POP_EYED_GOLDFISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_KILLIFISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_CRAWFISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SOFT_SHELLED_TURTLE
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_TADPOLE
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_FROG
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_FRESHWATER_GOBY
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_LOACH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_CATFISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_EEL
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_GIANT_SNAKEHEAD
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_BLUEGILL
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_YELLOW_PERCH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_BLACK_BASS
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_PIKE
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_POND_SMELT
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SWEETFISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_CHERRY_SALMON
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_CHAR
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_RAINBOW_TROUT
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_STRINGFISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SALMON
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_KING_SALMON
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_MITTEN_CRAB
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_GUPPY
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_NIBBLE_FISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_ANGELFISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_NEON_TETRA
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_PIRANHA
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_AROWANA
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_DORADO
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_GAR
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_ARAPAIMA
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SADDLED_BICHIR
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SEA_BUTTERFLY
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SEA_HORSE
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_CLOWN_FISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SURGEONFISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_BUTTERFLY_FISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_NAPOLEONFISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_ZEBRA_TURKEYFISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_BLOWFISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_PUFFER_FISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_HORSE_MACKEREL
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_BARRED_KNIFEJAW
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SEA_BASS
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_RED_SNAPPER
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_DAB
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_OLIVE_FLOUNDER
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SQUID
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_MORAY_EEL
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_RIBBON_EEL
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_FOOTBALL_FISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_TUNA
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_BLUE_MARLIN
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_GIANT_TREVALLY
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_RAY
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_OCEAN_SUNFISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_HAMMERHEAD_SHARK
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SHARK
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SAW_SHARK
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_WHALE_SHARK
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_OARFISH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_COELACANTH
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_EMPTY_CAN
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_BOOT
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_OLD_TIRE
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_WATER_EGG
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SEAWEED
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SEA_GRAPES
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SEA_URCHIN
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_ACORN_BARNACLE
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_OYSTER
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_TURBAN_SHELL
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_ABALONE
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_EAR_SHELL
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_CLAM
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_PEARL_OYSTER
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SCALLOP
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SEA_ANEMONE
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SEA_STAR
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SEA_CUCUMBER
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SEA_SLUG
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_FLATWORM
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_MANTIS_SHRIMP
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SWEET_SHRIMP
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_TIGER_PRAWN
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SPINY_LOBSTER
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_LOBSTER
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SNOW_CRAB
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_HORSEHAIR_CRAB
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_RED_KING_CRAB
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SPIDER_CRAB
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_OCTOPUS
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_SPOTTED_GARDEN_EEL
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_CHAMBERED_NAUTILUS
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_HORSESHOE_CRAB
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_GIANT_ISOPOD
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_DEEP_SEA_EGG
    &AcFishFieldBase::PlaceFromNet, // item::FISH_ID_NUM
};

// 0x00860D9C
FishMuseumPlaceFunc* const g_FishMuseumPlaceFuncs[item::FISH_ID_NUM + 1] = {
    &AcFsMuBaseMove::Place, // item::FISH_ID_BITTERLING
    &AcFsMuBaseMove::Place, // item::FISH_ID_PALE_CHUB
    &AcFsMuBaseMove::Place, // item::FISH_ID_CRUCIAN_CARP
    &AcFsMuBaseMove::Place, // item::FISH_ID_DACE
    &AcFsMuBaseMove::Place, // item::FISH_ID_BARBEL_STEED
    &AcFsMuCarp::Place, // item::FISH_ID_CARP
    &AcFsMuCarp::Place, // item::FISH_ID_KOI
    &AcFsMuCylinder::Place, // item::FISH_ID_GOLDFISH
    &AcFsMuCylinder::Place, // item::FISH_ID_POP_EYED_GOLDFISH
    &AcFsMuCylinder::Place, // item::FISH_ID_KILLIFISH
    &AcFsMuWander::Place, // item::FISH_ID_CRAWFISH
    &AcFsMuSoftShelledTurtle::Place, // item::FISH_ID_SOFT_SHELLED_TURTLE
    &AcFsMuBaseMove::Place, // item::FISH_ID_TADPOLE
    &AcFsMuFrog::Place, // item::FISH_ID_FROG
    &AcFsMuBaseMove::Place, // item::FISH_ID_FRESHWATER_GOBY
    &AcFsMuBaseMove::Place, // item::FISH_ID_LOACH
    &AcFsMuBaseMove::Place, // item::FISH_ID_CATFISH
    &AcFsMuEel::Place, // item::FISH_ID_EEL
    &AcFsMuBaseMove::Place, // item::FISH_ID_GIANT_SNAKEHEAD
    &AcFsMuBaseMove::Place, // item::FISH_ID_BLUEGILL
    &AcFsMuBaseMove::Place, // item::FISH_ID_YELLOW_PERCH
    &AcFsMuFast::Place, // item::FISH_ID_BLACK_BASS
    &AcFsMuBaseMove::Place, // item::FISH_ID_PIKE
    &AcFsMuBaseMove::Place, // item::FISH_ID_POND_SMELT
    &AcFsMuBaseMove::Place, // item::FISH_ID_SWEETFISH
    &AcFsMuBaseMove::Place, // item::FISH_ID_CHERRY_SALMON
    &AcFsMuBaseMove::Place, // item::FISH_ID_CHAR
    &AcFsMuBaseMove::Place, // item::FISH_ID_RAINBOW_TROUT
    &AcFsMuBaseMove::Place, // item::FISH_ID_STRINGFISH
    &AcFsMuFast::Place, // item::FISH_ID_SALMON
    &AcFsMuFast::Place, // item::FISH_ID_KING_SALMON
    &AcFsMuWander::Place, // item::FISH_ID_MITTEN_CRAB
    &AcFsMuCylinder::Place, // item::FISH_ID_GUPPY
    &AcFsMuBaseMove::Place, // item::FISH_ID_NIBBLE_FISH
    &AcFsMuCylinder::Place, // item::FISH_ID_ANGELFISH
    &AcFsMuCylinder::Place, // item::FISH_ID_NEON_TETRA
    &AcFsMuPiranha::Place, // item::FISH_ID_PIRANHA
    &AcFsMuBaseMove::Place, // item::FISH_ID_AROWANA
    &AcFsMuFast::Place, // item::FISH_ID_DORADO
    &AcFsMuBaseMove::Place, // item::FISH_ID_GAR
    &AcFsMuBaseMove::Place, // item::FISH_ID_ARAPAIMA
    &AcFsMuBaseMove::Place, // item::FISH_ID_SADDLED_BICHIR
    &AcFsMuFloat::Place, // item::FISH_ID_SEA_BUTTERFLY
    &AcFsMuFloat::Place, // item::FISH_ID_SEA_HORSE
    &AcFsMuCylinder::Place, // item::FISH_ID_CLOWN_FISH
    &AcFsMuCylinder::Place, // item::FISH_ID_SURGEONFISH
    &AcFsMuCylinder::Place, // item::FISH_ID_BUTTERFLY_FISH
    &AcFsMuBaseMoveSea::Place, // item::FISH_ID_NAPOLEONFISH
    &AcFsMuBaseMoveSea::Place, // item::FISH_ID_ZEBRA_TURKEYFISH
    &AcFsMuPufferfish::Place, // item::FISH_ID_BLOWFISH
    &AcFsMuPufferfish::Place, // item::FISH_ID_PUFFER_FISH
    &AcFsMuKeepSwimming::Place, // item::FISH_ID_HORSE_MACKEREL
    &AcFsMuBaseMoveSea::Place, // item::FISH_ID_BARRED_KNIFEJAW
    &AcFsMuBaseMoveSea::Place, // item::FISH_ID_SEA_BASS
    &AcFsMuBaseMoveSea::Place, // item::FISH_ID_RED_SNAPPER
    &AcFsMuFlatfish::Place, // item::FISH_ID_DAB
    &AcFsMuFlatfish::Place, // item::FISH_ID_OLIVE_FLOUNDER
    &AcFsMuSquid::Place, // item::FISH_ID_SQUID
    &AcFsMuMoray::Place, // item::FISH_ID_MORAY_EEL
    &AcFsMuMoray::Place, // item::FISH_ID_RIBBON_EEL
    &AcFsMuBaseMoveSea::Place, // item::FISH_ID_FOOTBALL_FISH
    &AcFsMuKeepSwimming::Place, // item::FISH_ID_TUNA
    &AcFsMuKeepSwimming::Place, // item::FISH_ID_BLUE_MARLIN
    &AcFsMuKeepSwimming::Place, // item::FISH_ID_GIANT_TREVALLY
    &AcFsMuRay::Place, // item::FISH_ID_RAY
    &AcFsMuSunfish::Place, // item::FISH_ID_OCEAN_SUNFISH
    &AcFsMuShark::Place, // item::FISH_ID_HAMMERHEAD_SHARK
    &AcFsMuShark::Place, // item::FISH_ID_SHARK
    &AcFsMuBaseMoveSea::Place, // item::FISH_ID_SAW_SHARK
    &AcFsMuShark::Place, // item::FISH_ID_WHALE_SHARK
    &AcFsMuOarfish::Place, // item::FISH_ID_OARFISH
    &AcFsMuBaseMoveSea::Place, // item::FISH_ID_COELACANTH
    &AcFishMuseumBase::Place, // item::FISH_ID_EMPTY_CAN
    &AcFishMuseumBase::Place, // item::FISH_ID_BOOT
    &AcFishMuseumBase::Place, // item::FISH_ID_OLD_TIRE
    &AcFishMuseumBase::Place, // item::FISH_ID_WATER_EGG
    &AcFsMuSeaSimple::Place, // item::FISH_ID_SEAWEED
    &AcFsMuSeaSimple::Place, // item::FISH_ID_SEA_GRAPES
    &AcFsMuSeaSimple::Place, // item::FISH_ID_SEA_URCHIN
    &AcFsMuSeaSimple::Place, // item::FISH_ID_ACORN_BARNACLE
    &AcFsMuSeaSimple::Place, // item::FISH_ID_OYSTER
    &AcFsMuSeaSimple::Place, // item::FISH_ID_TURBAN_SHELL
    &AcFsMuSeaSimple::Place, // item::FISH_ID_ABALONE
    &AcFsMuSeaSimple::Place, // item::FISH_ID_EAR_SHELL
    &AcFsMuSeaSimple::Place, // item::FISH_ID_CLAM
    &AcFsMuSeaSimple::Place, // item::FISH_ID_PEARL_OYSTER
    &AcFsMuSeaScallop::Place, // item::FISH_ID_SCALLOP
    &AcFsMuSeaSimple::Place, // item::FISH_ID_SEA_ANEMONE
    &AcFsMuSeaSimple::Place, // item::FISH_ID_SEA_STAR
    &AcFsMuSeaMollusc::Place, // item::FISH_ID_SEA_CUCUMBER
    &AcFsMuSeaMollusc::Place, // item::FISH_ID_SEA_SLUG
    &AcFsMuSeaMollusc::Place, // item::FISH_ID_FLATWORM
    &AcFsMuSeaShrimp::Place, // item::FISH_ID_MANTIS_SHRIMP
    &AcFsMuSeaShrimp::Place, // item::FISH_ID_SWEET_SHRIMP
    &AcFsMuSeaShrimp::Place, // item::FISH_ID_TIGER_PRAWN
    &AcFsMuSeaLobster::Place, // item::FISH_ID_SPINY_LOBSTER
    &AcFsMuSeaLobster::Place, // item::FISH_ID_LOBSTER
    &AcFsMuSeaCrab::Place, // item::FISH_ID_SNOW_CRAB
    &AcFsMuSeaCrab::Place, // item::FISH_ID_HORSEHAIR_CRAB
    &AcFsMuSeaCrab::Place, // item::FISH_ID_RED_KING_CRAB
    &AcFsMuSeaCrabSp::Place, // item::FISH_ID_SPIDER_CRAB
    &AcFsMuSeaSimple::Place, // item::FISH_ID_OCTOPUS
    &AcFsMuSeaConger::Place, // item::FISH_ID_SPOTTED_GARDEN_EEL
    &AcFsMuSeaSimple::Place, // item::FISH_ID_CHAMBERED_NAUTILUS
    &AcFsMuSeaSimple::Place, // item::FISH_ID_HORSESHOE_CRAB
    &AcFsMuSeaSimple::Place, // item::FISH_ID_GIANT_ISOPOD
    &AcFishMuseumBase::Place, // item::FISH_ID_DEEP_SEA_EGG
    &AcFishCommon::PlaceNone2, // item::FISH_ID_NUM
};

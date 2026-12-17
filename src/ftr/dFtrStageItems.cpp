#include "field/dFdInfo.h"
#include "field/dField.h"
#include "field/field_Extern.h"
#include "ftr/ftr_Extern.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvGardenPlus.h"

// The furniture that is always in a room (names are ours).

namespace {
// the layer of the items
const u8 LAYER_GROUND = 0;
} // namespace

// 0x00167F18 (name is ours)
void ftr::PlaceStageFtr()
{
    Field* field = FdInfo::GetCurrentField();
    if (field == NULL) {
        return;
    }
    const stage::Name stage = stage::GetCurrent();
    if (stage::IsKind(stage::KIND_TRAIN_STATION_ENVIRONMENT, stage)) {
        const SvFgName locker(static_cast<SvFgName::ID>(SvFgName::NAME_TRAIN_STATION_LOCKER));
        field->PlaceItem(locker, 12, 11, LAYER_GROUND);
        SvFgName trashCan(static_cast<SvFgName::ID>(SvFgName::NAME_TRASH_CAN));
        SetFtrOrientation(&trashCan, 2);
        field->PlaceItem(trashCan, 12, 10, LAYER_GROUND);
        const SvFgName extinguisher(static_cast<SvFgName::ID>(SvFgName::NAME_EXTINGUISHER));
        field->PlaceItem(extinguisher, 3, 10, LAYER_GROUND);
        SvFgName bench(static_cast<SvFgName::ID>(SvFgName::NAME_UNI_DIRECTIONAL_CHAIR_INVISIBLE));
        SetFtrOrientation(&bench, 1);
        field->PlaceItem(bench, 3, 11, LAYER_GROUND);
        field->PlaceItem(bench, 3, 12, LAYER_GROUND);
        field->PlaceItem(bench, 3, 13, LAYER_GROUND);
    } else if (stage::IsKind(stage::KIND_CAFE_ENVIRONMENT, stage)) {
        SvFgName stool(static_cast<SvFgName::ID>(SvFgName::NAME_STOOL));
        SetFtrOrientation(&stool, 2);
        field->PlaceItem(stool, 3, 12, LAYER_GROUND);
        field->PlaceItem(stool, 4, 12, LAYER_GROUND);
        field->PlaceItem(stool, 5, 12, LAYER_GROUND);
        const SvFgName pothos(static_cast<SvFgName::ID>(SvFgName::NAME_POTHOS));
        field->PlaceItem(pothos, 2, 12, LAYER_GROUND);
        SvFgName chairLeft(static_cast<SvFgName::ID>(SvFgName::NAME_CAFE_DINING_CHAIR_INVISIBLE));
        SetFtrOrientation(&chairLeft, 1);
        SvFgName chairRight(static_cast<SvFgName::ID>(SvFgName::NAME_CAFE_DINING_CHAIR_INVISIBLE));
        SetFtrOrientation(&chairRight, 3);
        field->PlaceItem(chairLeft, 9, 11, LAYER_GROUND);
        field->PlaceItem(chairLeft, 9, 12, LAYER_GROUND);
        field->PlaceItem(chairRight, 11, 11, LAYER_GROUND);
        field->PlaceItem(chairRight, 11, 12, LAYER_GROUND);
    } else if (stage == stage::NAME_RECYCLE_SHOP) {
        const SvFgName chair(static_cast<SvFgName::ID>(SvFgName::NAME_RETAIL_CHAIR_INVISIBLE));
        field->PlaceItem(chair, 9, 5, LAYER_GROUND);
        field->PlaceItem(chair, 13, 6, LAYER_GROUND);
    } else if (stage::IsKind(stage::KIND_RV_CAR_ENVIRONMENT, stage)) {
        SvFgName rightChair(static_cast<SvFgName::ID>(SvFgName::NAME_RV_RIGHT_CHAIR_INVISIBLE));
        SetFtrOrientation(&rightChair, 3);
        field->PlaceItem(rightChair, 5, 9, LAYER_GROUND);
        SvFgName leftChair(static_cast<SvFgName::ID>(SvFgName::NAME_RV_LEFT_CHAIR_INVISIBLE));
        SetFtrOrientation(&leftChair, 3);
        field->PlaceItem(leftChair, 5, 12, LAYER_GROUND);
        SvFgName radio(static_cast<SvFgName::ID>(SvFgName::NAME_RV_RADIO_INVISIBLE));
        SetFtrOrientation(&radio, 1);
        field->PlaceItem(radio, 4, 10, LAYER_GROUND);
    } else if (stage == stage::NAME_OFFICE) {
        const SvFgName chair(static_cast<SvFgName::ID>(SvFgName::NAME_TOWN_HALL_CHAIR_INVISIBLE));
        SvFgName sofa(static_cast<SvFgName::ID>(SvFgName::NAME_TOWN_HALL_CHAIR_INVISIBLE));
        SetFtrOrientation(&sofa, 3);
        const SvFgName sunflower(static_cast<SvFgName::ID>(SvFgName::NAME_SUNFLOWER));
        const SvFgName globe(static_cast<SvFgName::ID>(SvFgName::NAME_COOL_GLOBE));
        field->PlaceItem(chair, 8, 6, LAYER_GROUND);
        field->PlaceItem(sunflower, 9, 10, LAYER_GROUND);
        field->PlaceItem(sofa, 10, 12, LAYER_GROUND);
        field->PlaceItem(sofa, 10, 13, LAYER_GROUND);
        field->PlaceItem(globe, 5, 4, LAYER_GROUND);
        // the plants of the variant of the town hall (Func6CBA2C)
        SvFgName plant0(SvFgName::s_Empty);
        SvFgName plant1(SvFgName::s_Empty);
        switch (Func6CBA2C()) {
        case 0:
            plant0.SetName(SvFgName::NAME_PINE_BONSAI);
            plant1.SetName(SvFgName::NAME_CALADIUM);
            break;
        case 1:
            plant0.SetName(SvFgName::NAME_MUGHO_BONSAI);
            plant1.SetName(SvFgName::NAME_SNAKE_PLANT);
            break;
        case 2:
            plant0.SetName(SvFgName::NAME_PONDEROSA_BONSAI);
            plant1.SetName(SvFgName::NAME_BELLPOINT);
            break;
        case 3:
            plant0.SetName(SvFgName::NAME_PLUM_BONSAI);
            plant1.SetName(SvFgName::NAME_WEEPING_FIG);
            break;
        }
        field->PlaceItem(plant0, 7, 4, LAYER_GROUND);
        field->PlaceItem(plant1, 5, 13, LAYER_GROUND);
    } else if (stage == stage::NAME_RESET_MONITORING_CENTER) {
        const SvFgName toilet(static_cast<SvFgName::ID>(SvFgName::NAME_TOILET));
        field->PlaceItem(toilet, 1, 1, LAYER_GROUND);
        field->PlaceItem(toilet, 2, 1, LAYER_GROUND);
    } else if (stage == stage::NAME_CAMP_NPC && Func6CC54C()) {
        // (the tent of the camping villager)
        const SvFgName lantern(static_cast<SvFgName::ID>(SvFgName::NAME_LANTERN));
        const SvFgName backpack(static_cast<SvFgName::ID>(SvFgName::NAME_BACKPACK));
        field->PlaceItem(lantern, 6, 10, LAYER_GROUND);
        field->PlaceItem(backpack, 9, 10, LAYER_GROUND);
    } else if (stage == stage::NAME_DREAM) {
        const SvFgName couch(static_cast<SvFgName::ID>(SvFgName::NAME_DREAM_SUITE_COUCH_INVISIBLE));
        field->PlaceItem(couch, 6, 7, LAYER_GROUND);
        SvFgName bed(static_cast<SvFgName::ID>(SvFgName::NAME_DREAM_SUITE_BED_INVISIBLE));
        SetFtrOrientation(&bed, 3);
        field->PlaceItem(bed, 9, 10, LAYER_GROUND);
        const SvFgName cacao(static_cast<SvFgName::ID>(SvFgName::NAME_CACAO_TREE));
        field->PlaceItem(cacao, 10, 6, LAYER_GROUND);
        SvFgName caladium(static_cast<SvFgName::ID>(SvFgName::NAME_CALADIUM));
        SetFtrOrientation(&caladium, 2);
        field->PlaceItem(caladium, 6, 6, LAYER_GROUND);
        SetFtrOrientation(&caladium, 3);
        field->PlaceItem(caladium, 7, 6, LAYER_GROUND);
    } else if (stage == stage::NAME_MUSEUM_SHOP) {
        const SvFgName locker(static_cast<SvFgName::ID>(SvFgName::NAME_MUSEUM_LOCKER));
        field->PlaceItem(locker, 10, 5, LAYER_GROUND);
        field->PlaceItem(locker, 11, 5, LAYER_GROUND);
    } else if (stage == stage::NAME_POST_OFFICE) {
        SvFgName bellpoint(static_cast<SvFgName::ID>(SvFgName::NAME_BELLPOINT));
        SetFtrOrientation(&bellpoint, 1);
        field->PlaceItem(bellpoint, 5, 13, LAYER_GROUND);
        const SvFgName snakePlant(static_cast<SvFgName::ID>(SvFgName::NAME_SNAKE_PLANT));
        field->PlaceItem(snakePlant, 10, 13, LAYER_GROUND);
    } else if (stage == stage::NAME_BEAUTY_SALON) {
        SvFgName bench(static_cast<SvFgName::ID>(SvFgName::NAME_UNI_DIRECTIONAL_CHAIR_INVISIBLE));
        SetFtrOrientation(&bench, 1);
        field->PlaceItem(bench, 10, 9, LAYER_GROUND);
        field->PlaceItem(bench, 10, 11, LAYER_GROUND);
        field->PlaceItem(bench, 5, 12, LAYER_GROUND);
        field->PlaceItem(bench, 5, 13, LAYER_GROUND);
    } else if (stage::IsKind(stage::KIND_CLUB, stage)) {
        SvFgName chairFront(static_cast<SvFgName::ID>(SvFgName::NAME_SLEEK_CHAIR));
        SetFtrOrientation(&chairFront, 2);
        SvFgName chairRight(static_cast<SvFgName::ID>(SvFgName::NAME_SLEEK_CHAIR));
        SetFtrOrientation(&chairRight, 3);
        SvFgName chairLeft(static_cast<SvFgName::ID>(SvFgName::NAME_SLEEK_CHAIR));
        SetFtrOrientation(&chairLeft, 1);
        if (stage == stage::NAME_CLUB444_LIVE) {
            field->PlaceItem(chairFront, 5, 7, LAYER_GROUND);
            field->PlaceItem(chairFront, 10, 7, LAYER_GROUND);
            field->PlaceItem(chairFront, 6, 8, LAYER_GROUND);
            field->PlaceItem(chairFront, 7, 8, LAYER_GROUND);
            field->PlaceItem(chairFront, 8, 8, LAYER_GROUND);
            field->PlaceItem(chairFront, 9, 8, LAYER_GROUND);
        } else if (stage == stage::NAME_CLUB444_DJKK || stage == stage::NAME_CLUB444) {
            field->PlaceItem(chairLeft, 4, 11, LAYER_GROUND);
            field->PlaceItem(chairLeft, 4, 12, LAYER_GROUND);
            field->PlaceItem(chairLeft, 4, 13, LAYER_GROUND);
            field->PlaceItem(chairRight, 11, 11, LAYER_GROUND);
            field->PlaceItem(chairRight, 11, 12, LAYER_GROUND);
            field->PlaceItem(chairRight, 11, 13, LAYER_GROUND);
            // the gyroids of the club
            const SvClubLol* club = &GetGardenData()->townData.shops.clubLol;
            if (club != NULL) {
                field->PlaceItem(club->gyroids[0], 5, 2, LAYER_GROUND);
                field->PlaceItem(club->gyroids[1], 6, 2, LAYER_GROUND);
                field->PlaceItem(club->gyroids[2], 9, 2, LAYER_GROUND);
                field->PlaceItem(club->gyroids[3], 10, 2, LAYER_GROUND);
            }
            if (stage == stage::NAME_CLUB444_DJKK) {
                SvFgName table(static_cast<SvFgName::ID>(SvFgName::NAME_DJ_KK_TABLE));
                SetFtrOrientation(&table, 2);
                field->PlaceItem(table, 8, 4, LAYER_GROUND);
            } else if (stage == stage::NAME_CLUB444) {
                SvFgName vacuum(static_cast<SvFgName::ID>(SvFgName::NAME_VACUUM_CLEANER));
                SetFtrOrientation(&vacuum, 1);
                field->PlaceItem(vacuum, 4, 10, LAYER_GROUND);
            }
        }
    } else if (stage == stage::NAME_SHOE_SHOP) {
        const SvFgName aloe(static_cast<SvFgName::ID>(SvFgName::NAME_ALOE));
        field->PlaceItem(aloe, 5, 13, LAYER_GROUND);
    } else if (stage == stage::NAME_MUSEUM_FISH_2) {
        SvFgName cushion(static_cast<SvFgName::ID>(SvFgName::NAME_MUSEUM_CUSHION_CHAIR_INVISIBLE));
        SetFtrOrientation(&cushion, 3);
        field->PlaceItem(cushion, 2, 12, LAYER_GROUND);
        field->PlaceItem(cushion, 2, 13, LAYER_GROUND);
        SetFtrOrientation(&cushion, 1);
        field->PlaceItem(cushion, 3, 12, LAYER_GROUND);
        field->PlaceItem(cushion, 3, 13, LAYER_GROUND);
    } else if (stage == stage::NAME_TOUR_DESK) {
        SvFgName chair(static_cast<SvFgName::ID>(SvFgName::NAME_ISLAND_HUT_CHAIR_INVISIBLE));
        SetFtrOrientation(&chair, 1);
        field->PlaceItem(chair, 3, 9, LAYER_GROUND);
        field->PlaceItem(chair, 3, 11, LAYER_GROUND);
        SetFtrOrientation(&chair, 3);
        field->PlaceItem(chair, 6, 9, LAYER_GROUND);
        field->PlaceItem(chair, 6, 11, LAYER_GROUND);
        SvFgName bellpoint(static_cast<SvFgName::ID>(SvFgName::NAME_BELLPOINT));
        SetFtrOrientation(&bellpoint, 3);
        field->PlaceItem(bellpoint, 13, 10, LAYER_GROUND);
    } else if (stage == stage::NAME_CHIP_TUTORIAL) {
        const SvFgName desk(static_cast<SvFgName::ID>(SvFgName::NAME_WHITE_OFFICE_DESK));
        field->PlaceItem(desk, 7, 9, LAYER_GROUND);
        const SvFgName sunflower(static_cast<SvFgName::ID>(SvFgName::NAME_SUNFLOWER));
        field->PlaceItem(sunflower, 6, 9, LAYER_GROUND);
        SvFgName billboard(static_cast<SvFgName::ID>(SvFgName::NAME_BILLBOARD));
        SetFtrOrientation(&billboard, 0);
        field->PlaceItem(billboard, 7, 6, LAYER_GROUND);
    }
}

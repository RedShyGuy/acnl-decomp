#pragma once

#include "decomp.h"

namespace isfactory {
// the types of the tours (GetTourType; names after the builders that CreateBuilder makes for them, the comments give the
// English names of the tours after Nookipedia "Island Tours" / Thonky; each type has three levels Easy/Official/Elite)
enum TourType : s8
{
    TOUR_TYPE_NONE = -1,            // no tour (GetTourType of the tour -1, TourData::GetCurrentTourType off a tour)
    TOUR_TYPE_HIDE_AND_SEEK = 0,    // Hide-and-Seek Tour
    TOUR_TYPE_FLOWER_PICKING = 1,   // Gardening Tour
    TOUR_TYPE_FISHING = 2,          // the fishing tours
    TOUR_TYPE_INSECT_CATCHING = 3,  // the bug-catching tours
    TOUR_TYPE_BALLOON = 4,          // Balloon-Hunt Tour
    TOUR_TYPE_TREASURE_HUNT = 5,    // Item-Matching Tour (each treasure is buried twice; SYS_Player 81/82: "I made a pair!")
    TOUR_TYPE_PIKOHAN = 6,          // Hammer Tour (pikohan = toy hammer)
    TOUR_TYPE_MAZE = 7,             // Labyrinth Tour
    TOUR_TYPE_MINING = 8,           // Ore-Hunter Tour
    TOUR_TYPE_FOSSIL_DIG = 9,       // Fossil Finder's / Fossil Hunter's Tour (with huts, see ishutfact2)
    TOUR_TYPE_DIVING = 10,          // the free-diving tours
    TOUR_TYPE_BORROWING_RACE = 11,  // Scavenger Tour (with huts, see ishutfact2)
    TOUR_TYPE_NUM = 12,
};
} // namespace isfactory

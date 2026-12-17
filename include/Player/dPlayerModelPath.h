#pragma once

#include "decomp.h"

class SvFgName;

// The paths of the model files of the clothes of the players: "Player/<part>_mdl/<model name>.bcres" with the model
// name of the outfit parameters (item::GetOutfitModelName), built in a function-local static string; NULL: the item
// has no model (names are ours).
const char* GetTopsModelPath(const SvFgName* item); // 0x001768C8
const char* GetShoesModelPath(const SvFgName* item); // 0x00179978
// (only items of item::CLOTHES_PART_BOTTOMS)
const char* GetBottomsModelPath(const SvFgName* item); // 0x0017C3D0

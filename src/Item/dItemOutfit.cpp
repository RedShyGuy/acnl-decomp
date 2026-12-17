// the copies of the outfit helpers in the common area (names are ours)
#include "Sv/dSvFgName.h"
#include "item/item_Api.h"

// 0x0076BB44 (name is ours)
item::ClothesPart GetItemClothesPart(const SvFgName* item)
{
    const item::OutfitParam* param = item::GetOutfitParam(item);
    if (param == NULL) {
        return item::CLOTHES_PART_NONE;
    }
    if (param->part >= item::CLOTHES_PART_NUM) {
        return item::CLOTHES_PART_NONE;
    }
    return static_cast<item::ClothesPart>(param->part);
}

// 0x0076C9A0 (name is ours)
const char* item::GetOutfitModelName(const SvFgName* item)
{
    item::OutfitParam* param = const_cast<item::OutfitParam*>(item::GetOutfitParam(item));
    if (param == NULL) {
        return NULL;
    }
    param->modelName[8] = '\0';
    if (param->modelName[0] == '\0') {
        return NULL;
    }
    return param->modelName;
}

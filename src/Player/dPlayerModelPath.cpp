#include "Player/dPlayerModelPath.h"
#include "Sv/dSvFgName.h"
#include "item/item_Api.h"

#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"

// the formats of the paths (pointers in .data, each behind the guard of its string; not in the unnamed namespace,
// GCC would fold them)
// 0x00954F84
const char* s_BottomsModelFormat = "Player/btms_mdl/%s.bcres";
// 0x00954FA8
const char* s_ShoesModelFormat = "Player/shoe_mdl/%s.bcres";
// 0x00954FB0
const char* s_TopsModelFormat = "Player/tops_mdl/%s.bcres";

// 0x001768C8 (name is ours)
const char* GetTopsModelPath(const SvFgName* item)
{
    // 0x00AB0658 (guard 0x00954FAC)
    static sead::FixedSafeString<64> s_TopsModelPath;
    if (!item->IsUsual()) {
        return NULL;
    }
    const char* name = item::GetOutfitModelName(item);
    if (name == NULL) {
        return NULL;
    }
    {
        sead::StringFormatter formatter(&s_TopsModelPath);
        formatter.append(s_TopsModelFormat);
        formatter.append(name);
        formatter.flush();
    }
    return s_TopsModelPath.getCString();
}

// 0x00179978 (name is ours)
const char* GetShoesModelPath(const SvFgName* item)
{
    // 0x00AB060C (guard 0x00954FA4)
    static sead::FixedSafeString<64> s_ShoesModelPath;
    if (!item->IsUsual()) {
        return NULL;
    }
    const char* name = item::GetOutfitModelName(item);
    if (name == NULL) {
        return NULL;
    }
    {
        sead::StringFormatter formatter(&s_ShoesModelPath);
        formatter.append(s_ShoesModelFormat);
        formatter.append(name);
        formatter.flush();
    }
    return s_ShoesModelPath.getCString();
}

// 0x0017C3D0 (name is ours)
const char* GetBottomsModelPath(const SvFgName* item)
{
    // 0x00AB05C0 (guard 0x00954F80)
    static sead::FixedSafeString<64> s_BottomsModelPath;
    if (GetItemClothesPart(item) != item::CLOTHES_PART_BOTTOMS) {
        return NULL;
    }
    const char* name = item::GetOutfitModelName(item);
    if (name == NULL) {
        return NULL;
    }
    {
        sead::StringFormatter formatter(&s_BottomsModelPath);
        formatter.append(s_BottomsModelFormat);
        formatter.append(name);
        formatter.flush();
    }
    return s_BottomsModelPath.getCString();
}

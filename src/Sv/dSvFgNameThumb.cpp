// The items of the save data (SvFgName, Sv/dSvFgName.h; names are ours). The Thumb part (built with -mthumb -mfloat-
// abi=softfp, see CMakeLists.txt).
asm(".eabi_attribute Tag_ABI_VFP_args, 3");

#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"

// 0x00111F84 (name is ours)
bool SvFgName::IsFurnitureOfType(u32 type) const
{
    if (Func30B658()) {
        const u32 itemType = GetFurnitureType();
        if (itemType != 13 && itemType == type) {
            return true;
        }
    }
    return false;
}

// 0x001126A0 (name is ours)
bool SvFgName::Func1126A0() const
{
    if (IsEmpty()) {
        return false;
    }
    if (!Func30B658()) {
        return false;
    }
    switch (GetKind()) {
    case item::KIND_DUMMY_FTR:
    case item::KIND_TOPS:
    case item::KIND_CAP:
    case item::KIND_ACCE:
    case item::KIND_UMBRELLA:
    case item::KIND_INSECT:
    case item::KIND_FISH:
    case item::KIND_FOSSIL:
    case item::KIND_HANIWA:
    case item::KIND_FRUIT:
    case item::KIND_SHELL:
    case item::KIND_FLOWER:
    case item::KIND_PICTURE:
    case item::KIND_FAKE_PICTURE:
    case item::KIND_SCULPTURE:
    case item::KIND_FAKE_SCULPTURE:
        return true;
    default:
        return false;
    }
}

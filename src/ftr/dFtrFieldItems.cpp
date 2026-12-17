#include "Ac/dAcFtr.h"
#include "Ac/dAcFtrExtern.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "field/dField.h"
#include "ftr/ftr_Extern.h"
#include "Item/item_Api.h"
#include "Sc/dScStageExtern.h"
#include "Sv/dSvFgName.h"

// Items of the fields of the rooms (names are ours).

namespace {

// the shape of the item (ParamItemEntry::shape & 15; 5 and more count as SHAPE_1X1)
DECOMP_ALWAYS_INLINE u8 GetShapeOf(const item::ParamItemEntry* entry)
{
    const u8 shape = entry->shape & 15;
    if (shape >= AcFtr::SHAPE_NUM) {
        return AcFtr::SHAPE_1X1;
    }
    return shape;
}

} // namespace

// 0x0016E088 (name is ours)
void ftr::MoveFgItem(Field* src, Field* dst, stage::Name srcStage, stage::Name dstStage, s32 srcX, s32 srcZ, s32 dstX,
                     s32 dstZ, s32 dx, s32 dz, bool skipKind4)
{
    const SvFgName* item = src->GetFg(srcX, srcZ, 0);
    if (item == NULL) {
        return;
    }
    const item::ParamItemEntry* entry = item::GetParamItemEntry(*item);
    if (entry == NULL) {
        return;
    }
    if (Func7493C4(entry) == 4 && skipKind4) {
        return;
    }
    dst->PlaceItem(*item, dstX, dstZ, 0);
    src->PlaceItem(SvFgName::s_Empty, srcX, srcZ, 0);
    if (GetShapeOf(entry) == AcFtr::SHAPE_2X1) {
        // (item is read again after the unit was emptied, as in the original)
        dst->PlaceItem(*item, dstX + dx, dstZ + dz, 0);
        src->PlaceItem(SvFgName::s_Empty, srcX + dx, srcZ + dz, 0);
    }
    Func319770(dstX, dstZ, 0, Func583604(srcX, srcZ, 0, srcStage), dstStage);
}

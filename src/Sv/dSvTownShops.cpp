#include "Sv/dSvTown.h"

#include "fgobj/fgobj_Api.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "ftr/dFtrApi.h"
#include "stage/stage_Api.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "time/time_Api.h"

// 0x005CE224 (name is ours)
void SvTownShops::Clear()
{
    shopZakka.Clear();
    Func314144(&unk_0x179A4);
    Func109FF4(ablesItems);
    Func2A809C(labellesItems);
    Func10B38C(&unk_0x132C0);
    Func10A7FC(reddItems);
    Func108B54(&kicks);
    Func20D8E4(unk_0x13428);
    Func10AB28(reTailPremiumItems);
    Func10AF5C(&museumShopUnlockState);
    Func10B6CC(nooksHomeItems);
    Func108A98(&gracie);
    clubLol.Clear();
    Func108444(&dreamSuiteUnlockStatus);
    Func10A4A4(&fortuneTellerUnlockStatus);
    Func10B438(&unk_0x17981[0xB]);
    Func20D628(islandShopItems);
    Func10B1E0(&unk_0x17A24);
    Func106BAC(campground.shopItems);
    unk_0x17A4C = SvDate();
    unk_0x17A50 = 0;
    for (u32 i = 0; i < 16; i++) {
        unk_0x17A54[i] = 0;
    }
}

// 0x001CDEF0 (name is ours)
void SvUpdateShopsUnk17A50()
{
    if (g_pSvCurrentPlayer != NULL && g_pSvCurrentPlayer->playerFlags.finishedFirstDay) {
        const nn::fnd::DateTimeParameters* date = time::GetCurrentDate();
        if (static_cast<u32>(date->hour - 7) < 15) {
            GetGardenData()->townData.shops.unk_0x17A50 = 1;
            return;
        }
    }
    GetGardenData()->townData.shops.unk_0x17A50 = 0;
}

// 0x001E4AE0 (name is ours)
void SetDreamSuiteUnlockStatus(u8* status, u8 value)
{
    switch (value) {
    case 0:
        break;
    case 1:
        GetGardenData()->townData.townFlags.unk_0x3_5 = 1;
        GetGardenData()->townData.history.AddKindToday(SvTownHistory::KIND_DREAM_SUITE);
        break;
    }
    *status = value;
}

// 0x001E4B34 (name is ours)
void SvGracieShop::SellItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster)
{
    if (index >= 0x12) {
        return;
    }
    SvFgName item = isItemSold[index] ? SvFgName(static_cast<SvFgName::ID>(Func303BD4(&items[index])
                                                                               ? SvFgName::NAME_GRACIE_SOLD_OUT_SIGN_WALL
                                                                               : SvFgName::NAME_GRACIE_SOLD_OUT_SIGN))
                                      : items[index];
    if (isItemSold[index] == 0) {
        isItemSold[index] = 1;
        if (stage::GetCurrent() == stage) {
            if (Func30B658(&item)) {
                if (Func303BD4(&item)) {
                    ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_GRACIE_WALL, isIgnoreMaster);
                } else {
                    ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_GRACIE, isIgnoreMaster);
                }
            } else {
                Field* field = FdInfo::GetCurrentField();
                if (field != NULL) {
                    field->PlaceItem(SvFgName(SvFgName::NAME_GRACIE_SOLD_OUT_SIGN), x, z, 0);
                    fgobj::RefreshUnit(x, z, true);
                }
            }
        }
    }
}

// 0x001E4CA4 (name is ours)
void SvKicksShop::SellItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster)
{
    if (index >= 6) {
        return;
    }
    SvFgName item = isItemSold[index] ? SvFgName(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN) : items[index];
    if (isItemSold[index] == 0) {
        isItemSold[index] = 1;
        if (stage::GetCurrent() == stage) {
            if (Func30B658(&item)) {
                if (Func303BD4(&item)) {
                    ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_NOOKLINGS_WALL, isIgnoreMaster);
                } else {
                    ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_GENERAL, isIgnoreMaster);
                }
            } else {
                Field* field = FdInfo::GetCurrentField();
                if (field != NULL) {
                    field->PlaceItem(SvFgName(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN), x, z, 0);
                    fgobj::RefreshUnit(x, z, true);
                }
            }
        }
    }
}

#include "ftr/dFtrHaniwaMenu.h"
#include "Bs/dBsMenuMgr.h"
#include "Other/dControl2Button.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvPlayer.h"
#include "script/dItemFilters.h"

// 0x001BA350 (name is ours)
void ftr::GetHaniwaMenuResult(SvFgName* item)
{
    *item = SvFgName::s_Empty;
    if (BsMenuMgr::s_Result == Control2Button::BUTTON_RIGHT) {
        const SvPlayer* player = SvGetCurrentPlayer();
        *item = player == NULL ? SvFgName::s_Empty : *player->inventory.GetItem(BsMenuMgr::s_SelectedSlot);
    }
    BsMenuMgr::s_DisabledPocketSlots = 0;
}

// 0x001BA3C4 (name is ours)
bool ftr::OpenHaniwaMenu()
{
    // menu 31 is one of the BsMenuItemSelect menus (MENU_ITEM_SELECT_FIRST..LAST); its own name is open
    return BsMenuMgr::Func6D3D90(BsMenuMgr::GetPocketSlotMask(FilterHaniwa), 31, BsMenuMgr::s_MenuParam);
}

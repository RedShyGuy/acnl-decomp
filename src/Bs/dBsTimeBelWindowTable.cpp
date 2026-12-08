#include "Bs/dBsTimeBelWindow.h"
#include "Bs/dBsMenuMgr.h"

// (the constant tables of BsTimeBelWindow in a file of their own, so that GCC does not fold them into the code)

// 0x00857A64
const u8 BsTimeBelWindow::s_MenuKinds[5] = {
    BsMenuMgr::MENU_BORROW_THING_LIST, BsMenuMgr::MENU_SIGN_LIST_VILLAGER, BsMenuMgr::MENU_SIGN_LIST_LIVE_VENUE,
    BsMenuMgr::MENU_BINGO_CARD_0,      BsMenuMgr::MENU_BINGO_CARD_1,
};

// 0x00857B1C
const s32 BsTimeBelWindow::s_KindMax[KIND_NUM] = {0, 99, 999, 999, 9999, 999, 99, 999, 999999, 9, 4};

// 0x00857B48
const u32 BsTimeBelWindow::s_MoneyFinishSounds[MONEY_KIND_NONE] = {
    SE_SYS_MONEY_ROLL_F, SE_SYS_MONEY_ROLL_F, SE_SYS_TOUR_MEDAL_ROLL_F, SE_SYS_GAME_COIN_ROLL_F, SE_SYS_TICKET_NUM_ROLL_F,
};

// 0x00857B5C
const u32 BsTimeBelWindow::s_MoneyRollSounds[MONEY_KIND_NONE] = {
    SE_SYS_MONEY_ROLL, SE_SYS_MONEY_ROLL, SE_SYS_TOUR_MEDAL_ROLL, SE_SYS_GAME_COIN_ROLL, SE_SYS_TICKET_NUM_ROLL,
};

// 0x00857BD4
const u32 BsTimeBelWindow::s_TourCountdownSounds[6] = {
    SE_SYS_TIMER_CLOCK_4, SE_SYS_TIMER_CLOCK_5, SE_SYS_TIMER_CLOCK_6,
    SE_SYS_TIMER_CLOCK_7, SE_SYS_TIMER_CLOCK_8, SE_SYS_TIMER_CLOCK_9,
};

// 0x00857BEC
const u32 BsTimeBelWindow::s_WeedCountdownSounds[6] = {
    SE_SYS_TIMER_CLOCK_9, SE_SYS_TIMER_CLOCK_8, SE_SYS_TIMER_CLOCK_7,
    SE_SYS_TIMER_CLOCK_6, SE_SYS_TIMER_CLOCK_5, SE_SYS_TIMER_CLOCK_4,
};

// 0x00857C04
const u32 BsTimeBelWindow::s_CountdownSounds[6] = {
    SE_SYS_TIMER_CLOCK_4, SE_SYS_TIMER_CLOCK_5, SE_SYS_TIMER_CLOCK_6,
    SE_SYS_TIMER_CLOCK_7, SE_SYS_TIMER_CLOCK_8, SE_SYS_TIMER_CLOCK_9,
};

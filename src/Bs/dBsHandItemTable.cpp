#include "Bs/dBsHandItem.h"

// The states of the items of BsHandItem (in their own file: GCC would fold them otherwise).

// 0x009503D0
BsHandItem::Item::StateFuncs BsHandItem::Item::s_StateFuncs[STATE_NUM] = {
    {&BsHandItem::Item::EnterPlayerAppear, &BsHandItem::Item::UpdatePlayerAppear},
    {&BsHandItem::Item::EnterPlayerHold, &BsHandItem::Item::UpdatePlayerHold},
    {&BsHandItem::Item::EnterToPlayer, &BsHandItem::Item::UpdateToPlayer},
    {&BsHandItem::Item::EnterPlayerVanish, &BsHandItem::Item::UpdatePlayerVanish},
    {&BsHandItem::Item::EnterNpcAppear, &BsHandItem::Item::UpdateNpcAppear},
    {&BsHandItem::Item::EnterNpcHold, &BsHandItem::Item::UpdateNpcHold},
    {&BsHandItem::Item::EnterNpcHoldNear, &BsHandItem::Item::UpdateNpcHoldNear},
    {&BsHandItem::Item::EnterToNpc, &BsHandItem::Item::UpdateToNpc},
    {&BsHandItem::Item::EnterNpcVanish, &BsHandItem::Item::UpdateNpcVanish},
    {&BsHandItem::Item::EnterNpcMouth, &BsHandItem::Item::UpdateNpcMouth},
    {&BsHandItem::Item::EnterNpc2Appear, &BsHandItem::Item::UpdateNpc2Appear},
    {&BsHandItem::Item::EnterNpc2Hold, &BsHandItem::Item::UpdateNpc2Hold},
    {&BsHandItem::Item::EnterNpc2HoldNear, &BsHandItem::Item::UpdateNpc2HoldNear},
    {&BsHandItem::Item::EnterToNpc2, &BsHandItem::Item::UpdateToNpc2},
    {&BsHandItem::Item::EnterNpc2Vanish, &BsHandItem::Item::UpdateNpc2Vanish},
    {&BsHandItem::Item::EnterNpc2VanishLate, &BsHandItem::Item::UpdateNpc2VanishLate},
    {&BsHandItem::Item::EnterEnd, &BsHandItem::Item::UpdateEnd},
    {&BsHandItem::Item::EnterFree, &BsHandItem::Item::UpdateFree},
    {&BsHandItem::Item::EnterToFree, &BsHandItem::Item::UpdateToFree},
};

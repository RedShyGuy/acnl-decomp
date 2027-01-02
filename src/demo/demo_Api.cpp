#include "demo/demo_Api.h"
#include "Player/dPlayerApi.h"
#include "Ac/dAcPlayer.h"
#include "Bs/dBsDemoCancelMgr.h"
#include "Other/dDemoActor.h"
#include "demo/dOrderList.h"
#include "demo/demo_Extern.h"
#include "netgame/dPacketId.h"
#include "netgame/netgame_Api.h"
#include "stage/stage_Api.h"

#include <string.h>
#include "field/dStrcMap.h"

namespace demo {
// 0x009526B0
BitFlag<3> s_Flags;
// 0x009526B4
u32 s_ActorId;
// 0x009526B8
u32 s_PartnerId;
// 0x009526BC
Order* s_pCurrentOrder;
// 0x009526C0
s32 s_Counter;
// 0x009526C4
u32 s_PendingActorId;

namespace {
// a new order in the list
inline bool MakeOrder(u32 partnerId, u32 actorId, OrderID id, u8 priority, u8 param)
{
    Order* order = s_OrderList.Alloc();
    if (order == NULL) {
        return false;
    }
    order->m_PartnerId = partnerId;
    order->m_ActorId = actorId;
    order->m_Id = id;
    order->m_Priority = priority;
    order->m_Param = param;
    order->m_State = ORDER_STATE_QUEUED;
    s_OrderList.InsertByPriority(order);
    return true;
}

// an order for the player
inline bool MakePlayerOrder(OrderID id, u8 priority)
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return false;
    }
    return MakeOrder(0, static_cast<DemoActor*>(player)->GetId(), id, priority, 0);
}

// the current order is of the kind and has not ended
inline bool IsOrderRunning(OrderID id)
{
    return CheckOrder(id) && s_pCurrentOrder->m_Result != 1;
}

// the end of the current order of the kind
inline bool EndOrder(OrderID id)
{
    if (!CheckOrder(id)) {
        return false;
    }
    s_pCurrentOrder->m_Result = 1;
    return true;
}
} // namespace

// 0x00316DA4 (name after libgarden)
bool CheckOrder(OrderID id, bool checkState)
{
    Order* order = s_pCurrentOrder;
    if (order == NULL) {
        return false;
    }
    if (checkState) {
        if (order->m_State != ORDER_STATE_RUNNING) {
            return false;
        }
        if (order->m_Result == 2) {
            return false;
        }
    }
    if (id == REVOKED_PLAYER_CONTROL) {
        return true;
    }
    return order->m_Id == id;
}

// 0x00316D98 (name is ours)
bool IsAnyOrder()
{
    return CheckOrder(REVOKED_PLAYER_CONTROL);
}

// 0x0052C498 (name is ours)
void UpdateStarted()
{
    Order* order = s_pCurrentOrder;
    if (order != NULL && order->m_State == ORDER_STATE_STARTED && s_OrderFunctions[order->m_Id].update(order)) {
        s_pCurrentOrder->m_State = ORDER_STATE_RUNNING;
    }
}

// 0x0052C4EC (name is ours)
OrderID GetCurrentOrderId()
{
    if (s_pCurrentOrder == NULL) {
        return REVOKED_PLAYER_CONTROL;
    }
    return static_cast<OrderID>(s_pCurrentOrder->m_Id);
}

// 0x0052C508 (name is ours)
void Initialize(bool all)
{
    s_OrderList.Reset();
    s_pCurrentOrder = NULL;
    s_ActorId = 0;
    s_PartnerId = 0;
    s_Counter = 0;
    if (all) {
        s_Flags.Fill(false);
        s_PendingActorId = 0;
    }
}

// 0x0052C550 (name is ours)
bool ConsumeFlag1()
{
    if (!s_Flags.Test(FLAG_1)) {
        return false;
    }
    s_Flags.On(FLAG_0);
    s_Flags.Clear(FLAG_1);
    return true;
}

// 0x0052C588 (name is ours)
void StartNextOrder()
{
    if (s_pCurrentOrder != NULL) {
        return;
    }
    for (Order* order = s_OrderList.GetFirst(); order != NULL;
         order = static_cast<Order*>(order->m_pNext)) {
        if (s_OrderFunctions[order->m_Id].start(order)) {
            s_OrderList.Erase(order);
            s_pCurrentOrder = order;
            order->m_State = ORDER_STATE_STARTED;
            return;
        }
    }
}

// 0x0052C600 (name is ours)
bool IsOrder5Running()
{
    return IsOrderRunning(ORDER_5);
}

// 0x0052C63C (name is ours)
void SetFlag2()
{
    s_Flags.On(FLAG_2);
}

// 0x0052C654 (name is ours)
bool MakeOrder13()
{
    return MakePlayerOrder(ORDER_13, 4);
}

// 0x0052C6C8 (name after libgarden)
bool MakeOrderPlayerThink(u8 param)
{
    if (CheckOrder(REVOKED_PLAYER_CONTROL)) {
        return false;
    }
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return false;
    }
    return MakeOrder(0, static_cast<DemoActor*>(player)->GetId(), PLAYER_THINK, 4, param);
}

// 0x0052C750 (name is ours)
bool MakeOrderWarp()
{
    if (CheckOrder(REVOKED_PLAYER_CONTROL)) {
        return false;
    }
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return false;
    }
    return MakeOrder(0, static_cast<DemoActor*>(player)->GetId(), WARP, 0, 0);
}

// 0x0052C7D8 (name is ours)
bool MakeOrderSave()
{
    return MakePlayerOrder(SAVE, 4);
}

// 0x0052C84C (name is ours)
bool MakeOrderInteract(DemoActor* actor)
{
    u32 actorId = 0;
    u32 partnerId = actor->GetId();
    return MakeOrder(partnerId, actorId, INTERACT, 3, 0);
}

// 0x0052C8A8 (name is ours)
bool IsCreditsRunning()
{
    return IsOrderRunning(CREDITS);
}

// 0x0052C8E4 (name is ours)
bool EndOrder5()
{
    if (!CheckOrder(ORDER_5)) {
        return false;
    }
    s_pCurrentOrder->m_Result = 1;
    return true;
}

// 0x0052C914 (name is ours)
DemoActor* GetTalkActor()
{
    if (!CheckOrder(INTERACT) && !CheckOrder(DEFAULT_TALK)) {
        return NULL;
    }
    if (s_PartnerId != 0) {
        return FindDemoActor(s_PartnerId);
    }
    return FindDemoActor(s_ActorId);
}

// 0x0052C96C (name is ours)
void ClearFlag2()
{
    s_Flags.Clear(FLAG_2);
}

// 0x0052CA8C (name is ours)
bool MakeOrder11()
{
    return MakePlayerOrder(ORDER_11, 4);
}

// 0x0052CB00 (name is ours)
void StartFirstOrder()
{
    ResetLocks();
    s_OrderList.Reset();
    s_pCurrentOrder = NULL;
    s_ActorId = 0;
    s_PartnerId = 0;
    s_Counter = 0;
    Order* order = s_OrderList.Alloc();
    const u32 structureId = GetEntranceStructureActorId();
    order->m_ActorId = 0;
    order->m_State = ORDER_STATE_RUNNING;
    order->m_Result = 4;
    order->m_Priority = 2;
    order->m_PartnerId = structureId;
    if (structureId != 0) {
        order->m_Id = ORDER_3;
        order->m_Result = 8;
    } else {
        order->m_Id = ORDER_0;
        order->m_Result = 5;
    }
    s_pCurrentOrder = order;
}

// 0x0052CB84 (name is ours)
bool MakeOrderDefaultTalk(DemoActor* actor)
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return false;
    }
    return MakeOrder(static_cast<DemoActor*>(player)->GetId(), actor->GetId(), DEFAULT_TALK, 3, 0);
}

// 0x0052CC00 (name after libgarden)
bool RevokeNetgameLockOrder()
{
    if (!CheckOrder(NETGAME_LOCK)) {
        return false;
    }
    s_pCurrentOrder->m_Result = 1;
    return true;
}

// 0x0052CC30 (name is ours)
bool EndCredits()
{
    if (!CheckOrder(CREDITS)) {
        return false;
    }
    s_pCurrentOrder->m_Result = 1;
    return true;
}

// 0x0052CC60 (name is ours)
bool MakeOrder9()
{
    if (s_Flags.Test(FLAG_2)) {
        return false;
    }
    ::Func5C3998();
    return MakePlayerOrder(ORDER_9, 5);
}

// 0x0052CCF4 (name is ours)
bool IsCounterRunning()
{
    return s_Counter > 0;
}

// 0x0052CD10 (name is ours)
bool EndOrder13()
{
    return EndOrder(ORDER_13);
}

// 0x0052CD44 (name is ours)
bool EndPlayerThink()
{
    if (!CheckOrder(PLAYER_THINK)) {
        return false;
    }
    s_pCurrentOrder->m_Result = 1;
    return true;
}

// 0x0052CD74 (name after libgarden)
bool MakeOrderNetgameLock()
{
    if (PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false) == NULL) {
        return false;
    }
    if (CheckOrder(REVOKED_PLAYER_CONTROL)) {
        return false;
    }
    if (!PlayerCanInterruptAction()) {
        return false;
    }
    Order* order = s_OrderList.Alloc();
    if (order == NULL) {
        return false;
    }
    // (the current order at once, not queued)
    order->m_PartnerId = 0;
    order->m_ActorId = 0;
    order->m_Id = NETGAME_LOCK;
    order->m_Priority = 0;
    order->m_Param = 0;
    order->m_State = ORDER_STATE_RUNNING;
    order->m_Result = 4;
    s_pCurrentOrder = order;
    PlayerInterruptAction();
    return true;
}

// 0x0052CE08 (name is ours)
bool EndSave()
{
    return EndOrder(SAVE);
}

// 0x0052CE3C (name is ours)
bool EndTalk(DemoActor* actor)
{
    if (stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent()) ||
        stage::IsKind(stage::KIND_MINI_GAME, stage::GetCurrent())) {
        return true;
    }
    if (!CheckOrder(INTERACT) && !CheckOrder(DEFAULT_TALK)) {
        return false;
    }
    if (actor->GetId() != s_pCurrentOrder->m_ActorId) {
        return false;
    }
    s_pCurrentOrder->m_Result = 1;
    return true;
}

// 0x0052CED8 (name is ours)
void SetPartner(DemoActor* actor)
{
    s_PartnerId = actor->GetId();
}

// 0x0052CEF0 (name is ours)
u8 GetAnswer(u8 request)
{
    if (request == 2) {
        return 1;
    }
    if (request == 4) {
        return 3;
    }
    if (request == 6) {
        return 5;
    }
    if (request == 8) {
        return 7;
    }
    return 1;
}

// 0x0052CF24 (name is ours)
DemoActor* GetActor()
{
    if (!CheckOrder(INTERACT) && !CheckOrder(DEFAULT_TALK)) {
        return NULL;
    }
    if (s_ActorId == 0) {
        return NULL;
    }
    return FindDemoActor(s_ActorId);
}

// 0x0052CF70 (name is ours)
bool MakeOrderDefaultTalk3(DemoActor* actor)
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return false;
    }
    return MakeOrder(static_cast<DemoActor*>(player)->GetId(), actor->GetId(), DEFAULT_TALK, 3, 3);
}

// 0x0052CFEC (name is ours)
bool EndOrder11()
{
    return EndOrder(ORDER_11);
}

// 0x0052D020 (name after libgarden)
bool MakeOrderIslandForceLeaveThink()
{
    if (CheckOrder(REVOKED_PLAYER_CONTROL)) {
        return false;
    }
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return false;
    }
    return MakeOrder(0, static_cast<DemoActor*>(player)->GetId(), ISLAND_FORCE_LEAVE_THINK, 4, 0);
}

// 0x0052D0A8 (name is ours)
bool EndOrder0Or3()
{
    if (!CheckOrder(ORDER_0) && !CheckOrder(ORDER_3)) {
        return false;
    }
    if (s_pCurrentOrder->m_Result == 5) {
        s_pCurrentOrder->m_Result = 1;
        return true;
    }
    return false;
}

// 0x0052D0FC (name is ours)
bool MakeOrderDefaultTalk1(DemoActor* actor)
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return false;
    }
    return MakeOrder(static_cast<DemoActor*>(player)->GetId(), actor->GetId(), DEFAULT_TALK, 3, 1);
}

// 0x0052D178 (name is ours)
bool MakeOrderDefaultTalk2(DemoActor* actor)
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return false;
    }
    return MakeOrder(static_cast<DemoActor*>(player)->GetId(), actor->GetId(), DEFAULT_TALK, 3, 2);
}

// 0x0052D1F4 (name is ours)
bool MakeOrder5(bool force)
{
    if (!force && CheckOrder(REVOKED_PLAYER_CONTROL)) {
        return false;
    }
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return false;
    }
    return MakeOrder(0, static_cast<DemoActor*>(player)->GetId(), ORDER_5, 1, 0);
}

// 0x0052D28C (name is ours)
bool MakeOrderDefaultTalk4(DemoActor* actor)
{
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return false;
    }
    return MakeOrder(static_cast<DemoActor*>(player)->GetId(), actor->GetId(), DEFAULT_TALK, 3, 4);
}

// 0x0052D308 (name is ours)
bool IsFlag1()
{
    return s_Flags.Test(FLAG_1);
}

// 0x0052D320 (name is ours)
bool MakeOrderCredits()
{
    if (CheckOrder(REVOKED_PLAYER_CONTROL)) {
        return false;
    }
    AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
    if (player == NULL) {
        return false;
    }
    return MakeOrder(0, static_cast<DemoActor*>(player)->GetId(), CREDITS, 1, 0);
}

// 0x0052D3A8 (name is ours)
bool SetPendingActor(u32 actorId)
{
    if (s_PendingActorId != 0) {
        return false;
    }
    s_PendingActorId = actorId;
    return true;
}

// 0x0052D3C8 (name is ours)
bool EndIslandForceLeaveThink(u8 param)
{
    if (!CheckOrder(ISLAND_FORCE_LEAVE_THINK)) {
        return false;
    }
    s_pCurrentOrder->m_Result = 1;
    s_pCurrentOrder->m_Param = param;
    return true;
}

// 0x0052D404 (name is ours)
bool EndTalk3(DemoActor* actor)
{
    if (stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent())) {
        return true;
    }
    if (!CheckOrder(INTERACT) && !CheckOrder(DEFAULT_TALK)) {
        return false;
    }
    if (actor->GetId() != s_pCurrentOrder->m_ActorId || netgame::IsMultiPlayer()) {
        return false;
    }
    s_pCurrentOrder->m_Result = 3;
    return true;
}

// 0x0052D49C (name is ours)
void ClearFlag0()
{
    s_Flags.Clear(FLAG_0);
}

// 0x0052DFFC (name is ours)
void UpdateEnding()
{
    Order* order = s_pCurrentOrder;
    if (order == NULL || order->m_State != ORDER_STATE_ENDING || !s_OrderFunctions[order->m_Id].finish(order)) {
        return;
    }
    if (s_PendingActorId != 0) {
        Order* talk = s_OrderList.Alloc();
        AcPlayer* player = PlayerGetActorEntry(netgame::PLAYER_NO_MY_NO, false);
        if (player != NULL) {
            talk->m_PartnerId = static_cast<DemoActor*>(player)->GetId();
            talk->m_ActorId = s_PendingActorId;
            talk->m_Id = DEFAULT_TALK;
            talk->m_State = ORDER_STATE_QUEUED;
            if (s_OrderFunctions[DEFAULT_TALK].start(talk)) {
                s_pCurrentOrder->Reset();
                s_pCurrentOrder = talk;
                talk->m_State = ORDER_STATE_STARTED;
                s_PendingActorId = 0;
                return;
            }
            talk->Reset();
            return;
        }
    }
    s_pCurrentOrder->Reset();
    s_pCurrentOrder = NULL;
    if (BsDemoCancelMgr::s_pInstance != NULL) {
        BsDemoCancelMgr::s_pInstance->Reset();
    }
}

// 0x0052E0F8 (name is ours)
void UpdateRunning()
{
    Order* order = s_pCurrentOrder;
    if (order != NULL && order->m_State == ORDER_STATE_RUNNING && s_OrderFunctions[order->m_Id].end(order)) {
        s_pCurrentOrder->m_State = ORDER_STATE_ENDING;
    }
}

// 0x0052E14C (name is ours)
void UpdateList()
{
    s_OrderList.Clear();
    if (s_Counter > 0) {
        s_Counter--;
    }
    ProcessNet();
}

// 0x0052E17C (name is ours)
bool IsTalking()
{
    return CheckOrder(INTERACT) || CheckOrder(DEFAULT_TALK);
}
} // namespace demo

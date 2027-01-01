// The functions of the kinds of orders (s_OrderFunctions: start, update, end, finish), spread over the code
// from 0x00165688 to 0x00189D70 (names are ours, after the kind and the step). The results (Order::m_Result) and the talk kinds
// (Order::m_1C) are numbers whose meaning is not known yet: 1 done, 4 talk accepted, 5 running, 6 the player puts the
// held item away, 7 the actor is busy, 8..10 the lock of order 3, 11 the host is asked, 12 finished.
#include "demo/demo_Api.h"
#include "demo/dOrder.h"
#include "demo/demo_Extern.h"
#include "Bs/dBsGrowUp.h"
#include "Bs/dBsMenuMgr.h"
#include "netgame/netgame_Api.h"
#include "Other/dDemoActor.h"
#include "Player/dPlayerApi.h"

namespace demo {

namespace {

// the actor gets the message; the host is told about it if the actor is locked and the player is a guest outside its
// stage
inline void NotifyActor(DemoActor* actor, u8 message)
{
    if (actor->IsFlag2() && IsGuestOutsideStage()) {
        SendRequest(actor->GetId(), message, 3);
    }
    actor->vf_0x50(message, netgame::PLAYER_NO_MAX);
}

// whether the actor is busy (result 7); else it starts the talk
inline bool IsActorBusy(Order* order, DemoActor* actor)
{
    if (actor->vf_0x6C()) {
        order->m_Result = 7;
        return true;
    }
    order->m_Result = 5;
    NotifyActor(actor, order->m_1C);
    return false;
}

} // namespace

// 0x0016DDC0 (name is ours)
u32 StartPlayerTalk(Order* order)
{
    if (!netgame::IsMultiplePlayer()) {
        DemoActor* accepting = DemoActor::FindAccepting(order->m_ActorId);
        if (accepting != NULL) {
            order->m_ActorId = accepting->GetId();
            order->m_1C = 6;
        }
    }
    DemoActor* actor = FindDemoActor(order->m_ActorId);
    if (actor->IsFlag2()) {
        if (IsGuestOutsideStage()) {
            SendRequest(order->m_ActorId, order->m_1C, 2);
            order->m_Result = 11;
        } else {
            if (order->m_1C == 4 && netgame::IsMultiplePlayer()) {
                DemoActor* self = FindDemoActor(order->m_ActorId);
                if (!self->vf_0x70(FindDemoActor(order->m_PartnerId))) {
                    return false;
                }
            }
            order->m_Result = 4;
        }
    } else {
        const u8 lock = RequestLock(order->m_ActorId);
        if (lock == 0) {
            order->m_Result = 11;
        } else if (lock == 1) {
            order->m_Result = 4;
        } else {
            return false;
        }
    }
    s_ActorId = order->m_ActorId;
    if (order->m_1C != 4) {
        return PlayerStartStandTalk();
    }
    if (order->m_Param == 4) {
        return PlayerStartSwimTalk();
    }
    if (order->m_Param == 3) {
        return PlayerStartLieTalk();
    }
    if (order->m_Param == 2) {
        return PlayerChangeToPoseTalk();
    }
    if (order->m_Param == 1) {
        return PlayerStartSitTalk();
    }
    return PlayerStartStandOrNetTalk();
}

// ORDER_0

// 0x001662A8 (name is ours)
u32 Order0Start(Order*)
{
    return false;
}

// 0x00165ED4 (name is ours)
bool Order0Update(Order*)
{
    return true;
}

// 0x00189CD4 (name is ours)
bool Order0End(Order* order)
{
    return !s_Flags.Test(FLAG_0) && order->m_Result == 1;
}

// 0x00189BF8 (name is ours)
bool Order0Finish(Order*)
{
    return true;
}

// INTERACT

// 0x00165BDC (name is ours)
u32 InteractStart(Order* order)
{
    if (s_Counter > 0) {
        return false;
    }
    DemoActor* partner = FindDemoActor(order->m_PartnerId);
    if (!PlayerCanStartStandTalk()) {
        return false;
    }
    order->m_1C = 2;
    DemoActor* actor = DemoActor::FindNearestInReach(partner);
    if (actor == NULL) {
        return false;
    }
    order->m_ActorId = actor->GetId();
    return StartPlayerTalk(order);
}

// 0x00165750 (name is ours)
bool InteractUpdate(Order* order)
{
    DemoActor* actor = FindDemoActor(order->m_ActorId);
    if (actor == NULL) {
        order->m_Result = 2;
        return true;
    }
    if (order->m_Result == 11) {
        const u8 net = GetNetResult();
        if (net == 1) {
            order->m_Result = 4;
        } else if (net == 2) {
            order->m_Result = 2;
            return true;
        } else {
            return false;
        }
    }
    switch (order->m_Result) {
    case 4: {
        actor->vf_0x50(GetAnswer(order->m_1C), netgame::PLAYER_NO_MAX);
        const u32 state = actor->GetState();
        if (state != 2) {
            PlayerStartPutawayHeldItem(state == 1 ? 1 : 3, 0);
            order->m_Result = 6;
            return false;
        }
        return !IsActorBusy(order, actor);
    }
    case 6:
        if (!Func5C1E18()) {
            return false;
        }
        return !IsActorBusy(order, actor);
    case 7:
        return !IsActorBusy(order, actor);
    default:
        return true;
    }
}

// the talk is told to end (results 1, 2: done; 3: the actor gets the messages 7 and 8)
// 0x00189B74 (name is ours)
bool InteractEnd(Order* order)
{
    switch (order->m_Result) {
    case 1:
    case 2:
        return true;
    case 3: {
        DemoActor* actor = FindDemoActor(order->m_ActorId);
        actor->vf_0x50(7, netgame::PLAYER_NO_MAX);
        actor->vf_0x50(8, netgame::PLAYER_NO_MAX);
        order->m_Result = 5;
        return false;
    }
    case 5:
        return false;
    default:
        return true;
    }
}

// the talk ends: the actor is told and unlocked
// 0x001894C8 (name is ours)
bool InteractFinish(Order* order)
{
    s_Counter = 5;
    if (order->m_Result != 12) {
        if (!PlayerEndDemoAction()) {
            return false;
        }
        if (order->m_Result == 1) {
            DemoActor* actor = FindDemoActor(order->m_ActorId);
            if (actor != NULL) {
                NotifyActor(actor, 14);
                if (!actor->IsFlag2()) {
                    Unlock();
                }
            }
        }
        s_ActorId = 0;
        s_PartnerId = 0;
        order->m_Result = 12;
    }
    return true;
}

// DEFAULT_TALK

// 0x001662B0 (name is ours)
u32 DefaultTalkStart(Order* order)
{
    if (order->m_Param == 4) {
        if (!PlayerCanStartSwimTalk()) {
            return false;
        }
    } else if (order->m_Param == 3) {
        if (!PlayerCanStartLieTalk()) {
            return false;
        }
    } else if (order->m_Param == 2) {
        if (!Func5C67A0()) {
            return false;
        }
    } else if (order->m_Param == 1) {
        if (!PlayerCanStartSitTalk()) {
            return false;
        }
    } else if (!Func5C3F40()) {
        return false;
    }
    order->m_1C = 4;
    return StartPlayerTalk(order);
}

// (a nop that falls into InteractUpdate)
// 0x0016574C (name is ours)
bool DefaultTalkUpdate(Order* order)
{
    return InteractUpdate(order);
}

// 0x00189CF4 (name is ours)
bool DefaultTalkEnd(Order* order)
{
    switch (order->m_Result) {
    case 1:
    case 2:
        return true;
    case 3: {
        DemoActor* actor = FindDemoActor(order->m_ActorId);
        actor->vf_0x50(7, netgame::PLAYER_NO_MAX);
        actor->vf_0x50(8, netgame::PLAYER_NO_MAX);
        order->m_Result = 5;
        return false;
    }
    case 5:
        return false;
    default:
        return true;
    }
}

// 0x00189C00 (name is ours)
bool DefaultTalkFinish(Order* order)
{
    s_Counter = 5;
    if (order->m_Result != 12) {
        if (!PlayerEndDemoAction()) {
            return false;
        }
        if (order->m_Result == 1) {
            DemoActor* actor = FindDemoActor(order->m_ActorId);
            if (actor != NULL) {
                NotifyActor(actor, 14);
                if (!actor->IsFlag2()) {
                    Unlock();
                }
            }
        }
        s_ActorId = 0;
        s_PartnerId = 0;
        order->m_Result = 12;
    }
    return true;
}

// ORDER_3

// 0x00165B20 (name is ours)
u32 Order3Start(Order*)
{
    return false;
}

// 0x0016571C (name is ours)
bool Order3Update(Order*)
{
    return true;
}

// (8: lock the partner, 9: wait for the host, 10: locked, the partner gets the message 9)
// 0x00189A5C (name is ours)
bool Order3End(Order* order)
{
    if (order->m_Result == 8) {
        if (FindDemoActor(order->m_PartnerId) == NULL) {
            return false;
        }
        const u8 lock = RequestLock(order->m_PartnerId);
        if (lock == 0) {
            order->m_Result = 9;
        } else if (lock == 1) {
            order->m_Result = 10;
        } else if (lock == 2) {
            return false;
        }
    }
    if (order->m_Result == 9) {
        switch (GetNetResult()) {
        case 1:
            order->m_Result = 10;
            break;
        case 2:
            order->m_Result = 8;
            return false;
        default:
            return false;
        }
    }
    if (order->m_Result == 10) {
        order->m_Result = 5;
        DemoActor* partner = FindDemoActor(order->m_PartnerId);
        if (partner != NULL) {
            partner->vf_0x50(9, netgame::PLAYER_NO_MAX);
        }
    }
    return order->m_Result == 1;
}

// 0x001894A4 (name is ours)
bool Order3Finish(Order*)
{
    Unlock();
    return true;
}

// WARP

// 0x00165BB4 (name is ours)
u32 WarpStart(Order*)
{
    return true;
}

// 0x0016573C (name is ours)
bool WarpUpdate(Order*)
{
    return true;
}

// 0x00189B5C (name is ours)
bool WarpEnd(Order*)
{
    return false;
}

// 0x001894BC (name is ours)
bool WarpFinish(Order*)
{
    return true;
}

// ORDER_5 and CREDITS (the same functions)

// 0x0016DDB0 (name is ours)
u32 Order5Start(Order* order)
{
    order->m_Result = 5;
    return true;
}

// 0x0016CB28 (name is ours)
bool Order5Update(Order*)
{
    return true;
}

// 0x00168E10 (name is ours)
bool Order5End(Order* order)
{
    return order->m_Result == 1;
}

// 0x00167F10 (name is ours)
bool Order5Finish(Order*)
{
    return true;
}

// PLAYER_THINK

// (m_Param: the menu to open while the player thinks)
// 0x00165B58 (name is ours)
u32 PlayerThinkStart(Order* order)
{
    if (BsMenuMgr::Get() == NULL) {
        return false;
    }
    if (!BsMenuMgr::Get()->IsAllMenusClosed()) {
        return false;
    }
    if (!PlayerStartThink()) {
        return false;
    }
    if (order->m_Param != BsMenuMgr::MENU_NO_PROCESS) {
        BsMenuMgr::Get()->CreateMenuProcess(static_cast<BsMenuMgr::Menu>(order->m_Param), 0);
    }
    order->m_Result = 5;
    return true;
}

// 0x00165734 (name is ours)
bool PlayerThinkUpdate(Order*)
{
    return true;
}

// 0x00189B4C (name is ours)
bool PlayerThinkEnd(Order* order)
{
    return order->m_Result == 1;
}

// 0x001894B8 (name is ours)
bool PlayerThinkFinish(Order*)
{
    return PlayerEndDemoAction();
}

// ISLAND_FORCE_LEAVE_THINK

// 0x0016C9E0 (name is ours)
u32 IslandForceLeaveThinkStart(Order* order)
{
    if (BsMenuMgr::Get() == NULL) {
        return false;
    }
    if (!PlayerStartThink()) {
        return false;
    }
    order->m_Result = 5;
    return true;
}

// 0x00169B80 (name is ours)
bool IslandForceLeaveThinkUpdate(Order*)
{
    return true;
}

// 0x0016635C (name is ours)
bool IslandForceLeaveThinkEnd(Order* order)
{
    return order->m_Result == 1;
}

// (m_Param: the player disappears)
// 0x00166270 (name is ours)
bool IslandForceLeaveThinkFinish(Order* order)
{
    if (order->m_Param != 0) {
        return PlayerDisappearIfControlled();
    }
    return PlayerEndDemoAction();
}

// ORDER_9

// 0x00168DD4 (name is ours)
u32 Order9Start(Order*)
{
    if (!Func5C4948()) {
        return false;
    }
    if (!PlayerStartStandOrSwimTalk()) {
        return false;
    }
    BsGrowUp::TransitionAfterGrowUp();
    s_Flags.On(FLAG_1);
    return true;
}

// 0x0016636C (name is ours)
bool Order9Update(Order*)
{
    return true;
}

// 0x00165688 (name is ours)
bool Order9End(Order*)
{
    return false;
}

// SAVE

// 0x00165BBC (name is ours)
u32 SaveStart(Order*)
{
    if (!Func5C37F4()) {
        return false;
    }
    if (!PlayerStartAnyTalk()) {
        return false;
    }
    return true;
}

// 0x00165744 (name is ours)
bool SaveUpdate(Order*)
{
    return true;
}

// 0x00189B64 (name is ours)
bool SaveEnd(Order* order)
{
    return order->m_Result == 1;
}

// 0x001894C4 (name is ours)
bool SaveFinish(Order*)
{
    return PlayerEndDemoAction();
}

// ORDER_11

// 0x00166288 (name is ours)
u32 Order11Start(Order*)
{
    if (!Func5C37F4()) {
        return false;
    }
    if (!PlayerStartAnyTalk()) {
        return false;
    }
    return true;
}

// 0x00165ECC (name is ours)
bool Order11Update(Order*)
{
    return true;
}

// 0x00189CC4 (name is ours)
bool Order11End(Order* order)
{
    return order->m_Result == 1;
}

// 0x00189BF4 (name is ours)
bool Order11Finish(Order*)
{
    return PlayerEndDemoAction();
}

// NETGAME_LOCK

// 0x00169B54 (name is ours)
u32 NetgameLockStart(Order*)
{
    return false;
}

// 0x00168EFC (name is ours)
bool NetgameLockUpdate(Order*)
{
    return true;
}

// 0x00165C90 (name is ours)
bool NetgameLockEnd(Order* order)
{
    return order->m_Result == 1;
}

// 0x00165B1C (name is ours)
bool NetgameLockFinish(Order*)
{
    return PlayerEndDemoAction();
}

// ORDER_13

// 0x00165B28 (name is ours)
u32 Order13Start(Order* order)
{
    if (!Func5C3820()) {
        return false;
    }
    if (!PlayerStartRoomEdit()) {
        return false;
    }
    order->m_Result = 4;
    return true;
}

// 0x00165724 (name is ours)
bool Order13Update(Order* order)
{
    order->m_Result = 5;
    return true;
}

// 0x00189B3C (name is ours)
bool Order13End(Order* order)
{
    return order->m_Result == 1;
}

// 0x001894B4 (name is ours)
bool Order13Finish(Order*)
{
    return PlayerEndDemoAction();
}
} // namespace demo

// 0x005C1534 (name is ours)
bool PlayerEndDemoActionEntry(demo::Order* /* order */)
{
    return PlayerEndDemoAction();
}

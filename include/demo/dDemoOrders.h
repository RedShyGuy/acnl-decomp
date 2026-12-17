#pragma once

#include "decomp.h"

// The functions of the kinds of orders (s_OrderFunctions: start, update, end, finish; names are ours, after the kind and
// the step; src/demo/dDemoOrders.cpp).
namespace demo {
class Order;

// the player starts the talk with the actor of the order (by the talk kind m_1C and the pose m_Param)
u32 StartPlayerTalk(Order* order); // 0x0016DDC0
bool Order0Start(Order* order); // 0x001662A8
bool Order0Update(Order* order); // 0x00165ED4
bool Order0End(Order* order); // 0x00189CD4
bool Order0Finish(Order* order); // 0x00189BF8
bool InteractStart(Order* order); // 0x00165BDC
bool InteractUpdate(Order* order); // 0x00165750
bool InteractEnd(Order* order); // 0x00189B74
bool InteractFinish(Order* order); // 0x001894C8
bool DefaultTalkStart(Order* order); // 0x001662B0
bool DefaultTalkUpdate(Order* order); // 0x0016574C
bool DefaultTalkEnd(Order* order); // 0x00189CF4
bool DefaultTalkFinish(Order* order); // 0x00189C00
bool Order3Start(Order* order); // 0x00165B20
bool Order3Update(Order* order); // 0x0016571C
bool Order3End(Order* order); // 0x00189A5C
bool Order3Finish(Order* order); // 0x001894A4
bool WarpStart(Order* order); // 0x00165BB4
bool WarpUpdate(Order* order); // 0x0016573C
bool WarpEnd(Order* order); // 0x00189B5C
bool WarpFinish(Order* order); // 0x001894BC
bool Order5Start(Order* order); // 0x0016DDB0
bool Order5Update(Order* order); // 0x0016CB28
bool Order5End(Order* order); // 0x00168E10
bool Order5Finish(Order* order); // 0x00167F10
bool PlayerThinkStart(Order* order); // 0x00165B58
bool PlayerThinkUpdate(Order* order); // 0x00165734
bool PlayerThinkEnd(Order* order); // 0x00189B4C
bool PlayerThinkFinish(Order* order); // 0x001894B8
bool IslandForceLeaveThinkStart(Order* order); // 0x0016C9E0
bool IslandForceLeaveThinkUpdate(Order* order); // 0x00169B80
bool IslandForceLeaveThinkEnd(Order* order); // 0x0016635C
bool IslandForceLeaveThinkFinish(Order* order); // 0x00166270
bool Order9Start(Order* order); // 0x00168DD4
bool Order9Update(Order* order); // 0x0016636C
bool Order9End(Order* order); // 0x00165688
bool SaveStart(Order* order); // 0x00165BBC
bool SaveUpdate(Order* order); // 0x00165744
bool SaveEnd(Order* order); // 0x00189B64
bool SaveFinish(Order* order); // 0x001894C4
bool Order11Start(Order* order); // 0x00166288
bool Order11Update(Order* order); // 0x00165ECC
bool Order11End(Order* order); // 0x00189CC4
bool Order11Finish(Order* order); // 0x00189BF4
bool NetgameLockStart(Order* order); // 0x00169B54
bool NetgameLockUpdate(Order* order); // 0x00168EFC
bool NetgameLockEnd(Order* order); // 0x00165C90
bool NetgameLockFinish(Order* order); // 0x00165B1C
bool Order13Start(Order* order); // 0x00165B28
bool Order13Update(Order* order); // 0x00165724
bool Order13End(Order* order); // 0x00189B3C
bool Order13Finish(Order* order); // 0x001894B4
} // namespace demo

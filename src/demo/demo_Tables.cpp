// the table of the kinds of orders (in its own file: GCC would fold it into the functions)
#include "demo/demo_Api.h"
#include "Player/dPlayerApi.h"
#include "demo/demo_Extern.h"
#include "demo/dDemoOrders.h"

namespace demo {
// 0x0085F250
extern const OrderFunctions s_OrderFunctions[ORDER_ID_NUM] = {
    {Order0Start, Order0Update, Order0End, Order0Finish}, // ORDER_0
    {InteractStart, InteractUpdate, InteractEnd, InteractFinish}, // INTERACT
    {DefaultTalkStart, DefaultTalkUpdate, DefaultTalkEnd, DefaultTalkFinish}, // DEFAULT_TALK
    {Order3Start, Order3Update, Order3End, Order3Finish}, // ORDER_3
    {WarpStart, WarpUpdate, WarpEnd, WarpFinish}, // WARP
    {Order5Start, Order5Update, Order5End, Order5Finish}, // ORDER_5
    {Order5Start, Order5Update, Order5End, Order5Finish}, // CREDITS
    {PlayerThinkStart, PlayerThinkUpdate, PlayerThinkEnd, PlayerThinkFinish}, // PLAYER_THINK
    {IslandForceLeaveThinkStart, IslandForceLeaveThinkUpdate, IslandForceLeaveThinkEnd, IslandForceLeaveThinkFinish}, // ISLAND_FORCE_LEAVE_THINK
    {Order9Start, Order9Update, Order9End, PlayerEndDemoActionEntry}, // ORDER_9
    {SaveStart, SaveUpdate, SaveEnd, SaveFinish}, // SAVE
    {Order11Start, Order11Update, Order11End, Order11Finish}, // ORDER_11
    {NetgameLockStart, NetgameLockUpdate, NetgameLockEnd, NetgameLockFinish}, // NETGAME_LOCK
    {Order13Start, Order13Update, Order13End, Order13Finish}, // ORDER_13
};
} // namespace demo

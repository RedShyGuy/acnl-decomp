#pragma once

#include "decomp.h"
#include "nn/nex/nex_Core.h"
#include "nn/nex/nex_PacketBundling.h"
#include "nn/nex/nex_StreamBundling.h"
#include "nn/nex/nex_TransportBufferThread.h"

// The globals of nex that pia reads (the monitoring data of inet::NatTraverser, the state check of
// inet::NexFacade::Startup): Core::s_ThreadMode, Core::s_IsTransportThreaded and the settings of
// the transport buffer threads.

// Old names of the settings, still used by inet_NatTraverser.cpp.
#define g_TransportBufferThreadSleepTime TransportBufferThread::s_SleepTime
#define g_TransportReceiveCount TransportBufferThread::s_ReceiveCount
#define g_TransportSendCount TransportBufferThread::s_SendCount
#define g_Unknown0x96C92B PacketBundling::s_Unknown0x96C92B

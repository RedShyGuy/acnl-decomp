// The times of the NAT traversal which the program can set (file name is ours)
#include "nn/pia/inet/inet_NexNatTraversalProtocol.h"
#include "nn/pia/common/common_Result.h"
#include "nn/pia/common/common_SessionBeginMonitoringContent.h"
#include "nn/pia/common/common_SessionStateMonitoringContent.h"
#include "nn/pia/common/common_String.h"
#include "nn/pia/common/common_TimeSpan.h"
#include "nn/pia/inet/inet_NatPortDetecter.h"
#include "nn/pia/inet/inet_NatProbeData.h"
#include "nn/pia/inet/inet_NatRelayInterface.h"
#include "nn/pia/inet/inet_NatTraverser.h"
#include "nn/pia/inet/inet_NexFacade.h"
#include "nn/pia/session/session_Mesh.h"
#include "nn/pia/session/session_ProcessUpdateMeshJob.h"
#include "nn/pia/transport/transport_PacketHandler.h"
#include "nn/pia/transport/transport_ProtocolMessageReader.h"
#include "nn/pia/transport/transport_ProtocolMessageWriter.h"
#include "nn/pia/transport/transport_StationConnectionInfoTable.h"

namespace nn {
namespace pia {
namespace inet {
// the interval of updateNatTraversal (in .data; name is ours)
// 0x0097E41C
s32 g_NatTraversalUpdateIntervalMSec = 300;
// a probe of a connected station is kept this long (name is ours)
// 0x0097FA10
s32 g_NatProbeKeepTimeMSec = 90000;
} // namespace inet
} // namespace pia
} // namespace nn

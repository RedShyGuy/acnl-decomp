#include "nn/pia/local/local_LocalNetworkFactory.h"
#include "nn/pia/local/local_LocalInputStream.h"
#include "nn/pia/local/local_LocalKickoutManageJob.h"
#include "nn/pia/local/local_LocalLeaveWithHostMigrationJobNew.h"
#include "nn/pia/local/local_LocalMatchBrowseMatchmakeJob.h"
#include "nn/pia/local/local_LocalMatchCreateSessionJob.h"
#include "nn/pia/local/local_LocalMatchDestroySessionJob.h"
#include "nn/pia/local/local_LocalMatchJoinSessionJob.h"
#include "nn/pia/local/local_LocalMatchLeaveSessionJob.h"
#include "nn/pia/local/local_LocalMatchMeshLayerController.h"
#include "nn/pia/local/local_LocalMatchUpdateApplicationDataJob.h"
#include "nn/pia/local/local_LocalOutputStream.h"
#include "nn/pia/local/local_LocalProcessHostMigrationJobNew.h"
#include "nn/pia/session/session_CreateMeshJob.h"
#include "nn/pia/session/session_JoinMeshJob.h"
#include "nn/pia/session/session_LeaveMeshJob.h"
#include "nn/pia/session/session_SignatureSettingStorage.h"
#include "nn/pia/transport/transport_ConnectStationJob.h"
#include "nn/pia/transport/transport_DisconnectStationJob.h"
#include "nn/pia/transport/transport_StationPacketHandler.h"

namespace nn {
namespace pia {
namespace local {
// 0x004180C4 | fefates:callseq
nn::pia::common::IPacketInput* nn::pia::local::LocalNetworkFactory::CreateInputStream()
{
    return new LocalInputStream();
}

// 0x004180F4
nn::pia::session::JoinMeshJob* nn::pia::local::LocalNetworkFactory::CreateJoinMeshJob()
{
    return new session::JoinMeshJob();
}

// 0x00418114
nn::pia::session::LeaveMeshJob* nn::pia::local::LocalNetworkFactory::CreateLeaveMeshJob()
{
    return new session::LeaveMeshJob();
}

// 0x00418134 | fefates:callseq
nn::pia::common::IPacketOutput* nn::pia::local::LocalNetworkFactory::CreateOutputStream()
{
    return new LocalOutputStream();
}

// 0x00418164 | fefates:callseq
nn::pia::session::CreateMeshJob* nn::pia::local::LocalNetworkFactory::CreateCreateMeshJob()
{
    return new session::CreateMeshJob();
}

// 0x00418184
nn::pia::transport::PacketHandler* nn::pia::local::LocalNetworkFactory::CreatePacketHandler()
{
    return new transport::StationPacketHandler();
}

// 0x004181A4
nn::pia::session::JointSessionJob* nn::pia::local::LocalNetworkFactory::CreateJointSessionJob()
{
    return NULL;
}

// 0x004181AC
nn::pia::session::KickoutManageJob* nn::pia::local::LocalNetworkFactory::CreateKickoutManageJob()
{
    return new LocalKickoutManageJob();
}

// 0x004181CC | fefates:callseq
nn::pia::transport::ConnectStationJob* nn::pia::local::LocalNetworkFactory::CreateConnectStationJob()
{
    return new transport::ConnectStationJob();
}

// 0x004181EC
nn::pia::session::ModifyAttributeJob* nn::pia::local::LocalNetworkFactory::CreateModifyAttributeJob()
{
    return NULL;
}

// 0x004181F4
nn::pia::session::JoinSessionJob* nn::pia::local::LocalNetworkFactory::CreateJoinSessionJob()
{
    return new LocalMatchJoinSessionJob();
}

// 0x00418214 | fefates:callseq
nn::pia::transport::DisconnectStationJob* nn::pia::local::LocalNetworkFactory::CreateDisconnectStationJob()
{
    return new transport::DisconnectStationJob();
}

// 0x00418234
nn::pia::session::LeaveSessionJob* nn::pia::local::LocalNetworkFactory::CreateLeaveSessionJob()
{
    return new LocalMatchLeaveSessionJob();
}

// 0x00418254
nn::pia::session::CreateSessionJob* nn::pia::local::LocalNetworkFactory::CreateCreateSessionJob()
{
    return new LocalMatchCreateSessionJob();
}

// 0x00418274
nn::pia::session::DestroySessionJob* nn::pia::local::LocalNetworkFactory::CreateDestroySessionJob()
{
    return new LocalMatchDestroySessionJob();
}

// 0x00418294
nn::pia::session::ProcessHostMigrationJob* nn::pia::local::LocalNetworkFactory::CreateProcessHostMigrationJob()
{
    return new LocalProcessHostMigrationJobNew();
}

// 0x004182B4
nn::pia::session::SignatureSettingStorage* nn::pia::local::LocalNetworkFactory::CreateSignatureSettingStorage()
{
    return new session::SignatureSettingStorage();
}

// 0x004182E4
nn::pia::session::UpdateSessionSettingJob* nn::pia::local::LocalNetworkFactory::CreateUpdateSessionSettingJob()
{
    return NULL;
}

// 0x004182EC
nn::pia::session::MeshLayerController* nn::pia::local::LocalNetworkFactory::CreateMeshLayerController()
{
    return new LocalMatchMeshLayerController();
}

// 0x00418318
nn::pia::session::UpdateApplicationDataJob* nn::pia::local::LocalNetworkFactory::CreateUpdateApplicationDataJob()
{
    return new LocalMatchUpdateApplicationDataJob();
}

// 0x00418338
nn::pia::session::LeaveWithHostMigrationJob* nn::pia::local::LocalNetworkFactory::CreateLeaveWithHostMigrationJob()
{
    return new LocalLeaveWithHostMigrationJobNew();
}

// 0x00418358
nn::pia::session::AutoMatchmakeJob* nn::pia::local::LocalNetworkFactory::CreateAutoMatchmakeJob()
{
    return NULL;
}

// 0x00418360
nn::pia::session::BrowseMatchmakeJob* nn::pia::local::LocalNetworkFactory::CreateBrowseMatchmakeJob()
{
    return new LocalMatchBrowseMatchmakeJob();
}

// 0x00418380
u16* nn::pia::local::LocalNetworkFactory::CreateStringBuffer(u32)
{
    return NULL;
}

// 0x00418388
nn::pia::session::ClearMatchmakeSystemPasswordJob* nn::pia::local::LocalNetworkFactory::CreateClearMatchmakeSystemPasswordJob()
{
    return NULL;
}

// 0x00418390
nn::pia::session::GenerateMatchmakeSystemPasswordJob* nn::pia::local::LocalNetworkFactory::CreateGenerateMatchmakeSystemPasswordJob()
{
    return NULL;
}

// 0x00418398
nn::pia::local::LocalNetworkFactory::LocalNetworkFactory()
{
    // only the vptr (in the original too)
}

// 0x004183B0
// 0x004183A8 (deleting dtor)
nn::pia::local::LocalNetworkFactory::~LocalNetworkFactory()
{
    // empty (in the original too)
}

// 0x0044EEF4
nn::Result nn::pia::local::LocalNetworkFactory::CreateProtocols()
{
    // no protocols of its own
    return nn::Result();
}

// 0x0044EEFC
nn::pia::common::MonitoringDataSender* nn::pia::local::LocalNetworkFactory::CreateMonitoringDataSender()
{
    return NULL;
}

// 0x0044EF04
nn::pia::transport::MissingStationHandler* nn::pia::local::LocalNetworkFactory::CreateMissingStationHandler()
{
    return NULL;
}

} // namespace local
} // namespace pia
} // namespace nn

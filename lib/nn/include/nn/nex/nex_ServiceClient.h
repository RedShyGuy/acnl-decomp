#pragma once

#include "decomp.h"
#include "nn/nex/nex_Credentials.h"
#include "nn/nex/nex_EndPoint.h"
#include "nn/nex/nex_ProtocolCallContext.h"
#include "nn/nex/nex_RVClientCore.h"
#include "nn/nex/nex_RootObject.h"
#include "nn/nex/nex_Scheduler.h"

namespace nn {
namespace nex {
class ClientProtocol;
class Credentials;
class EndPoint;
class ProtocolCallContext;
class ProtocolRegistry;

// The base of the clients of a back end: the default credentials (with the connections) of its
// protocols. The names of the members and of the functions without a reference name are ours.
// RTTI N2nn3nex13ServiceClientE @ 0x008CE290
// vtable 0x008FC990 (vptr 0x008FC998), offset_to_top 0, 10 entries
class ServiceClient : public ::nn::nex::RootObject
{
public:
    // id: the id of the client
    explicit ServiceClient(unsigned int id); // 0x0036D600
    virtual ~ServiceClient(); // 0x0036D6F4 slot 0x00 | fefates:bytes
    // 0x0036D6E4 slot 0x04 (deleting dtor)
    virtual void vf_0x08(); // 0x0036D484 slot 0x08
    virtual bool Bind(nn::nex::Credentials* pCredentials); // 0x0036D528 slot 0x0C
    virtual bool Unbind(); // 0x0036D5A4 slot 0x10
    virtual bool IsConnected() const; // 0x0072AA08 slot 0x14
    // 0x0072AB28 slot 0x18 | fefates:bytes
    virtual bool IsFaulty() const
    {
        if (m_pDefaultCredentials == NULL || m_IsLocal) {
            return false;
        }
        EndPoint* pConnection = m_pDefaultCredentials->m_pConnection;
        return pConnection != NULL && pConnection->IsFaulty();
    }
    virtual void ConnectionStateHasChanged(); // 0x0036D524 slot 0x1C
    virtual void UpdateProtocolsDefaultCredentials(nn::nex::Credentials* pCredentials) = 0; // slot 0x20
    // the call goes to the connection of its credentials (or of the default ones); false if there
    // is none
    // 0x0072AAEC slot 0x24
    virtual bool SetCallOwner(nn::nex::ProtocolCallContext* pContext)
    {
        Credentials* pCredentials = pContext->m_pCredentials != NULL ? pContext->m_pCredentials : m_pDefaultCredentials;
        if (pCredentials == NULL || pCredentials->m_pConnection == NULL) {
            return false;
        }
        EndPoint* pConnection = pCredentials->m_pConnection;
        pContext->SetOwner(pConnection, pConnection->m_ConnectionId);
        return true;
    }
    void SetDefaultCredentials(nn::nex::Credentials* pCredentials); // 0x0036D488 | fefates:bytes [tier B]
    // false if the registry does not take the responder (only a nop in the original at the end that
    // falls into ProtocolRegistry::RegisterProtocol)
    bool RegisterProtocol(nn::nex::ClientProtocol* pProtocol); // 0x00383520 | fefates:bytes [tier B]
    // (nothing is left of it in this build: armlink put its only instruction in the place of every
    // call, so the body is not in the binary)
    bool UnregisterProtocol(nn::nex::ClientProtocol* pProtocol);
    // the connection of the stream type (10: the secure one)
    nn::nex::EndPoint* GetConnection(unsigned short streamType) const; // 0x0072AAA4 | fefates:bytes [tier B]
    nn::nex::ProtocolRegistry* GetProtocolRegistry() const; // 0x0072AADC

    u32 m_Id;                             // 0x04
    Credentials* m_pDefaultCredentials;   // 0x08
    bool m_IsLocal;                       // 0x0C (no connections)
};
ASSERT_SIZE(ServiceClient, 0x10);
} // namespace nex
} // namespace nn

#include "nn/nex/nex_NintendoNotificationEventManager.h"
#include "nn/nex/nex_NintendoNotificationEvent.h"
#include "nn/nex/nex_String.h"

namespace nn {
namespace nex {
// 0x003CA5F4 slot 0x5C | fefates:bytes
void nn::nex::NintendoNotificationEventManager::ProcessNintendoNotificationEvent(const nn::nex::NintendoNotificationEvent& event)
{
    if (m_pParent != NULL) {
        m_pParent->ProcessNintendoNotificationEvent(event);
        return;
    }
    qSet<NintendoNotificationEventHandler*>::iterator it = m_Handlers.begin();
    while (it != m_Handlers.end()) {
        (*it)->ProcessNintendoNotificationEvent(event);
        ++it;
    }
}

// 0x003CA6A0 | fefates:bytes [tier B]
nn::nex::NintendoNotificationEventManager::NintendoNotificationEventManager(nn::nex::NintendoNotificationEventManager* pParent) : m_pParent(pParent)
{
    m_Flags |= FLAG_UNKNOWN_8;
    SetName(String(L"NintendoNotificationEventManager"));
}

// 0x003CA7E0 slot 0x00 | fefates:bytes
// 0x003CA7D0 (deleting dtor)
nn::nex::NintendoNotificationEventManager::~NintendoNotificationEventManager()
{
    m_Handlers.erase(m_Handlers.begin(), m_Handlers.end());
}

} // namespace nex
} // namespace nn


// The messages to the debugger about loaded modules (file name is ours)
#include "nn/crypto/crypto_Api.h"
#include "nn/os/os_Atomic.h"
#include "nn/ro/detail/detail_Api.h"
#include "nn/ro/detail/ro_LdrRoClient.h"
#include "nn/ro/ro_Module.h"
#include "nn/svc/svc_Api.h"
#include <string.h>
#include "nn/err/CTR/CTR_Api.h"
#include "nn/ro/ro_Module_EnumerateCallback.h"
#include "nn/srv/srv_Api.h"
#include <stdlib.h>

namespace nn {
namespace ro {
namespace detail {
namespace {
// a hash of the registration list (SHA-256 of the first 0x80 bytes of a module)
struct Hash
{
    u8 m_Data[32];
};

// the name of a module in the debug information of its registration list
inline void Notify(Module* module, bool isLoad)
{
    if (!s_IsDebugInfoAvailable) {
        return;
    }
    Hash hash;
    nn::crypto::CalculateSha256(&hash, module, sizeof(module->m_Hashes));
    RegistrationList* list;
    int index = FindHash(&list, &hash);
    if (index < 0) {
        return;
    }
    if (list->m_DebugInfoSize == 0) {
        return;
    }
    const DebugInfoTable* table = reinterpret_cast<const DebugInfoTable*>(reinterpret_cast<uptr>(list) + list->m_DebugInfoOffset);
    if (table->m_EntryCount <= index) {
        return;
    }
    const u32* entries = reinterpret_cast<const u32*>(reinterpret_cast<uptr>(list) + table->m_EntriesOffset);
    const u32* nameInfo = reinterpret_cast<const u32*>(reinterpret_cast<uptr>(list) + entries[index * 2]);
    const char* name = reinterpret_cast<const char*>(list) + nameInfo[0];
    if (name == NULL) {
        return;
    }
    ModuleNotification notification;
    notification.m_Name = name;
    notification.m_NameSize = nameInfo[1] + 1;
    notification.m_Module = module;
    uptr data = 0;
    const Segment* segments = reinterpret_cast<const Segment*>(module->m_SegmentTableOffset);
    for (s32 i = 0; i < module->m_SegmentTableCount; i++) {
        if (segments[i].m_Type == SEGMENT_TYPE_DATA) {
            data = segments[i].m_Offset;
            break;
        }
    }
    notification.m_DataAddress = data;
    if (isLoad) {
        BreakLoadRo(&notification, sizeof(notification));
    } else {
        BreakUnloadRo(&notification, sizeof(notification));
    }
}
} // namespace

// 0x0097F058
bool s_IsDebugInfoAvailable;

// 0x00129B94 (name is ours)
void SetDebugInfoAvailable(bool isAvailable)
{
    s_IsDebugInfoAvailable = isAvailable;
}

// 0x0013E998 (name is ours)
void NotifyUnload(Module* module)
{
    Notify(module, false);
}

// 0x0034D1E0 (name is ours)
void NotifyLoad(Module* module)
{
    Notify(module, true);
}
} // namespace detail
} // namespace ro
} // namespace nn

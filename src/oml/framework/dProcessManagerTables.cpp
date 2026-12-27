#include "oml/framework/dProcessManager.h"

// The process tables of the ProcessManager and their accessors. The original has them in a file of their own: the
// functions address the tables through their own data block 0x9762B4 (not the block of s_pInstance 0x9762AC), and
// ProcessManager calls them (file name is ours).

namespace oml {
namespace framework {

// 0x009762B4
const ProcessInfo* ProcessManager::s_pInfos = NULL;
// 0x009762B8
const ProcessFactory* ProcessManager::s_pFactories = NULL;
// 0x009762BC
s32 ProcessManager::s_IndexCount = -1;

// 0x00521394 | libgarden [tier A]
const ProcessInfo* oml::framework::ProcessManager::GetInfo(ProcessIndex index)
{
    if (s_IndexCount > 0 && index < static_cast<u32>(s_IndexCount)) {
        return &s_pInfos[index];
    }
    return NULL;
}

// 0x005213C8 | libgarden [tier A]
Process* oml::framework::ProcessManager::CallCreate(ProcessIndex index)
{
    return s_pFactories[index].create();
}

// 0x005213DC | libgarden [tier A]
void oml::framework::ProcessManager::CallDestroy(ProcessIndex index, Process* process)
{
    s_pFactories[index].destroy(process);
}

// 0x005213F8 (name is ours)
void oml::framework::ProcessManager::SetTables(const ProcessInfo* infos, const ProcessFactory* factories, s32 count)
{
    s_pInfos = infos;
    s_pFactories = factories;
    s_IndexCount = count;
}

} // namespace framework
} // namespace oml

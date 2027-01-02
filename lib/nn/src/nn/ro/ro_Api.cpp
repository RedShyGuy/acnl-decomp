#include "nn/dbg/dbg_ApiUsage.h"
#include "nn/err/CTR/CTR_Api.h"
#include "nn/ro/detail/detail_Api.h"
#include "nn/ro/detail/ro_LdrRoClient.h"
#include "nn/ro/ro_Module.h"
#include "nn/ro/ro_Module_EnumerateCallback.h"
#include "nn/srv/srv_Api.h"
#include "nn/svc/svc_Api.h"
#include <stdlib.h>
#include <string.h>
#include "nn/crypto/crypto_Api.h"
#include "nn/os/os_Atomic.h"

// the end of the program in memory (the end of its data, aligned to a page): a symbol of the linker, so ARMCC
// cannot fold it into constants (the name is ours)
// 0x00AFA000
extern "C" u8 __program_end__[];
// the start of the code of the program and its size (symbols of the linker, the size as the address of one; the
// names are ours)
// 0x00100000
extern "C" u8 __code_start__[];
// 0x007398A0
extern "C" u8 __code_size__[];

namespace nn {
namespace ro {
namespace detail {
namespace {
const nn::HandleValue INVALID_HANDLE = {0};
const char SERVICE_NAME[] = "ldr:ro";
// ldr:ro maps heap memory (from HEAP_ADDRESS on) behind the program (from the end of the program on)
const uptr HEAP_ADDRESS = 0x08000000;
inline uptr GetProgramEnd()
{
    return reinterpret_cast<uptr>(__program_end__);
}

// a hash of the registration list (SHA-256 of the first 0x80 bytes of a module)
struct Hash
{
    u8 m_Data[32];
};
} // namespace

// 0x00975F98
State s_State;

// 0x0011F6AC (name is ours)
uptr GetCodeSize()
{
    return reinterpret_cast<uptr>(__code_size__);
}
} // namespace detail

// 0x0011FC70 (name is ours)
nn::Result Initialize(uptr crs, size_t size)
{
    // (the original passes IsCodeAddress to a function that armlink removed)
    return detail::Initialize(crs, size);
}

// 0x0011FC9C (name is ours)
RegistrationList* RegisterList(uptr crr, size_t size)
{
    if (detail::LdrRoClient::LoadCRR(PSEUDO_HANDLE_CURRENT_PROCESS, crr, size).IsFailure()) {
        return NULL;
    }
    RegistrationList* list = reinterpret_cast<RegistrationList*>(crr);
    detail::s_State.m_CurrentList = list;
    if (list->m_DebugInfoSize != 0) {
        detail::SetDebugInfoAvailable(true);
    }
    return list;
}

namespace detail {
// 0x0012427C | fefates:bytes [tier B]
bool IsCodeAddress(uptr address)
{
    // the module of the address: is it code (the class name is from the binary)
    class CodeChecker : public Module::EnumerateCallback
    {
    public:
        explicit CodeChecker(uptr address) : m_Address(address), m_IsCode(false), m_IsChecked(false) {}

        // 0x0077A4B8 slot 0x00 [local class IsCodeAddress(unsigned int)::CodeChecker] (name is ours)
        virtual bool operator()(Module* module)
        {
            m_IsChecked = true;
            RegionInfo info;
            module->GetRegionInfo(&info);
            if (info.m_CodeAddress <= m_Address && m_Address < info.m_CodeAddress + info.m_CodeSize) {
                m_IsCode = true;
                return false;
            }
            return true;
        }

        uptr m_Address;     // 0x4
        bool m_IsCode;      // 0x8
        bool m_IsChecked;   // 0x9, a module was there
    };

    CodeChecker checker(address);
    Module::Enumerate(&checker);
    if (checker.m_IsChecked) {
        return checker.m_IsCode;
    }
    uptr code = GetCodeAddress();
    return code <= address && address < code + GetCodeSize();
}

// 0x001299C8 (name is ours)
uptr GetCodeAddress()
{
    return reinterpret_cast<uptr>(__code_start__);
}
} // namespace detail

// 0x00129B18 (name is ours)
void Module::Enumerate(EnumerateCallback* callback)
{
    Module* staticModule = detail::GetStaticModule();
    if (staticModule == NULL) {
        return;
    }
    for (Module* module = staticModule->m_Next; module != NULL; module = module->m_Next) {
        if (!(*callback)(module)) {
            return;
        }
    }
    for (Module* module = staticModule->m_Previous; module != NULL; module = module->m_Next) {
        if (!(*callback)(module)) {
            return;
        }
    }
}

namespace detail {
// 0x0012E5D0 (name is ours)
nn::Result Initialize(uptr crs, size_t size)
{
    nn::dbg::detail::RecordApiUsage(0, nn::dbg::detail::API_USAGE_RO_INITIALIZE);
    if (s_Session != INVALID_HANDLE) {
        return nn::Result(RESULT_ALREADY_INITIALIZED);
    }
    nn::Result result = nn::srv::GetServiceHandle(&s_Session, SERVICE_NAME, strlen(SERVICE_NAME), 0);
    if (result.IsFailure()) {
        return result;
    }
    uptr mapped = crs;
    if (crs >= HEAP_ADDRESS) {
        mapped = crs - (HEAP_ADDRESS - GetProgramEnd());
    }
    result = LdrRoClient::Initialize(PSEUDO_HANDLE_CURRENT_PROCESS, crs, size, mapped);
    if (result.IsFailure()) {
        nn::err::CTR::ThrowFatalErrAllIfFailure(nn::svc::CloseHandle(s_Session));
        s_Session = INVALID_HANDLE;
        return result;
    }
    s_State.m_StaticModule = reinterpret_cast<Module*>(mapped);
    SetDebugInfoAvailable(false);
    return result;
}

// 0x00130A1C (name is ours)
Module* GetStaticModule()
{
    return s_State.m_StaticModule;
}

// 0x00136650 (name is ours)
nn::Result Finalize()
{
    if (s_Session == INVALID_HANDLE) {
        return nn::Result(RESULT_NOT_INITIALIZED);
    }
    nn::Result result;
    Module* staticModule = s_State.m_StaticModule;
    if (staticModule != NULL) {
        // the loaded modules, from the last one on
        Module* first = staticModule->m_Next;
        if (first != NULL) {
            Module* module;
            do {
                module = first->m_Previous;
                result = module->Unload();
                if (result.IsFailure()) {
                    break;
                }
            } while (module != first);
        }
        if (result.IsSuccess()) {
            first = staticModule->m_Previous;
            if (first != NULL) {
                Module* module;
                do {
                    module = first->m_Previous;
                    result = module->Unload();
                    if (result.IsFailure()) {
                        break;
                    }
                } while (module != first);
            }
        }
        if (result.IsFailure()) {
            return result;
        }
    }
    RegistrationList* list = s_State.m_CurrentList;
    if (list != NULL) {
        while (list->m_Previous != NULL) {
            list = list->m_Previous;
        }
        while (list != NULL) {
            RegistrationList* next = list->m_Next;
            result = list->Unregister();
            if (result.IsFailure()) {
                break;
            }
            list = next;
        }
        if (result.IsFailure()) {
            return result;
        }
    }
    result = LdrRoClient::Shutdown(PSEUDO_HANDLE_CURRENT_PROCESS, ToLoadAddress(reinterpret_cast<uptr>(s_State.m_StaticModule)));
    if (result.IsFailure()) {
        return result;
    }
    s_State.m_StaticModule = NULL;
    nn::err::CTR::ThrowFatalErrAllIfFailure(nn::svc::CloseHandle(s_Session));
    s_Session = INVALID_HANDLE;
    return result;
}

// 0x0013B388 (name is ours)
void SetCurrentList(RegistrationList* list)
{
    s_State.m_CurrentList = list;
}

// 0x00140704 (name is ours)
int FindHash(RegistrationList** found, const void* hash)
{
    for (RegistrationList* list = s_State.m_CurrentList; list != NULL; list = list->m_Next) {
        const Hash* hashes = reinterpret_cast<const Hash*>(reinterpret_cast<uptr>(list) + list->m_HashTableOffset);
        const Hash* end = hashes + list->m_HashCount;
        // the first hash that is not smaller (the hashes are sorted)
        const Hash* first = hashes;
        s32 count = end - first;
        while (count > 0) {
            s32 half = count / 2;
            const Hash* middle = first + half;
            if (memcmp(middle, hash, sizeof(Hash)) < 0) {
                first = middle + 1;
                count = count - half - 1;
            } else {
                count = half;
            }
        }
        if (first != end) {
            int index = first - hashes;
            if (index != -1) {
                *found = list;
                return index;
            }
        }
    }
    return -1;
}
} // namespace detail

// 0x0034CC64 (name is ours)
nn::Result GetSizeInfo(SizeInfo* info, const void* cro)
{
    return Module::GetSizeInfo(info, cro);
}

// 0x0034CD7C (name is ours)
bool Module::Finalize()
{
    return DoFinalize();
}

// 0x0034CE10 (name is ours)
bool Module::Initialize()
{
    return DoInitialize();
}
} // namespace ro
} // namespace nn

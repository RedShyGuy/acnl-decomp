// The exception index tables of the loaded modules, for the unwinder (file name is ours)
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

namespace nn {
namespace ro {
namespace detail {
namespace {
// the start and the size of the code of the program (linker symbols in the original)
const uptr CODE_ADDRESS = 0x00100000;

// the key of FindExceptionIndex (names are ours)
struct ExceptionIndexKey
{
    uptr m_Address;
    const ExceptionIndexEntry* m_TableEnd;
};

// an address relative to itself in 31 bits (the entries of the exception index table)
inline uptr DecodePrel31(const u32* p)
{
    return reinterpret_cast<uptr>(p) + (static_cast<s32>(*p << 1) >> 1);
}
} // namespace

// the module of the program (its exception index table) is the first node
// 0x0097F038 (name is ours)
ExceptionIndexNode s_ProgramExceptionIndex = {NULL, NULL, CODE_ADDRESS, 0x008398A0, NULL, NULL};
// 0x0097F050
ExceptionIndexList s_ExceptionIndexList = {&s_ProgramExceptionIndex, &s_ProgramExceptionIndex};

// 0x0012E54C (name is ours)
const ExceptionIndexEntry* FindExceptionIndex(uptr address)
{
    for (ExceptionIndexNode* node = s_ExceptionIndexList.m_Head; node != NULL; node = node->m_Next) {
        if (node->m_CodeBegin <= address && address < node->m_CodeEnd) {
            ExceptionIndexKey key;
            key.m_Address = address;
            key.m_TableEnd = node->m_TableEnd;
            return static_cast<const ExceptionIndexEntry*>(bsearch(&key, node->m_TableBegin, node->m_TableEnd - node->m_TableBegin,
                                                                   sizeof(ExceptionIndexEntry), CompareExceptionIndex));
        }
    }
    return NULL;
}

// 0x001309D0 (name is ours)
int CompareExceptionIndex(const void* key, const void* entry)
{
    const ExceptionIndexKey* indexKey = static_cast<const ExceptionIndexKey*>(key);
    const ExceptionIndexEntry* indexEntry = static_cast<const ExceptionIndexEntry*>(entry);
    // the function of the entry reaches up to the one of the next entry
    uptr next = (indexEntry + 1 == indexKey->m_TableEnd) ? 0xFFFFFFFF : DecodePrel31(&indexEntry[1].m_Function);
    if (indexKey->m_Address < DecodePrel31(&indexEntry->m_Function)) {
        return -1;
    }
    return next <= indexKey->m_Address ? 1 : 0;
}

// 0x0013E8F8 (name is ours)
nn::Result UnregisterExceptionIndex(Module* module)
{
    ExceptionIndexNode* node = NULL;
    nn::Result result = CallControlObject(module, &node, CONTROL_GET_EXCEPTION_INDEX);
    if (result.IsFailure() || node == NULL) {
        return nn::Result(RESULT_NO_EXCEPTION_INDEX);
    }
    if (s_ExceptionIndexList.m_Tail == node) {
        s_ExceptionIndexList.m_Tail = node->m_Previous;
    }
    if (node->m_Next != NULL) {
        node->m_Next->m_Previous = node->m_Previous;
    }
    node->m_Previous->m_Next = node->m_Next;
    node->m_Next = NULL;
    node->m_Previous = NULL;
    node->m_CodeBegin = 0;
    node->m_CodeEnd = 0;
    return nn::Result();
}

// 0x0034CD08 (name is ours)
nn::Result RegisterExceptionIndex(Module* module)
{
    ExceptionIndexNode* node = NULL;
    nn::Result result = CallControlObject(module, &node, CONTROL_GET_EXCEPTION_INDEX);
    if (result.IsFailure() || node == NULL) {
        return nn::Result(RESULT_NO_EXCEPTION_INDEX);
    }
    node->m_CodeBegin = module->m_CodeOffset;
    node->m_CodeEnd = module->m_CodeOffset + module->m_CodeSize;
    ExceptionIndexNode* tail = s_ExceptionIndexList.m_Tail;
    node->m_Previous = tail;
    node->m_Next = NULL;
    nn::os::detail::DataMemoryBarrier();
    tail->m_Next = node;
    s_ExceptionIndexList.m_Tail = node;
    return nn::Result();
}
} // namespace detail
} // namespace ro
} // namespace nn

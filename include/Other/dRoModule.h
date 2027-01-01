#pragma once

#include "decomp.h"
#include "Other/ddLoadSplit.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadListNode.h"

namespace nn {
namespace ro {
class Module;
} // namespace ro
} // namespace nn

// a module (CRO) of the game: the file is loaded and the module started when it is there (member names are ours)
// RTTI 8RoModule @ 0x008CD554
// vtable 0x008F9D90 (vptr 0x008F9D98), offset_to_top 0, 4 entries
class RoModule : public ::dLoadSplit
{
public:
    // (inline in the users: 0x006A5ACC)
    explicit RoModule(const sead::SafeStringBase<char>& name);
    virtual ~RoModule(); // 0x006B2200 slot 0x00 | slot vf_0x00 of ssys::st::ListNode
    // 0x006B21E4 slot 0x04 | slot vf_0x04 of ssys::st::ListNode (deleting dtor)
    virtual void OnLoaded(); // 0x006B20F0 slot 0x08 (symbols.json: vf_0x08)
    virtual void OnReset();  // 0x006B2198 slot 0x0C (symbols.json: vf_0x0C)

    sead::FixedSafeString<32> m_Name; // 0x0EC "Module<name>.cro"
    nn::ro::Module* m_pModule;        // 0x118
    void* m_pBuffer;                  // 0x11C .data and .bss of the module
    u8 m_State;                       // 0x120
    sead::ListNode m_ListNode;        // 0x124 in the list of the manager
};
ASSERT_SIZE(RoModule, 0x12C);

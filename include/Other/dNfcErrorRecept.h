#pragma once

#include "decomp.h"
#include "script/dIFlowRecept.h"
#include "script/dITalkRecept.h"

// the steps of the errors (names are ours)
void Func20418C(); // 0x0020418C
bool Func20420C(); // 0x0020420C
void Func2041F0(); // 0x002041F0
s32 Func203F04(s8 flags); // 0x00203F04
s32 Func20409C(const u64* value, u32 kind); // 0x0020409C

// RTTI 14NfcErrorRecept @ 0x008CBD00
// vtable 0x008F03E8 (vptr 0x008F03F0), offset_to_top 0, 67 entries
// vtable 0x008F04FC (vptr 0x008F0504), offset_to_top -124, 14 entries
class NfcErrorRecept : public ::script::ITalkRecept, public ::script::IFlowRecept
{
public:
    // a function the recept calls with the parameters of the event (name is ours)
    struct Callback
    {
        u32 _unknown;
        bool (*func)(u16 error, u16 param);

        // (inline)
        bool Call(u16 error, u16 param) const { return func != NULL && func(error, param); }
    };

    NfcErrorRecept(); // ctor candidate(s) 0x00270A28 (unverified)
    virtual ~NfcErrorRecept(); // 0x00270AA0 slot 0x00 | slot vf_0x00 of script::ITalkRecept
    // 0x00270A84 slot 0x04 | slot vf_0x04 of script::ITalkRecept (deleting dtor)
    virtual s32 OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node); // 0x0027054C slot 0xFC
    virtual s32 OnBranch(u32* index, const libms::FlowNodeBranch& node); // 0x00270810 slot 0x100
    virtual void OnNode(const libms::FlowNode& node); // 0x002709FC slot 0x104
    virtual void OnFlowEnd(); // 0x005DA264 slot 0x108

    Callback* m_pStartCallback;  // 0x0F0 before the first step of an error (NULL: none)
    Callback* m_pEndCallback;    // 0x0F4 when the error has been handled (NULL: none)
    u64 unk_0xF8;                // 0x0F8
    // the state of the error that is handled (name is ours)
    struct Work
    {
        u32 state;     // 0x00 the step of the error
        s32 unk_0x4;   // 0x04 the result of Func203F04 (the branch 96 reads it)
        s32 error;     // 0x08 the error of the event 7 (-1: none)
        s8 unk_0xC;    // 0x0C the argument of Func203F04
        u8 isEnabled;  // 0x0D the start callback has not yet allowed the error
        u8 unk_0xE;    // 0x0E
    } m_Work;          // 0x100
};

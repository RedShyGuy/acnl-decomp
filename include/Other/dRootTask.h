#pragma once

#include "decomp.h"
#include "sead/seadHostIOMgr_Parameter.h"
#include "sead/seadUlcdTask.h"

// RTTI 8RootTask @ 0x008CD56C
// vtable 0x008F9DBC (vptr 0x008F9DC4), offset_to_top 0, 27 entries
class RootTask : public ::sead::UlcdTask
{
public:
    RootTask(const sead::TaskConstructArg& arg, const char* name); // ctor address unknown
    virtual ~RootTask(); // 0x006B26C0 slot 0x00 | slot vf_0x00 of sead::IDisposer
    // 0x006B26B0 slot 0x04 | slot vf_0x04 of sead::IDisposer (deleting dtor)
    virtual void prepare(); // 0x006B2660 slot 0x28 | slot vf_0x28 of sead::TaskBase
    virtual void enter(); // 0x006B2604 slot 0x30 | slot vf_0x30 of sead::TaskBase
    virtual void calc(); // 0x006B2600 slot 0x58 | virtual slot, introduced by sead::DualScreenTask

    u8 m_IsPrepared;                        // 0x1AC
    u8 m_IsEntered;                         // 0x1AD
    u8 m_Unknown0x1AE[2];                   // 0x1AE
    sead::TaskBase* m_pSystemTask;          // 0x1B0
    sead::HostIOMgr::Parameter m_Parameter; // 0x1B4
};

#pragma once

#include "decomp.h"
#include "net/dSearchDataResult.h"
#include "Sv/dSvCommon.h"

namespace sead {
class Heap;
}

// The data store of the dream suite (class name after the RTTI; a sead singleton; the rest is ours, game code not decompiled
// yet): BsReturnSaveMgr creates it when the return starts and ends it step by step.
class DataStore
{
public:
    // RTTI N9DataStore8DataInfoE @ 0x008D40CC
    // vtable 0x0090C238 (vptr 0x0090C240), offset_to_top 0, 6 entries
    class DataInfo : public ::net::SearchDataResult
    {
    public:
        DataInfo(); // ctor candidate(s) 0x006E4DDC (unverified)
        virtual ~DataInfo(); // 0x0050D1AC slot 0x00
        // 0x006E4DF4 slot 0x04 (deleting dtor)
        // refuses the object m_ResultFilter.m_ExcludedDataId and, when its flag is set, the own objects and (data types
        // with bit 15) the ones whose id is in SvPlayer::unk_0x8FD0
        virtual bool OnSet(u32 ownerId, u64 dataId, u16 dataType); // 0x00770494 slot 0x14

        u8 m_Unknown0x40[0x20]; // 0x40
    };
    class SingletonDisposer_;
    // what DataInfo::OnSet refuses (names are ours)
    struct ResultFilter
    {
        u8 m_Unknown0x0[8];          // 0x00
        SvS64 m_ExcludedDataId;      // 0x08 never a result
        u8 m_Unknown0x10[0x45];      // 0x10
        bool m_IsFiltered;           // 0x55 no own objects and none known by the own player
        u8 m_Unknown0x56[2];         // 0x56
    };

    static const u32 DATA_INFO_NUM = 100;

    // (inline in SingletonDisposer_::~SingletonDisposer_ 0x006E3DF8)
    ~DataStore();

    // (sead singleton; names after sead)
    static DataStore* createInstance(sead::Heap* heap); // 0x006E3148
    static void deleteInstance(); // 0x006E31B0

    // the steps of the end of the data store (true: started) and the state of the last one (1: done, -1: failed; names are ours)
    bool Func6E2F2C(); // 0x006E2F2C
    bool Func6E3084(); // 0x006E3084
    bool Func6E414C(); // 0x006E414C
    s32 Func6E4870(); // 0x006E4870
    static void Func6E2FCC(); // 0x006E2FCC

    u8 m_SingletonDisposerBuf[0x10];    // 0x0000
    u8 m_Unknown0x10[0x1D0];            // 0x0010
    DataInfo m_DataInfos[DATA_INFO_NUM]; // 0x01E0
    u8 m_Unknown0x2760[8];              // 0x2760
    void* m_pUnknown0x2768;             // 0x2768 (from the stage heap)
    void* m_pUnknown0x276C;             // 0x276C (from the stage heap)
    ResultFilter m_ResultFilter;        // 0x2770

    static u8 s_Unknown9526A4; // (set by Func6E2FCC)
    static DataStore* s_pInstance;
    static SingletonDisposer_* s_pDisposer;
};
ASSERT_SIZE(DataStore, 0x27C8);
ASSERT_OFFSET(DataStore, m_ResultFilter, 0x2770);
ASSERT_SIZE(DataStore::ResultFilter, 0x58);

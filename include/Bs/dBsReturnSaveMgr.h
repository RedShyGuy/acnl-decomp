#pragma once

#include "decomp.h"
#include "Other/dBase.h"
#include "script/dITalkRecept.h"
#include "Sv/dSvMyDesign.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShared.h"
#include "Sv/dSvStepInner.h"

// The return from the dream suite (class name after the RTTI, the rest is ours): when the visit starts it keeps the designs
// of the player and some parts of the save data; on the way back the own save data is loaded again (SvStepInner), the kept
// parts are put back, and it is saved; the data store of the dream suite (DataStore) is ended step by step. A failed request
// shows its message of SYS_Save and goes back to the load.
// RTTI 15BsReturnSaveMgr @ 0x008CBFB4
// vtable 0x008F1600 (vptr 0x008F1608), offset_to_top 0, 16 entries
// vtable 0x008F1648 (vptr 0x008F1650), offset_to_top -20, 63 entries
class BsReturnSaveMgr : public ::Base, public ::script::ITalkRecept
{
public:
    // the states (m_State; s_StateFuncs)
    enum State : u8
    {
        STATE_KEEP = 0,       // the part of the storage data is kept
        STATE_LOAD = 1,       // the own save data is loaded, the kept parts are put back, it is saved (m_SaveStep)
        STATE_RESTORE = 2,    // the part of the storage data is put back
        STATE_DATA_STORE = 3, // the data store is ended (m_DataStoreStep)
        STATE_TRANSITION = 4, // back through the entrance
        STATE_ERROR = 5,      // the message of a failed request, then back to the load
        STATE_NUM = 6,
    };

    typedef void (BsReturnSaveMgr::*StateFunc)();

    BsReturnSaveMgr(); // 0x0028E850
    virtual ~BsReturnSaveMgr(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Initialize() override; // 0x0028E6E8 slot 0x0C
    oml::framework::Result Finalize() override; // 0x0028E7DC slot 0x18
    oml::framework::Result Calc() override; // 0x0028E798 slot 0x24

    void UpdateError(); // 0x0028E1EC
    void UpdateTransition(); // 0x0028E230
    void UpdateRestore(); // 0x0028E278
    void UpdateKeep(); // 0x0028E2B0
    void UpdateDataStore(); // 0x0028E2E8
    void UpdateLoad(); // 0x0028E3D4

    static StateFunc s_StateFuncs[STATE_NUM];

    u8 _unk8D[3];                               // (the tail padding of ITalkRecept stays free: SvMyDesign is word
                                                // aligned in the original)
    SvMyDesign m_Patterns[10];                  // 0x0090 SvPlayer::patterns
    u8 m_PatternOrder[10];                      // 0x54F0 SvPlayer::patternOrder
    u8 _unk54FA[6];
    SvStorageDataUnk14CB4Unk208 m_StorageUnk208; // 0x5500 SvStorageDataUnk14CB4::unk_0x208
    u32 m_StorageUnk214;                        // 0x550C SvStorageDataUnk14CB4::unk_0x214
    SvPlayerUnk8F99 m_PlayerUnk8F99;            // 0x5510 SvPlayer::unk_0x8F99
    SvStorageDataUnk14E54 m_StorageUnk1A0;      // 0x5514 SvStorageDataUnk14CB4::unk_0x1A0
    SvStepInner m_Request;                      // 0x5580
    u8 m_State;                                 // 0x55B8 State
    u8 m_DataStoreStep;                         // 0x55B9
    u8 m_SaveStep;                              // 0x55BA
};
ASSERT_OFFSET(BsReturnSaveMgr, m_Patterns, 0x90);
ASSERT_OFFSET(BsReturnSaveMgr, m_PlayerUnk8F99, 0x5510);
ASSERT_OFFSET(BsReturnSaveMgr, m_Request, 0x5580);
ASSERT_SIZE(BsReturnSaveMgr, 0x55C0);

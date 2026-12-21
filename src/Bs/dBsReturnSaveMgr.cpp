#include "Bs/dBsReturnSaveMgr.h"
#include "Bs/dBsTimeBelWindow.h"
#include "Bs/dBsReturnSaveMgrExtern.h"
#include "Player/dPlayerApi.h"
#include "Bs/dBsSvMgr.h"
#include "Other/dDataStore.h"
#include "Other/dVisitorLocalInfo.h"
#include "netgame/dGameFunctions.h"
#include "netgame/dGameGlobals.h"
#include "netgame/netgame_Api.h"
#include "Other/dSaveProcess.h"
#include "script/dMgr.h"
#include "script/dTalkSystem.h"
#include "Sound/dSoundMgr.h"
#include "stage/dTransitionMgr.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvProc.h"
#include "Sv/dSvSaveMemory.h"
#include <cstring>

namespace {

// the steps of STATE_LOAD
enum SaveStep : u8
{
    SAVE_STEP_LOAD = 0,
    SAVE_STEP_LOAD_WAIT = 1,
    SAVE_STEP_APPLY = 2,
    SAVE_STEP_APPLY_WAIT = 3,
    SAVE_STEP_SAVE = 4,
    SAVE_STEP_SAVE_WAIT = 5,
    SAVE_STEP_DONE = 6,
};

// the steps of STATE_DATA_STORE (the end of the data store)
enum DataStoreStep : u8
{
    DATA_STORE_STEP_1 = 0,
    DATA_STORE_STEP_1_WAIT = 1,
    DATA_STORE_STEP_2 = 2,
    DATA_STORE_STEP_2_WAIT = 3,
    DATA_STORE_STEP_3 = 4,
    DATA_STORE_STEP_3_WAIT = 5,
};

// the results of Func6E4870
const s32 DATA_STORE_DONE = 1;
const s32 DATA_STORE_FAILED = -1;
// the byte of the object g_pUnknown94F4C8 that is cleared when a request fails
const u32 UNKNOWN_94F4C8_FLAG = 0xA10;

// the kept part of the storage data
DECOMP_ALWAYS_INLINE SvStorageDataUnk14CB4* GetStorage(SvSharedData* shared)
{
    return &shared->storageBox.unk_0x14CB4;
}

// the message of a failed request
DECOMP_ALWAYS_INLINE void StartError(BsReturnSaveMgr* mgr)
{
    g_pUnknown94F4C8[UNKNOWN_94F4C8_FLAG] = 0;
    mgr->SetFile("SYS_Save");
    mgr->SetNumberText(mgr->m_Request.m_Detail);
    script::Mgr::s_pInstance->m_pTalk->SetRecept(mgr);
    mgr->m_pOwner->Next(true);
    mgr->m_State = BsReturnSaveMgr::STATE_ERROR;
}

} // namespace

// 0x0028E1EC
void BsReturnSaveMgr::UpdateError()
{
    if (m_pOwner->IsIdle()) {
        script::Mgr::s_pInstance->m_pTalk->ReleaseRecept();
        SvReturnToLoad();
        Stop();
    }
}

// 0x0028E230
void BsReturnSaveMgr::UpdateTransition()
{
    if (stage::GetTransitionMgr()->TransitionByEntrance(0, 4, 4, 3, 4)) {
        Stop();
    }
}

// 0x0028E278
void BsReturnSaveMgr::UpdateRestore()
{
    std::memcpy(&GetStorage(GetSharedData())->unk_0x1A0, &m_StorageUnk1A0, sizeof(m_StorageUnk1A0));
    m_State = STATE_DATA_STORE;
}

// 0x0028E2B0
void BsReturnSaveMgr::UpdateKeep()
{
    std::memcpy(&m_StorageUnk1A0, &GetStorage(GetSharedData())->unk_0x1A0, sizeof(m_StorageUnk1A0));
    m_State = STATE_LOAD;
}

// 0x0028E2E8
void BsReturnSaveMgr::UpdateDataStore()
{
    DataStore* dataStore = DataStore::s_pInstance;
    switch (m_DataStoreStep) {
    case DATA_STORE_STEP_1:
        if (dataStore->Func6E2F2C()) {
            m_DataStoreStep = DATA_STORE_STEP_1_WAIT;
        }
        return;
    case DATA_STORE_STEP_1_WAIT: {
        const s32 result = dataStore->Func6E4870();
        if (result == DATA_STORE_DONE) {
            m_DataStoreStep = DATA_STORE_STEP_2;
        } else if (result == DATA_STORE_FAILED) {
            m_State = STATE_TRANSITION;
        }
        return;
    }
    case DATA_STORE_STEP_2:
        if (dataStore->Func6E414C()) {
            m_DataStoreStep = DATA_STORE_STEP_2_WAIT;
        }
        return;
    case DATA_STORE_STEP_2_WAIT: {
        const s32 result = dataStore->Func6E4870();
        if (result == DATA_STORE_DONE || result == DATA_STORE_FAILED) {
            m_DataStoreStep = DATA_STORE_STEP_3;
        }
        return;
    }
    case DATA_STORE_STEP_3:
        if (dataStore->Func6E3084()) {
            m_DataStoreStep = DATA_STORE_STEP_3_WAIT;
        }
        return;
    case DATA_STORE_STEP_3_WAIT: {
        const s32 result = dataStore->Func6E4870();
        if (result == DATA_STORE_DONE || result == DATA_STORE_FAILED) {
            m_State = STATE_TRANSITION;
        }
        return;
    }
    default:
        return;
    }
}

// 0x0028E3D4
void BsReturnSaveMgr::UpdateLoad()
{
    switch (m_SaveStep) {
    case SAVE_STEP_LOAD:
        m_Request.Reset();
        m_Request.m_Flags = SaveProcess::LOAD_FILE_GARDEN_PLUS;
        if (m_Request.Start()) {
            DataStore::Func6E2FCC();
            m_SaveStep = SAVE_STEP_LOAD_WAIT;
        }
        return;
    case SAVE_STEP_LOAD_WAIT: {
        if (!m_Request.m_IsDone) {
            return;
        }
        netgame::SetNetGameType(netgame::TYPE_NONE);
        if (m_Request.m_Result != SvStepInner::RESULT_OK) {
            StartError(this);
            return;
        }
        // (the own save data is back: the kept parts are put back into it)
        SvGetSaveMemoryChecked();
        SoundMgr::SOnGameLoaded();
        SvPlayer* player = SvGetCurrentPlayer();
        for (u32 i = 0; i < 10; i++) {
            player->designs.patterns[i].Assign(&m_Designs.patterns[i]);
        }
        std::memcpy(player->designs.patternOrder, m_Designs.patternOrder, sizeof(m_Designs.patternOrder));
        SvGetCurrentPlayer()->unk_0x8F99 = m_PlayerUnk8F99;
        SvStorageDataUnk14CB4* storage = GetStorage(GetSharedData());
        std::memcpy(&storage->unk_0x208, &m_StorageUnk208, sizeof(m_StorageUnk208));
        storage->unk_0x214 = m_StorageUnk214;
        if (SvGetCurrentPlayer() != NULL) {
            SvGetCurrentPlayer()->unk_0x8F77.unk_0xC_6 = 1;
        }
        m_SaveStep = SAVE_STEP_APPLY;
        return;
    }
    case SAVE_STEP_APPLY:
        m_Request.Reset();
        m_Request.m_Flags = SvStepInner::FLAG_KEEP_ERROR | (10 << 6);
        if (m_Request.Start()) {
            m_SaveStep = SAVE_STEP_APPLY_WAIT;
        }
        return;
    case SAVE_STEP_APPLY_WAIT:
        if (!m_Request.m_IsDone) {
            return;
        }
        if (m_Request.m_Result != SvStepInner::RESULT_OK) {
            StartError(this);
            return;
        }
        m_SaveStep = SAVE_STEP_SAVE;
        return;
    case SAVE_STEP_SAVE:
        m_Request.Reset();
        m_Request.m_Flags = SvStepInner::FLAG_SAVE_FRIENDS | (1 << 11);
        if (m_Request.Start()) {
            m_SaveStep = SAVE_STEP_SAVE_WAIT;
        }
        return;
    case SAVE_STEP_SAVE_WAIT:
        if (!m_Request.m_IsDone) {
            return;
        }
        if (m_Request.m_Result != SvStepInner::RESULT_OK) {
            StartError(this);
            return;
        }
        m_SaveStep = SAVE_STEP_DONE;
        return;
    case SAVE_STEP_DONE:
        m_State = STATE_RESTORE;
        return;
    default:
        return;
    }
}

// 0x0028E6E8
oml::framework::Result BsReturnSaveMgr::Initialize()
{
    DataStore::createInstance(NULL);
    SvPlayer* player = g_PlayerWork.own.pPlayer;
    for (u32 i = 0; i < 10; i++) {
        m_Designs.patterns[i].Assign(&player->designs.patterns[i]);
    }
    std::memcpy(m_Designs.patternOrder, player->designs.patternOrder, sizeof(m_Designs.patternOrder));
    m_PlayerUnk8F99 = g_PlayerWork.own.pPlayer->unk_0x8F99;
    const SvStorageDataUnk14CB4* storage = GetStorage(&GetGardenPlus()->sharedData);
    m_StorageUnk214 = storage->unk_0x214;
    std::memcpy(&m_StorageUnk208, &storage->unk_0x208, sizeof(m_StorageUnk208));
    return oml::framework::RESULT_SUCCESS;
}

// 0x0028E798
oml::framework::Result BsReturnSaveMgr::Calc()
{
    (this->*s_StateFuncs[m_State])();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0028E7DC
oml::framework::Result BsReturnSaveMgr::Finalize()
{
    if (g_Unknown95D35D != 0) {
        netgame::SetNetGameType(netgame::TYPE_NONE);
        DataStore::deleteInstance();
        return oml::framework::RESULT_SUCCESS;
    }
    PlayerPutOnPajamas();
    netgame::Func3043F4(&netgame::g_UnknownA83000);
    Func2C2CF4(VisitorLocalInfo::s_pInstance);
    BsTimeBelWindow::EndWeedingEvent();
    DataStore::deleteInstance();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0028E850
BsReturnSaveMgr::BsReturnSaveMgr() : m_Request(SvStepInner::FLAG_KEEP_ERROR)
{
}

// 0x0028E954
// 0x0028E904 (deleting dtor)
// 0x00775764 (thunk)
// 0x00775714 (deleting thunk)
BsReturnSaveMgr::~BsReturnSaveMgr()
{
    // (only the members and bases are destroyed)
}

#include "sead/hostio/seadNode.h"
#include "sead/seadAudioMgr.h"
#include "sead/seadAudioMgr_SingletonDisposer_.h"
#include "sead/seadAudioPlayerCtr.h"
#include "sead/seadAudioResetterCtr.h"
#include "sead/seadAudioResourceLoader.h"
#include "sead/seadAudioSettingParameter.h"
#include "sead/seadAudioSystemCtr.h"
#include "sead/seadHeapMgr.h"
#include "sead/seadNew.h"

#include <new>

namespace sead {
// 0x009762D8
AudioMgr* AudioMgr::s_pInstance = NULL;
// 0x009762DC
AudioMgr::SingletonDisposer_* AudioMgr::s_pSingletonDisposer = NULL;

// 0x00125F10 (name is ours)
sead::AudioMgr* sead::AudioMgr::createInstance(Heap* heap)
{
    if (s_pInstance == NULL) {
        u8* buffer = new (heap, 4) u8[sizeof(AudioMgr)];
        s_pSingletonDisposer = new (buffer + offsetof(AudioMgr, mSingletonDisposerBuffer)) SingletonDisposer_(heap);
        s_pInstance = new (buffer) AudioMgr();
    }
    return s_pInstance;
}

// 0x00125FC4 (name is ours)
void sead::AudioMgr::initialize(AudioSettingParameter* param, Heap* heap)
{
    if (heap != NULL) {
        mHeap = heap;
    } else {
        mHeap = HeapMgr::s_pInstance->getCurrentHeap();
    }
    if (param != NULL) {
        mSystem = param->mSystem;
        mResetter = param->mResetter;
        mPlayer = param->mPlayer;
        mResourceLoader = param->mResourceLoader;
        while (param->mSubsets.mCount != 0) {
            ListNode* node = param->mSubsets.popFront();
            mSubsets.pushBack(node != NULL ? param->mSubsets.listNodeToObj(node) : NULL);
        }
    }
    if (mSystem == NULL) {
        mSystem = new (heap, 4) AudioSystemCtr();
        mIsSystemOwner = true;
    }
    if (mPlayer == NULL) {
        mPlayer = new (heap, 4) AudioPlayerCtr();
        mIsPlayerOwner = true;
    }
    if (mResetter == NULL) {
        mResetter = new (heap, 4) AudioResetterCtr();
        mIsResetterOwner = true;
    }
    if (mSystem != NULL) {
        mSystem->initialize();
    }
    if (mPlayer != NULL) {
        mPlayer->initialize();
    }
    if (mResetter != NULL) {
        mResetter->initialize(this);
    }
    if (mResourceLoader != NULL) {
        mResourceLoader->initialize(this);
    }
    if (mSubsets.mCount != 0) {
        for (AudioSubsetBase* subset = mSubsets.front(); subset != mSubsets.endObj(); subset = mSubsets.next(subset)) {
            subset->initialize(this, heap);
        }
    }
    if (mResourceLoader != NULL) {
        mResourceLoader->setupPlayer();
    }
    mIsInitialized = true;
}

// 0x0013C80C (name is ours)
void sead::AudioMgr::deleteInstance()
{
    SingletonDisposer_* disposer = s_pSingletonDisposer;
    if (disposer == NULL) {
        return;
    }
    s_pSingletonDisposer = NULL;
    disposer->~SingletonDisposer_();
    delete s_pInstance;
    s_pInstance = NULL;
}

// 0x0013C858 (name is ours)
void sead::AudioMgr::finalize()
{
    if (!mIsInitialized) {
        return;
    }
    if (mPlayer != NULL) {
        mPlayer->finalize();
    }
    if (mResourceLoader != NULL) {
        mResourceLoader->finalize();
    }
    if (mSubsets.mCount != 0) {
        for (AudioSubsetBase* subset = mSubsets.front(); subset != mSubsets.endObj(); subset = mSubsets.next(subset)) {
            subset->finalize();
        }
    }
    if (mSystem != NULL) {
        mSystem->finalize();
    }
    mIsInitialized = false;
}

// 0x00560A98 slot 0x00
// 0x00560A40 (deleting dtor)
sead::AudioMgr::SingletonDisposer_::~SingletonDisposer_()
{
    if (this != AudioMgr::s_pSingletonDisposer) {
        return;
    }
    AudioMgr::s_pSingletonDisposer = NULL;
    AudioMgr::s_pInstance->~AudioMgr();
    AudioMgr::s_pInstance = NULL;
}

// 0x00560AE8 (name is ours)
void sead::AudioMgr::calc()
{
    if (!mIsInitialized) {
        return;
    }
    if (mPlayer != NULL) {
        mPlayer->calc();
    }
    if (mResetter != NULL) {
        mResetter->calc();
    }
    if (mSubsets.mCount != 0) {
        for (AudioSubsetBase* subset = mSubsets.front(); subset != mSubsets.endObj(); subset = mSubsets.next(subset)) {
            subset->calc();
        }
    }
}

// 0x00560C0C slot 0x04
// 0x00560B78 (deleting dtor)
sead::AudioMgr::~AudioMgr()
{
    finalize();
    if (mIsSystemOwner && mSystem != NULL) {
        delete mSystem;
        mSystem = NULL;
    }
    if (mIsPlayerOwner && mPlayer != NULL) {
        delete mPlayer;
        mPlayer = NULL;
    }
    if (mIsResetterOwner && mResetter != NULL) {
        delete mResetter;
        mResetter = NULL;
    }
}
} // namespace sead

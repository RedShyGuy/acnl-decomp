#include "sead/seadIDisposer.h"
#include "Other/dDLLRoMgr_SingletonDisposer_.h"

// 0x0095269C
DLLRoMgr* DLLRoMgr::s_pInstance;
// 0x009526A0
DLLRoMgr::SingletonDisposer_* DLLRoMgr::s_pDisposer;

// ctor candidate(s) 0x0011F0FC (unverified)
DLLRoMgr::SingletonDisposer_::SingletonDisposer_()
{
}

// 0x006A4FB4 slot 0x00 | slot vf_0x00 of sead::IDisposer
DLLRoMgr::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pDisposer) {
        s_pDisposer = NULL;
        s_pInstance->~DLLRoMgr();
        s_pInstance = NULL;
    }
}


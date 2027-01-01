#include "sead/seadIDisposer.h"
#include "Other/dIslandData_SingletonDisposer_.h"

// 0x00954238
IslandData* IslandData::s_pInstance;
// 0x0095423C
IslandData::SingletonDisposer_* IslandData::s_pDisposer;

// ctor candidate(s) 0x001AD148 (unverified)
IslandData::SingletonDisposer_::SingletonDisposer_()
{
}

// 0x001AD230 slot 0x00 | slot vf_0x00 of sead::IDisposer
IslandData::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pDisposer) {
        s_pDisposer = NULL;
        s_pInstance->~IslandData();
        s_pInstance = NULL;
    }
}


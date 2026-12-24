#include "Other/dDataStore.h"
#include "sead/seadIDisposer.h"
#include "Other/dDataStore_SingletonDisposer_.h"

// 0x009526A8
DataStore* DataStore::s_pInstance;

// (inline in DataStore::createInstance 0x006E3148)
DataStore::SingletonDisposer_::SingletonDisposer_()
{
}

// 0x006E3DF8 slot 0x00 | slot vf_0x00 of sead::IDisposer
DataStore::SingletonDisposer_::~SingletonDisposer_()
{
}

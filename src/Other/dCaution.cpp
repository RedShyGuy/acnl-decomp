#include "state/dMode.h"
#include "Other/dCaution.h"
#include "sead/seadIDisposer.h"
#include "Other/dCaution_SingletonDisposer_.h"

// 0x009524CC
Caution* Caution::s_pInstance = NULL;
// 0x009524D0
Caution::SingletonDisposer_* Caution::s_pDisposer;

// ctor address unknown
Caution::Caution()
{
}

// ctor address unknown
Caution::SingletonDisposer_::SingletonDisposer_()
{
}

// 0x0060CDE8 slot 0x00 | slot vf_0x00 of sead::IDisposer
Caution::SingletonDisposer_::~SingletonDisposer_()
{
    if (this == s_pDisposer) {
        s_pDisposer = NULL;
        s_pInstance->~Caution();
        s_pInstance = NULL;
    }
}

// 0x0060CFF0 slot 0x00
// 0x0060CFB8 (deleting dtor)
Caution::~Caution()
{
    // (only the members are destroyed)
}


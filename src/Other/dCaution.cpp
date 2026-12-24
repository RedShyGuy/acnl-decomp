#include "state/dMode.h"
#include "Other/dCaution.h"
#include "sead/seadIDisposer.h"
#include "Other/dCaution_SingletonDisposer_.h"

// 0x009524CC
Caution* Caution::s_pInstance = NULL;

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
}

// 0x0060CFF0 slot 0x00 | virtual slot, introduced by Caution
void Caution::vf_0x00()
{
}

// 0x0060CFB8 slot 0x04 | virtual slot, introduced by Caution
void Caution::vf_0x04()
{
}


#include "state/dMode.h"
#include "Other/dHomeBtnProhibition.h"
#include "sead/seadIDisposer.h"
#include "Other/dHomeBtnProhibition_SingletonDisposer_.h"

// 0x00953CD0
HomeBtnProhibition* HomeBtnProhibition::s_pInstance = NULL;

// ctor address unknown
HomeBtnProhibition::HomeBtnProhibition()
{
}

// ctor address unknown
HomeBtnProhibition::SingletonDisposer_::SingletonDisposer_()
{
}

// 0x002E32A0 slot 0x00 | slot vf_0x00 of sead::IDisposer
HomeBtnProhibition::SingletonDisposer_::~SingletonDisposer_()
{
}

// 0x002E38B4 slot 0x00 | virtual slot, introduced by HomeBtnProhibition
void HomeBtnProhibition::vf_0x00()
{
}

// 0x002E385C slot 0x04 | virtual slot, introduced by HomeBtnProhibition
void HomeBtnProhibition::vf_0x04()
{
}


#include "Bs/dBsLightBase.h"

// 0x00950574
const char* BsLightBase::s_Name = "謎の光";

// 0x001C2D50
// 0x001C2D40 (deleting dtor)
BsLightBase::~BsLightBase()
{
    // empty (in the original too)
}

// 0x005220B8 slot 0x0C
oml::framework::Result BsLightBase::Initialize()
{
    return Base::Initialize();
}

// 0x005220D8 slot 0x18
oml::framework::Result BsLightBase::Finalize()
{
    return Base::Finalize();
}

// 0x005220C4 slot 0x24
oml::framework::Result BsLightBase::Calc()
{
    return Base::Calc();
}

// 0x005220AC slot 0x30
oml::framework::Result BsLightBase::Draw()
{
    return Base::Draw();
}

// 0x0070E3BC slot 0x3C (name is ours)
u32 BsLightBase::GetTypeMask()
{
    return TYPE_MASK_BASE | TYPE_MASK_ENVIRONMENT;
}

// 0x001C2D10 slot 0x48 (name is ours)
const char* BsLightBase::GetName()
{
    return s_Name;
}

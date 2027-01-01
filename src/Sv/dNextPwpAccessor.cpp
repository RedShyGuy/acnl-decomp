#include "Sv/dSvStrc.h"

#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvTown.h"

// the object of NextPwpAccessor::Get (an empty object; its methods read the save data)
// 0x00958234
NextPwpAccessor g_NextPwpAccessor;

// 0x0030CEDC (name is ours)
NextPwpAccessor* NextPwpAccessor::Get()
{
    return &g_NextPwpAccessor;
}

namespace {
// (inline) the project of the save data
inline SvPwpProject* GetNextPwp()
{
    return &GetGardenPlus()->data.townData.nextPwpToBuild;
}
} // namespace

// 0x00302704 (name is ours)
u32 NextPwpAccessor::GetStrcId() const
{
    return GetNextPwp()->strcs.GetId();
}

// 0x00718E6C (name is ours)
u8 NextPwpAccessor::GetUnitX() const
{
    return GetNextPwp()->strcs.GetX();
}

// 0x00718E90 (name is ours)
u8 NextPwpAccessor::GetUnitZ() const
{
    return GetNextPwp()->strcs.GetY();
}

// 0x00314A50 (name is ours)
bool NextPwpAccessor::IsInProgress() const
{
    if (GetNextPwp()->GetState() != 0 && !GetNextPwp()->IsState4()) {
        return true;
    }
    return false;
}

// 0x0070BE20 (name is ours)
bool NextPwpAccessor::IsState3() const
{
    return GetNextPwp()->IsState3();
}

// 0x0070BE4C (name is ours)
u32 NextPwpAccessor::GetPaidBells() const
{
    return GetNextPwp()->GetPaidBells();
}

// 0x0070BE6C (name is ours)
bool NextPwpAccessor::IsPaid() const
{
    return GetNextPwp()->IsPaid();
}

// 0x0070BEBC (name is ours)
u32 NextPwpAccessor::GetTotalCost() const
{
    return GetNextPwp()->GetTotalCost();
}

// 0x0070BEDC (name is ours)
bool NextPwpAccessor::IsState4() const
{
    return GetNextPwp()->IsState4();
}

// 0x0070BF70 (name is ours)
s8 NextPwpAccessor::GetUnk0() const
{
    return GetNextPwp()->GetUnk0();
}

// 0x0070BF90 (name is ours)
s8 NextPwpAccessor::GetUnk1() const
{
    return GetNextPwp()->GetUnk1();
}

// 0x0070BFB0 (name is ours)
s32 NextPwpAccessor::GetRemainingBells() const
{
    return GetNextPwp()->GetRemainingBells();
}

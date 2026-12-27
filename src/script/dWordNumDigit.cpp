#include "script/dWordNumDigit.h"
#include "Other/dHelpers31.h"
#include "Bs/dBsFtrMgrExtern.h"
#include "Item/item_Api.h"
#include "event/dEventBase.h"
#include "script/dNumberFormat.h"

namespace script {
// 0x00312C58 (name after the RTTI)
WordNumDigit::WordNumDigit() : m_Kind(0), m_Value(0)
{
}

// 0x00312D38 slot 0x00 | slot vf_0x00 of script::WordPtr
// 0x005E3E04 (deleting dtor)
WordNumDigit::~WordNumDigit()
{
    // empty (in the original too)
}

} // namespace script

// 0x00312CD4 (name is ours)
void script::WordNumDigit::Func312CD4(s32 value, u32 a, u32 b, u32 c)
{
    NumberFormat format;
    format.Format(this, value, a, b, c);
    m_Value = value;
    m_Kind = 0;
}

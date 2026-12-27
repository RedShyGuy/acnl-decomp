#pragma once

#include "decomp.h"
#include "esc/dBsEscModelBase.h"

namespace esc {
// vtable +0xDEBAC in ModuleMiniGame0.cro, offset_to_top 0, 35 entries
class BsEscUkiFishShadowModel : public ::esc::BsEscModelBase
{
public:
    BsEscUkiFishShadowModel(); // ModuleMiniGame0.cro +0x012044 (import thunk 0x00150E38)
    virtual ~BsEscUkiFishShadowModel(); // ModuleMiniGame0.cro +0x01208C slot 0x00
    u8 m_Unknown14[0x1CC]; // 0x14 the members of the module class (not decompiled yet)
};
ASSERT_SIZE(BsEscUkiFishShadowModel, 0x1E0);
} // namespace esc

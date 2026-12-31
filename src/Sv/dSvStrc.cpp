#include "Sv/dSvStrc.h"

// (the original calls these from SvPwpProject and SvStrcData: another file)

namespace {
// the first id that is no structure
const u16 STRC_ID_EMPTY = 0xFC;
} // namespace

// 0x0024EF44 (name is ours)
void SvStrc::ReplaceId(u16 newId)
{
    if (id < STRC_ID_EMPTY && newId < STRC_ID_EMPTY) {
        id = newId;
    }
}

// 0x0024EF94 (name is ours)
void SvStrc::Set(u16 newId, u8 x, u8 y)
{
    if (id >= STRC_ID_EMPTY && newId < STRC_ID_EMPTY) {
        xCoord = x;
        id = newId;
        yCoord = y;
    }
}

// 0x0024EFD8 (name is ours)
void SvStrc::Clear()
{
    id = STRC_ID_EMPTY;
    xCoord = 0;
    yCoord = 0;
}

// 0x0024EFF0
SvStrc::SvStrc()
{
    // empty (in the original too)
}

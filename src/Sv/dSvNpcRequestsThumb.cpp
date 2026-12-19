// The records of the villagers and of the players around the requests of the villagers (Sv/dSvNpcRequests.h; all names
// are ours). The Thumb part (built with -mthumb -mfloat-abi=softfp, see CMakeLists.txt).
asm(".eabi_attribute Tag_ABI_VFP_args, 3");

#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcRef.h"
#include "netgame/dGameFunctions.h"
#include "Other/dHelpers31.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"

// 0x001141E8 (name is ours)
SvNpcDataUnk19574::SvNpcDataUnk19574()
{
    // (only the date is built)
}

// 0x0030816C (name is ours)
void SvNpcDataUnk1767A::ClearNpcDataUnk1767A()
{
    unk_0x0.Func30836C();
    for (u32 i = 0; i < 16; i++) {
        unk_0x30[i].ClearNpcHomeHistory();
    }
    netgame::ClearPlayerId(&unk_0xF66);
}

// 0x0030E320 (name is ours)
void Func30E320(void* unused, SvNpcDataUnk173A4* data)
{
    SvNpcDataUnk1764E* state = &data->unk_0x16;
    if (!state->Func309DC8()) {
        return;
    }
    if (!Func2FF70C(&GetGardenData()->players, &data->unk_0x0)) {
        data->ClearNpcDataUnk173A4();
        return;
    }
    switch (state->unk_0x8) {
    case 14:
        if (state->unk_0x9 == 0 && (data->IsNpcDataUnk173A4Bit(0) || data->IsNpcDataUnk173A4Bit(1))) {
            data->Func30B944(2);
        }
        break;
    case 15:
        if (state->unk_0x9 != 1) {
            data->ClearNpcDataUnk173A4();
        }
        break;
    case 16:
        if (state->unk_0x9 == 0 && (data->IsNpcDataUnk173A4Bit(0) || data->IsNpcDataUnk173A4Bit(1))) {
            data->Func30B944(2);
        }
        break;
    case 17:
        if (state->unk_0x9 != 1) {
            data->ClearNpcDataUnk173A4();
        }
        break;
    }
}

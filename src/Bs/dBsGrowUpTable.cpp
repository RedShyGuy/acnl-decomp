#include "Bs/dBsGrowUp.h"

// The update and enter functions of the states of BsGrowUp (in their own file: GCC would fold them otherwise).

// 0x00950384
BsGrowUp::StateFunc BsGrowUp::s_UpdateFuncs[STATE_NUM] = {
    &BsGrowUp::UpdateWait, &BsGrowUp::UpdateDemo, &BsGrowUp::UpdateTalk, &BsGrowUp::UpdateNone,
};

// 0x009503A4
BsGrowUp::StateFunc BsGrowUp::s_EnterFuncs[STATE_NUM] = {
    &BsGrowUp::EnterWait, NULL, &BsGrowUp::EnterTalk, &BsGrowUp::EnterSave,
};

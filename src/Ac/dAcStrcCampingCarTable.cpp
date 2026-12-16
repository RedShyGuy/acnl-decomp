#include "Ac/dAcStrcCampingCar.h"

// (in its own file: GCC would otherwise resolve the member function pointers of the states at the calls)
// 0x00846068
const AcStrcCampingCar::StateFuncs AcStrcCampingCar::s_StateFuncs[STATE_NUM] = {
    {&AcStrcCampingCar::BeginIdle, &AcStrcCampingCar::CalcIdle, &AcStrcCampingCar::EndIdle},
    {&AcStrcCampingCar::BeginSound, &AcStrcCampingCar::CalcSound, &AcStrcCampingCar::EndSound},
    {&AcStrcCampingCar::BeginEngine, &AcStrcCampingCar::CalcEngine, &AcStrcCampingCar::EndEngine},
};

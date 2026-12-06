#include "Bs/dBsFireworkMgr.h"
#include "Particle/dParticleId.h"

// (in a file of their own: GCC would fold the tables into BsFireworkMgr)
namespace bsfireworkmgr {
// the shots of the fireworks show (BsFireworkMgr::ChooseShots)
// 0x00847BA4
extern const u8 s_ShowShots[4] = {BsFireworkMgr::SHOT_A, BsFireworkMgr::SHOT_B, BsFireworkMgr::SHOT_C, BsFireworkMgr::SHOT_D};
// the particles of the digits 0..9 of the year (BsFireworkMgr::FireYearDigit)
// 0x00847BA8
extern const u32 s_DigitParticles[10] = {
    PARTICLE_CG_ENV_FIREWORKS00, PARTICLE_CG_ENV_FIREWORKS01, PARTICLE_CG_ENV_FIREWORKS02, PARTICLE_CG_ENV_FIREWORKS03,
    PARTICLE_CG_ENV_FIREWORKS04, PARTICLE_CG_ENV_FIREWORKS05, PARTICLE_CG_ENV_FIREWORKS06, PARTICLE_CG_ENV_FIREWORKS07,
    PARTICLE_CG_ENV_FIREWORKS08, PARTICLE_CG_ENV_FIREWORKS09,
};
} // namespace bsfireworkmgr

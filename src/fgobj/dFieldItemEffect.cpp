#include "fgobj/dFieldItemEffect.h"
#include "ssys/ma/dVec3.h"
#include "Audio/dAudioObj1.h"
#include "fgobj/fgobj_Api.h"
#include "fgobj/fgobj_Extern.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "Other/dSeadParticle.h"
#include "Other/dSeadParticleHandle.h"
#include "Particle/dParticleId.h"
#include "script/dScriptExtern.h"
#include "Sound/dSoundLabel.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvFgName.h"

namespace {
// the number of flowers with a step effect
const u32 FLOWER_STEP_NUM = SvFgName::NAME_JACOBS_LADDER_WILTED - SvFgName::NAME_RED_TULIPS_009F + 1;
// the emit rate of the effect of a trampled flower
const f32 TRAMPLE_EMIT_RATE = 2.0f;

// the field of stage (NAME_CURRENT: the current field)
inline Field* GetFieldOfStage(stage::Name stage)
{
    if (stage == stage::NAME_CURRENT) {
        return FdInfo::GetCurrentField();
    }
    return stage::GetField(GetFieldName(stage));
}
} // namespace

// 0x00168E20 (name is ours)
void ReplaceFieldItem(s32 x, s32 z, u8 layer, stage::Name stage, const SvFgName& item)
{
    SvFgName fg(item);
    Field* field = GetFieldOfStage(stage);
    if (stage::IsKind(stage::KIND_OUTDOOR, stage)) {
        const SvFgName* old = field->GetFg(x, z, 0);
        if (old == NULL) {
            return;
        }
        if (old->IsWatered()) {
            fg.SetWatered();
        } else {
            fg.Func6BC70C();
        }
    }
    field->PlaceItem(fg, x, z, layer);
}

// 0x001703C0 (name is ours)
void PlayFlowerStepEffect(const SvFgName* fg, s32 x, s32 z, bool isTrampled)
{
    const u16 id = fg->GetFgNameId();
    if (static_cast<u32>(id - SvFgName::NAME_RED_TULIPS_009F) >= FLOWER_STEP_NUM) {
        return;
    }
    if (isTrampled) {
        ssys::ma::Vec3 position;
        fgobj::GetObjectPosition(&position, *fg, x, z, false);
        AudioObj1 audio;
        audio.Start(&position);
        audio.StartSound(SE_OBJ_FLOWER_TRAMPLED);
    } else {
        ssys::ma::Vec3 position;
        fgobj::GetObjectPosition(&position, *fg, x, z, false);
        AudioObj1 audio;
        audio.Start(&position);
        audio.StartSound(SE_OBJ_FLOWER_SWING);
    }
    const u32 index = id - SvFgName::NAME_RED_TULIPS_009F;
    const s32 particle = fgobj::s_FlowerStepParticles[index];
    if (particle == -1) {
        return;
    }
    ssys::ma::Vec3 position;
    fgobj::GetObjectPosition(&position, *fg, x, z, false);
    SeadParticleHandle handle;
    SeadParticle::Start(&handle, particle, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
    if (isTrampled) {
        handle.SetEmitRate(TRAMPLE_EMIT_RATE);
        const s32 trampled = fgobj::s_FlowerTrampleParticles[index];
        if (trampled != -1) {
            SeadParticle::Start(trampled, &position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
        }
    }
}

namespace {
// the effect of the removed weed or clover by the plants of the season (SEASON_COLUMN_BUSH); the image at 0x0086010C
// is copied to the stack (a local array in the original)
inline void StartGrassEffect(s32 season, const ssys::ma::Vec3* position)
{
    const s32 particles[] = {
        PARTICLE_CGU_FG_GRASSE00, PARTICLE_CGU_FG_GRASSE01, PARTICLE_CGU_FG_GRASSE02, PARTICLE_CGU_FG_GRASSE03,
        PARTICLE_CGU_FG_GRASSE04, PARTICLE_CGU_FG_GRASSE05, PARTICLE_CGU_FG_GRASSE06, PARTICLE_CGU_FG_GRASSE07,
        PARTICLE_CGU_FG_GRASSE08, PARTICLE_CGU_FG_GRASSE09, PARTICLE_CGU_FG_GRASSE10, PARTICLE_CGU_FG_GRASSE11,
        PARTICLE_CGU_FG_GRASSE12, PARTICLE_CGU_FG_GRASSE13, PARTICLE_CGU_FG_GRASSE14, PARTICLE_CGU_FG_GRASSE15,
        PARTICLE_CGU_FG_GRASSE16, PARTICLE_CGU_FG_GRASSE17,
    };
    SeadParticle::Start(particles[season], position, &ANGLE16_VEC3_ZERO, &VEC3_ONE, true, 0);
}
} // namespace

// 0x001758B0 (name is ours)
void PlayFieldItemRemoveEffect(const SvFgName* fg, s32 x, s32 z, bool isDug)
{
    const u8 fgKind = fg->GetFgKind();
    if (fgKind == SvFgName::FG_KIND_WILTED_FLOWER || (isDug && SvFgName::IsFlowerFgKind(fgKind))) {
        PlayFlowerStepEffect(fg, x, z, true);
        return;
    }
    if (fgKind == SvFgName::FG_KIND_WEED) {
        ssys::ma::Vec3 position;
        fgobj::GetObjectPosition(&position, *fg, x, z, false);
        const s32 season = env::GetCurrentSeasonValue(SEASON_COLUMN_BUSH);
        const u32 index = fg->GetFgNameId() - SvFgName::NAME_WEED_A;
        position.x += fgobj::s_WeedEffectOffsetX[index];
        position.z += fgobj::s_WeedEffectOffsetZ[index];
        StartGrassEffect(season, &position);
        if (!isDug) {
            SeadParticle::Start(fgobj::s_SoilParticles[env::GetCurrentSeasonValue(SEASON_COLUMN_GROUND)], &position, &ANGLE16_VEC3_ZERO,
                                &VEC3_ONE, true, 0);
        }
    } else if (fgKind == SvFgName::FG_KIND_CLOVER) {
        ssys::ma::Vec3 position;
        fgobj::GetObjectPosition(&position, *fg, x, z, false);
        StartGrassEffect(env::GetCurrentSeasonValue(SEASON_COLUMN_BUSH), &position);
        if (!isDug) {
            SeadParticle::Start(fgobj::s_SoilParticles[env::GetCurrentSeasonValue(SEASON_COLUMN_GROUND)], &position, &ANGLE16_VEC3_ZERO,
                                &VEC3_ONE, true, 0);
        }
    }
}

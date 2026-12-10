#include "Other/dSeadParticleHandle.h"
#include "Bs/dBsLightExtern.h"
#include "sead/ptcl/seadEmitterInstance.h"
#include "sead/ptcl/seadPtclResource.h"
#include "sead/ptcl/seadPtclSystem.h"
#include "sead/seadMathCalcCommon.h"

namespace {
// the factors of the emitter records are 8.8 fixed point numbers
const f32 FIXED_POINT_ONE = 256.0f;
// the color of the light that the effects take (Func1E5EB8)
const u32 LIGHT_COLOR_KIND = 28;
// SetStartFrameMax
const s32 START_FRAME_MAX = 0x7FFFFFFF;
} // namespace

// (name is ours)
// 0x00ABF0AC
ssys::st::List SeadParticleHandle::s_List;
// (name is ours)
// 0x00AB90AC
u32 SeadParticleHandle::s_PreCalcBuffer[SeadParticleHandle::PRE_CALC_BUFFER_WORDS];

// constructs s_List and registers its destructor
// 0x0079CED8 (static initializer)

inline void SeadParticleHandle::AddToList()
{
    if (!(m_Flags & FLAG_IN_LIST)) {
        s_List.PushBack(this);
        m_Flags |= FLAG_IN_LIST;
    }
}

inline void SeadParticleHandle::RemoveFromList()
{
    if (m_Flags & FLAG_IN_LIST) {
        s_List.Erase(this);
        m_Flags &= ~FLAG_IN_LIST;
    }
}

// 0x002E60D4 (name is ours)
bool SeadParticleHandle::Fade()
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set == NULL) {
        return false;
    }
    if (set->mIsStopCalc) {
        Kill();
        return true;
    }
    set->mIsFadeRequest = true;
    AddToList();
    m_Flags |= FLAG_FADING;
    return true;
}

// 0x002E61B8 (name is ours)
void SeadParticleHandle::SetMatrixRT(const nn::math::MTX34* matrix)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        sead::Matrix34CalcCtr<f32>::copy(set->mRT, *matrix);
        set->mSRT = set->mRT;
        set->mScale = sead::Vector3<f32>::ones;
        set->mPtclScaleXY.x = set->mPtclScale.x * set->mScale.x;
        set->mPtclScaleXY.y = set->mPtclScale.y * set->mScale.y;
    }
}

// 0x002E624C (name is ours)
void SeadParticleHandle::SetMatrix(const nn::math::MTX34* matrix, f32 scale)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        for (s32 j = 0; j < 3; j++) {
            for (s32 i = 0; i < 3; i++) {
                set->mSRT.m[i][j] = matrix->m[i][j] * scale;
            }
        }
        for (s32 i = 0; i < 3; i++) {
            set->mSRT.m[i][3] = matrix->m[i][3];
        }
        sead::Matrix34CalcCtr<f32>::copy(set->mRT, *matrix);
        set->mScale.x = scale;
        set->mScale.y = scale;
        set->mScale.z = scale;
        set->mPtclScaleXY.x = set->mPtclScale.x * set->mScale.x;
        set->mPtclScaleXY.y = set->mPtclScale.y * set->mScale.y;
    }
}

// 0x002E6344 (name is ours)
void SeadParticleHandle::UpdateAll()
{
    SeadParticleHandle* next;
    for (SeadParticleHandle* handle = static_cast<SeadParticleHandle*>(s_List.GetFirst()); handle != NULL; handle = next) {
        next = static_cast<SeadParticleHandle*>(handle->GetNext());
        if (Func1E8A64() && (handle->m_Flags & FLAG_LIGHT_COLOR)) {
            handle->ApplyLightColor();
        }
        if ((handle->m_Flags & FLAG_IN_LIST) && (handle->m_Flags & FLAG_FADING) && !handle->IsAlive()) {
            handle->Kill();
        }
    }
    Func1E8A74(false);
}

// 0x002E64A4 (name is ours)
bool SeadParticleHandle::EmitParticle(const nn::math::VEC3* offset)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set == NULL) {
        return false;
    }
    set->emitParticle(*reinterpret_cast<const sead::Vector3<f32>*>(offset));
    return true;
}

// 0x002E64E0 (name is ours)
void SeadParticleHandle::Detach()
{
    RemoveFromList();
    m_pEmitterSet = NULL;
}

// 0x002E651C (name is ours)
s32 SeadParticleHandle::GetEmitCnt(s32 index) const
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set == NULL) {
        return 0;
    }
    return set->getEmitCnt(index);
}

// 0x002E6550 (name is ours)
void SeadParticleHandle::SetDirectional(const nn::math::VEC3* direction)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->mDirectional.x = direction->x;
        set->mDirectional.y = direction->y;
        set->mDirectional.z = direction->z;
        set->mIsSetDirectional = true;
    }
}

// 0x002E659C (name is ours)
void SeadParticleHandle::SetEmitterVolumeScale(const nn::math::VEC3* scale)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->mEmitterVolumeScale.x = scale->x;
        set->mEmitterVolumeScale.y = scale->y;
        set->mEmitterVolumeScale.z = scale->z;
    }
}

// 0x002E65E0 (name is ours)
void SeadParticleHandle::SetEmitRate(f32 rate)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        s32 value = static_cast<s32>(rate * FIXED_POINT_ONE);
        for (s32 i = 0; i < set->mNumEmitter; i++) {
            set->mRecord[i].emitRate = value;
        }
    }
}

// 0x002E6644 (name is ours)
void SeadParticleHandle::SetPtclScale(f32 scale)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->mPtclScale.y = scale;
        set->mPtclScale.x = scale;
        set->mPtclScaleXY.x = scale * set->mScale.x;
        set->mPtclScaleXY.y = scale * set->mScale.y;
    }
}

// 0x002E6690 (name is ours)
void SeadParticleHandle::SetPtclScale(f32 scaleX, f32 scaleY)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->mPtclScale.x = scaleX;
        set->mPtclScale.y = scaleY;
        set->mPtclScaleXY.x = scaleX * set->mScale.x;
        set->mPtclScaleXY.y = scaleY * set->mScale.y;
    }
}

// 0x002E66DC (name is ours)
void SeadParticleHandle::SetDirectionalVelocityScale(f32 scale)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->mDirectionalVelocityScale = scale;
    }
}

// 0x002E6708 (name is ours)
void SeadParticleHandle::SetKillOnFade(bool isKillOnFade)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->mIsStopCalc = isKillOnFade;
    }
}

// 0x002E6734 (name is ours)
void SeadParticleHandle::SetEmitInterval(f32 interval)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        s32 value = static_cast<s32>(interval * FIXED_POINT_ONE);
        for (s32 i = 0; i < set->mNumEmitter; i++) {
            set->mRecord[i].emitInterval = value;
        }
    }
}

// 0x002E6798 (name is ours)
void SeadParticleHandle::ApplyLightColor()
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        const sead::Color4f color = Func1E5EB8(LIGHT_COLOR_KIND);
        set->mColor.r = color.r;
        set->mColor.g = color.g;
        set->mColor.b = color.b;
        m_Flags |= FLAG_LIGHT_COLOR;
        AddToList();
    }
}

// 0x002E681C (name is ours)
void SeadParticleHandle::SetFigureVelocityScale(f32 scale)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->mFigureVelocityScale = scale;
    }
}

// 0x002E6848 (name is ours)
void SeadParticleHandle::SetStartFrameMax(bool isMax)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->mStartFrame = isMax ? START_FRAME_MAX : 0;
    }
}

// 0x002E6880 (name is ours)
void SeadParticleHandle::SetPtclCallback(sead::ptcl::PtclCallback callback, s32 index)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        if (index >= 0) {
            set->mRecord[index].callback = callback;
            return;
        }
        for (s32 i = 0; i < set->mNumEmitter; i++) {
            set->mRecord[i].callback = callback;
        }
    }
}

// 0x002E6934 (name is ours)
bool SeadParticleHandle::Release()
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        if (set->mIsStopCalc) {
            Kill();
            return true;
        }
        set->mIsFadeRequest = true;
    }
    RemoveFromList();
    m_pEmitterSet = NULL;
    return true;
}

// 0x002E6A1C (name is ours)
bool SeadParticleHandle::Kill()
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set == NULL) {
        return false;
    }
    set->kill();
    RemoveFromList();
    m_pEmitterSet = NULL;
    return true;
}

// 0x002E6A88 (name is ours)
void SeadParticleHandle::Clear()
{
    Release();
    m_Flags = 0;
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->field_0xF8 = 0;
    }
}

// 0x002E6ACC (name is ours)
void SeadParticleHandle::SetTransform(const nn::math::VEC3* position, const math::Angle16Vec3* rotate, bool isCurvedFromCamera)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        nn::math::MTX34 matrix;
        MakeEffectMatrix(&matrix, position, rotate, isCurvedFromCamera);
        sead::Matrix34CalcCtr<f32>::copy(set->mRT, matrix);
        set->mSRT = set->mRT;
        set->mScale = sead::Vector3<f32>::ones;
        set->mPtclScaleXY.x = set->mPtclScale.x * set->mScale.x;
        set->mPtclScaleXY.y = set->mPtclScale.y * set->mScale.y;
    }
}

// 0x002E6C58 (name is ours)
void SeadParticleHandle::SetMatrix(const nn::math::MTX34* matrix)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->setMtx(*static_cast<const sead::Matrix34<f32>*>(matrix));
    }
}

// 0x002E6C8C (name is ours)
void SeadParticleHandle::SetTransform(const nn::math::VEC3* position, const math::Angle16Vec3* rotate,
                                      const nn::math::VEC3* scale, bool isCurvedFromCamera)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        sead::Matrix34<f32> matrix;
        MakeEffectMatrix(&matrix, position, rotate, isCurvedFromCamera);
        sead::Matrix34CalcCtr<f32>::scaleBases(matrix, scale->x, scale->y, scale->z);
        set->setMtx(matrix);
    }
}

// 0x002E6DD4 (name is ours)
void SeadParticleHandle::SetAlpha(f32 alpha)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->mColor.a = alpha;
    }
}

// 0x002E6E00 (name is ours)
void SeadParticleHandle::SetColor(const sead::Color4f* color)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->mColor = *color;
        m_Flags |= FLAG_COLOR;
    }
}

// 0x002E6E44 (name is ours)
void SeadParticleHandle::SetColor(f32 r, f32 g, f32 b)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->mColor.r = r;
        set->mColor.g = g;
        set->mColor.b = b;
        m_Flags |= FLAG_COLOR;
    }
}

// 0x002E6E84 (name is ours)
void SeadParticleHandle::PreCalc(s32 frames)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->preCalc(frames, s_PreCalcBuffer);
    }
}

// 0x002E6F10 slot 0x00
// 0x002E6EC4 (deleting dtor)
SeadParticleHandle::~SeadParticleHandle()
{
    RemoveFromList();
}

// 0x00316940 (name is ours)
SeadParticleHandle::SeadParticleHandle() : m_pEmitterSet(NULL), m_Flags(0)
{
}

// 0x007213E4 (name is ours)
bool SeadParticleHandle::HasUserDataBit(s32 bit) const
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set == NULL) {
        return false;
    }
    const sead::ptcl::EmitterSetTbl& table = set->mSystem->mResources[set->mResourceID]->mEmitterSetTbl[set->mEmitterSetID];
    return ((table.userData >> 16) & (1 << bit)) != 0;
}

// 0x00721454 (name is ours)
bool SeadParticleHandle::IsFading() const
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    return set == NULL || set->mIsFadeRequest || (m_Flags & FLAG_FADING);
}

// 0x00721490 (name is ours)
bool SeadParticleHandle::IsAlive() const
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    return set != NULL && set->mNumCreated > 0;
}

// 0x00307CB4 (name is ours)
void SeadParticleHandle::SetUserData(void* data)
{
    sead::ptcl::EmitterSet* set = GetEmitterSet();
    if (set != NULL) {
        set->field_0xF8 = reinterpret_cast<uptr>(data);
    }
}

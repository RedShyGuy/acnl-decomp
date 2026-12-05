#include "Bs/dBsLightParam.h"
#include "Other/dHeapInit.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringFormatter.h"
#include "sead/seadExpHeap.h"
#include "ssys/ma/dFile.h"
#include "ssys/ma/dFileData.h"
#include "ssys/ma/ma_Math.h"

namespace {
// the blend of two colors (through sead::Color4f copies of them, as in the original)
inline void LerpColor(BsLightColor* out, const BsLightColor& a, const BsLightColor& b, f32 t)
{
    sead::Color4f color;
    sead::Color4f colorA = a.ToColor4f();
    sead::Color4f colorB = b.ToColor4f();
    color.setLerp(colorA, colorB, t);
    out->Set(color);
}

// a parameter block of a file (the whole file)
template <typename T>
inline void LoadParamFile(T* param, const sead::SafeStringBase<char>& path)
{
    if (param == NULL) {
        return;
    }
    ssys::ma::FileData file;
    if (ssys::ma::File::IsExist(path) && file.Load(path, HeapInit::s_pWorkHeap, 32)) {
        *param = *reinterpret_cast<const T*>(file.m_pData);
        file.Unload();
    }
}
// the parameters of a file into param (always a variable here)
template <typename T>
DECOMP_ALWAYS_INLINE void LoadCatalogParamFile(T* param, const char* name)
{
    sead::FixedSafeString<256> path;
    sead::StringFormatter formatter(&path);
    formatter.append(name).flush();
    ssys::ma::FileData file;
    if (ssys::ma::File::IsExist(path) && file.Load(path, HeapInit::s_pWorkHeap, 32)) {
        *param = *reinterpret_cast<const T*>(file.m_pData);
        file.Unload();
    }
}
} // namespace

// 0x00A19590
BsLightCatalogParams g_BsLightCatalogParams;

// 0x001BAD7C (name is ours)
void LoadCatalogLightParams()
{
    LoadCatalogParamFile(&g_BsLightCatalogParams.ambient, "Light/Catalog.bltpa");
    LoadCatalogParamFile(&g_BsLightCatalogParams.diffuse, "Light/Catalog.bltpf");
    LoadCatalogParamFile(&g_BsLightCatalogParams.hemiSphere, "Light/Catalog.bltph");
}

// 0x001BB008 (name is ours)
void LoadLightParam(BsLightPointParam* param, const sead::SafeStringBase<char>& path)
{
    LoadParamFile(param, path);
}

// 0x001BB084 (name is ours)
void LoadLightParam(BsLightAmbientParam* param, const sead::SafeStringBase<char>& path)
{
    LoadParamFile(param, path);
}

// 0x001BB0FC (name is ours)
void LoadLightParam(BsLightFixParamData* param, const sead::SafeStringBase<char>& path)
{
    LoadParamFile(param, path);
}

// 0x001BB178 (name is ours)
void LoadLightParam(BsLightHemiSphereParam* param, const sead::SafeStringBase<char>& path)
{
    LoadParamFile(param, path);
}

// 0x001BB1F4 (name is ours)
BsLightAmbientParam GetCatalogAmbientParam()
{
    return g_BsLightCatalogParams.ambient;
}

// 0x001BB208 (name is ours)
BsLightFixParamData GetCatalogDiffuseParam()
{
    return g_BsLightCatalogParams.diffuse;
}

// 0x001BB230 (name is ours)
BsLightHemiSphereParam GetCatalogHemiSphereParam()
{
    return g_BsLightCatalogParams.hemiSphere;
}

// 0x001C296C (name is ours)
void LerpLightParam(BsLightAmbientParam* out, const BsLightAmbientParam* a, const BsLightAmbientParam* b, f32 t)
{
    *out = *a;
    LerpColor(&out->color, a->color, b->color, t);
}

// 0x001C2A08 (name is ours)
void LerpLightParam(BsLightFixParamData* out, const BsLightFixParamData* a, const BsLightFixParamData* b, f32 t)
{
    *out = *a;
    LerpColor(&out->diffuse, a->diffuse, b->diffuse, t);
    LerpColor(&out->specular, a->specular, b->specular, t);
    LerpColor(&out->ambient, a->ambient, b->ambient, t);
    out->value = static_cast<u8>(static_cast<f32>(a->value) * (1.0f - t) + static_cast<f32>(b->value) * t);
}

// 0x001C2B94 (name is ours)
void LerpLightParam(BsLightHemiSphereParam* out, const BsLightHemiSphereParam* a, const BsLightHemiSphereParam* b, f32 t)
{
    *out = *a;
    LerpColor(&out->groundColor, a->groundColor, b->groundColor, t);
    LerpColor(&out->skyColor, a->skyColor, b->skyColor, t);
    out->lerpFactor = a->lerpFactor * (1.0f - t) + b->lerpFactor * t;
    nn::math::VEC3 direction(a->direction.x + (b->direction.x - a->direction.x) * t,
                             a->direction.y + (b->direction.y - a->direction.y) * t,
                             a->direction.z + (b->direction.z - a->direction.z) * t);
    ssys::ma::NormalizeIfPossible(&direction);
    out->direction = direction;
}

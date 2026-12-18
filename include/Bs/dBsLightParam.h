#pragma once

#include "decomp.h"
#include "nn/math/math_Vector3.h"
#include "sead/seadColor4f.h"
#include "sead/seadSafeStringBase.h"

// The parameters of the light processes as they are in the light files (Light/<name>.bltp*), with the functions that load
// them and blend two of them (all names are ours; fields without a known use are _unk).

// a color of the files (r, g, b, a; a plain struct: the classes do not initialize their parameters)
struct BsLightColor
{
    f32 r;
    f32 g;
    f32 b;
    f32 a;

    sead::Color4f ToColor4f() const { return sead::Color4f(r, g, b, a); }
    void Set(const sead::Color4f& color)
    {
        r = color.r;
        g = color.g;
        b = color.b;
        a = color.a;
    }
};
ASSERT_SIZE(BsLightColor, 0x10);

// an ambient light (24 bytes)
struct BsLightAmbientParam
{
    u8 _unk0[4];
    BsLightColor color;     // 0x04
    u8 _unk14[4];
};
ASSERT_SIZE(BsLightAmbientParam, 0x18);

// a directional fragment light (60 bytes)
struct BsLightFixParamData
{
    u8 _unk0[2];
    u8 value;                   // 0x02 (given to env::SetShadowAlpha)
    u8 _unk3;
    BsLightColor diffuse;       // 0x04
    BsLightColor specular;      // 0x14 (specular 0 and 1)
    BsLightColor ambient;       // 0x24
    u16 rotationX;              // 0x34 the direction: down, turned about x, then about y
    u16 rotationY;              // 0x36
    u8 _unk38[4];
};
ASSERT_SIZE(BsLightFixParamData, 0x3C);

// a hemisphere light (56 bytes)
struct BsLightHemiSphereParam
{
    u16 _unk0;
    u8 _unk2;
    u8 _unk3;
    BsLightColor groundColor;   // 0x04 (to the shader uniform HslGCol via g3d::HemiSphereLight::SetGroundColor)
    BsLightColor skyColor;      // 0x14 (to HslSCol)
    f32 lerpFactor;             // 0x24
    nn::math::VEC3_ direction;  // 0x28
    u32 _unk34;
};
ASSERT_SIZE(BsLightHemiSphereParam, 0x38);

// a point fragment light (120 bytes)
struct BsLightPointParam
{
    u8 _unk0[2];
    u8 lightSets;                       // 0x02 the mask of the light sets of BsLightMgr
    u8 _unk3;
    BsLightColor diffuse;               // 0x04
    BsLightColor specular;              // 0x14 (specular 0 and 1)
    BsLightColor ambient;               // 0x24
    nn::math::VEC3_ position;           // 0x34 (on the curve of the world)
    f32 distanceAttenuationStart;       // 0x40
    f32 distanceAttenuationEnd;         // 0x44
    u8 _unk48[0x30];
};
ASSERT_SIZE(BsLightPointParam, 0x78);

// the parameters of the catalog lights ("Light/Catalog.bltpa/.bltpf/.bltph")
struct BsLightCatalogParams
{
    BsLightAmbientParam ambient;        // 0x00
    BsLightFixParamData diffuse;        // 0x18
    BsLightHemiSphereParam hemiSphere;  // 0x54
};
ASSERT_SIZE(BsLightCatalogParams, 0x8C);

// the parameters from a file (nothing for a missing file or NULL)
void LoadLightParam(BsLightPointParam* param, const sead::SafeStringBase<char>& path); // 0x001BB008
void LoadLightParam(BsLightAmbientParam* param, const sead::SafeStringBase<char>& path); // 0x001BB084
void LoadLightParam(BsLightFixParamData* param, const sead::SafeStringBase<char>& path); // 0x001BB0FC
void LoadLightParam(BsLightHemiSphereParam* param, const sead::SafeStringBase<char>& path); // 0x001BB178
// out = a blended towards b by t (the colors, values and the direction; the rest from a)
void LerpLightParam(BsLightAmbientParam* out, const BsLightAmbientParam* a, const BsLightAmbientParam* b, f32 t); // 0x001C296C
void LerpLightParam(BsLightFixParamData* out, const BsLightFixParamData* a, const BsLightFixParamData* b, f32 t); // 0x001C2A08
void LerpLightParam(BsLightHemiSphereParam* out, const BsLightHemiSphereParam* a, const BsLightHemiSphereParam* b,
                    f32 t); // 0x001C2B94

// the parameters of the catalog lights from their files (at the start of the game)
void LoadCatalogLightParams(); // 0x001BAD7C
BsLightAmbientParam GetCatalogAmbientParam(); // 0x001BB1F4
BsLightFixParamData GetCatalogDiffuseParam(); // 0x001BB208
BsLightHemiSphereParam GetCatalogHemiSphereParam(); // 0x001BB230

#include "Other/dGrShader.h"
#include "g3d/g3d_System.h"
#include "nw/gfx/res/gfx_ResShader.h"
#include <string.h>

// 0x00953B00 (name is ours)
const char* GrShader::s_InputNames[GrShader::INPUT_NUM] = {
    "aPosition.xyz", "aNormal.xyz",   "aTangent.xyz", "aColor",          "aTexCoord0.xy",   "aTexCoord1.xy",
    "aTexCoord2.xy", "aBoneIndex",    "aBoneWeight",  "aUserAttribute0", "aUserAttribute1", "aUserAttribute2",
};
// 0x00953B30 (name is ours)
const char* GrShader::s_FloatUniformNames[GrShader::FLOAT_UNIFORM_NUM] = {
    "WrldMtx", "NormMtx", "PosOffs", "IrScale", "TexcMap", "TexMtx0", "TexMtx1",
    "TexMtx2", "TexTran", "MatAmbi", "MatDiff", "UnivReg", "ProjMtx", "ViewMtx",
};
// 0x00953B68 (name is ours)
const char* GrShader::s_BoolUniformNames[GrShader::BOOL_UNIFORM_NUM] = {
    "IsSmoSk", "IsRgdSk", "IsHemiL", "IsHemiO", "IsVertA", "IsBoneW", "UvMap0",
    "UvMap1",  "UvMap2",  "IsVertL", "IsTex1",  "IsTex2",  "IsQuate",
};

// 0x009CAFE0 (name is ours)
nn::gr::CTR::Shader GrShader::s_Shaders[GrShader::SHADER_NUM];
// 0x00A15380 (name is ours)
nn::gr::CTR::BindSymbolVSInput GrShader::s_Inputs[GrShader::SHADER_NUM][GrShader::INPUT_NUM];
// 0x00A15500 (name is ours)
nn::gr::CTR::BindSymbolVSFloat GrShader::s_FloatUniforms[GrShader::SHADER_NUM][GrShader::FLOAT_UNIFORM_NUM];
// 0x00A156C0 (name is ours)
nn::gr::CTR::BindSymbolVSBool GrShader::s_BoolUniforms[GrShader::SHADER_NUM][GrShader::BOOL_UNIFORM_NUM];

// the shaders and the symbols
// 0x00787AB8 (static initializer)

// 0x005A3FF0 (name is ours)
void GrShader::Initialize()
{
    const nw::gfx::res::ResBinaryShaderData* data = g3d::GetShader(0);
    for (s32 i = 0; i < SHADER_NUM; i++) {
        nn::gr::CTR::Shader* shader = &s_Shaders[i];
        shader->SetupBinary(data->binary.ToPtr(), i, -1);
        for (s32 j = 0; j < INPUT_NUM; j++) {
            shader->SearchBindSymbol(&s_Inputs[i][j], s_InputNames[j]);
        }
        for (s32 j = 0; j < FLOAT_UNIFORM_NUM; j++) {
            shader->SearchBindSymbol(&s_FloatUniforms[i][j], s_FloatUniformNames[j]);
        }
        for (s32 j = 0; j < BOOL_UNIFORM_NUM; j++) {
            shader->SearchBindSymbol(&s_BoolUniforms[i][j], s_BoolUniformNames[j]);
        }
    }
}

// 0x005A40F4 (name is ours)
void GrShader::Setup(s32 index)
{
    m_Index = index;
    m_pShader = &s_Shaders[index];
    for (s32 i = 0; i < INPUT_NUM; i++) {
        m_pInputs[i] = &s_Inputs[index][i];
    }
    for (s32 i = 0; i < FLOAT_UNIFORM_NUM; i++) {
        m_pFloatUniforms[i] = &s_FloatUniforms[index][i];
    }
}

// 0x005A41A0 (name is ours)
void GrShader::SetBoolUniform(s32 index, bool value)
{
    m_pShader->SetVsBool(s_BoolUniforms[m_Index][index], value);
}

// 0x005A41EC (name is ours)
nn::gr::CTR::BindSymbolVSInput* GrShader::GetInput(s32 index)
{
    return &s_Inputs[m_Index][index];
}

// 0x005A4208 (name is ours)
GrShader::GrShader()
{
    std::memset(this, 0, sizeof(*this));
}

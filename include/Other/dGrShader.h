#pragma once

#include "decomp.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"
#include "nn/gr/CTR/gr_BindSymbol.h"
#include "nn/gr/CTR/gr_BindSymbolVSBool.h"
#include "nn/gr/CTR/gr_BindSymbolVSFloat.h"
#include "nn/gr/CTR/gr_Shader.h"
#include "nn/gr/CTR/CTR_Api.h"
#include "nn/gr/CTR/gr_Registers.h"
#include "nn/gr/CTR/detail/gr_Command.h"
#include "nn/math/math_MTX34.h"

// One of the four programs of the default shader of g3d (g3d::GetShader(0)) as an nn::gr::CTR::Shader with the bind
// symbols of its inputs and uniforms (names in s_InputNames/s_FloatUniformNames/s_BoolUniformNames, the default
// uniforms of nw::gfx). The shaders and symbols are global (Initialize); an object refers to the ones of a program.
// Used by BsGrRenderer and the shadow renderer. The class, function and member names are ours.
class GrShader
{
public:
    static const s32 SHADER_NUM = 4;
    static const s32 INPUT_NUM = 12;
    static const s32 FLOAT_UNIFORM_NUM = 14;
    static const s32 BOOL_UNIFORM_NUM = 13;

    // the inputs (s_InputNames)
    enum Input
    {
        INPUT_POSITION = 0,
        INPUT_NORMAL = 1,
        INPUT_TANGENT = 2,
        INPUT_COLOR = 3,
        INPUT_TEX_COORD_0 = 4,
        INPUT_TEX_COORD_1 = 5,
        INPUT_TEX_COORD_2 = 6,
        INPUT_BONE_INDEX = 7,
        INPUT_BONE_WEIGHT = 8,
        INPUT_USER_ATTRIBUTE_0 = 9,
        INPUT_USER_ATTRIBUTE_1 = 10,
        INPUT_USER_ATTRIBUTE_2 = 11,
    };
    // the float uniforms (s_FloatUniformNames)
    enum FloatUniform
    {
        FLOAT_UNIFORM_WRLD_MTX = 0,
        FLOAT_UNIFORM_NORM_MTX = 1,
        FLOAT_UNIFORM_POS_OFFS = 2,
        FLOAT_UNIFORM_IR_SCALE = 3,
        FLOAT_UNIFORM_TEXC_MAP = 4,
        FLOAT_UNIFORM_TEX_MTX_0 = 5,
        FLOAT_UNIFORM_TEX_MTX_1 = 6,
        FLOAT_UNIFORM_TEX_MTX_2 = 7,
        FLOAT_UNIFORM_TEX_TRAN = 8,
        FLOAT_UNIFORM_MAT_AMBI = 9,
        FLOAT_UNIFORM_MAT_DIFF = 10,
        FLOAT_UNIFORM_UNIV_REG = 11,
        FLOAT_UNIFORM_PROJ_MTX = 12,
        FLOAT_UNIFORM_VIEW_MTX = 13,
    };
    // the bool uniforms (s_BoolUniformNames)
    enum BoolUniform
    {
        BOOL_UNIFORM_IS_SMO_SK = 0,
        BOOL_UNIFORM_IS_RGD_SK = 1,
        BOOL_UNIFORM_IS_HEMI_L = 2,
        BOOL_UNIFORM_IS_HEMI_O = 3,
        BOOL_UNIFORM_IS_VERT_A = 4,
        BOOL_UNIFORM_IS_BONE_W = 5,
        BOOL_UNIFORM_UV_MAP_0 = 6,
        BOOL_UNIFORM_UV_MAP_1 = 7,
        BOOL_UNIFORM_UV_MAP_2 = 8,
        BOOL_UNIFORM_IS_VERT_L = 9,
        BOOL_UNIFORM_IS_TEX_1 = 10,
        BOOL_UNIFORM_IS_TEX_2 = 11,
        BOOL_UNIFORM_IS_QUATE = 12,
    };

    GrShader(); // 0x005A4208

    // the shaders and their symbols from the default shader binary
    static void Initialize(); // 0x005A3FF0
    // the object refers to program index
    void Setup(s32 index); // 0x005A40F4
    // a bool uniform of the program
    void SetBoolUniform(s32 index, bool value); // 0x005A41A0
    // an input symbol of the program
    nn::gr::CTR::BindSymbolVSInput* GetInput(s32 index); // 0x005A41EC

    // (inline in the users; names are ours) a matrix / a vector (stored w, z, y, x) as a float uniform
    static u32* PutMatrixUniform(u32* command, const nn::gr::CTR::BindSymbolVSFloat* symbol,
                                 const nn::math::MTX34* matrix)
    {
        *command++ = symbol->m_Start | 0x80000000;
        *command++ = PICA_COMMAND_HEADER(REG_VSH_FLOATUNIFORM_INDEX);
        nn::gr::CTR::CopyMtx34WithHeader(reinterpret_cast<f32*>(command), matrix,
                                         PICA_COMMAND_HEADER_BURST(REG_VSH_FLOATUNIFORM_DATA, 0xF, 11));
        return command + 14;
    }
    static u32* PutVectorUniform(u32* command, const nn::gr::CTR::BindSymbolVSFloat* symbol, const f32* vector)
    {
        *command++ = symbol->m_Start | 0x80000000;
        *command++ = PICA_COMMAND_HEADER_SEQUENCE(REG_VSH_FLOATUNIFORM_INDEX, 0xF, 4);
        const u32* words = reinterpret_cast<const u32*>(vector);
        *command++ = words[3];
        *command++ = words[2];
        *command++ = words[1];
        *command++ = words[0];
        return command;
    }

    static nn::gr::CTR::Shader s_Shaders[SHADER_NUM];
    static nn::gr::CTR::BindSymbolVSInput s_Inputs[SHADER_NUM][INPUT_NUM];
    static nn::gr::CTR::BindSymbolVSFloat s_FloatUniforms[SHADER_NUM][FLOAT_UNIFORM_NUM];
    static nn::gr::CTR::BindSymbolVSBool s_BoolUniforms[SHADER_NUM][BOOL_UNIFORM_NUM];
    static const char* s_InputNames[INPUT_NUM];
    static const char* s_FloatUniformNames[FLOAT_UNIFORM_NUM];
    static const char* s_BoolUniformNames[BOOL_UNIFORM_NUM];

    nn::gr::CTR::Shader* m_pShader;                                     // 0x00
    nn::gr::CTR::BindSymbolVSInput* m_pInputs[INPUT_NUM];               // 0x04
    nn::gr::CTR::BindSymbolVSFloat* m_pFloatUniforms[FLOAT_UNIFORM_NUM]; // 0x34
    s32 m_Index;                                                        // 0x6C
};
ASSERT_SIZE(GrShader, 0x70);

#include "nw/gfx/gfx_ShaderProgram.h"

#include "nn/gr/CTR/detail/gr_CommandHeader.h"
#include "nn/gr/CTR/gr_Registers.h"
#include "nn/gx/detail/gx_Context.h"
#include "nn/gx/detail/gx_Shader.h"
#include "nn/nstd/nstd_String.h"
#include "nw/gfx/gfx_ShaderBinaryInfo.h"
#include "nw/gfx/internal/internal_Api.h"

namespace nw {
namespace gfx {
namespace {
// the upper half of a BOOLUNIFORM value
const u32 BOOL_UNIFORM_HIGH = 0x7FFF0000;
// the type of a bool constant of a DVLE
const u16 CONSTANT_TYPE_BOOL = 0;

// the bool constants of a shader as the bits of its bool uniforms
inline u32 GetBoolConstants(const nn::gx::detail::DvleHeader* pShader)
{
    const nn::gx::detail::DvleConstant* pConstants = reinterpret_cast<const nn::gx::detail::DvleConstant*>(
        reinterpret_cast<const u8*>(pShader) + pShader->m_ConstantOffset);
    u32 bits = 0;
    for (int i = 0; i < static_cast<int>(pShader->m_ConstantCount); ++i) {
        if (pConstants[i].m_Type == CONSTANT_TYPE_BOOL) {
            bits |= (pConstants[i].m_Values[0] & 1) << pConstants[i].m_Id;
        }
    }
    return bits;
}

// the commands copied to the current command list
inline void PutCommands(const u32* pCommand, u32 size)
{
    nnnstdMemCpy(nn::gx::detail::s_pCommandBufferCurrent, pCommand, size);
    nn::gx::detail::s_pCommandBufferCurrent =
        reinterpret_cast<u32*>(reinterpret_cast<u8*>(nn::gx::detail::s_pCommandBufferCurrent) + (size & ~3));
}
} // namespace

// 0x004975B8 | nintendogs:bytes [tier B]
void nw::gfx::ShaderProgram::ActivateDescription(res::ResShaderProgramDescription description)
{
    const res::ResBinaryShaderData* pBinary = description.ptr()->owner.To<res::ResBinaryShaderData>();
    const bool isGeometryShaderEnabled = description.ptr()->geometryShaderIndex >= 0;
    bool isSameMode = false;
    bool isSameBinary = false;
    if (m_ActiveDescription.ptr() != NULL) {
        if (isGeometryShaderEnabled == (m_ActiveDescription.ptr()->geometryShaderIndex >= 0)) {
            isSameMode = true;
        }
        if (pBinary == m_ActiveDescription.ptr()->owner.To<res::ResBinaryShaderData>()) {
            isSameBinary = true;
        }
    }
    if (!isSameMode) {
        internal::SetupShaderProgramMode(isGeometryShaderEnabled);
        m_GeometryMode = isGeometryShaderEnabled ? GEOMETRY_MODE_GEOMETRY : GEOMETRY_MODE_VERTEX;
        m_ProgramModeCommand[0] = isGeometryShaderEnabled;
    }
    if (!isSameBinary) {
        PutCommands(pBinary->pCommonCommand, pBinary->commonCommandSize);
    }
    PutCommands(description.ptr()->pCommand, description.ptr()->commandSize);

    // the bool constants of the shaders
    const ShaderBinaryInfo* pInfo = pBinary->pBinaryInfo;
    m_VertexBoolUniformCommand[0] |= GetBoolConstants(
        static_cast<const nn::gx::detail::DvleHeader*>(pInfo->m_pShaders[description.ptr()->vertexShaderIndex]));
    if (isGeometryShaderEnabled) {
        m_GeometryBoolUniformCommand[0] |= GetBoolConstants(
            static_cast<const nn::gx::detail::DvleHeader*>(pInfo->m_pShaders[description.ptr()->geometryShaderIndex]));
    }
    m_ActiveDescription = description;
}

// 0x0049777C | nintendogs:bytes [tier A]
nw::gfx::ShaderProgram::ShaderProgram(os::IAllocator* pAllocator)
    : GfxObject(pAllocator), m_ActiveDescription(NULL), m_Unknown0xC(0), m_GeometryMode(GEOMETRY_MODE_NONE)
{
    m_VertexBoolUniformCommand[0] = BOOL_UNIFORM_HIGH;
    m_VertexBoolUniformCommand[1] = PICA_COMMAND_HEADER_SEQUENCE(REG_VSH_BOOLUNIFORM, 0xF, 4);
    m_VertexBoolUniformCommand[2] = 0;
    m_VertexBoolUniformCommand[3] = 0;
    m_VertexBoolUniformCommand[4] = 0;
    m_VertexBoolUniformCommand[5] = 0;
    m_GeometryBoolUniformCommand[0] = BOOL_UNIFORM_HIGH;
    m_GeometryBoolUniformCommand[1] = PICA_COMMAND_HEADER_SEQUENCE(REG_GSH_BOOLUNIFORM, 0xF, 4);
    m_GeometryBoolUniformCommand[2] = 0;
    m_GeometryBoolUniformCommand[3] = 0;
    m_GeometryBoolUniformCommand[4] = 0;
    m_GeometryBoolUniformCommand[5] = 0;
    m_ProgramModeCommand[0] = 0;
    m_ProgramModeCommand[1] = PICA_COMMAND_HEADER_MASK(REG_VSH_COM_MODE, 0x1);
}

// 0x00497804 slot 0x00
// 0x00497800 (deleting dtor)
nw::gfx::ShaderProgram::~ShaderProgram()
{
    // empty (in the original too)
}

} // namespace gfx
} // namespace nw

#include "Bs/dBsGrRenderer_Functor.h"
#include "Bs/dBsGrRenderer.h"
#include "nn/gx/gx_Api.h"
#include "nn/nstd/nstd_String.h"
#include "Other/dGrShader.h"
#include "Other/dTourData.h"
#include "Other/dWaterCurtain.h"
#include "stage/stage_Api.h"

namespace {
// the parameter of nngxGetCmdlistParameteri: the current address of the command buffer
const GLenum CMDLIST_CURRENT_ADDRESS = 0x208;

// the setup commands of the curtain into the command buffer
inline u32* AddSetupCommands(u32* command, const WaterCurtain* curtain)
{
    nnnstdMemCpy(command, curtain->m_SetupCommand.pCommand, curtain->m_SetupCommand.num * sizeof(u32));
    return command + curtain->m_SetupCommand.num;
}
} // namespace

// 0x0020E694
WaterCurtain::WaterCurtain(s32 unknown) : BsGrRenderer::Functor(unknown)
{
}

// 0x0020E6F8 slot 0x00
// 0x0020E6CC (deleting dtor)
WaterCurtain::~WaterCurtain()
{
}

// 0x0020E178 slot 0x08
void WaterCurtain::Draw(nw::gfx::MeshRenderer* renderer)
{
    (void)renderer;
    if (BsGrRenderer::GetInstance() == NULL) {
        return;
    }
    GrShader* shader = BsGrRenderer::GetInstance()->GetShader();
    u32* command;
    nngxGetCmdlistParameteri(CMDLIST_CURRENT_ADDRESS, reinterpret_cast<GLint*>(&command));
    u32* start = command;
    // (the locals next, end and last keep start and command in the registers of the original)
    u32* next = AddSetupCommands(command, this);
    command = next;
    u32* end = GrShader::PutMatrixUniform(command, shader->m_pFloatUniforms[GrShader::FLOAT_UNIFORM_UNIV_REG],
                                          &m_Matrix);
    command = end;
    nngxMoveCommandbufferPointer((reinterpret_cast<uptr>(end) - reinterpret_cast<uptr>(start)) & ~3);
    m_Shape.Draw();

    // drawn a second time in the village and on the island of the tours (in the states 0 and 1 of the tour)
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())
        || (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent())
            && (TourData::s_pInstance->m_State == 0 || TourData::s_pInstance->m_State == 1))) {
        nngxGetCmdlistParameteri(CMDLIST_CURRENT_ADDRESS, reinterpret_cast<GLint*>(&command));
        start = command;
        u32* last = GrShader::PutMatrixUniform(command, shader->m_pFloatUniforms[GrShader::FLOAT_UNIFORM_UNIV_REG],
                                               &m_SecondMatrix);
        command = last;
        nngxMoveCommandbufferPointer((reinterpret_cast<uptr>(command) - reinterpret_cast<uptr>(start)) & ~3);
        m_Shape.Draw();
    }
}

// The empty destructor of the shape (no address: armlink removed its body). It stands behind ~WaterCurtain: ARMCC
// drops the call of an empty function whose body it has seen, and the original calls it (a nop).
WaterCurtainShape::~WaterCurtainShape()
{
}

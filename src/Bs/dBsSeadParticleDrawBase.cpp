#include "Bs/dBsSeadParticleDrawBase.h"
#include "nn/nstd/nstd_String.h"
#include "Bs/dBsCamera.h"
#include "Bs/dBsSeadParticleDrawBaseHioNode.h"
#include "g3d/g3d_System.h"
#include "nn/gr/CTR/CTR_Api.h"
#include "nn/gr/CTR/detail/gr_Command.h"
#include "nn/gr/CTR/detail/gr_CommandHeader.h"
#include "nn/gr/CTR/gr_Registers.h"
#include "nn/gx/gx_Api.h"
#include "nw/gfx/gfx_Camera.h"
#include "Other/dHeapInit.h"
#include "Other/dSeadParticle.h"
#include "sead/ptcl/seadPtclSystem.h"
#include "sead/seadExpHeap.h"
#include "sead/seadSafeStringBase.h"
#include "ssys/ma/dFlushCache.h"
#include <string.h>


// 0x009513F0 (name is ours)
bool BsSeadParticleDrawBase::s_IsDepthOffsetEnabled = true;
// 0x009513F4 (name is ours)
f32 BsSeadParticleDrawBase::s_DepthOffset = 0.0f;

namespace {
// 0x009513F8
BsSeadParticleDrawBaseHioNode s_SeadParticleDrawBaseHioNode;
} // namespace

// the node
// 0x0079F0F8 (static initializer)

namespace {
// the parameter of nngxGetCmdlistParameteri: the current address of the command buffer
const GLenum CMDLIST_CURRENT_ADDRESS = 0x208;
// the command buffer: words for each emitter and each particle, and a fixed part
const u32 COMMAND_BYTES_FIXED = 0x800;
const u32 COMMAND_BYTES_PER_EMITTER = 384;
const u32 COMMAND_BYTES_PER_PTCL = 112;
// the vertex data of a stripe (positions, texture coordinates and directions) and its indices
const u32 STRIPE_VERTEX_BYTES = 40;
const u32 STRIPE_INDEX_BYTES = 12;
const u8 BUFFER_ALIGNMENT = 128;
// the depth map of the particles: the scale and the unit of the offset (the polygon offset unit of a 24-bit depth buffer)
const f32 DEPTH_SCALE = -1.0f;
const f32 DEPTH_OFFSET_UNIT = 128.0f;
const f32 DEPTH_MAX_24 = 16777215.0f;

// the size of the command buffer for the sizes of a particle system
inline u32 CalcCommandBufferSize(u8 numPtclLog2, u8 numEmitterLog2, u8 /*numEmitterSetLog2*/)
{
    return (COMMAND_BYTES_PER_PTCL << numPtclLog2) + (COMMAND_BYTES_PER_EMITTER << numEmitterLog2) + COMMAND_BYTES_FIXED;
}
} // namespace

// 0x0032F704 slot 0x40 (name is ours)
void BsSeadParticleDrawBase::Render(nw::gfx::MeshRenderer* /*renderer*/)
{
    if (m_CommandWords <= 0) {
        return;
    }
    u32* start;
    nngxGetCmdlistParameteri(CMDLIST_CURRENT_ADDRESS, reinterpret_cast<GLint*>(&start));
    if (BsCamera::s_pInstance == NULL) {
        return;
    }
    const nw::gfx::Camera* camera = nw::gfx::DynamicCast<nw::gfx::Camera>(BsCamera::s_pInstance->m_MainG3dCamera.m_pNode);
    const sead::Matrix34<f32> view = *static_cast<const sead::Matrix34<f32>*>(&camera->m_ViewMatrix);
    u32* command = SeadParticle::GetInstance()->m_pSystem->beginRenderBillboard(start, view);
    nnnstdMemCpy(command, m_pCommandBuffer, m_CommandWords * sizeof(u32));
    command += m_CommandWords;
    command = SeadParticle::GetInstance()->m_pSystem->endRender(command);
    nngxMoveCommandbufferPointer((reinterpret_cast<uptr>(command) - reinterpret_cast<uptr>(start)) & ~3);
    g3d::SetupRenderContext();
}

// 0x0032F7FC (name is ours)
void BsSeadParticleDrawBase::DrawFuncOpaque(nw::gfx::MeshRenderer* renderer, void* userData)
{
    static_cast<BsSeadParticleDrawBase*>(userData)->Render(renderer);
}

// 0x0032F814 (name is ours)
void BsSeadParticleDrawBase::DrawFuncTranslucent(nw::gfx::MeshRenderer* renderer, void* userData)
{
    static_cast<BsSeadParticleDrawBase*>(userData)->Render(renderer);
}

// 0x0032F82C (name is ours)
u32* BsSeadParticleDrawBase::PutDepthCommands(u32* command, f32 offset)
{
    *command++ = 1;
    *command++ = PICA_COMMAND_HEADER(REG_DEPTHMAP_ENABLE);
    *command++ = nn::gr::CTR::Float32ToFloat24(DEPTH_SCALE);
    *command++ = PICA_COMMAND_HEADER(REG_DEPTHMAP_SCALE);
    f32 depthOffset = 0.0f;
    if (s_IsDepthOffsetEnabled) {
        depthOffset = 0.0f - DEPTH_SCALE * offset * DEPTH_OFFSET_UNIT / DEPTH_MAX_24;
    }
    *command++ = nn::gr::CTR::Float32ToFloat24(depthOffset);
    *command++ = PICA_COMMAND_HEADER(REG_DEPTHMAP_OFFSET);
    return command;
}

// 0x0032F8E0 (name is ours)
oml::framework::Result BsSeadParticleDrawBase::Draw()
{
    if (SeadParticle::GetInstance() == NULL || !SeadParticle::GetInstance()->m_IsDrawPaused) {
        sead::ptcl::PtclSystem* system = SeadParticle::GetInstance()->m_pSystem;
        if (system->hasEmitterGroup(m_Group) || SeadParticle::GetInstance()->m_pSystem->mStripeGroupHead[m_Group] != NULL) {
            m_Func.AddToScene(0);
        }
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0032F958 (name is ours)
oml::framework::Result BsSeadParticleDrawBase::Initialize()
{
    sead::Heap* heap = (m_Group == SeadParticle::GROUP_MINIGAME || m_Group == SeadParticle::GROUP_2D)
                           ? static_cast<sead::Heap*>(HeapInit::s_pStageHeap)
                           : static_cast<sead::Heap*>(HeapInit::s_pSeadParticleHeap);
    m_Allocator.CreateExpHeap(heap->getMaxAllocatableSize(4), heap, sead::SafeStringBase<char>("BsSeadParticleDrawBase"),
                              sead::Heap::HEAP_DIRECTION_FORWARD, false);
    m_Func.Initialize(&m_Allocator);
    m_Func.SetFunctions(NULL, DrawFuncTranslucent, this);
    const u8 numPtclLog2 = GetNumPtclLog2();
    const u8 numEmitterLog2 = GetNumEmitterLog2();
    m_CommandBufferSize = CalcCommandBufferSize(numPtclLog2, numEmitterLog2, GetNumEmitterSetLog2());
    m_pCommandBuffer = static_cast<u32*>(m_Allocator.Alloc(m_CommandBufferSize, BUFFER_ALIGNMENT));
    m_CommandWords = 0;
    if (GetNumStripes() > 0) {
        m_pStripeVertexBuffers[0] = m_Allocator.Alloc(GetNumStripes() * STRIPE_VERTEX_BYTES, BUFFER_ALIGNMENT);
        m_pStripeVertexBuffers[1] = m_Allocator.Alloc(GetNumStripes() * STRIPE_VERTEX_BYTES, BUFFER_ALIGNMENT);
        m_pStripeIndexBuffer = static_cast<u16*>(m_Allocator.Alloc(GetNumStripes() * STRIPE_INDEX_BYTES, BUFFER_ALIGNMENT));
        sead::ptcl::PtclSystem::initIBO(m_pStripeIndexBuffer, GetNumStripes());
    } else {
        m_pStripeVertexBuffers[1] = NULL;
        m_pStripeVertexBuffers[0] = NULL;
    }
    m_StripeBufferIndex = 0;
    m_Allocator.Adjust();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0032FB4C (name is ours)
oml::framework::Result BsSeadParticleDrawBase::Calc()
{
    if (SeadParticle::GetInstance() != NULL && SeadParticle::GetInstance()->m_IsCalcPaused) {
        return oml::framework::RESULT_SUCCESS;
    }
    if (SeadParticle::GetInstance()->m_pSystem->hasEmitterGroup(m_Group) ||
        SeadParticle::GetInstance()->m_pSystem->mStripeGroupHead[m_Group] != NULL) {
        u32* command = SeadParticle::GetInstance()->m_pSystem->beginCalc(m_pCommandBuffer);
        command = PutDepthCommands(command, s_DepthOffset);
        command = SeadParticle::GetInstance()->m_pSystem->calcEmitterGroup(command, m_Group);
        command = SeadParticle::GetInstance()->m_pSystem->endCalc(command);
        m_StripeBufferIndex = 1 - m_StripeBufferIndex;
        if (GetNumStripes() > 0) {
            SeadParticle::GetInstance()->m_pSystem->setStripeBuffer(m_pStripeVertexBuffers[m_StripeBufferIndex], m_pStripeIndexBuffer,
                                                                    GetNumStripes());
            if (SeadParticle::GetInstance()->m_pSystem->mStripeGroupHead[m_Group] != NULL) {
                command = SeadParticle::GetInstance()->m_pSystem->beginStripeCalc(command);
                command = PutDepthCommands(command, s_DepthOffset);
                command = SeadParticle::GetInstance()->m_pSystem->renderStripeGroup(command, m_Group);
                command = SeadParticle::GetInstance()->m_pSystem->endStripeCalc(command);
            }
        }
        m_CommandWords = command - m_pCommandBuffer;
    }
    // the vertices of the stripes are written by the CPU
    if (GetNumStripes() > 0 && SeadParticle::GetInstance()->m_pSystem->mStripeGroupHead[m_Group] != NULL) {
        ssys::ma::FlushCache::AddEntry(reinterpret_cast<uptr>(m_pStripeVertexBuffers[m_StripeBufferIndex]),
                                       GetNumStripes() * STRIPE_VERTEX_BYTES);
    }
    return oml::framework::RESULT_SUCCESS;
}

// 0x0032FD64 (name is ours)
oml::framework::Result BsSeadParticleDrawBase::Finalize()
{
    m_Func.Finalize();
    if (m_pCommandBuffer != NULL) {
        m_Allocator.Free(m_pCommandBuffer);
        m_pCommandBuffer = NULL;
    }
    if (m_pStripeVertexBuffers[0] != NULL) {
        m_Allocator.Free(m_pStripeVertexBuffers[0]);
        m_pStripeVertexBuffers[0] = NULL;
    }
    if (m_pStripeVertexBuffers[1] != NULL) {
        m_Allocator.Free(m_pStripeVertexBuffers[1]);
        m_pStripeVertexBuffers[1] = NULL;
    }
    if (m_pStripeIndexBuffer != NULL) {
        m_Allocator.Free(m_pStripeIndexBuffer);
        m_pStripeIndexBuffer = NULL;
    }
    m_Allocator.DestroyHeap();
    return oml::framework::RESULT_SUCCESS;
}

// 0x0032FDF4 (name is ours)
BsSeadParticleDrawBase::BsSeadParticleDrawBase()
    : m_StripeBufferIndex(0), m_CommandWords(0), m_CommandBufferSize(0), m_pCommandBuffer(NULL), m_pStripeIndexBuffer(NULL),
      m_Group(0)
{
    m_pStripeVertexBuffers[0] = NULL;
    m_pStripeVertexBuffers[1] = NULL;
}

// 0x0032FE70 slot 0x00
// 0x0032FE40 (deleting dtor)
BsSeadParticleDrawBase::~BsSeadParticleDrawBase()
{
    // (only the members are destroyed)
}

// 0x0072618C slot 0x48 (name is ours)
u8 BsSeadParticleDrawBase::GetNumEmitterLog2()
{
    SeadParticle::GetInstance();
    return SeadParticle::GetInstance()->m_Config.numEmitterLog2;
}

// 0x007261A4 slot 0x44 (name is ours)
u8 BsSeadParticleDrawBase::GetNumPtclLog2()
{
    SeadParticle::GetInstance();
    return SeadParticle::GetInstance()->m_Config.numPtclLog2;
}

// 0x007261BC slot 0x50 (name is ours)
s32 BsSeadParticleDrawBase::GetNumStripes()
{
    return DEFAULT_STRIPE_NUM;
}

// 0x007261C8 slot 0x4C (name is ours)
u8 BsSeadParticleDrawBase::GetNumEmitterSetLog2()
{
    SeadParticle::GetInstance();
    return SeadParticle::GetInstance()->m_Config.numEmitterSetLog2;
}

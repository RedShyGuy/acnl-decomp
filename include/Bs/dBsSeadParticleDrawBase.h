#pragma once

#include "decomp.h"
#include "g3d/dFunc.h"
#include "Other/dBase.h"
#include "ssys/ma/dHeapAllocator.h"

namespace nw {
namespace gfx {
class MeshRenderer;
} // namespace gfx
} // namespace nw

// The base of the draw processes of the particles (one per group of SeadParticle, children of BsSeadParticleMgr): Calc
// calculates the emitters of the group (and its stripes into two vertex buffers in turn) into a command buffer, the
// g3d function node plays the commands back in a draw pass with the billboard matrix of the game camera. Member and
// function names are ours.
// RTTI 22BsSeadParticleDrawBase @ 0x008CCDBC
// vtable 0x008F69B8 (vptr 0x008F69C0), offset_to_top 0, 21 entries
class BsSeadParticleDrawBase : public ::Base
{
public:
    // the stripes of the default (stripe buffers of 40 bytes per stripe: positions, texture coordinates, directions)
    static const s32 DEFAULT_STRIPE_NUM = 256;

    BsSeadParticleDrawBase(); // 0x0032FDF4
    virtual ~BsSeadParticleDrawBase(); // 0x0032FE70 slot 0x00
    // 0x0032FE40 slot 0x04 (deleting dtor)
    oml::framework::Result Initialize() override; // 0x0032F958 slot 0x0C
    oml::framework::Result Finalize() override; // 0x0032FD64 slot 0x18
    oml::framework::Result Calc() override; // 0x0032FB4C slot 0x24
    oml::framework::Result Draw() override; // 0x0032F8E0 slot 0x30
    // plays the commands of the last Calc back
    virtual void Render(nw::gfx::MeshRenderer* renderer); // 0x0032F704 slot 0x40
    // the sizes the command buffer is made for (by default those of the particle system) and the stripes
    virtual u8 GetNumPtclLog2(); // 0x007261A4 slot 0x44
    virtual u8 GetNumEmitterLog2(); // 0x0072618C slot 0x48
    virtual u8 GetNumEmitterSetLog2(); // 0x007261C8 slot 0x4C
    virtual s32 GetNumStripes(); // 0x007261BC slot 0x50

    // the function of the draw passes (userData: the process; two copies, for the opaque and the translucent pass)
    static void DrawFuncOpaque(nw::gfx::MeshRenderer* renderer, void* userData); // 0x0032F7FC
    static void DrawFuncTranslucent(nw::gfx::MeshRenderer* renderer, void* userData); // 0x0032F814

    // the depth map commands before the particles: scale -1, offset from offset (when s_IsDepthOffsetEnabled)
    u32* PutDepthCommands(u32* command, f32 offset); // 0x0032F82C

    static bool s_IsDepthOffsetEnabled;
    static f32 s_DepthOffset;

    ssys::ma::HeapAllocator m_Allocator;   // 0x14
    g3d::Func m_Func;                      // 0x1C
    s32 m_StripeBufferIndex;               // 0x24 the vertex buffer of the stripes of this frame
    s32 m_CommandWords;                    // 0x28
    u32 m_CommandBufferSize;               // 0x2C
    u32* m_pCommandBuffer;                 // 0x30
    void* m_pStripeVertexBuffers[2];       // 0x34
    u16* m_pStripeIndexBuffer;             // 0x3C
    u8 m_Group;                            // 0x40 SeadParticle::Group
};
ASSERT_SIZE(BsSeadParticleDrawBase, 0x44);

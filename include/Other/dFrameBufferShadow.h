#pragma once

#include "decomp.h"
#include "nn/gr/CTR/gr_BindSymbolVSFloat.h"
#include "nn/gr/CTR/gr_Combiner.h"
#include "nn/gr/CTR/gr_RenderState.h"
#include "sead/seadFrameBufferCtr.h"

// The frame buffer of the shadow map of BsShadowMapMgr: binding it also clears the material color uniform to white and
// sets the render state, the frame buffer access (color only) and a combiner of the primary color (member names are ours).
// RTTI 17FrameBufferShadow @ 0x008CC648
// vtable 0x008F3A70 (vptr 0x008F3A78), offset_to_top 0, 8 entries
class FrameBufferShadow : public ::sead::FrameBufferCtr
{
public:
    // a frame buffer of width x height (the virtual size too) with the uniform of the material color and the render state
    FrameBufferShadow(const nn::gr::CTR::FrameBuffer& frameBuffer, const nn::gr::CTR::BindSymbolVSFloat& colorSymbol,
                      const nn::gr::CTR::RenderState& renderState, f32 width, f32 height); // 0x002CDDAC (name is ours)
    virtual ~FrameBufferShadow(); // 0x002CDF34 slot 0x08
    // 0x002CDF18 slot 0x0C (deleting dtor)
    virtual void bindImpl_() const; // 0x0071FC04 slot 0x1C | slot vf_0x1C of sead::FrameBuffer

    nn::gr::CTR::BindSymbolVSFloat m_ColorSymbol; // 0x064
    nn::gr::CTR::Combiner m_Combiner;             // 0x06C
    nn::gr::CTR::RenderState m_RenderState;       // 0x100
};
ASSERT_OFFSET(FrameBufferShadow, m_ColorSymbol, 0x64);
ASSERT_OFFSET(FrameBufferShadow, m_RenderState, 0x100);
ASSERT_SIZE(FrameBufferShadow, 0x180);

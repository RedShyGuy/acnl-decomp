#pragma once

#include "decomp.h"
#include "Bs/dBsGrRenderer.h"

namespace nw {
namespace gfx {
class MeshRenderer;
} // namespace gfx
} // namespace nw

// RTTI N12BsGrRenderer7FunctorE @ 0x008CD918
// something BsGrRenderer draws once in a pass (it is queued again every frame; the class has no vtable of its own
// in the binary; member names are ours)
class BsGrRenderer::Functor
{
public:
    explicit Functor(s32 unknown) : m_Unknown04(unknown) {}
    virtual ~Functor() {}
    // draws with the GrShader of the renderer
    virtual void Draw(nw::gfx::MeshRenderer* renderer) = 0;

    s32 m_Unknown04; // 0x04 (-1 in the strings of the balloons)
};

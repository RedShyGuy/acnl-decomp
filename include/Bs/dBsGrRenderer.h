#pragma once

#include "decomp.h"
#include "g3d/dFunc.h"
#include "Other/dBase.h"
#include "Other/dGrShader.h"
#include "sead/seadPtrArrayImpl.h"
#include "ssys/ma/dHeapAllocator.h"
#include "Utl/dUtlBase.h"

namespace nw {
namespace gfx {
class MeshRenderer;
} // namespace gfx
} // namespace nw

// The renderer of the nn::gr drawings of the game (balloon strings, water curtains ...): objects queue a Functor for
// the opaque or the translucent pass every frame; the g3d function node draws and removes them. Member and function
// names are ours.
// RTTI 12BsGrRenderer @ 0x008CB520
// vtable 0x008EE044 (vptr 0x008EE04C), offset_to_top 0, 22 entries
class BsGrRenderer : public ::UtlBase<Base>
{
public:
    class Functor;
    // the functors of a pass in a frame
    static const s32 FUNCTOR_NUM = 20;

    BsGrRenderer(); // 0x001F9C88
    virtual ~BsGrRenderer(); // 0x001F9D24 slot 0x00
    // 0x001F9CF8 slot 0x04 (deleting dtor)
    oml::framework::Result Calc() override; // 0x001F9C80 slot 0x24
    oml::framework::Result Draw() override; // 0x001F9C68 slot 0x30
    bool StartInitialize() override; // 0x001F9B68 slot 0x40
    oml::framework::Result UpdateInitialize() override; // 0x001F9B60 slot 0x44
    bool EndInitialize() override; // 0x001F9B10 slot 0x48
    bool StartFinalize() override; // 0x001F9C58 slot 0x4C
    oml::framework::Result UpdateFinalize() override; // 0x001F9C50 slot 0x50
    bool EndFinalize() override; // 0x001F9BC8 slot 0x54

    // the instance (NULL: none)
    static BsGrRenderer* GetInstance(); // 0x001F9C40
    // the shader the functors draw with (program 2 of the default shader)
    GrShader* GetShader(); // 0x001F9C60
    // a functor for the opaque / translucent pass of this frame (ignored when the list is full)
    void AddOpaque(Functor* functor); // 0x001F9BF8
    void AddTranslucent(Functor* functor); // 0x001F9C1C
    // the functions of the passes (userData: the renderer): the functors of the list draw and leave it
    static void DrawOpaque(nw::gfx::MeshRenderer* renderer, void* userData); // 0x001883D0
    static void DrawTranslucent(nw::gfx::MeshRenderer* renderer, void* userData); // 0x00188458

    static BsGrRenderer* s_pInstance;

    ssys::ma::HeapAllocator m_Allocator;                       // 0x14
    g3d::Func m_Func;                                          // 0x1C
    GrShader m_Shader;                                         // 0x24
    sead::FixedPtrArray<Functor, FUNCTOR_NUM> m_OpaqueList;      // 0x94
    sead::FixedPtrArray<Functor, FUNCTOR_NUM> m_TranslucentList; // 0xF0
};
ASSERT_SIZE(BsGrRenderer, 0x14C);

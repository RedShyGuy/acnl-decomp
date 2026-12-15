#pragma once

#include "decomp.h"
#include "Other/dDemoActor.h"

// vtable +0x98040 in ModuleOutdoor.cro, offset_to_top 0, 54 entries
class AcStrc : public ::DemoActor
{
public:
    class Recept;
    AcStrc(); // ctor address unknown
    virtual ~AcStrc(); // ModuleOutdoor.cro +0x04B92C slot 0x00
    // (introduced by AcStrc; true once the structure has started: BsStrcMgr::UpdateInitialize waits for it)
    virtual bool vf_0x78(); // ModuleOutdoor.cro +0x07E770 slot 0x78
    virtual void vf_0x7C(u32 a, u32 b); // ModuleOutdoor.cro +0x05FF78 slot 0x7C
    virtual void vf_0x80(); // ModuleOutdoor.cro +0x05FF6C slot 0x80
    virtual void vf_0x84(); // ModuleOutdoor.cro +0x05FF80 slot 0x84
    // (AcPlayer::TryStartStrcAction: true when the player starts ROD_FISH_SHOW at the structure; meaning unknown)
    virtual bool vf_0x88(); // ModuleOutdoor.cro +0x07E688 slot 0x88
    virtual void vf_0x8C(); // ModuleOutdoor.cro +0x05FEE8 slot 0x8C
    // (AcPlayer::StartFaceCutoutCamera: true when the structure gives the camera its own position, Func1502C8;
    // AcPlayer::TryStartStrcAction: the player puts its face into it with SIGNBOARD_WAIT = a face cutout standee)
    virtual bool vf_0x90(); // ModuleOutdoor.cro +0x07E680 slot 0x90
    virtual void vf_0x94(); // ModuleOutdoor.cro +0x05FF84 slot 0x94
    virtual void vf_0x98(); // ModuleOutdoor.cro +0x05FAF8 slot 0x98
    // fills out (the structures with a model write it first; meaning of the rest unknown)
    virtual void vf_0x9C(void* out); // ModuleOutdoor.cro +0x05FAF0 slot 0x9C
    // (meaning ours) whether the structure casts a shadow on the shadow map (BsShadowMapMgr)
    virtual bool vf_0xA0(); // ModuleOutdoor.cro +0x07E7AC slot 0xA0

    // (the members from the tail padding of DemoActor up to 0x8A; UtlBase<AcStrc> keeps its flags at 0x8A,
    // AcStrcCampingCar's constructor clears them after the constructor of AcStrc)
    u8 m_UnknownAcStrc66[0x24]; // 0x66
};

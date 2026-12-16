#pragma once

#include "decomp.h"
#include "netgame/netgame_Api.h"
#include "Other/dDemoActor.h"

// A brochure (class name after the RTTI, the rest is ours): it creates the talking actor PROC_AC_BROCHURE_MSG
// (AcSimpleTalk<BrochureTalkRecept>) at its position, which the player can read when both face each other; itself it
// cannot be talked to.
// RTTI 10AcBrochure @ 0x008CAF10
// vtable 0x008EB59C (vptr 0x008EB5A4), offset_to_top 0, 30 entries
class AcBrochure : public ::DemoActor
{
public:
    AcBrochure() {}
    // (empty; the copy of the original falls through into ~DemoActor)
    virtual ~AcBrochure(); // 0x006E5358 slot 0x00
    // 0x00313B14 slot 0x04 (deleting dtor)
    // the index of the demo actor is the argument of the process
    bool CanInitialize() const override; // 0x00189FB8 slot 0x08
    // the message actor
    void HandleInitializationResult(oml::framework::Result) override; // 0x00189F18 slot 0x10
    oml::framework::Result Calc() override; // 0x00189FB0 slot 0x24
    oml::framework::Result Draw() override; // 0x00189FA8 slot 0x30
    bool vf_0x48(DemoActor* actor) override; // 0x0070B278 slot 0x48
};
ASSERT_SIZE(AcBrochure, 0x68);

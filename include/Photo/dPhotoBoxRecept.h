#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"

// The talk of AcSimpleTalk<PhotoBoxRecept> (class name after the RTTI of ModuleDowntown, the rest is ours). The class is in ModuleDowntown
// (vtables and overrides); the main program builds it in the factory of the actor (inline constructor) and
// destroys it with the actor (implicit destructor, its copies are in dPhotoBoxRecept.cpp of the module).
// vtable +0x128A4 in ModuleDowntown.cro, offset_to_top 0, 72 entries
// vtable +0x129CC in ModuleDowntown.cro, offset_to_top -124, 14 entries
class PhotoBoxRecept : public ::ObjTalkRecept
{
public:
    explicit PhotoBoxRecept(DemoActor* actor) : ObjTalkRecept(actor) {}

    void SetupTalk() override; // ModuleDowntown.cro +0x002434 slot 0x104
    s32 OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node) override; // ModuleDowntown.cro +0x0023C0 slot 0x10C
};
ASSERT_SIZE(PhotoBoxRecept, 0x104);

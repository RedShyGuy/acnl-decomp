#include "Other/dObjTalkRecept.h"
#include "Photo/dPhotoBoxRecept.h"

// (the destructor is implicit; its copies in the module)
// ModuleDowntown.cro +0x002464 slot 0x00
// ModuleDowntown.cro +0x002454 (deleting dtor)
// ModuleDowntown.cro +0x010B14 (thunk)
// ModuleDowntown.cro +0x010B00 (deleting thunk)

// ModuleDowntown.cro +0x002434 slot 0x104
void PhotoBoxRecept::SetupTalk()
{
}

// ModuleDowntown.cro +0x0023C0 slot 0x10C
// ModuleDowntown.cro +0x010A88 (thunk)
s32 PhotoBoxRecept::OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
}

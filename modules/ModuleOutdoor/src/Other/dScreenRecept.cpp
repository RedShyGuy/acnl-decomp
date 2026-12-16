#include "Other/dObjTalkRecept.h"
#include "Other/dScreenRecept.h"

// (the destructor is implicit; its copies in the module)
// ModuleOutdoor.cro +0x018648 slot 0x00
// ModuleOutdoor.cro +0x018638 (deleting dtor)
// ModuleOutdoor.cro +0x07F8EC (thunk)
// ModuleOutdoor.cro +0x07F8D8 (deleting thunk)

// ModuleOutdoor.cro +0x018608 slot 0x104
void ScreenRecept::SetupTalk()
{
}

// ModuleOutdoor.cro +0x0182E8 slot 0x10C
// ModuleOutdoor.cro +0x0182E0 (thunk)
s32 ScreenRecept::OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
}

// ModuleOutdoor.cro +0x018480 slot 0x110
// ModuleOutdoor.cro +0x018478 (thunk)
s32 ScreenRecept::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
}

#include "Other/dObjTalkRecept.h"
#include "Other/dSignRecept.h"

// (the destructor is implicit; its copies in the module)
// ModuleOutdoor.cro +0x00A1B4 slot 0x00
// ModuleOutdoor.cro +0x00A1A4 (deleting dtor)
// ModuleOutdoor.cro +0x07F8B4 (thunk)
// ModuleOutdoor.cro +0x07F8A0 (deleting thunk)

// ModuleOutdoor.cro +0x00A0C0 slot 0x64
void SignRecept::GetTag17_5(script::IWord* word)
{
}

// ModuleOutdoor.cro +0x00A09C slot 0x104
void SignRecept::SetupTalk()
{
}

// ModuleOutdoor.cro +0x009F4C slot 0x10C
// ModuleOutdoor.cro +0x07F748 (thunk)
s32 SignRecept::OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
}

// ModuleOutdoor.cro +0x00A028 slot 0x110
// ModuleOutdoor.cro +0x07F828 (thunk)
s32 SignRecept::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
}

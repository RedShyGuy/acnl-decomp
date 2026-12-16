#include "Other/dObjTalkRecept.h"
#include "Other/dRentalHaniwaTalkRecept.h"

// (the destructor is implicit; its copies in the module)
// ModuleOutdoor.cro +0x05E8A8 slot 0x00
// ModuleOutdoor.cro +0x05E898 (deleting dtor)
// ModuleOutdoor.cro +0x07FA00 (thunk)
// ModuleOutdoor.cro +0x07F9EC (deleting thunk)

// ModuleOutdoor.cro +0x07E62C slot 0xF8
void RentalHaniwaTalkRecept::GetVoices(sead::CheckedArray<u8, 4>* voices)
{
}

// ModuleOutdoor.cro +0x05E82C slot 0x104
void RentalHaniwaTalkRecept::SetupTalk()
{
}

// ModuleOutdoor.cro +0x05E5F0 slot 0x10C
// ModuleOutdoor.cro +0x05E5E8 (thunk)
s32 RentalHaniwaTalkRecept::OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
}

// ModuleOutdoor.cro +0x05E7C8 slot 0x110
// ModuleOutdoor.cro +0x07F984 (thunk)
s32 RentalHaniwaTalkRecept::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
}

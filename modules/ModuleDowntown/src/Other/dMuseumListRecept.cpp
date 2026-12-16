#include "Other/dObjTalkRecept.h"
#include "Other/dMuseumListRecept.h"

// (the destructor is implicit; its copies in the module)
// ModuleDowntown.cro +0x00265C slot 0x00
// ModuleDowntown.cro +0x00264C (deleting dtor)
// ModuleDowntown.cro +0x010C40 (thunk)
// ModuleDowntown.cro +0x010C2C (deleting thunk)

// ModuleDowntown.cro +0x002574 slot 0x4C
void MuseumListRecept::GetWord2AC(script::IWord* word, u32 index, u32 subIndex)
{
}

// ModuleDowntown.cro +0x00262C slot 0x104
void MuseumListRecept::SetupTalk()
{
}

// ModuleDowntown.cro +0x002468 slot 0x110
// ModuleDowntown.cro +0x010B1C (thunk)
s32 MuseumListRecept::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
}

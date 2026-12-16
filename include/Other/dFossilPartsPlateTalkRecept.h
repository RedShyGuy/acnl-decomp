#pragma once

#include "decomp.h"
#include "Other/dObjTalkRecept.h"
#include "Sv/dSvFgName.h"

// The talk of the plates of the fossils made of parts in the museum (AcFossilPartsPlate; class name after the RTTI of
// ModuleMusFossil, the rest is ours). The class is in ModuleMusFossil; the main program builds and destroys it through
// the import thunks of the constructor and the destructor.
// vtable +0x2514 in ModuleMusFossil.cro, offset_to_top 0, 72 entries
// vtable +0x263C in ModuleMusFossil.cro, offset_to_top -124, 14 entries
class FossilPartsPlateTalkRecept : public ::ObjTalkRecept
{
public:
    explicit FossilPartsPlateTalkRecept(DemoActor* actor); // ModuleMusFossil.cro +0x000CCC (import thunk 0x00150AF8)
    virtual ~FossilPartsPlateTalkRecept(); // ModuleMusFossil.cro +0x000D28 (import thunk 0x0014FE40)

    void GetWord2AC(script::IWord* word, u32 index, u32 subIndex) override; // ModuleMusFossil.cro +0x000B28 slot 0x4C
    void OnPageEnd(u8 value) override; // ModuleMusFossil.cro +0x000C1C slot 0xA4
    void SetupTalk() override; // ModuleMusFossil.cro +0x000BA4 slot 0x104

    SvFgName m_Item; // 0x102
};
ASSERT_SIZE(FossilPartsPlateTalkRecept, 0x108);

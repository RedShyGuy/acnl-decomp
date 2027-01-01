#pragma once

#include "decomp.h"
#include "script/dWordFix.h"

// The words of the item names of the catalog lists. In the original the lists hold arrays of them: every slot
// starts as the word of item 0x2000 (SvFgName::USUAL_BEGIN) and is otherwise the WordFix<33> member at offset 0 (the
// lists pass the arrays to SelectBase::SetNames and item::GetName as script::WordFix<33>*).
struct CatalogWord
{
    CatalogWord(); // 0x001CC084
    ~CatalogWord(); // 0x001CC0BC
    script::WordFix<33> m_Word; // 0x0
};
ASSERT_SIZE(CatalogWord, 0x5C);

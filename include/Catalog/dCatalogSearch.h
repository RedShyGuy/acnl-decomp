#pragma once

#include "decomp.h"
#include "script/dWordFix.h"

// (game code in a CRO module, names are ours) a page of the results of a search of the catalog menu
struct SearchResultPage
{
    static const s32 ITEM_NUM = 32;

    script::WordFix<33> names[ITEM_NUM];  // 0x000
    u16 ids[ITEM_NUM];                    // 0xB80
    SearchResultPage* pNext;              // 0xBC0
};
ASSERT_OFFSET(SearchResultPage, ids, 0xB80);
ASSERT_OFFSET(SearchResultPage, pNext, 0xBC0);

// The search of the catalog menu (BsMenuCatalog::m_pSearch, made in the Nookling stores): the text typed on the software
// keyboard is searched among the items in a CRO module, the results come in pages. The class lies in the module; the
// main program calls it through import thunks (names are ours).
class CatalogSearch
{
public:
    // (the functions are import thunks into the module)
    CatalogSearch(); // 0x0014FE80
    // (inline: the destructor of a member at +0x38 was removed by armlink)
    ~CatalogSearch() {}
    // a new search (the results are cleared)
    void Reset(); // 0x0014FE60
    // the search has ended
    bool IsDone(); // 0x0014FE68
    // the text buffer of the keyboard
    wchar_t* GetText(); // 0x0014FE70
    // the search starts with the text
    void Start(); // 0x0014FE78
    void Finalize(); // 0x0014FE88
    // the number of pages, the first page and the number of results
    s32 GetPageNum(); // 0x0014FD98
    SearchResultPage* GetFirstPage(); // 0x0014FDA0
    s32 GetResultNum(); // 0x0014FDA8

    u8 _unknown[0x1C24]; // 0x0000 (in the module)
};
ASSERT_SIZE(CatalogSearch, 0x1C24);

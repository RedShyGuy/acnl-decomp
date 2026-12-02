#pragma once

#include "decomp.h"
#include "List/dInstSelect.h"
#include "Catalog/dCatalogSearch.h"
#include "script/dWordFix.h"

class BsMenuCatalog;

// The list of the results of a search in the catalog menu (BsMenuCatalog): the pages of the results are listed in
// an array, item i is entry i % 32 of page i / 32. Only the class name is from the RTTI; all other names are ours.
// RTTI 10SearchList @ 0x008CB1C4
// vtable 0x008EC3B0 (vptr 0x008EC3B8), offset_to_top 0, 26 entries
class SearchList : public ::InstSelect<8>
{
public:
    SearchList(); // (inline, in CatalogBase::Create<SearchList>)
    virtual ~SearchList(); // 0x001AF8F0 slot 0x00
    // 0x001AF8E0 slot 0x04 (deleting dtor)
    void Finalize() override; // 0x001B0304 slot 0x0C
    s32 GetSelectedId() const override // 0x0070BD48 slot 0x20
    {
        if (m_Selected == -1) {
            return -1;
        }
        return m_pPages[m_Selected >> 5]->ids[m_Selected & 31];
    }
    bool SetupItems() override; // 0x001AF814 slot 0x34
    script::IWord* GetItemWord(s32 index) override // 0x0070BD7C slot 0x64
    {
        return &m_pPages[index >> 5]->names[index & 31];
    }

    SearchResultPage** m_pPages;  // 0x12CC
    BsMenuCatalog* m_pCatalog;    // 0x12D0
};
ASSERT_OFFSET(SearchList, m_pPages, 0x12CC);
ASSERT_SIZE(SearchList, 0x12D4);

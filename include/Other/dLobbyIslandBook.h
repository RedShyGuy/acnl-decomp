#pragma once

#include "decomp.h"
#include "Other/dAddressBook.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "netgame/netgame_Api.h"

// RTTI 15LobbyIslandBook @ 0x008CC0BC
// vtable 0x008F1AF8 (vptr 0x008F1B00), offset_to_top 0, 8 entries
// The book of the island (ADDRESS_BOOK_LOBBY_ISLAND): its two buildings (SvTownDataUnk1CA92::islandBuildings, the island
// map of the session when there is one, else the one of the town). Names are ours.
class LobbyIslandBook : public ::AddressBook
{
public:
    LobbyIslandBook(); // 0x0029BE60
    ~LobbyIslandBook() override; // 0x0029BE74 slot 0x00
    // 0x0029BE70 slot 0x04 (deleting dtor)
    void Build() override; // 0x0029BE58 slot 0x08
    void Reset() override; // 0x0029BE5C slot 0x0C
    u32 GetNum() override; // 0x0071BF20 slot 0x10
    // the index-th building that is not empty
    Entry Get(u32 index) override; // 0x0071BE4C slot 0x14
};

inline u32 LobbyIslandBook::GetNum()
{
    return SvTownDataUnk1CA92::ISLAND_BUILDING_NUM;
}

inline AddressBook::Entry LobbyIslandBook::Get(u32 index)
{
    Entry entry;
    entry.Clear();
    u32 num = 0;
    SvTownDataUnk1CA92* island = static_cast<SvTownDataUnk1CA92*>(netgame::GetIslandMap());
    if (island == NULL) {
        island = &GetGardenData()->townData.unk_0x1CA92;
    }
    if (island != NULL) {
        for (u32 i = 0; i < SvTownDataUnk1CA92::ISLAND_BUILDING_NUM; i++) {
            SvStrc* strc = island->GetBuilding(i);
            if (strc->IsEmpty()) {
                continue;
            }
            if (num != index) {
                num++;
                continue;
            }
            entry.unitX = strc->xCoord;
            entry.unitZ = strc->yCoord;
            entry.structure = strc->GetId();
            entry.index = i;
            return entry;
        }
    }
    return entry;
}

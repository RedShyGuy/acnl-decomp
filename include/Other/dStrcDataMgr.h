#pragma once

#include "decomp.h"
#include "mutil/dBaseResourceMgr.h"
#include "mutil/dLoaderWrapper.h"

struct SvPwpProject;

// The data files of the structures ("Strc/data/*.bin"), loaded at the start of the game into six resource managers by
// the group of the structure, and the object StrcDataMgr that hands them out (the files and the groups are from the
// paths; the classes have no RTTI, all names are ours). GetStructureData 0x006CB530 picks the manager by the group of a
// structure (Func5CAF48/Func5CAF84/Func5CAFC0/Func5CB000/Func5CB054, model houses, player and villager houses).
namespace strcdata {
// "dobj": the shops of Main Street and other buildings (27 files, see s_DobjFiles)
class DobjMgr : public mutil::BaseResourceMgr<mutil::LoaderWrapper, 31u>
{
public:
    ~DobjMgr(); // 0x001BCAD0

    // the data of a structure: the four shops 133..136 (STRUCTURE_NOOKLING_STORES, STRUCTURE_GARDENING_STORE,
    // STRUCTURE_KICKS, STRUCTURE_SHAMPOODLE) by the name of their current stage ("dobj_<name>"), the others by their
    // model name (NULL while it is not loaded)
    u8* Get(u8 structure); // 0x001BC3A8
    // the data used for a model house without a house ("dobj_dummy")
    u8* GetDummy(); // 0x001BC6A0
    // all files start / go on loading (true: all are loaded)
    bool LoadAll(); // 0x001BC7B8
};

// "fobj": the structures of the group Func5CAF84 by their model name
class FobjMgr : public mutil::BaseResourceMgr<mutil::LoaderWrapper, 110u>
{
public:
    ~FobjMgr(); // 0x001BCFEC

    u8* Get(u8 structure); // 0x001BCAFC
    bool LoadAll();        // 0x001BCC40
};

// "hobj": the houses (tent, player houses by their size, villager houses by their kind, the largest player houses by
// their style)
class HobjMgr : public mutil::BaseResourceMgr<mutil::LoaderWrapper, 20u>
{
public:
    ~HobjMgr(); // 0x001BD8F4

    // "hobj_tent_%02d" (only the tent 1 is loaded)
    u8* GetTent(u8 kind); // 0x001BD018
    bool LoadAll();       // 0x001BD174
    // "hobj_myhouse_%02d" (SvHouseExterior::houseSize 1..6)
    u8* GetMyHouse(u8 size); // 0x001BD4E0
    // "hobj_npchouse_%02d" (the low four bits of VillagerEntry::birthMonth)
    u8* GetNpcHouse(u8 kind); // 0x001BD63C
    // "hobj_myhouse_max_%02d" (SvHouseExterior::houseStyle 0..3)
    u8* GetMyHouseMax(u8 style); // 0x001BD798
};

// "sobj": the structures of the group Func5CB000 by their model name; the symbol tree (STRUCTURE_TOWN_PLAZA) by its
// size
class SobjMgr : public mutil::BaseResourceMgr<mutil::LoaderWrapper, 62u>
{
public:
    ~SobjMgr(); // 0x001BE330

    u8* Get(u8 structure); // 0x001BD920
    bool LoadAll();        // 0x001BDCAC
};

// "fobj" of the group Func5CB054 by their model name
class FobjSpMgr : public mutil::BaseResourceMgr<mutil::LoaderWrapper, 3u>
{
public:
    ~FobjSpMgr(); // 0x001BE814

    u8* Get(u8 structure); // 0x001BE35C
    bool LoadAll();        // 0x001BE498
};

// "sobj_plan": the construction sites of the Public Works Projects (the fences by their size, three buildings and the
// bridges by their direction)
class PlanMgr : public mutil::BaseResourceMgr<mutil::LoaderWrapper, 18u>
{
public:
    ~PlanMgr(); // 0x001BEF7C

    bool LoadAll();        // 0x001BE840
    u8* Get(u8 structure); // 0x001BEB54
};

// the object that hands out the data of the managers (one instance at 0x0095CEF0 without fields; its methods only
// forward to the managers)
class StrcDataMgr
{
public:
    static StrcDataMgr* GetInstance(); // 0x00304540

    u8* GetDobjData(u8 structure);   // 0x001B159C
    u8* GetFobjData(u8 structure);   // 0x001B15A8
    u8* GetSobjData(u8 structure);   // 0x001B15B4
    u8* GetFobjSpData(u8 structure); // 0x001B15C0
    // all managers start / go on loading (true: all files are loaded)
    bool Load(); // 0x001B15CC
    // the data of the house of the villager of a villager house structure (8..17)
    u8* GetNpcHouseData(u8 structure); // 0x001B1634
    // the data of the house of a model house structure (the dummy data when the slot has no house)
    u8* GetModelHouseData(u8 structure); // 0x001B16A4
    // the data of the house of a player (SvPlayerHouseList)
    u8* GetPlayerHouseData(u32 index); // 0x001B1740
    u8* GetPlanData(u8 structure); // 0x001B18AC
    // (another copy of GetNpcHouseData's call; GetStructureData calls it with the kind of the house)
    u8* GetNpcHouseDataOfKind(u8 kind); // 0x001B18B8
    // the managers get their heaps in the heap of the stage data (no callers in code.bin)
    void Initialize(); // 0x001B18C4

    // the data of the construction site of the next Public Works Project when the structure at (x, y) is its site,
    // else that of the structure
    static u8* GetStructureOrPlanData(u8 x, u8 y, u8 structure); // 0x001B17C4
};

extern DobjMgr s_DobjMgr;
extern FobjMgr s_FobjMgr;
extern HobjMgr s_HobjMgr;
extern SobjMgr s_SobjMgr;
extern FobjSpMgr s_FobjSpMgr;
extern PlanMgr s_PlanMgr;
} // namespace strcdata

// (game code, not decompiled yet; names are ours) the data of a structure by its group (see strcdata)
u8* GetStructureData(u8 structure); // 0x006CB530
// the name of the construction site of a fence or a building of a Public Works Project ("sobj_plan_*")
const char* GetPlanFenceName(u8 structure); // 0x006CBE40
// a group of structures by the string of the structure in the table 0x0095CB00 (that of FobjSpMgr; meaning open)
bool Func5CB054(u8 structure); // 0x005CB054
// SvTownFlags::unk_0x0_0 of the town (the symbol tree uses its first model "sobj_symboltree_pre")
bool Func6CBAA8(); // 0x006CBAA8
// SvPwpProject::unk_0x2 is 4
bool Func70BEF4(const SvPwpProject* project); // 0x0070BEF4

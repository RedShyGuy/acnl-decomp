// the tables of the EntryData (compiled together with dNetGameMgr_EntryData.cpp, see cmake/multifile_groups.txt:
// the functions address them through one base literal)
#include "netgame/dNetGameMgr.h"
#include "netgame/dPacketHandlers.h"

namespace netgame {
// the frames of the telop in front of a tour (name is ours)
// 0x0087CD24
extern const u32 s_TourTelopFrames = 0xB4;
using namespace packet;

// 0x0087CD2C
const u32 netgame::NetGameMgr::EntryData::s_PlayerFlagSize = 1;
// 0x0087CD30
const u32 netgame::NetGameMgr::EntryData::s_BufferSize = 0x89D;
// 0x0087CD34
const u32 netgame::NetGameMgr::EntryData::s_FlagSize = 1;
// 0x0087CD38
const u32 netgame::NetGameMgr::EntryData::s_FlagOffset = 0;
// 0x0087CD3C
const netgame::NetGameMgr::EntryData::FlagBuildFunction netgame::NetGameMgr::EntryData::s_FlagBuildFunction = EntryBuildFlag;
// 0x0087CD40
const netgame::NetGameMgr::EntryData::FlagApplyFunction netgame::NetGameMgr::EntryData::s_FlagApplyFunction = EntryApplyFlag;
// 0x0087CD44
const u32 netgame::NetGameMgr::EntryData::s_SectionSizes[2] = {1, 1};
// 0x0087CD4C
const netgame::NetGameMgr::EntryData::SectionBuildFunction netgame::NetGameMgr::EntryData::s_SectionBuildFunctions[2] = {
    EntryBuildSection0,
    EntryBuildSection1,
};
// 0x0087CD54
const netgame::NetGameMgr::EntryData::SectionApplyFunction netgame::NetGameMgr::EntryData::s_SectionApplyFunctions[2] = {
    EntryApplySection0,
    EntryApplySection1,
};
// 0x0087CD5C
const u32 netgame::NetGameMgr::EntryData::s_DataSizes[3] = {1, 0xB4, 0x7E8};
// 0x0087CD68
const u32 netgame::NetGameMgr::EntryData::s_DataOffsets[3] = {0, 1, 0xB5};
// 0x0087CD74
const netgame::NetGameMgr::EntryData::DataSaveFunction netgame::NetGameMgr::EntryData::s_DataSaveFunctions[3] = {
    EntrySaveUnknown,
    EntrySaveNpcShareInfo,
    EntrySaveUnknownA83000,
};
// 0x0087CD80
const netgame::NetGameMgr::EntryData::DataLoadFunction netgame::NetGameMgr::EntryData::s_DataLoadFunctions[3] = {
    EntryLoadUnknown,
    EntryLoadNpcShareInfo,
    EntryLoadUnknownA83000,
};
} // namespace netgame

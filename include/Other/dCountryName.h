#pragma once

#include "decomp.h"

namespace script {
class IWord;
} // namespace script

// The names of the countries and regions of the profile (the country and region codes of the console settings, as
// SvPersonalId has them; game code 0x001B9E9C..0x001BA034 and the data 0x00858DAC..0x0085F1D8; all names are ours).

// the lists of names (indices into s_RegionListNames)
enum RegionList : u8
{
    REGION_LIST_JPN = 0, // STR_RegionJPN
    REGION_LIST_USA = 1, // STR_RegionUSA
    REGION_LIST_EUR = 2, // STR_RegionEUR
    REGION_LIST_KOR = 3, // STR_RegionKOR
    REGION_LIST_AUS = 4, // STR_RegionAUS
    REGION_LIST_NUM = 5,
};

// a region of a country
struct CountryRegion
{
    u32 nameIndex; // 0x0 the index of the name in the list of the country
    u8 code;       // 0x4 the region code
};
ASSERT_SIZE(CountryRegion, 0x8);

// the sort orders of the regions (8 of them; meaning not checked, not read by the names)
static const u32 REGION_ORDER_NUM = 8;

// a country
struct CountryInfo
{
    u32 nameIndex;               // 0x00 the index of the name of the country in its list
    u16 code;                    // 0x04 the country code
    u8 list;                     // 0x06 RegionList
    u32 unk_0x8;                 // 0x08 (a mask: 0, 0xE, 0x1F0, 0x1FE or 0x1FF; meaning unknown)
    const CountryRegion* regions; // 0x0C
    u32 regionNum;               // 0x10
    const u8* regionOrders;      // 0x14 REGION_ORDER_NUM orders of regionNum bytes
};
ASSERT_SIZE(CountryInfo, 0x18);

// the country codes (0..185)
static const u32 COUNTRY_NUM = 186;
// the countries with a name
static const u32 COUNTRY_INFO_NUM = 118;

// the entry of s_Countries of a country code (-1: none)
extern const s8 s_CountryInfoIndices[COUNTRY_NUM];
extern const CountryInfo s_Countries[COUNTRY_INFO_NUM];
// the names of the lists of RegionList
extern const char* s_RegionListNames[REGION_LIST_NUM];

// the name of the country into word (emptied first); false: no word or no country with the code
bool GetCountryName(script::IWord* word, u8 country); // 0x001B9E9C
// the name of the region of the country into word, the name of the country when the country has no such region
bool GetCountryRegionName(script::IWord* word, u8 country, u8 region); // 0x001B9F20

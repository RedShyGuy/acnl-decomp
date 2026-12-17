#include "Other/dCountryName.h"
#include "script/dIWord.h"
#include "script/dStrMgr.h"

// 0x00952688
const char* s_RegionListNames[REGION_LIST_NUM] = {
    "STR_RegionJPN", "STR_RegionUSA", "STR_RegionEUR", "STR_RegionKOR", "STR_RegionAUS",
};

// 0x001B9E9C (name is ours)
bool GetCountryName(script::IWord* word, u8 country)
{
    if (word == NULL) {
        return false;
    }
    word->Clear();
    if (country >= COUNTRY_NUM) {
        return false;
    }
    const s8 index = s_CountryInfoIndices[country];
    if (index == -1) {
        return false;
    }
    const CountryInfo& info = s_Countries[index];
    script::StrMgr::s_pInstance->GetString(word, s_RegionListNames[info.list], info.nameIndex);
    return true;
}

// 0x001B9F20 (name is ours)
bool GetCountryRegionName(script::IWord* word, u8 country, u8 region)
{
    if (word != NULL) {
        word->Clear();
        if (country < COUNTRY_NUM) {
            const s8 index = s_CountryInfoIndices[country];
            if (index != -1) {
                const CountryInfo& info = s_Countries[index];
                for (u32 i = 0; i < info.regionNum; i++) {
                    if (info.regions[i].code == region) {
                        script::StrMgr::s_pInstance->GetString(word, s_RegionListNames[info.list],
                                                               info.regions[i].nameIndex);
                        return true;
                    }
                }
            }
        }
    }
    return GetCountryName(word, country);
}

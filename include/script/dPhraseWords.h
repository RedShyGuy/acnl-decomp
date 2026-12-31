#pragma once

#include "decomp.h"
#include "script/dInsert.h"
#include "script/dPhrase.h"

// The words of the insert of a phrase, read by the tag handlers of the engines (inline; names after the slots of
// Insert).

namespace script {
inline IWord* Phrase::GetDateYear()
{
    IWord* word = m_pInsert->GetDateYear();
    return word;
}

inline IWord* Phrase::GetDateMonthName()
{
    IWord* word = m_pInsert->GetDateMonthName();
    return word;
}

inline IWord* Phrase::GetDateDay()
{
    IWord* word = m_pInsert->GetDateDay();
    return word;
}

inline IWord* Phrase::GetDateHour()
{
    IWord* word = m_pInsert->GetDateHour();
    return word;
}

inline IWord* Phrase::GetDateMinute()
{
    IWord* word = m_pInsert->GetDateMinute();
    return word;
}

inline IWord* Phrase::GetDateSecond()
{
    IWord* word = m_pInsert->GetDateSecond();
    return word;
}

inline IWord* Phrase::GetNumber(u32 index)
{
    IWord* word = m_pInsert->GetNumber(index);
    return word;
}

inline IWord* Phrase::GetYear(u32 index)
{
    IWord* word = m_pInsert->GetYear(index);
    return word;
}

inline IWord* Phrase::GetMonth(u32 index)
{
    IWord* word = m_pInsert->GetMonth(index);
    return word;
}

inline IWord* Phrase::GetDay(u32 index)
{
    IWord* word = m_pInsert->GetDay(index);
    return word;
}

inline IWord* Phrase::GetTag4_16(u32 index)
{
    IWord* word = m_pInsert->GetTag4_16(index);
    return word;
}

inline IWord* Phrase::GetTag4_17(u32 index)
{
    IWord* word = m_pInsert->GetTag4_17(index);
    return word;
}

inline IWord* Phrase::GetTag4_18()
{
    IWord* word = m_pInsert->GetTag4_18();
    return word;
}

inline IWord* Phrase::GetTag4_19(u32 index)
{
    IWord* word = m_pInsert->GetTag4_19(index);
    return word;
}

inline IWord* Phrase::GetTag4_20(u32 index)
{
    IWord* word = m_pInsert->GetTag4_20(index);
    return word;
}

inline IWord* Phrase::GetTag5_0()
{
    IWord* word = m_pInsert->GetTag5_0();
    return word;
}

inline IWord* Phrase::GetTag5_1()
{
    IWord* word = m_pInsert->GetTag5_1();
    return word;
}

inline IWord* Phrase::GetTag5_2()
{
    IWord* word = m_pInsert->GetTag5_2();
    return word;
}

inline IWord* Phrase::GetTag5_3()
{
    IWord* word = m_pInsert->GetTag5_3();
    return word;
}

inline IWord* Phrase::GetTag5_5()
{
    IWord* word = m_pInsert->GetTag5_5();
    return word;
}

inline IWord* Phrase::GetTag5_6()
{
    IWord* word = m_pInsert->GetTag5_6();
    return word;
}

inline IWord* Phrase::GetTag5_7()
{
    IWord* word = m_pInsert->GetTag5_7();
    return word;
}

inline IWord* Phrase::GetWeekday()
{
    IWord* word = m_pInsert->GetWeekday();
    return word;
}

inline IWord* Phrase::GetImpression(u32 index)
{
    IWord* word = m_pInsert->GetImpression(index);
    return word;
}

inline IWord* Phrase::GetConstellation()
{
    IWord* word = m_pInsert->GetConstellation();
    return word;
}

inline IWord* Phrase::GetTag5_12()
{
    IWord* word = m_pInsert->GetTag5_12();
    return word;
}

inline IWord* Phrase::GetDrink(u32 index)
{
    IWord* word = m_pInsert->GetDrink(index);
    return word;
}

inline IWord* Phrase::GetObject(u32 index)
{
    IWord* word = m_pInsert->GetObject(index);
    return word;
}

inline IWord* Phrase::GetSweets(u32 index)
{
    IWord* word = m_pInsert->GetSweets(index);
    return word;
}

inline IWord* Phrase::GetSports(u32 index)
{
    IWord* word = m_pInsert->GetSports(index);
    return word;
}

inline IWord* Phrase::GetHobby(u32 index)
{
    IWord* word = m_pInsert->GetHobby(index);
    return word;
}

inline IWord* Phrase::GetFood(u32 index)
{
    IWord* word = m_pInsert->GetFood(index);
    return word;
}

inline IWord* Phrase::GetMusic(u32 index)
{
    IWord* word = m_pInsert->GetMusic(index);
    return word;
}

inline IWord* Phrase::GetTag5_21(u32 index)
{
    IWord* word = m_pInsert->GetTag5_21(index);
    return word;
}

inline IWord* Phrase::GetAmPm()
{
    IWord* word = m_pInsert->GetAmPm();
    return word;
}

inline IWord* Phrase::GetTag5_24()
{
    IWord* word = m_pInsert->GetTag5_24();
    return word;
}

inline IWord* Phrase::GetBook(u32 index)
{
    IWord* word = m_pInsert->GetBook(index);
    return word;
}

inline IWord* Phrase::GetSeason(u32 index)
{
    IWord* word = m_pInsert->GetSeason(index);
    return word;
}

inline IWord* Phrase::GetTag5_31(u32 index)
{
    IWord* word = m_pInsert->GetTag5_31(index);
    return word;
}

inline IWord* Phrase::GetTag5_33(u32 index)
{
    IWord* word = m_pInsert->GetTag5_33(index);
    return word;
}

inline IWord* Phrase::GetTag5_35()
{
    IWord* word = m_pInsert->GetTag5_35();
    return word;
}

inline IWord* Phrase::GetTag5_36()
{
    IWord* word = m_pInsert->GetTag5_36();
    return word;
}

inline IWord* Phrase::GetTag5_37()
{
    IWord* word = m_pInsert->GetTag5_37();
    return word;
}

inline IWord* Phrase::GetTag5_32(u32 index)
{
    IWord* word = NULL;
    if (index < 23) {
        word = m_pInsert->GetTag5_32(index);
    }
    return word;
}

inline IWord* Phrase::GetWord2AC(u32 index, u32 subIndex)
{
    IWord* word = m_pInsert->GetWord2AC(index, subIndex);
    return word;
}

inline IWord* Phrase::GetTag17_4(u32 index)
{
    IWord* word = m_pInsert->GetTag17_4(index);
    return word;
}

inline IWord* Phrase::GetTag17_5()
{
    IWord* word = m_pInsert->GetTag17_5();
    return word;
}

inline IWord* Phrase::GetTag0_4()
{
    IWord* word = m_pInsert->GetTag0_4();
    return word;
}

inline IWord* Phrase::GetTag17_8()
{
    IWord* word = m_pInsert->GetTag17_8();
    return word;
}

inline IWord* Phrase::GetTag20_0(u32 index)
{
    IWord* word = m_pInsert->GetTag20_0(index);
    return word;
}

inline IWord* Phrase::GetTag20_1(u32 index)
{
    IWord* word = m_pInsert->GetTag20_1(index);
    return word;
}

inline IWord* Phrase::GetTag20_2(u32 index)
{
    IWord* word = m_pInsert->GetTag20_2(index);
    return word;
}

inline IWord* Phrase::GetTag20_3()
{
    IWord* word = m_pInsert->GetTag20_3();
    return word;
}
} // namespace script

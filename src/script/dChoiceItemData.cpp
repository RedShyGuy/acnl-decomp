#include "event/dEventBase.h"
#include "Other/dRegion.h"
#include "script/dChoiceStandard.h"

namespace script {
// 0x005E3E14 (name is ours)
void ChoiceItemData::SetPunctuation(u32 punctuation)
{
    const s32 region = GetRegion();
    const bool isFrench = region == event::REGION_EUROPE_FRENCH || region == event::REGION_AMERICA_FRENCH;
    const bool isItalian = region == event::REGION_EUROPE_ITALIAN;
    const bool isGerman = region == event::REGION_EUROPE_GERMAN;
    const bool isSpanish = region == event::REGION_EUROPE_SPANISH || region == event::REGION_AMERICA_SPANISH;
    const bool isEnglish = region == event::REGION_AMERICA_ENGLISH || region == event::REGION_EUROPE_ENGLISH;
    switch (punctuation) {
    case 0:
    case 5:
        if (isFrench || isItalian || isSpanish || isEnglish) {
            isCapital = true;
        }
        if (isEnglish || isFrench) {
            isPeriod = true;
        }
        if (isItalian || isGerman) {
            isExclamation = true;
        }
        break;
    case 1:
        if (isEnglish) {
            isCapital = true;
            isPeriod = true;
        }
        if (isItalian || isGerman) {
            isExclamation = true;
        }
        break;
    case 2:
    case 3:
        if (isEnglish || isFrench) {
            isCapital = true;
            isPeriod = true;
        }
        if (isItalian || isGerman) {
            isExclamation = true;
        }
        break;
    case 4:
        if (isFrench || isItalian || isEnglish) {
            isPeriod = true;
        }
        if (isGerman) {
            isExclamation = true;
        }
        break;
    case 6:
        if (isEnglish || isFrench || isItalian || isGerman) {
            isPeriod = true;
        }
        break;
    case 7:
        if (isEnglish || isFrench) {
            isPeriod = true;
        }
        break;
    }
}

// 0x005E3F94 (name is ours)
void ChoiceItemData::SetLabel(const char* label, s32 number, s32 value, s32 sound, s32 data, u8 kind)
{
    type = TYPE_LABEL;
    pWord = NULL;
    isCapital = false;
    isPeriod = false;
    isExclamation = false;
    this->label = label;
    this->number = number;
    this->value = value;
    this->sound = sound;
    this->data = data;
    this->kind = kind;
}

// 0x005E3FDC (name is ours)
void ChoiceItemData::SetWord(const IWord* word, s32 value, s32 sound, s32 data, u8 kind)
{
    type = TYPE_WORD;
    number = -1;
    label = NULL;
    isCapital = false;
    isPeriod = false;
    isExclamation = false;
    pWord = word;
    this->value = value;
    this->sound = sound;
    this->data = data;
    this->kind = kind;
}

// 0x005E4020 (name is ours)
ChoiceItemData::ChoiceItemData(const char* label, s32 number, s32 value, s32 sound, s32 data, u8 kind)
    : type(TYPE_LABEL), pWord(NULL), label(label), number(number), value(value), sound(sound), data(data), kind(kind),
      isCapital(false), isPeriod(false), isExclamation(false)
{
}

// 0x005E4068 (name is ours)
ChoiceItemData::ChoiceItemData(const IWord* word, s32 value, s32 sound, s32 data, u8 kind)
    : type(TYPE_WORD), pWord(word), label(NULL), number(-1), value(value), sound(sound), data(data), kind(kind),
      isCapital(false), isPeriod(false), isExclamation(false)
{
}

// 0x005E40AC (name is ours)
ChoiceItemData::ChoiceItemData()
    : type(TYPE_NONE), pWord(NULL), label(NULL), number(-1), value(0), sound(0), data(0), kind(ChoiceItem::KIND_DECIDE),
      isCapital(false), isPeriod(false), isExclamation(false)
{
}

// 0x005E40E8 (name is ours)
ChoiceItemData::~ChoiceItemData()
{
    // empty (in the original too)
}

} // namespace script

#pragma once

#include "decomp.h"

// the ids of the emoticons (reactions), 1..64; the names are the English texts of romfs Script/Str/STR_Emoticon
// (text id - 1); the ids without a text (hidden reactions and those of special characters, 47..64) are named after
// the animation of their step table (s_Steps<N> in dEmoticonActionTable.cpp, the character by its model code)
enum EmoticonId : u8
{
    EMOTICON_NONE = 0,
    EMOTICON_HAPPINESS = 1, // "Happiness"
    EMOTICON_LAUGHTER = 2, // "Laughter"
    EMOTICON_JOY = 3, // "Joy"
    EMOTICON_LOVE = 4, // "Love"
    EMOTICON_GLEE = 5, // "Glee"
    EMOTICON_ANGER = 6, // "Anger"
    EMOTICON_AGGRAVATION = 7, // "Aggravation"
    EMOTICON_OUTRAGE = 8, // "Outrage"
    EMOTICON_WORRY = 9, // "Worry"
    EMOTICON_SIGHING = 10, // "Sighing"
    EMOTICON_THOUGHT = 11, // "Thought"
    EMOTICON_SADNESS = 12, // "Sadness"
    EMOTICON_DISTRESS = 13, // "Distress"
    EMOTICON_SORROW = 14, // "Sorrow"
    EMOTICON_ALARMED = 15, // (name is ours) MR_HA, startled gasp; no text
    EMOTICON_SURPRISE = 16, // "Surprise"
    EMOTICON_DISBELIEF = 17, // "Disbelief"
    EMOTICON_SHOCKED = 18, // "Shocked"
    EMOTICON_COLD_CHILL = 19, // "Cold Chill"
    EMOTICON_FEARFUL = 20, // "Fearful"
    EMOTICON_AGREEMENT = 21, // "Agreement"
    EMOTICON_INSPIRATION = 22, // "Inspiration"
    EMOTICON_CURIOSITY = 23, // "Curiosity"
    EMOTICON_HEARTBREAK = 24, // "Heartbreak"
    EMOTICON_SLEEPY = 25, // "Sleepy"
    EMOTICON_BASHFULNESS = 26, // "Bashfulness"
    EMOTICON_RESIGNATION = 27, // "Resignation"
    EMOTICON_MISCHIEF = 28, // "Mischief"
    EMOTICON_DELIGHT = 29, // "Delight"
    EMOTICON_SNEEZING = 30, // "Sneezing"
    EMOTICON_CHEERING = 31, // (name is ours) MR_CHEER; no text
    EMOTICON_GREETINGS = 32, // "Greetings"
    EMOTICON_PRIDE = 33, // "Pride"
    EMOTICON_HOT = 34, // (name is ours) MR_HOT, played in summer with long sleeves; no text
    EMOTICON_GRIN = 35, // (name is ours) MR_GRIN; no text
    EMOTICON_SHEEPISHNESS = 36, // "Sheepishness"
    EMOTICON_FAINT_SMILE = 37, // (name is ours) MR_FAINTSMILE; no text
    EMOTICON_SUNNINESS = 38, // "Sunniness"
    EMOTICON_SHYNESS = 39, // "Shyness"
    EMOTICON_DISAGREEMENT = 40, // "Disagreement"
    EMOTICON_MISTAKEN = 41, // "Mistaken"
    EMOTICON_FLOURISH = 42, // "Flourish"
    EMOTICON_DAYDREAMING = 43, // "Daydreaming"
    EMOTICON_SHOWMANSHIP = 44, // "Showmanship"
    EMOTICON_SLEEP = 45, // (name is ours) MR_SLEEP, sleep bubble; no text
    EMOTICON_SHRUNK_FUNK_SHUFFLE = 46, // "Shrunk Funk Shuffle"
    EMOTICON_GULLIVER_LYING = 47, // (name is ours) MR_SEG, seg = Gulliver lying on the beach
    EMOTICON_RESETTI_OUTRAGE = 48, // (name is ours) MR_MOL_1/2, mol = Mr. Resetti; effect and sound of OUTRAGE
    EMOTICON_RESETTI_ANGER = 49, // (name is ours) MR_MOL_3; sound of ANGER
    EMOTICON_RESETTI_COLD_CHILL = 50, // (name is ours) MR_MOL_4/5; effect and sound of COLD_CHILL
    EMOTICON_RESETTI_SURPRISE = 51, // (name is ours) MR_MOL_6/7; effect and sound of SURPRISE
    EMOTICON_RESETTI_RESIGNATION = 52, // (name is ours) MR_MOL_8/9; sound of RESIGNATION
    EMOTICON_RESETTI_ANGER_2 = 53, // (name is ours) MR_MOL_10/11; second animation with the sound of ANGER
    EMOTICON_RESETTI_FURY = 54, // (name is ours) MR_MOL_12/13, sound SE_MR_SPNPC_MOL_GEKIDO
    EMOTICON_RESETTI_GENTLE = 55, // (name is ours) MR_MOL_GENTLE
    EMOTICON_COPPER_SALUTE = 56, // (name is ours) MR_PLC_SALUTE, plc = Copper
    EMOTICON_RESETTI_RESET_CENTER_DISPLEASED = 57, // (name is ours) MR_MOO_HUKIGEN, moo = a model of Mr. Resetti in the Reset Centre
    EMOTICON_RESETTI_RESET_CENTER_EXASPERATED = 58, // (name is ours) MR_MOO_AKIRE
    EMOTICON_RESETTI_RESET_CENTER_SURPRISE = 59, // (name is ours) MR_MOO_BIKKURI; effect and sound of SURPRISE
    EMOTICON_RESETTI_RESET_CENTER_STRUGGLE = 60, // (name is ours) MR_MOO_MOGAKU; only a sound
    EMOTICON_KATRINA_SPELL = 61, // (name is ours) MR_BPT_SPELL, bpt = Katrina
    EMOTICON_KATRINA_DIVINE = 62, // (name is ours) MR_BPT_DIVINE, telling the fortune
    EMOTICON_CHIP_APPRAISE = 63, // (name is ours) BEV_ESTIMATE, bev = Chip
    EMOTICON_LYLE_TABLET = 64, // (name is ours) MR_OTT_TABLET, ott = Lyle
    EMOTICON_MAX = 64, // the last id
};

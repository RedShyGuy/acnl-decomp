#pragma once

#include "decomp.h"

// the ids of the emoticons (reactions) of the players, 1..64; the names are the English texts of romfs
// Script/Str/STR_Emoticon (text id - 1), the ids without a text are EMOTICON_UNKNOWN_<id> (name is ours)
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
    EMOTICON_UNKNOWN_15 = 15,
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
    EMOTICON_UNKNOWN_31 = 31,
    EMOTICON_GREETINGS = 32, // "Greetings"
    EMOTICON_PRIDE = 33, // "Pride"
    EMOTICON_UNKNOWN_34 = 34,
    EMOTICON_UNKNOWN_35 = 35,
    EMOTICON_SHEEPISHNESS = 36, // "Sheepishness"
    EMOTICON_UNKNOWN_37 = 37,
    EMOTICON_SUNNINESS = 38, // "Sunniness"
    EMOTICON_SHYNESS = 39, // "Shyness"
    EMOTICON_DISAGREEMENT = 40, // "Disagreement"
    EMOTICON_MISTAKEN = 41, // "Mistaken"
    EMOTICON_FLOURISH = 42, // "Flourish"
    EMOTICON_DAYDREAMING = 43, // "Daydreaming"
    EMOTICON_SHOWMANSHIP = 44, // "Showmanship"
    EMOTICON_UNKNOWN_45 = 45,
    EMOTICON_SHRUNK_FUNK_SHUFFLE = 46, // "Shrunk Funk Shuffle"
    EMOTICON_UNKNOWN_47 = 47,
    EMOTICON_UNKNOWN_48 = 48,
    EMOTICON_UNKNOWN_49 = 49,
    EMOTICON_UNKNOWN_50 = 50,
    EMOTICON_UNKNOWN_51 = 51,
    EMOTICON_UNKNOWN_52 = 52,
    EMOTICON_UNKNOWN_53 = 53,
    EMOTICON_UNKNOWN_54 = 54,
    EMOTICON_UNKNOWN_55 = 55,
    EMOTICON_UNKNOWN_56 = 56,
    EMOTICON_UNKNOWN_57 = 57,
    EMOTICON_UNKNOWN_58 = 58,
    EMOTICON_UNKNOWN_59 = 59,
    EMOTICON_UNKNOWN_60 = 60,
    EMOTICON_UNKNOWN_61 = 61,
    EMOTICON_UNKNOWN_62 = 62,
    EMOTICON_UNKNOWN_63 = 63,
    EMOTICON_UNKNOWN_64 = 64,
    EMOTICON_MAX = 64,
};

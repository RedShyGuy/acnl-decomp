#pragma once

// Museum exhibition rooms.
//
// Offsets in /* */ are relative to the struct and verified by the ASSERT_SIZE checks.

#include "decomp.h"
#include "Sv/dSvCommon.h"
#include "Sv/dSvHouse.h"
#include "Sv/dSvMyDesign.h"

namespace script {
class WordPtrSv;
class WordCPtrSv;
} // namespace script

struct SvMuseumExhibit {
    // (the constructor of the save data builds it) the members are built, then Clear
    SvMuseumExhibit(); // 0x001B65E4
    // (names are ours) no owner, the room cleared with the default wallpaper and flooring, no poster, no title /
    // (from ModuleIndoor) the same, then the template poster (SvMyDesign::ResetToTemplate(19)), the title "No Title"
    // (STR_Common) and the room size 4
    void Clear(); // 0x001B6538
    void SetDefault(); // 0x001B63DC
    // (from ModuleIndoor; name is ours) the owner
    void SetPlayerIndex(s8 index); // 0x001B63CC
    // exhibitPoster (name is ours)
    SvMyDesign* GetPoster(); // 0x001B63C4
    // museumRoom (name is ours)
    SvRoom* GetRoom(); // 0x001B63D4
    // (names are ours) the room has an owner (playerIndex is a save number; a copy in the shared code)
    bool HasOwner() const; // 0x0070CCD8
    // the title of the exhibition room (the second one is a copy in the shared code)
    char16* GetTitle(); // 0x001B65D8
    const char16* GetTitle() const; // 0x0070CCE8
    // a word on a title (TITLE_LENGTH characters; the second one is a copy in the shared code)
    static script::WordPtrSv MakeTitleWordPtr(char16* title); // 0x001B65BC
    static script::WordCPtrSv MakeTitleWordCPtr(const char16* title); // 0x0070CD8C

    // the characters of exhibitTitle (with the terminating character; name is ours)
    static const u32 TITLE_LENGTH = 0x11;

    /* 0x0000 */ s8 playerIndex; // ctor sets to 0xFF (-1: none)
    /* 0x0001 */ u8 pad_0x1;
    /* 0x0002 */ SvRoom museumRoom;
    /* 0x0304 */ SvMyDesign exhibitPoster;
    /* 0x0B74 */ char16 exhibitTitle[0x11];
    /* 0x0B96 */ u16 pad_0xB96;
};
ASSERT_SIZE(SvMuseumExhibit, 0xB98);

// the museum (one struct in the original: GetExhibit gets its address)
struct SvMuseum {
    // (inline in the constructor of the save data) the members, then Init
    SvMuseum() { Init(); }
    // (names are ours) the donations and the exhibition rooms are cleared (also when the town data is cleared)
    void Init(); // 0x006BD128
    // the exhibition room (the first one for an index of 4 or more)
    SvMuseumExhibit* GetExhibit(u8 index); // 0x006BCED8 (name is ours)
    // (a copy of it in the shared code, used on the constant museum)
    const SvMuseumExhibit* GetExhibit(u8 index) const; // 0x0076DE58
    // a player of a save number is removed: the donations of the player get the donor DONOR_FORMER, the exhibition
    // rooms of the player are cleared (SvGardenData::RemovePlayer)
    void RemovePlayer(u32 saveNo); // 0x006BCCBC
    // all donations and their dates are cleared
    void ClearDonations(); // 0x006BCF04
    // the four exhibition rooms are cleared (two copies; the second is called when a new town is set up)
    void ClearExhibits(); // 0x006BD014
    void ClearExhibits2(); // 0x006BD0F0
    // the donation of an item gets the donor DONOR_FORMER
    void SetFormerDonor(const SvFgName& item); // 0x006BD04C
    // the current player donates an item: donor = save number + 1, date = today; then the tests whether a group and the
    // whole museum are complete run (their results are not used: the code after them was removed)
    void Donate(const SvFgName& item); // 0x006BD168
    // (name is ours) an item with a donation is shown in the room (a museum stage)
    bool HasDonationInRoom(u8 room); // 0x0076DEE0

    // (copies of the inline functions of the museum in the shared area; names are ours) the donor of an item (0: not
    // donated; 1..4: save number + 1, DONOR_FORMER) / the kind and index have a place in the museum / all fish and sea
    // creatures / all pictures and sculptures are donated
    u8 GetDonor(const SvFgName& item) const; // 0x0076E684
    // whether the item is donated (GetDonor is not 0)
    bool IsDonated(const SvFgName& item) const; // 0x0076D8A8
    // the date of the donation of an item (2012-01-01 for an item without a place in the museum)
    SvDate GetDonationDate(const SvFgName& item) const; // 0x0076DD84
    // (a member: the original gets the kind and index in r1/r2; this is not used)
    bool HasPlace(u8 kind, u32 index) const; // 0x0076E730
    // whether the item of a kind and index is donated (false without a place in the museum)
    bool IsDonated(u8 kind, u32 index) const; // 0x0076D824
    bool IsFishComplete() const; // 0x0076D8D4
    bool IsArtComplete() const; // 0x0076E150
    // all insects / all fossils are donated
    bool IsInsectComplete() const; // 0x0076DE84
    bool IsFossilComplete() const; // 0x0076DD28
    // the part of a group that is donated in percent (1 when something is donated; at most 100): fish and sea creatures,
    // insects, fossils, pictures and sculptures
    s32 GetFishPercent() const; // 0x0076E230
    s32 GetInsectPercent() const; // 0x0076E4C8
    s32 GetFossilPercent() const; // 0x0076E44C
    s32 GetArtPercent() const; // 0x0076E5CC
    // (names are ours; in src/Other/dHelpers30.cpp) the number of donated insects (72) / fish and sea creatures (72 + 30) /
    // fossils (67) (called by the day change 0x10ADB6..)
    u32 CountDonatedInsects() const; // 0x00305B98
    u32 CountDonatedFish() const; // 0x00305BEC
    u32 CountDonatedFossils() const; // 0x00305C84

    // the donor of a donation that was made by a player who was removed from the town (name is ours)
    static const u8 DONOR_FORMER = 5;
    // the numbers of the items of the groups (names are ours)
    enum {
        FOSSIL_NUM = 67,
        FISH_NUM = 72,
        DIVE_FISH_NUM = 30,
        INSECT_NUM = 72,
        PICTURE_NUM = 25,
        SCULPTURE_NUM = 8,
    };

    // the dates of the donations of the groups
    /* 0x0000 */ SvDate fossilDates[FOSSIL_NUM];
    /* 0x010C */ SvDate fishDates[FISH_NUM];
    /* 0x022C */ SvDate diveFishDates[DIVE_FISH_NUM];
    /* 0x02A4 */ SvDate insectDates[INSECT_NUM];
    /* 0x03C4 */ SvDate pictureDates[PICTURE_NUM];
    /* 0x0428 */ SvDate sculptureDates[SCULPTURE_NUM];
    // the donors of the groups (0: no donation, else save number + 1 or DONOR_FORMER)
    /* 0x0448 */ u8 fossilDonors[FOSSIL_NUM];
    /* 0x048B */ u8 fishDonors[FISH_NUM];
    /* 0x04D3 */ u8 diveFishDonors[DIVE_FISH_NUM];
    /* 0x04F1 */ u8 insectDonors[INSECT_NUM];
    /* 0x0539 */ u8 pictureDonors[PICTURE_NUM];
    /* 0x0552 */ u8 sculptureDonors[SCULPTURE_NUM];
    /* 0x055A */ u8 pad_0x55A[2];
    /* 0x055C */ SvMuseumExhibit exhibits[4];
};
ASSERT_SIZE(SvMuseum, 0x33BC);



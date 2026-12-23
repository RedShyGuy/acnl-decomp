#include "Sv/dSvTown.h"

#include "stage/stage_Extern.h"
#include "event/event_Extern.h"
#include "time/time_Api.h"

namespace {
// the kind of a structure (KIND_NUM: none)
inline s8 GetKindOfStructure(u32 structure)
{
    for (u32 i = 0; i < SvTownHistory::STRUCTURE_KIND_NUM; i++) {
        if (SvTownHistory::s_StructureKinds[i].structure == structure) {
            return SvTownHistory::s_StructureKinds[i].kind;
        }
    }
    return SvTownHistory::KIND_NUM;
}

// an entry is copied (the date through SetSvDate)
inline void CopyEntry(SvTownHistory::Entry* dst, const SvTownHistory::Entry* src)
{
    event::SetSvDate(&dst->date, src->date.year, src->date.month, src->date.day);
    dst->kind = src->kind;
    dst->index = src->index;
}

// the first entry that matches is removed (the later ones move down; the last place is cleared)
template <typename TMatch>
inline void RemoveEntry(SvTownHistory* history, TMatch match)
{
    bool isFound = false;
    for (s32 i = 0; i < history->count; i++) {
        if (isFound) {
            CopyEntry(&history->entries[i - 1], &history->entries[i]);
        } else if (match(history->entries[i])) {
            isFound = true;
        }
    }
    if (!isFound) {
        return;
    }
    history->count--;
    SvTownHistory::Entry& last = history->entries[history->count];
    last.date.year = 0;
    last.date.month = 0;
    last.date.day = 0;
    last.kind = SvTownHistory::KIND_NONE;
    last.index = -1;
}

// the entries of a kind (for RemoveEntry)
struct MatchKind
{
    explicit MatchKind(s8 kind_) : kind(kind_) {}
    bool operator()(const SvTownHistory::Entry& entry) const { return entry.kind == kind; }

    s8 kind;
};

// the entries of a kind with an index (for RemoveEntry)
struct MatchKindAndIndex
{
    MatchKindAndIndex(s8 kind_, s32 index_) : kind(kind_), index(index_) {}
    bool operator()(const SvTownHistory::Entry& entry) const { return entry.kind == kind && entry.index == index; }

    s8 kind;
    s32 index;
};
} // namespace

// 0x0070CDF8 (name is ours)
const SvTownHistory::Entry* SvTownHistory::GetEntry(s32 index) const
{
    if (index < count) {
        return &entries[index];
    }
    return NULL;
}

// 0x0070CDA8 (name is ours)
u8 SvTownHistory::GetStructureOfKind(s8 kind) const
{
    for (u32 i = 0; i < STRUCTURE_KIND_NUM; i++) {
        if (s_StructureKinds[i].kind == kind) {
            return s_StructureKinds[i].structure;
        }
    }
    return STRUCTURE_EMPTY_SPACE;
}

// 0x001B6680 (name is ours)
void SvTownHistory::AddKind(u32 kind, const SvDate* date)
{
    if (kind >= KIND_NUM) {
        return;
    }
    if (kind == KIND_PLAYER_MOVED_IN || kind == KIND_VILLAGER_MOVED_IN || kind == KIND_MUSEUM_2F ||
        kind == KIND_DREAM_SUITE || kind == KIND_FORTUNE_TELLER) {
        return;
    }
    Add(kind, -1, date);
}

// 0x00303720 (name is ours)
void SvTownHistory::AddKindToday(u32 kind)
{
    AddKind(kind, NULL);
}

// 0x001B66B8 (name is ours)
void SvTownHistory::RemovePlayer(u32 saveNo)
{
    if (saveNo >= 4) {
        return;
    }
    RemoveEntry(this, MatchKindAndIndex(KIND_PLAYER_MOVED_IN, static_cast<s32>(saveNo)));
}

// 0x001B67AC (name is ours)
void SvTownHistory::AddStructure(u32 structure)
{
    const s8 kind = GetKindOfStructure(structure);
    if (kind < KIND_NUM) {
        Add(kind, -1, NULL);
    }
}

// 0x001B6818 (name is ours)
void SvTownHistory::AddVillager(u32 index)
{
    if (index < 10) {
        Add(KIND_VILLAGER_MOVED_IN, index, NULL);
    }
}

// 0x001B6834 (name is ours)
void SvTownHistory::Add(s8 kind, s8 index, const SvDate* date)
{
    if (count >= HISTORY_NUM) {
        return;
    }
    SvDate day;
    if (date != NULL) {
        day = *date;
    } else if (kind != KIND_PLAYER_MOVED_IN) {
        event::GetTodaySvDate(&day, true);
    } else {
        event::GetTodaySvDate(&day, false);
    }
    if (count == 0) {
        entries[0].date = day;
        entries[0].kind = kind;
        entries[0].index = index;
        count = 1;
        return;
    }
    for (s32 i = count - 1; i >= 0; i--) {
        if (event::CompareSvDate(&day, entries[i].date.year, entries[i].date.month, entries[i].date.day) >= 0) {
            entries[i + 1].date = day;
            entries[i + 1].kind = kind;
            entries[i + 1].index = index;
            count++;
            return;
        }
        CopyEntry(&entries[i + 1], &entries[i]);
    }
    entries[0].date = day;
    entries[0].kind = kind;
    entries[0].index = index;
    count++;
}

// 0x001B6970 (name is ours)
void SvTownHistory::RemoveVillager(u32 index)
{
    if (index >= 10) {
        return;
    }
    RemoveEntry(this, MatchKindAndIndex(KIND_VILLAGER_MOVED_IN, static_cast<s32>(index)));
}

// 0x001B6A64 (name is ours)
void SvTownHistory::RemoveStructure(u32 structure)
{
    const s8 kind = GetKindOfStructure(structure);
    if (structure >= STRUCTURE_EMPTY_SPACE || kind == KIND_NUM) {
        return;
    }
    RemoveEntry(this, MatchKind(kind));
}

// 0x001B6BB8 (name is ours)
void SvTownHistory::AddPlayer(u32 saveNo)
{
    if (saveNo < 4) {
        Add(KIND_PLAYER_MOVED_IN, saveNo, NULL);
    }
}

// 0x001B6BD4 (name is ours)
SvTownHistory::SvTownHistory()
{
    for (u32 i = 0; i < HISTORY_NUM; i++) {
        entries[i].kind = KIND_NONE;
        entries[i].date.year = 0;
        entries[i].date.month = 0;
        entries[i].date.day = 0;
        entries[i].index = -1;
    }
    count = 0;
}

#include "Sv/dSvItemKindList.h"

#include <cstring>
#include "Item/item_Api.h"
#include "Other/dCatalogList.h"
#include "Other/dOrderList.h"
#include "Sv/dSvPlayer.h"
#include "Other/dDayHelpers2.h"
#include "script/dScriptExtern.h"

// The helpers of the bit field of the unlocked items and of the lists of unlocked items of a kind
// (the code from 0x006F0230 to 0x006F0714, 0x0024ABA8.. and copies in the shared code; all names are ours).

namespace {
// the kinds RemovePicturesAndCreatures removes
// 0x0088F534
const u8 s_RemovedKinds[] = {item::KIND_BROMIDE, item::KIND_FISH, item::KIND_INSECT, item::KIND_DIVE_FISH};

// (inline in the original, the code of SvPlayerUnlockedItems::IsUnlocked) the bit of the item is set
DECOMP_ALWAYS_INLINE bool IsUnlockedInline(const SvPlayerUnlockedItems* items, const SvFgName& name)
{
    const s32 index = name.GetIndex();
    if (index < 0 || static_cast<u32>(index >> 5) >= 0xBA) {
        return false;
    }
    return (items->bits[index >> 5] >> (index & 31)) & 1;
}

// (inline in the original, the code of SvItemKindList::GetCount after its test of the kind) the number of indices
DECOMP_ALWAYS_INLINE u32 CountIndices(const SvItemKindList* list)
{
    const s32* end = &list->indices[Func5360A8(list->kind)->count];
    u32 num = 0;
    for (const s32* index = list->indices; index < end && *index != -1; index++) {
        num++;
    }
    return num;
}
} // namespace

// (the static initializer builds the list empty with the inline constructor of SvItemKindListGlobal)
// 0x00790ADC (static initializer)

// 0x00AD3F1C
SvItemKindListGlobal g_UnlockedKindList;

// 0x0024ABA8 (name is ours)
DECOMP_NOINLINE void SvPlayerUnlockedItems::Clear()
{
    std::memset(bits, 0, sizeof(bits));
}

// 0x0024ABB0 (name is ours)
DECOMP_NOINLINE bool SvPlayerUnlockedItems::Set(const SvFgName& item)
{
    const s32 index = item.GetIndex();
    if (index < 0 || static_cast<u32>(index >> 5) >= 0xBA) {
        return false;
    }
    bits[index >> 5] |= 1u << (index & 31);
    return true;
}

// 0x0024ABF8 (name is ours)
DECOMP_NOINLINE bool SvPlayerUnlockedItems::Reset(const SvFgName& item)
{
    const s32 index = item.GetIndex();
    if (index < 0 || static_cast<u32>(index >> 5) >= 0xBA) {
        return false;
    }
    bits[index >> 5] &= ~(1u << (index & 31));
    return true;
}

// 0x007711D4 (name is ours)
bool SvPlayerUnlockedItems::IsUnlocked(SvFgName item) const
{
    return IsUnlockedInline(this, item);
}

// 0x00770D54 (name is ours)
bool SvPlayerUnlockedItems::IsKindComplete(u8 kind) const
{
    g_UnlockedKindList.Build(this, kind);
    if (g_UnlockedKindList.kind == item::KIND_END) {
        return false;
    }
    return g_UnlockedKindList.indices[Func5360A8(g_UnlockedKindList.kind)->count - 1] != -1;
}

// 0x00771214 (name is ours)
bool SvPlayerUnlockedItems::IsUnlockedOfKind(u8 kind, s32 index) const
{
    SvFgName name(static_cast<SvFgName::ID>(SvFgName::GetNameOfKind(kind, index)));
    return IsUnlockedInline(this, name);
}

// 0x006F0230 (name is ours)
void SvPlayerUnlockedItems::RemovePicturesAndCreatures()
{
    for (u32 i = 0; i < sizeof(s_RemovedKinds); i++) {
        const ItemNameRange* range = Func5360A8(s_RemovedKinds[i]);
        for (u32 id = range->first; id <= range->last; id++) {
            SvFgName name(static_cast<SvFgName::ID>(id));
            Reset(name);
        }
    }
}

// 0x006F02A4 (name is ours)
bool SvPlayerUnlockedItems::Unlock(const SvFgName& item, bool always)
{
    const item::Kind kind = item.GetKind();
    if (kind == item::KIND_END) {
        return false;
    }
    if (!always && (kind == item::KIND_INSECT || kind == item::KIND_FISH || kind == item::KIND_DIVE_FISH)) {
        return false;
    }
    return Set(item);
}

// 0x006F02F4 (name is ours)
bool SvItemKindList::Build(const SvPlayerUnlockedItems* items, u8 kind)
{
    Clear();
    u32 num = 0;
    const u32 count = Func5360A8(kind)->count;
    if (count > INDEX_NUM) {
        Clear();
        return false;
    }
    for (u32 i = 0; i < count; i++) {
        SvFgName name(static_cast<SvFgName::ID>(SvFgName::GetNameOfKind(kind, i)));
        if (IsUnlockedInline(items, name)) {
            indices[num++] = i;
        }
    }
    this->kind = kind;
    return true;
}

// 0x006F0438 (name is ours)
bool SvItemKindList::BuildGroup(const SvPlayerUnlockedItems* items, u8 kind, u32 group)
{
    Clear();
    u32 num = 0;
    const u32 count = Func5360A8(kind)->count;
    if (count > INDEX_NUM) {
        Clear();
        return false;
    }
    for (u32 i = 0; i < count; i++) {
        SvFgName item = SvFgName::MakeOfKind(kind, i);
        SvFgName name(static_cast<SvFgName::ID>(SvFgName::GetNameOfKind(kind, i)));
        if (IsUnlockedInline(items, name) && Func769264(&item) == group) {
            indices[num++] = i;
        }
    }
    this->kind = kind;
    return true;
}

// 0x006F05B8 (name is ours)
void SvItemKindList::Clear()
{
    for (u32 i = 0; i < INDEX_NUM; i++) {
        indices[i] = -1;
    }
    kind = item::KIND_END;
}

// 0x006F0608 (name is ours)
void SvItemKindList::RemoveGroup(u32 group)
{
    if (kind == item::KIND_END) {
        return;
    }
    s32 kept[INDEX_NUM];
    std::memset(kept, 0xFF, sizeof(kept));
    const u32 num = CountIndices(this);
    for (u32 i = 0; i < num; i++) {
        SvFgName item = SvFgName::MakeOfKind(kind, indices[i]);
        if (Func769264(&item) == group) {
            indices[i] = -1;
        }
        kept[i] = indices[i];
        indices[i] = -1;
    }
    u32 n = 0;
    for (u32 i = 0; i < INDEX_NUM; i++) {
        if (kept[i] != -1) {
            indices[n++] = kept[i];
        }
    }
}

// 0x007712C0 (name is ours)
s32 SvItemKindList::GetCount() const
{
    if (kind == item::KIND_END) {
        return 0;
    }
    return CountIndices(this);
}

// 0x00771278 (name is ours)
SvFgName::ID SvItemKindList::GetName(u8 kind, s32 index) const
{
    if (this->kind != kind || Func5360A8(this->kind)->count < static_cast<u32>(index)) {
        return static_cast<SvFgName::ID>(SvFgName::NAME_EMPTY);
    }
    return static_cast<SvFgName::ID>(SvFgName::GetNameOfKind(this->kind, indices[index]));
}

// (a copy in the shared code; declared in script/dScriptExtern.h; name is ours) the share of the unlocked items of a kind in
// percent: only for the insects, the fish, the sea creatures and the songs (otherwise 0); 100 when all are unlocked,
// at least 1 when any is
// 0x00770F68
u32 GetUnlockedPercentOfKind(const SvPlayerUnlockedItems* items, u8 kind)
{
    if (kind != item::KIND_INSECT && kind != item::KIND_FISH && kind != item::KIND_DIVE_FISH &&
        kind != item::KIND_MUSIC) {
        return 0;
    }
    g_UnlockedKindList.Build(items, kind);
    if (g_UnlockedKindList.kind != item::KIND_END && g_UnlockedKindList.indices[0] == -1) {
        return 0;
    }
    if (g_UnlockedKindList.kind != item::KIND_END &&
        g_UnlockedKindList.indices[Func5360A8(g_UnlockedKindList.kind)->count - 1] != -1) {
        return 100;
    }
    const u32 count = g_UnlockedKindList.GetCount();
    const u32 total = Func5360A8(kind)->count;
    if (total == 0) {
        return 0;
    }
    const f32 percent = static_cast<f32>(count) * 100.0f / static_cast<f32>(total);
    if (percent < 1.0f) {
        return 1;
    }
    return static_cast<u32>(percent);
}

// (a copy in the shared code; name is ours) the share in percent of the unlocked items among the usual items with bit 4
// of ParamItemEntry::unk_0x1B[1] (3718 of them; the badge 18 counts it); the number of those that are unlocked and the
// total go to count and total (when not NULL); 0 for none, 100 for all, at least 1 otherwise
// 0x0077107C
u32 GetUnlockedMarkedPercent(const SvPlayerUnlockedItems* items, u32* count, u32* total)
{
    const SvFgName first(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN));
    const item::ParamItemEntry* entry = item::GetParamItemEntry(first);
    if (entry == NULL) {
        return 0;
    }
    u32 num = 0;
    for (u32 i = 0; i < SvFgName::USUAL_COUNT; i++, entry++) {
        if ((entry->unk_0x1B[1] & 0x10) == 0) {
            continue;
        }
        const SvFgName item(static_cast<SvFgName::ID>(SvFgName::USUAL_BEGIN + i));
        if (IsUnlockedInline(items, item)) {
            num++;
        }
    }
    if (total != NULL) {
        *total = MARKED_ITEM_NUM;
    }
    if (count != NULL) {
        *count = num;
    }
    if (num == 0) {
        return 0;
    }
    if (num >= MARKED_ITEM_NUM) {
        return 100;
    }
    const f32 percent = static_cast<f32>(num) * 100.0f / static_cast<f32>(MARKED_ITEM_NUM);
    if (percent < 1.0f) {
        return 1;
    }
    return static_cast<u32>(percent);
}

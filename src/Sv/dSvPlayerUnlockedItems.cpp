#include "Sv/dSvItemKindList.h"

#include <cstring>
#include "Item/item_Api.h"
#include "Other/dCatalogList.h"
#include "Other/dOrderList.h"
#include "Sv/dSvPlayer.h"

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

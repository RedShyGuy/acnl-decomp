// The table of the villagers (VillagerEntry, Npc/dNpcVillager.h; names are ours). The Thumb part (built with -mthumb
// -mfloat-abi=softfp, see CMakeLists.txt).
asm(".eabi_attribute Tag_ABI_VFP_args, 3");

#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Npc/dNpcVillager.h"
#include "Sv/dSvPlayer.h"
#include "event/event_Extern.h"

// 0x00112788 (name is ours)
s32 Func112788(const void* npc)
{
    const VillagerEntry* entry = static_cast<const VillagerEntry*>(npc);
    return entry != NULL ? entry->birthDay : 1;
}

// 0x00112798 (name is ours)
bool Func112798(const VillagerEntry* entry)
{
    return entry != NULL ? entry->unk21_6 : false;
}

// 0x001127A6 (name is ours)
bool Func1127A6(const VillagerEntry* entry)
{
    return entry != NULL ? entry->unk21_7 : false;
}

// 0x001127B2 (name is ours)
bool Func1127B2(const VillagerEntry* entry)
{
    return entry != NULL ? (entry->unk1F >> 3) & 1 : false;
}

// 0x00112E0C (name is ours)
u8 Func112E0C(const VillagerEntry* entry)
{
    return entry != NULL ? entry->fashionLooks[0] : 0;
}

// 0x00112FE8 (name is ours)
s32 Func112FE8(const void* npc)
{
    const VillagerEntry* entry = static_cast<const VillagerEntry*>(npc);
    return entry != NULL ? entry->birthMonth >> 4 : 1;
}

// 0x00112FF6 (name is ours)
u8 Func112FF6(const VillagerEntry* entry)
{
    return entry != NULL ? entry->unk6 : 0;
}

// 0x00112FFE (name is ours)
u8 Func112FFE(const VillagerEntry* entry)
{
    return entry != NULL ? entry->unk7 : 0;
}

// 0x00310588 (name is ours)
bool Func310588(const VillagerEntry* entry, s32 index)
{
    if (entry == NULL) {
        return false;
    }
    // (ten flags: the bits 1 and 0 of unk1F, then the bits 7..0 of unk20)
    switch (index) {
    case 0: return (entry->unk1F >> 1) & 1;
    case 1: return entry->unk1F & 1;
    case 2: return entry->unk20 >> 7;
    case 3: return (entry->unk20 >> 6) & 1;
    case 4: return (entry->unk20 >> 5) & 1;
    case 5: return (entry->unk20 >> 4) & 1;
    case 6: return (entry->unk20 >> 3) & 1;
    case 7: return (entry->unk20 >> 2) & 1;
    case 8: return (entry->unk20 >> 1) & 1;
    case 9: return entry->unk20 & 1;
    default: return false;
    }
}

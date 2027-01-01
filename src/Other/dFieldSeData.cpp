#include "Other/dFieldSeData.h"
#include "Other/dHeapInit.h"
#include "sead/seadExpHeap.h"
#include "sead/seadSafeStringBase.h"
#include <string.h>

// 0x00AB8FC0 (name is ours)
dLoadSplit g_FieldSeData;

// the file of the sound sources
// 0x0078BEC8 (static initializer)

// 0x006EF8B0 (name is ours)
bool LoadFieldSeData()
{
    sead::Heap* heap = HeapInit::s_pFieldHeap;
    bool result = true;
    if (heap != NULL) {
        result = g_FieldSeData.Read(sead::SafeStringBase<char>("SeData/field/field.bin"), heap, 0);
    }
    return result;
}

// 0x006EF918 (name is ours)
u32 GetFieldSeSources(BgSoundSource* sources, u32 size, u16 bgName)
{
    if (g_FieldSeData.m_pData == NULL) {
        return 0;
    }
    const u8* counts = g_FieldSeData.m_pData + sizeof(u16);
    const u8 num = counts[bgName];
    const u16 bgNum = *reinterpret_cast<const u16*>(g_FieldSeData.m_pData);
    u32 first = 0;
    for (u32 i = 0; i < bgName; i++) {
        first += counts[i];
    }
    if (size < num * sizeof(BgSoundSource)) {
        return 0;
    }
    std::memcpy(sources, g_FieldSeData.m_pData + sizeof(u16) + bgNum + first * sizeof(BgSoundSource),
                num * sizeof(BgSoundSource));
    return num;
}

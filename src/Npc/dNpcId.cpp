#include "Npc/dNpcId.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "event/event_Extern.h"
#include "fgobj/fgobj_Api.h"
#include "field/dFdInfo.h"
#include "field/dField.h"
#include "ftr/dFtrApi.h"
#include "Npc/dNpcNetShareInfo.h"
#include "Npc/dNpcVillager.h"
#include "Sv/dSvNpcMove.h"
#include "sead/seadCriticalSection.h"
#include "sead/seadEnumText.h"
#include "sead/seadFixedSafeString.h"
#include "sead/seadStringUtil.h"
#include "sead/seadWFixedSafeString.h"
#include "stage/stage_Api.h"
#include "stage/stage_Extern.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvShopZakkaExtern.h"
#include "Sv/dSvTown.h"

#include <cstring>

// The ids of the characters and their model names (see Npc/dNpcId.h; all names are ours). The two groups keep their
// model names as sead enum texts that are split on the first use.

// the enum text of the group from 0x2000 (split in place by sead::EnumText::parse)
// 0x009831A0
char g_NpcSpIdEnumText[] = "sza_h, szo_h, alw_h, alp_h, rci_h, otg_h, hgh_h, end_h, skk_h, moo_h, ows_h, owl_h, xct_h, lrn_h, "
                           "kpp_h, gst, sza_h";
// the texts of the group from 0x2000 once they are split (NULL before)
// 0x00983214
char** g_pNpcSpIdTexts = NULL;
// the enum text of the group from 0x1000
// 0x00983218
char g_NpcOtherIdEnumText[] = "plc_h, pla_h, snt_h, pkn_h, pyn_h, mka_h, pck_h, bev_h, chm_h, tuk_h, boa_h, wrl_h, seo_h, seg_h, "
                              "cml_h, cwa";
// 0x00983288
char** g_pNpcOtherIdTexts = NULL;
// 0x00AF9140
char* g_NpcSpIdTexts[NPC_ID_SP_NUM];
// 0x00AF9184
char* g_NpcOtherIdTexts[NPC_ID_OTHER_NUM];
// the model name of the camping car for NPC_ID_SP_LAST (the base of the globals of the file in the original)
// 0x0095D380
const char* g_NpcSpLastCampingCarModelName = "szb";

namespace {
// the length of the model names of the two groups that the game compares and keeps
const s32 SHORT_MODEL_NAME_LENGTH = 3;

DECOMP_ALWAYS_INLINE bool IsOtherId(u32 npcId)
{
    return npcId - NPC_ID_OTHER_FIRST < NPC_ID_OTHER_NUM;
}

DECOMP_ALWAYS_INLINE bool IsSpId(u32 npcId)
{
    return npcId - NPC_ID_SP_FIRST < NPC_ID_SP_NUM;
}

DECOMP_ALWAYS_INLINE bool IsValidId(u32 npcId)
{
    return npcId < NPC_ID_VILLAGER_NUM || IsOtherId(npcId) || IsSpId(npcId);
}

// the texts of an enum text, split on the first use under the lock of sead::EnumText
DECOMP_ALWAYS_INLINE char** GetEnumTexts(char*** pTexts, char** texts, char* allText, s32 num)
{
    if (*pTexts == NULL) {
        sead::CriticalSection& cs = sead::EnumText::getParseCS();
        cs.lock();
        if (*pTexts == NULL) {
            sead::EnumText::parse(texts, allText, num);
            *pTexts = texts;
        }
        cs.unlock();
    }
    return *pTexts;
}

// the text of the group from 0x1000 / 0x2000 by the index in the group (NULL outside)
DECOMP_ALWAYS_INLINE const char* GetOtherText(u32 index)
{
    if (index >= NPC_ID_OTHER_NUM) {
        return NULL;
    }
    return GetEnumTexts(&g_pNpcOtherIdTexts, g_NpcOtherIdTexts, g_NpcOtherIdEnumText, NPC_ID_OTHER_NUM)[index];
}

DECOMP_ALWAYS_INLINE const char* GetSpText(u32 index)
{
    if (index >= NPC_ID_SP_NUM) {
        return NULL;
    }
    return GetEnumTexts(&g_pNpcSpIdTexts, g_NpcSpIdTexts, g_NpcSpIdEnumText, NPC_ID_SP_NUM)[index];
}

// the model name of a villager (the original copies the table of the pointers onto the stack)
DECOMP_ALWAYS_INLINE const char* GetVillagerModelNameOf(u32 npcId)
{
    u8* entries[NPC_ID_VILLAGER_NUM];
    std::memcpy(entries, event::g_UnknownA84AEC.entries, sizeof(entries));
    VillagerEntry* entry = reinterpret_cast<VillagerEntry*>(entries[npcId]);
    entry->modelName[VillagerEntry::MODEL_NAME_LENGTH] = 0;
    return entry->modelName;
}
} // namespace

// 0x001B5360 (name is ours)
const char* GetNpcTableModelName(u16 npcId)
{
    if (!IsValidId(npcId)) {
        return NULL;
    }
    sead::FixedSafeString<7> name;
    if (IsOtherId(npcId)) {
        return GetOtherText(npcId - NPC_ID_OTHER_FIRST);
    }
    if (!IsSpId(npcId)) {
        return GetVillagerModelNameOf(npcId);
    }
    name.format(GetSpText(npcId - NPC_ID_SP_FIRST));
    name.trim(SHORT_MODEL_NAME_LENGTH);
    if (name.isEqual(sead::SafeStringBase<char>("lrn"))) {
        name.format("LRN");
    }
    UnknownA8513C::Entry* entry = g_UnknownA8513C.Find(name.getCString());
    if (entry != NULL) {
        entry->model[SHORT_MODEL_NAME_LENGTH] = 0;
        return entry->model;
    }
    return NULL;
}

// 0x001B5668 (name is ours)
void AppendUpperNpcModelName(sead::BufferedSafeStringBase<char>* str, u16 npcId)
{
    if (!IsValidId(npcId)) {
        return;
    }
    str->overwriteAtImpl(-1, sead::SafeStringBase<char>(GetNpcModelName(npcId)), -1);
    if (IsOtherId(npcId) || IsSpId(npcId)) {
        str->trim(SHORT_MODEL_NAME_LENGTH);
    }
    sead::WFixedSafeString<7> wide;
    sead::WFixedSafeString<7> upper;
    sead::StringUtil::convertUtf8ToUtf16(wide.getBuffer(), wide.getBufferSize(), str->getCString(), -1);
    const s32 length = wide.getLength();
    for (s32 i = 0; i < length; i++) {
        upper.append(sead::StringUtil::toUpper(wide.sead::SafeStringBase<wchar_t>::at(i)));
    }
    sead::StringUtil::convertUtf16ToUtf8(str->getBuffer(), str->getBufferSize(), upper.getCString(), -1);
}

// 0x001B5A18 (name is ours)
bool IsVillagerNpcId(u16 npcId)
{
    return npcId < NPC_ID_VILLAGER_NUM;
}

// 0x001B5A30 (name is ours)
void SvCampground::SellShopItem(u8 stage, u32 index, s32 x, s32 z, bool isIgnoreMaster)
{
    if (index >= 2) {
        return;
    }
    SvFgName item = isShopItemSold[index] ? SvFgName(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN) : shopItems[index];
    if (isShopItemSold[index] == 0) {
        isShopItemSold[index] = 1;
        if (stage::GetCurrent() == stage) {
            if (item.Func30B658()) {
                if (item.Func303BD4()) {
                    ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_NOOKLINGS_WALL, isIgnoreMaster);
                } else {
                    ftr::PutSoldOutSign(x, z, ftr::SOLD_OUT_SIGN_GENERAL, isIgnoreMaster);
                }
            } else {
                Field* field = FdInfo::GetCurrentField();
                if (field != NULL) {
                    field->PlaceItem(SvFgName(SvFgName::NAME_GENERAL_SOLD_OUT_SIGN), x, z, 0);
                    fgobj::RefreshUnit(x, z, true);
                }
            }
        }
    }
}

// 0x001B5B74 (name is ours)
const char* GetNpcModelName(u16 npcId)
{
    if (!IsValidId(npcId)) {
        return NULL;
    }
    if (IsOtherId(npcId)) {
        return GetOtherText(npcId - NPC_ID_OTHER_FIRST);
    }
    if (IsSpId(npcId)) {
        return GetSpText(npcId - NPC_ID_SP_FIRST);
    }
    return GetVillagerModelNameOf(npcId);
}

// 0x001B5CC4 (name is ours)
bool IsOtherNpcId(u32 npcId)
{
    return IsOtherId(npcId);
}

// 0x001B5CD8 (name is ours)
bool IsSpNpcId(u32 npcId)
{
    return IsSpId(npcId);
}

// 0x001B5CEC (name is ours)
bool HasPlayerMetSpNpc(const u32* npcId, const SvPlayer* player)
{
    const SvPlayerFlags& flags = player->playerFlags;
    switch (*npcId) {
    case NPC_ID_SP_FIRST + 0:
    case NPC_ID_SP_FIRST + 16:
        return NpcNetShareInfo::s_pInstance->unk_0x9C == 0;
    case NPC_ID_SP_FIRST + 1:
        return flags.receivedHhsIntro;
    case NPC_ID_SP_FIRST + 2:
        return flags.unk_0x4_1;
    case NPC_ID_SP_FIRST + 3:
        return flags.cyrusIntroduced;
    case NPC_ID_SP_FIRST + 4:
    case NPC_ID_SP_FIRST + 9:
    case NPC_ID_SP_FIRST + 12:
        return true;
    case NPC_ID_SP_FIRST + 5:
        return !flags.unlockedSecretStorage || flags.unlockedHouseEditor;
    case NPC_ID_SP_FIRST + 6:
        return flags.unk_0xF_6;
    case NPC_ID_SP_FIRST + 7:
        return GetGardenPlus()->data.townData.shops.clubLol.unlockState >= 2;
    case NPC_ID_SP_FIRST + 8:
        return flags.kickIntroduced;
    case NPC_ID_SP_FIRST + 10:
        return flags.celesteIntroduced;
    case NPC_ID_SP_FIRST + 11:
        return flags.blathersIntroduced;
    case NPC_ID_SP_FIRST + 13:
        return flags.unk_0x4_1 && flags.unk_0x1_2;
    case NPC_ID_SP_FIRST + 14:
        return flags.knowKappn;
    case NPC_ID_SP_FIRST + 15:
        return flags.unk_0x27_3;
    default:
        return false;
    }
}

// 0x001B5EC8 (name is ours)
u16 GetNpcId(const NpcIdOrModelName* npc)
{
    if (!npc->isModelName) {
        return npc->id;
    }
    sead::SafeStringBase<char> modelName(npc->modelName);
    sead::FixedSafeString<7> model;
    model.copy(modelName);
    return FindNpcIdByModelName(model);
}

// 0x0070CBCC (name is ours)
SvFgName SvCampground::GetShopItem(u32 index) const
{
    if (index >= 2) {
        return SvFgName::s_Empty;
    }
    return shopItems[index];
}

// 0x001B5FEC (name is ours)
void SvCampground::SetRightCampingCar(u16 npcId, const SvPersonalId* data)
{
    campingCars[1] = npcId;
    unk_0x10 = HashPersonalId(data);
    GetGardenData()->townData.townFlags.unk_0xF_1 = 1;
    Func4DE31C(0);
    stage::SetOffset(0, 1);
}

// 0x001B6328 (name is ours)
void Func1B6328(u32* p, u32 value)
{
    *p = value;
}

// 0x001B6038 (name is ours)
u16 FindNpcIdByModelName(const sead::SafeStringBase<char>& model)
{
    for (u32 npcId = NPC_ID_OTHER_FIRST; npcId < NPC_ID_OTHER_FIRST + NPC_ID_OTHER_NUM; npcId++) {
        if (model.isEqualHead(sead::SafeStringBase<char>(GetOtherText(npcId - NPC_ID_OTHER_FIRST)), SHORT_MODEL_NAME_LENGTH)) {
            return npcId;
        }
    }
    for (u32 npcId = NPC_ID_SP_FIRST; npcId < NPC_ID_SP_FIRST + NPC_ID_SP_NUM; npcId++) {
        if (model.isEqualHead(sead::SafeStringBase<char>(GetSpText(npcId - NPC_ID_SP_FIRST)), SHORT_MODEL_NAME_LENGTH)) {
            return npcId;
        }
    }
    return NPC_ID_NOT_FOUND;
}

// 0x001B6330 (name is ours)
const char* GetCampingCarModelName(u16 npcId)
{
    if (npcId == NPC_ID_SP_LAST) {
        return g_NpcSpLastCampingCarModelName;
    }
    return GetNpcModelName(npcId);
}

// 0x001B6350 (name is ours)
bool IsValidNpcId(u16 npcId)
{
    return IsValidId(npcId);
}

// 0x001B6380 (name is ours)
u32 GetRandomScaledValue(const SvEncValue* value, f32 max, f32 min)
{
    return static_cast<f32>(value->Get()) * (GetRandomF(max - min) + min) + 0x1.fffeb0p-1f;
}

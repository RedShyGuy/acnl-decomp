#include "Sv/dSvMail.h"

#include <string.h>

#include "Item/item_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "event/event_Extern.h"
#include "netgame/dGameFunctions.h"
#include "script/dWordPtrSv.h"
#include "Other/dMailLoadAdapt.h"
#include "sead/seadIDelegate1.h"
#include "script/dPhrase.h"
#include "script/dMailPhrase.h"
#include "script/dScriptExtern.h"
#include "script/dWordFix.h"
#include "Ac/dAcNpcNml_TalkRcptExtern.h"
#include "Bs/dBsNpcMgrExtern.h"
#include "Other/dAddressBook.h"
#include "Other/dHelpers2F.h"
#include "Other/dHelpers31.h"
#include "Sv/dSvShared.h"
#include "Sv/dSvNpcDay.h"
#include "Sv/dSvNpc.h"
#include "Sv/dSvNpcRef.h"
#include "Sv/dSvNpcMove.h"
#include "Player/dPlayerWork.h"
#include "netgame/dNetGameMgr.h"
#include "time/time_Extern.h"
#include "Npc/dNpcVillager.h"
#include "time/time_Api.h"
#include "fgobj/fgobj_Extern.h"
#include "Other/dTownMailSend.h"
#include "Sv/dSvFgName.h"
#include "Sv/dSvTownTune.h"
#include "decomp.h"
#include "Ac/dAcNpcNml_TalkRcpt.h"
#include "sead/seadFixedSafeString.h"

// The functions of a letter (game code; all names are ours except the classes; the file name is from the RTTI of
// SimpleFuncDelegate).

namespace {
// (inline) the header of the current player: the one of the future letters for a receiver of the kind 6
inline void SetHeaderOfPlayer(SvMail* mail, const SvPlayer* player)
{
    if (mail->receiver.kind == 6) {
        mail->receiverNameIndent = player->letterTexts.defaultFutureLtrReceiverNameIndent;
        std::memcpy(mail->header, player->letterTexts.futureLetterHeader, sizeof(mail->header));
    } else {
        mail->receiverNameIndent = player->letterTexts.defaultLtrReceiverNameIndent;
        std::memcpy(mail->header, player->letterTexts.letterHeader, sizeof(mail->header));
    }
}

// (inline) the paper: an item of the kind 42 sets the bit 0x20, its index (0 if it is not a byte)
inline void SetPaperOf(SvMail* mail, const SvFgName& paper)
{
    if (paper.GetKind() == 42) {
        mail->letterFlag |= 0x20;
    }
    const s32 index = item::GetIndex(paper);
    mail->paperId = static_cast<u32>(index) <= 255 ? index : 0;
}
} // namespace

// 0x005CC70C (name is ours)
void SvMail::SetStatus(u32 kind)
{
    letterFlag = (letterFlag & ~7) | (kind & 7);
}

// 0x005CC724 (name is ours)
void SvMail::InitPlayerLetter(const SvFgName& paper)
{
    Clear();
    SetPaperOf(this, paper);
    stringIdOfSender = 0;
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    sender.kind = 1;
    netgame::AssignPersonalId(&sender.id, &player->playerInfo);
    letterFlag = (letterFlag & ~7) | 3;
    if (player->letterTexts.defaultFutureLtrReceiverNameIndent >= 32) {
        player->letterTexts.SetDefault();
    }
    std::memcpy(signature, player->letterTexts.letterSignature, sizeof(signature));
    SetHeaderOfPlayer(this, player);
}

// 0x005CC804 (name is ours)
void SvMail::SetReceiverNpc(s32 npcIndex)
{
    SvGardenPlus* plus = GetGardenPlus();
    void* npc = event::Func300928(plus->data.npcData.villagers.npcs, npcIndex);
    if (npc != NULL && static_cast<const SvNpcRef*>(npc)->Func302050()) {
        receiver.kind = 2;
        // (the person holds a villager reference in place of the player)
        Func6148BC(reinterpret_cast<SvNpcRef*>(&receiver.id), static_cast<const SvNpcRef*>(npc));
    }
    SvPlayer* player = SvGetCurrentPlayer();
    if (player != NULL) {
        SetHeaderOfPlayer(this, player);
    }
}

// 0x005CC894 (name is ours)
void SvMail::SetReceiverFuture()
{
    SvPlayer* player = SvGetCurrentPlayer();
    if (player == NULL) {
        return;
    }
    receiver.kind = 1;
    netgame::AssignPersonalId(&receiver.id, &player->playerInfo);
    receiver.kind = 6;
    receiverNameIndent = player->letterTexts.defaultFutureLtrReceiverNameIndent;
    std::memcpy(header, player->letterTexts.futureLetterHeader, sizeof(header));
}

// 0x005CC8F4 (name is ours)
void SvMail::SetSenderPlayer(const SvPersonalId* id)
{
    sender.Set(id, 1);
}

// 0x005CC904 (name is ours)
void SvMail::SetSenderNpc(const void* npc)
{
    sender.SetNpc(npc, 2);
}

// 0x005CC914 (name is ours)
void SvMail::SetPaper(const SvFgName& paper)
{
    SetPaperOf(this, paper);
}

// 0x005CC954 (name is ours)
void SvMail::MarkOpened()
{
    if ((letterFlag & 7) == 1) {
        letterFlag = (letterFlag & ~7) | 2;
    }
}

// (another copy of SetPaper)
// 0x005CC974 (name is ours)
void SvMail::SetPaper2(const SvFgName& paper)
{
    SetPaperOf(this, paper);
}

// 0x005CC9B4 (name is ours)
void SvMail::SetReceiverPlayer(u32 saveNo, bool keepHeader)
{
    SvPlayer* player = netgame::Func3038EC(saveNo & 0xFF);
    if (player != NULL && player->playerInfo.IsValid()) {
        receiver.Set(&player->playerInfo, 1);
    }
    if (keepHeader) {
        return;
    }
    SvPlayer* current = SvGetCurrentPlayer();
    if (current != NULL) {
        SetHeaderOfPlayer(this, current);
    }
}

// 0x005CCAF4 (name is ours)
void SvMail::FinishWriting()
{
    if ((letterFlag & 7) == 3) {
        letterFlag = (letterFlag & ~7) | 1;
    }
    if (!attachedItem.Func769190()) {
        letterFlag = (letterFlag & ~0x18) | 8;
    }
}

// 0x005CCB40 (name is ours)
void SvMailPerson::SetKindFuture()
{
    kind = 6;
}

// 0x005CCF24 (name is ours)
void SvMailPerson::Func5CCF24()
{
    switch (kind) {
    case 1:
    case 3:
        kind = 3;
        break;
    case 2:
    case 4:
        kind = 4;
        break;
    default:
        kind = 5;
        break;
    }
}

// 0x005CCF64 (name is ours)
void SvMailPerson::SetNpc(const void* npc, u8 kind)
{
    this->kind = kind;
    Func6148BC(reinterpret_cast<SvNpcRef*>(&id), static_cast<const SvNpcRef*>(npc));
}

// (an entry that falls into netgame::AssignPersonalId)
// 0x001B503C (name is ours)
void SvMailPerson::SetPlayer(const SvPersonalId* other)
{
    kind = 1;
    netgame::AssignPersonalId(&id, other);
}

// 0x005CCF6C (name is ours)
void SvMailPerson::Set(const SvPersonalId* other, u8 kind)
{
    this->kind = kind;
    netgame::AssignPersonalId(&id, other);
}

// 0x005CCF74 (name is ours)
void SvMail::Func5CCF74()
{
    letterFlag |= 0x40;
}

// 0x005CCF84 (name is ours)
script::WordPtrSv SvMail::GetBody()
{
    return script::WordPtrSv(body, 193);
}

// 0x005CCFA4 (name is ours)
void SvMail::Func5CCFA4()
{
    letterFlag &= ~0x40;
}

// 0x005CCFB4 (name is ours)
script::WordPtrSv SvMail::GetSignature()
{
    return script::WordPtrSv(signature, 33);
}

// 0x005CCFD4 (name is ours)
script::WordPtrSv SvMail::GetHeader()
{
    return script::WordPtrSv(header, 33);
}

// 0x005CCFF4
SvMail& SvMail::operator=(const SvMail& other)
{
    receiver = other.receiver;
    sender = other.sender;
    std::memcpy(header, other.header, sizeof(header));
    std::memcpy(body, other.body, sizeof(body));
    std::memcpy(signature, other.signature, sizeof(signature));
    receiverNameIndent = other.receiverNameIndent;
    paperId = other.paperId;
    letterFlag = other.letterFlag;
    stringIdOfSender = other.stringIdOfSender;
    letterType = other.letterType;
    attachedItem = other.attachedItem;
    melody = other.melody;
    return *this;
}

namespace {
// a callback of the mail loads that calls a function (the class name is from the RTTI)
class SimpleFuncDelegate : public sead::IDelegate1<script::Phrase*>
{
public:
    typedef void (*Func)(script::Phrase*);

    explicit SimpleFuncDelegate(Func func) : m_Func(func) {}
    void invoke(script::Phrase* phrase);

    Func m_Func;
};

// 0x004DC2AC slot 0x00
inline void SimpleFuncDelegate::invoke(script::Phrase* phrase)
{
    if (m_Func != NULL) {
        m_Func(phrase);
    }
}
} // namespace

// 0x005CCA48 (name is ours)
void SvMail::WriteFromPhrase(script::Phrase* phrase, const void* npc)
{
    script::WordFix<9> name;
    Func56E310(&name, npc);
    phrase->SetWord2B8(name, 0);
}

// 0x005CCB4C (name is ours)
bool SvMail::LoadNpc(const char* toFile, s32 toLabel, const char* bodyFile, s32 bodyLabel, const char* fromFile,
                     s32 fromLabel, const void* npc, const SvPersonalId* player, const SvFgName* paper,
                     sead::IDelegate1<script::Phrase*>* callback)
{
    MailLoadAdapt adapt;
    adapt.Begin();
    if (callback != NULL) {
        callback->invoke(adapt.GetPhrase());
    }
    WriteFromPhrase(adapt.GetPhrase(), npc);
    adapt.LoadNpc(this, toFile, toLabel, bodyFile, bodyLabel, fromFile, fromLabel, npc, player, paper);
    adapt.End();
    return adapt.IsDone();
}

// 0x005CCC30 (name is ours)
bool SvMail::LoadPlayer(const char* file, s32 toLabel, s32 bodyLabel, s32 fromLabel, const SvPersonalId* player,
                        const SvFgName* paper, u8 senderString, sead::IDelegate1<script::Phrase*>* callback)
{
    MailLoadAdapt adapt;
    adapt.Begin();
    if (callback != NULL) {
        callback->invoke(adapt.GetPhrase());
    }
    adapt.LoadPlayer(this, file, toLabel, bodyLabel, fromLabel, player, paper, senderString);
    adapt.End();
    return adapt.IsDone();
}

// 0x005CCCE0 (name is ours)
bool SvMail::LoadNpcRandom(const char* toFile, s32 toLabel, const char* bodyFile, s32 labelA, s32 labelB, s32 labelC,
                           const char* fromFile, s32 fromLabel, const void* npc, const SvPersonalId* player,
                           const SvFgName* paper, sead::IDelegate1<script::Phrase*>* callback)
{
    MailLoadAdapt adapt;
    adapt.Begin();
    if (callback != NULL) {
        callback->invoke(adapt.GetPhrase());
    }
    WriteFromPhrase(adapt.GetPhrase(), npc);
    adapt.LoadNpcRandom(this, toFile, toLabel, bodyFile, labelA, labelB, labelC, fromFile, fromLabel, npc, player,
                        paper);
    adapt.End();
    return adapt.IsDone();
}

// 0x005CCDC4 (name is ours)
bool SvMail::LoadPlayer(const char* file, s32 label, const SvPersonalId* player, const SvFgName* paper,
                        u8 senderString, void (*callback)(script::Phrase*))
{
    SimpleFuncDelegate delegate(callback);
    MailLoadAdapt adapt;
    adapt.Begin();
    static_cast<sead::IDelegate1<script::Phrase*>&>(delegate).invoke(adapt.GetPhrase());
    adapt.LoadPlayer(this, file, label, player, paper, senderString);
    adapt.End();
    return adapt.IsDone();
}

// 0x005CCE74 (name is ours)
bool SvMail::LoadPlayer(const char* file, s32 toLabel, s32 bodyLabel, s32 fromLabel, const SvPersonalId* player,
                        const SvFgName* paper, u8 senderString, void (*callback)(script::Phrase*))
{
    SimpleFuncDelegate delegate(callback);
    MailLoadAdapt adapt;
    adapt.Begin();
    static_cast<sead::IDelegate1<script::Phrase*>&>(delegate).invoke(adapt.GetPhrase());
    adapt.LoadPlayer(this, file, toLabel, bodyLabel, fromLabel, player, paper, senderString);
    adapt.End();
    return adapt.IsDone();
}

namespace {
// the time capsule of an index (0..7: player index * 2 + slot; others: the first)
inline svqst::TimeCapsule* CapsuleAt(SvTimeCapsuleList* capsules, u32 index)
{
    if (index < 8) {
        return &capsules->capsules[index >> 1][index & 1];
    }
    return capsules->capsules[0];
}
} // namespace

// 0x002C0468
bool AddMailboxLetter(SvMail* letters, const SvMail* mail)
{
    for (u32 i = 0; i < 10; i++) {
        if (letters[i].Func759120()) {
            letters[i] = *mail;
            return true;
        }
    }
    return false;
}

// 0x002F77EC (name is ours)
SvMail::~SvMail()
{
    // (only the members are destroyed)
}

// 0x002FF2AC (name is ours)
SvMail::SvMail()
{
    Clear();
}

// 0x002FF34C (name is ours)
void SvMail::Clear()
{
    receiver = SvMailPerson();
    sender = SvMailPerson();
    std::memset(header, 0, sizeof(header));
    std::memset(body, 0, sizeof(body));
    std::memset(signature, 0, sizeof(signature));
    receiverNameIndent = 0;
    paperId = 0;
    letterFlag = 0;
    stringIdOfSender = 0;
    letterType = 0;
    attachedItem = SvFgName::s_Empty;
    InitTownTune(reinterpret_cast<u8*>(melody.data));
}

// 0x002FF418 (name is ours)
bool SvMail::Func2FF418(u32 a, u32 b, u8* result)
{
    // (result gets the kind: 3, or 1 / 2 when the letter could not be sent)
    bool isSent = true;
    u8 kind = 3;
    switch (a) {
    case 0:
        isSent = DeliverLetter(this);
        break;
    case 1:
        if (!(isSent = DeliverLetter(this)) && !(isSent = AddLetterToPool(this))) {
            kind = 1;
        }
        break;
    case 2:
        isSent = AddLetterToPool(this);
        break;
    case 3:
        if (!(isSent = DeliverLetter(this)) && !(isSent = AddLetterToPool(this))) {
            kind = 2;
        }
        break;
    case 4: {
        SvPlayer* player = SvGetCurrentPlayer();
        if (player == NULL) {
            break;
        }
        if (Func71E954(player->letters) >= 0) {
            AddMailboxLetter(player->letters, this);
            break;
        }
        if (!(isSent = DeliverLetter(this))) {
            kind = 2;
        }
        break;
    }
    case 5:
        if (!(isSent = DeliverLetter(this))) {
            isSent = AddLetterToPool(this);
        }
        break;
    case 6:
        if (b == 1) {
            if (!(isSent = DeliverLetter(this))) {
                isSent = AddLetterToPool(this);
            }
        } else if (b == 0) {
            if (!(isSent = AddLetterToPool(this))) {
                kind = 1;
            }
        }
        break;
    case 7:
        if (!(isSent = AddLetterToPool(this))) {
            kind = 2;
        }
        break;
    case 8:
        if (!(isSent = DeliverLetter(this))) {
            kind = 2;
        }
        break;
    }
    if (result != NULL) {
        *result = kind;
    }
    return isSent;
}

// (the letter is written from a label of a file to a player on a paper with the sender string; the callback gets the
// phrase first; true: written. TODO(merge): the last parameter is a sead::IDelegate1<script::Phrase*>* (the callers
// pass 0))
// 0x00306374
bool SvMail::Func306374(const char* file, s32 label, const SvPersonalId* player, const SvFgName* paper, u32 a,
                        sead::IDelegate1<script::Phrase*>* callback)
{
    MailLoadAdapt adapt;
    adapt.Begin();
    if (callback != NULL) {
        callback->invoke(adapt.GetPhrase());
    }
    adapt.LoadPlayer(this, file, label, player, paper, a);
    adapt.End();
    return adapt.IsDone();
}

// (a letter of the villager to the player: the file "Mail_<personality>_<suffix>" of the kind (NpcLetterKind), the label
// and the present (PickVillagerGift) by the kind and the value, a paper of Func30DE0C; nothing for an unknown villager)
// 0x0030D044 (name is ours)
void SvMail::Func30D044(u16 villagerId, const SvPersonalId* player, u32 kind, SvFgName present, s32 value)
{
    SvNpc* npc = GetGardenData()->GetNpcData()->villagers.FindNpcByVillagerId(villagerId);
    const VillagerEntry* entry = event::g_UnknownA84AEC.GetEntry(villagerId);
    if (entry == NULL) {
        return;
    }
    u8 personality = entry->kinds >> 4;
    sead::FixedSafeString<32> file;
    s32 label;
    const char* const code = AcNpcNml::TalkRcpt::s_PersonalityCodes[personality];
    switch (kind) {
    case NPC_LETTER_Q03:
        file.format("Mail_%s_Q03", code);
        label = Func2FF638(3) + 12;
        if (Func2FF638(100) < 80) {
            present = PickVillagerGift(2, NULL, 0);
        } else {
            const SvNpcHomeHistory* record;
            if (npc != NULL && Func2FF638(100) < 20 && (record = Func30A1C4(npc, player)) != NULL) {
                present = PickVillagerGift(0, record, villagerId);
            } else {
                present = PickVillagerGift(1, NULL, 0);
            }
        }
        break;
    case NPC_LETTER_Q04: {
        file.format("Mail_%s_Q04", code);
        label = Func2FF638(3);
        const SvNpcHomeHistory* record;
        if (value == 0) {
            if (npc != NULL && (record = Func30A1C4(npc, player)) != NULL) {
                present = PickVillagerGift(0, record, villagerId);
            } else {
                present = PickVillagerGift(2, NULL, 0);
            }
        } else if (value == 1) {
            present = PickVillagerGift(1, NULL, 0);
        } else {
            present = PickVillagerGift(2, NULL, 0);
        }
        break;
    }
    case NPC_LETTER_Q08: {
        file.format("Mail_%s_Q08", code);
        label = value;
        const SvNpcHomeHistory* record;
        if (npc != NULL && static_cast<u32>(label) < 12 && (record = Func30A1C4(npc, player)) != NULL) {
            present = PickVillagerGift(s_Q08PresentKinds[label], record, villagerId);
        }
        if (present.IsEmpty()) {
            label = 12;
            present = PickVillagerGift(14, NULL, 0);
        }
        break;
    }
    case NPC_LETTER_Q09: {
        file.format("Mail_%s_Q09", code);
        label = value;
        const SvNpcHomeHistory* record;
        if (npc != NULL && label < 3 && (record = Func30A1C4(npc, player)) != NULL) {
            present = PickVillagerGift(0, record, villagerId);
        }
        if (present.IsEmpty()) {
            present = PickVillagerGift(14, NULL, 0);
        }
        break;
    }
    case NPC_LETTER_Q10:
        file.format("Mail_%s_Q10", code);
        label = Func2FF638(3);
        present = PickVillagerGift(1, NULL, 0);
        break;
    case NPC_LETTER_Q11: {
        file.format("Mail_%s_Q11", code);
        label = Func2FF638(3);
        const SvNpcHomeHistory* record;
        if (value == 0) {
            if (npc != NULL && (record = Func30A1C4(npc, player)) != NULL) {
                present = PickVillagerGift(0, record, villagerId);
            } else {
                present = PickVillagerGift(1, NULL, 0);
            }
        } else if (value == 1) {
            present = PickVillagerGift(1, NULL, 0);
        } else {
            present = PickVillagerGift(2, NULL, 0);
        }
        break;
    }
    case NPC_LETTER_NPC_BDAY: {
        file.format("Mail_%s_Npcbday", code);
        const SvNpcHomeHistory* record;
        if (npc != NULL && value == 0 && (record = Func30A1C4(npc, player)) != NULL) {
            present = PickVillagerGift(0, record, villagerId);
            label = Func2FF638(3) + 3;
        } else {
            present = PickVillagerGift(2, NULL, 0);
            label = Func2FF638(3) + 6;
        }
        break;
    }
    case NPC_LETTER_PC_BDAY:
        file.format("Mail_%s_Pcbday", code);
        label = static_cast<u32>(value) > 2 ? 2 : value;
        if (present.IsEmpty()) {
            if (value == 0) {
                switch (Func2FF638(4)) {
                case 0:
                    present = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_BIRTHDAY_TABLE));
                    break;
                case 1:
                    present = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_BIRTHDAY_CANDLES));
                    break;
                case 2:
                    present = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_BIRTHDAY_HAT));
                    break;
                default:
                    present = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_BIRTHDAY_SIGN));
                    break;
                }
            } else if (value == 1) {
                present = SvFgName(static_cast<SvFgName::ID>(SvFgName::NAME_BIRTHDAY_CAKE));
            } else {
                present = PickVillagerGift(1, NULL, 0);
            }
        }
        break;
    case NPC_LETTER_MOVE:
        file.format("Mail_%s_Move", code);
        if (!present.IsEmpty()) {
            label = Func2FF638(3) + 3;
        } else {
            label = Func2FF638(3);
        }
        break;
    case NPC_LETTER_VALENTINE:
        file.format("Mail_%s_Valentine", code);
        label = value;
        break;
    default:
        return;
    }

    SvFgName paper = Func30DE0C(personality);
    SvNpcRef sender;
    if (npc != NULL) {
        Func6148BC(&sender, &npc->npc);
    } else {
        sender.SetNpcRef(&villagerId, &personality, &GetGardenPlus()->data.townData.townData1);
    }
    Func30DFEC(file.getCString(), label + 1, &sender, player, &paper, NULL);
    if (!present.IsEmpty()) {
        Func769154(present, 1);
        if (kind != NPC_LETTER_PC_BDAY && npc != NULL) {
            Func112730(npc, &present);
        }
    }
}

// 0x0030DFEC (name is ours)
bool SvMail::Func30DFEC(const char* file, s32 label, const void* npc, const SvPersonalId* player, const SvFgName* paper, sead::IDelegate1<script::Phrase*>* callback)
{
    MailLoadAdapt adapt;
    adapt.Begin();
    if (callback != NULL) {
        callback->invoke(adapt.GetPhrase());
    }
    WriteFromPhrase(adapt.GetPhrase(), npc);
    adapt.LoadNpc(this, file, label, npc, player, paper);
    adapt.End();
    return adapt.IsDone();
}

// 0x00311B8C (name is ours)
const SvFgName* SvMail::Func311B8C() const
{
    return &attachedItem;
}

// 0x00311C40 (name is ours)
const SvPersonalId* SvMail::Func311C40() const
{
    u8 kind = sender.kind;
    if (kind == 1 || kind == 3 || kind == 6) {
        return &sender.id;
    }
    return NULL;
}

// 0x005BBEFC (name is ours)
void SvMail::Func5BBEFC()
{
    if (letterType & 0x20) {
        return;
    }
    SvNpcData* npcData = GetGardenData()->GetNpcData();
    SvTimeCapsuleList* capsules = &npcData->villagers.unk_0x17448;
    svqst::TimeCapsule* capsule = CapsuleAt(capsules, letterType & 7);
    if (!(letterType & 8) || !(letterType & 0x20)) {
        u8 state = capsule->unk_0x9;
        if (state < 3 || state >= 9) {
            return;
        }
        if (state < 4) {
            nn::fnd::DateTimeParameters date = time::SvTimeToParameters(&capsule->time);
            event::AddDays(&date, capsule->days);
            if (!event::IsNotBefore(*time::GetCurrentDate(), date)) {
                return;
            }
        }
    }
    s32 owner = -1;
    for (s32 i = 0; i < 4; i++) {
        if (&capsules->capsules[i][0] == capsule || &capsules->capsules[i][1] == capsule) {
            owner = i;
            break;
        }
    }
    if (GetGardenPlus()->data.players.GetIndex(PlayerGetOwnSvPlayer()) == static_cast<u32>(owner)) {
        SvNpc* npc = FindNpc(npcData->villagers.npcs, &capsule->npc);
        if (npc != NULL) {
            npc->Func112FB0(-4, NULL, 1);
        }
    }
    capsule->Func5BAB68();
}

// 0x005BC13C
SvFgName SvMail::GetTimeCapsuleItem() const
{
    SvFgName item(static_cast<SvFgName::ID>(SvFgName::NAME_TIME_CAPSULE));
    item.Func6BB828(letterType & 7);
    return item;
}

// (the first of the 10 letters for which Func759120 holds; -1: none)
// 0x002C05F8 (name is ours)
// 0x0071E994 (copy)
SvMail* GetMailboxLetter(SvMail* letters, u32 index)
{
    if (index < 10) {
        return &letters[index];
    }
    return letters;
}

// 0x002C0608 (name is ours)
void ClearMailboxLetter(SvMail* letters, u32 index)
{
    letters[index].Clear();
}

// 0x0071E954
s32 Func71E954(const SvMail* letters)
{
    for (u32 i = 0; i < 10; i++) {
        if (letters[i].Func759120()) {
            return i;
        }
    }
    return -1;
}

// 0x00759120
bool SvMail::Func759120() const
{
    return (letterFlag & 7) == 0;
}

// (the attached item and its appearance (bits 3..4 of letterFlag) are set; the original falls through into Func769190
// with the item: true when the item is wrapped)
// 0x00769154
bool SvMail::Func769154(const SvFgName& item, u32 value)
{
    attachedItem = item;
    letterFlag = (letterFlag & ~0x18) | ((value << 3) & 0x18);
    return item.Func769190();
}

// 0x00759DF0 (name is ours)
u32 SvMail::GetStatus() const
{
    return letterFlag & 7;
}

// (falls through into SvFgName::Func6BC820 with the attached item)
// 0x006BC774 (name is ours)
void Func6BC774(SvMail* mail, const SvTownId* town, SvPersonalId* player, u32 b)
{
    SvMailPerson* receiver = NULL;
    SvMailPerson* sender = NULL;
    const u8 receiverKind = mail->receiver.kind;
    const u8 senderKind = mail->sender.kind;
    if (receiverKind == 1 || receiverKind == 3 || receiverKind == 6) {
        receiver = &mail->receiver;
    }
    if (senderKind == 1 || senderKind == 3 || senderKind == 6) {
        sender = &mail->sender;
    }
    if (receiver != NULL && IsSamePlayer(&receiver->id.playerData, &player->playerData)) {
        AssignPersonalIdTown(&receiver->id, town);
    }
    if (sender != NULL && IsSamePlayer(&sender->id.playerData, &player->playerData)) {
        AssignPersonalIdTown(&sender->id, town);
    }
    mail->attachedItem.Func6BC820(b);
}

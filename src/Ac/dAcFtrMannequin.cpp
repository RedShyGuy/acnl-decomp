#include "Ac/dAcFtrMannequin.h"

#include "Bank/bank_Extern.h"
#include "Bs/dBsMenuItemExtern.h"
#include "netgame/netgame_Api.h"
#include "oml/framework/dProcess.h"
#include "Other/dOrderList.h"
#include "Sound/dSoundLabel.h"
#include "stage/stage_Api.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"
#include "Sv/dSvPlayer.h"
#include "Sv/dSvTown.h"

// The functions of AcFtrMannequin in the main program (the class itself is in ModuleFtr, see the header).

// 0x009855B8
AcFtrMannequin* AcFtrMannequin::s_Mannequins[MANNEQUIN_NUM];

// 0x0024F530
SvMannequin* AcFtrMannequin::GetMannequin(u32 index)
{
    if (stage::GetCurrent() == stage::NAME_DEPARTMENT_STORE_3F) {
        SvTownShops& shops = GetGardenPlus()->data.townData.shops;
        return index == 0 ? &shops.gracieMannequins[0] : &shops.gracieMannequins[1];
    }
    SvPlayer* player = Func6FB8CC();
    if (player == NULL) {
        player = SvGetCurrentPlayer();
    }
    return Func71CDDC(player->mannequins, index);
}

// 0x0024F58C
void AcFtrMannequin::OnDressed(u32 index)
{
    if (s_Mannequins[index] != NULL) {
        s_Mannequins[index]->ReloadOutfit();
        s_Mannequins[index]->SendOutfit();
        s_Mannequins[index]->StartSound(SE_OBJ_MANNEQUIN_ON);
    }
}

// 0x0024F5CC
void AcFtrMannequin::RemoveDesign(u32 saveNo, u32 index, bool isReload)
{
    SvPlayer* player = SvGetPlayer(static_cast<PlayerSaveNumber>(saveNo));
    for (u32 i = 0; i < MANNEQUIN_NUM; i++) {
        SvMannequin* mannequin = Func2A775C(player->mannequins, i);
        bool isChanged = false;
        if (Func76BA5C(mannequin->GetHat()) && mannequin->GetHat()->Func76CAE0() == index) {
            mannequin->hat = SvFgName::s_Empty;
            isChanged = true;
        }
        if (Func76BA5C(mannequin->GetTops()) && mannequin->GetTops()->Func76CAE0() == index) {
            mannequin->topWear = SvFgName::s_Empty;
            isChanged = true;
        }
        if ((isReload & isChanged) && s_Mannequins[i] != NULL) {
            s_Mannequins[i]->ReloadDesignParts();
        }
    }
}

// 0x0024F6C4 slot 0xC4
bool AcFtrMannequin::OnEndFinalize()
{
    s_Mannequins[GetIndex()] = NULL;
    m_Socks.Finalize();
    m_Tops.Finalize();
    m_Hat.Finalize();
    m_HatSkeletal.Finalize();
    m_Accessory.Finalize();
    m_Shoes.Finalize();
    m_Bottom.Finalize();
    return true;
}

// 0x0024F734 slot 0xB0
bool AcFtrMannequin::OnModelBuilt()
{
    m_Socks.Setup();
    m_Tops.Setup();
    m_Hat.Setup();
    m_HatSkeletal.Setup();
    m_Accessory.Setup();
    m_Shoes.Setup();
    m_Bottom.Setup();
    s_Mannequins[GetIndex()] = this;
    return true;
}

// 0x0024F7A4
void AcFtrMannequin::OnOutfitChanged(const AcPlayer* player, u32 index)
{
    (void)player;
    OnOutfitChanged(index, false);
}

// 0x0024F7B0
void AcFtrMannequin::OnOutfitChanged(u32 index, bool isRemote)
{
    if (s_Mannequins[index] != NULL) {
        s_Mannequins[index]->ReloadOutfit();
        if (isRemote) {
            s_Mannequins[index]->StartSound(SE_OBJ_MANNEQUIN_CHANGE_REMOTE);
        }
    }
}

// 0x0029C560 (name is ours)
void AcFtrMannequin::ReceiveOutfit(const OutfitPacket* packet)
{
    SvPlayer* player = netgame::IsMultiplePlayer() ? SvGetNetPlayer(netgame::PLAYER_NO_HOST) : SvGetCurrentPlayer();
    SvMannequin* mannequin = Func2A775C(player->mannequins, packet->index);
    mannequin->hat = packet->hat;
    mannequin->accessory = packet->accessory;
    mannequin->topWear = packet->tops;
    mannequin->bottomWear = packet->bottom;
    mannequin->socks = packet->socks;
    mannequin->shoes = packet->shoes;
    OnOutfitChanged(packet->index, true);
}

// 0x0029C618 (name is ours)
void AcFtrMannequin::OutfitPacket::Set(u32 index)
{
    this->index = index;
    const SvMannequin* mannequin = GetMannequin(index);
    hat = *mannequin->GetHat();
    accessory = *mannequin->GetAccessory();
    tops = *mannequin->GetTops();
    bottom = *mannequin->GetBottom();
    socks = *mannequin->GetSocks();
    shoes = *mannequin->GetShoes();
}

// 0x007EE310
template oml::framework::Process* oml::framework::Process::Create<AcFtrMannequin>();

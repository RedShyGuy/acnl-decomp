#include "Npc/dNpcBankTables.h"

#include "Bs/dBsNpcMgr.h"
#include "stage/stage_Api.h"

template <>
bool BankTable<HumanResTextureAnimBank, 10u>::FinalizeBanks()
{
    return FinalizeBanksImpl();
}

template <>
bool BankTable<NpcTopsBank, 10u>::FinalizeBanks()
{
    return FinalizeBanksImpl();
}

template <>
bool BankTable<ToolBank, 10u>::FinalizeBanks()
{
    return FinalizeBanksImpl();
}

// 0x001CD0D0
NpcBankTablesBase::NpcBankTablesBase() : m_Num(0)
{
}

// 0x001CC764 (name is ours)
bool NpcBankTablesBase::Create(sead::Heap* heap, u32 num, u32 topsNum, u32 toolNum, u32 accessoryNum,
                               const sead::SafeStringBase<char>& name)
{
    m_ToolName.format("%sTool", name.getCString());
    m_TopsName.format("%sTops", name.getCString());
    m_AccessoryName.format("%sAcc", name.getCString());
    m_EyeTextureAnimName.format("%sEyeTex", name.getCString());
    m_MouthTextureAnimName.format("%sMouthTex", name.getCString());
    bool isAll = true;
    if (toolNum != 0) {
        isAll = m_Tool.Initialize(heap, toolNum, m_ToolName.getCString());
    }
    if (topsNum != 0) {
        isAll &= m_Tops.Initialize(heap, topsNum, m_TopsName.getCString());
    }
    isAll &= m_EyeTextureAnim.Initialize(heap, num, m_EyeTextureAnimName.getCString());
    isAll &= m_MouthTextureAnim.Initialize(heap, num, m_MouthTextureAnimName.getCString());
    if (accessoryNum != 0) {
        isAll &= m_Accessory.Initialize(heap, accessoryNum, m_AccessoryName.getCString());
    }
    m_Num = num;
    return isAll;
}

// 0x0060F254 (name is ours)
bool NpcNmlBankTables::Create(sead::Heap* heap, u32 num)
{
    bool isAll = true;
    u32 toolNum = 0;
    if (stage::IsKind(stage::KIND_OUTDOOR, stage::GetCurrent()) || BsNpcMgr::s_State.unk16 ||
        stage::GetCurrent() == stage::NAME_MINI_GAME_0) {
        toolNum = num;
        BsNpcMgr::s_State.unk16 = false;
    }
    sead::SafeStringBase<char> name("Npc");
    m_ModelName.format("%sBody", name.getCString());
    isAll &= m_Model.Initialize(heap, num, m_ModelName.getCString());
    isAll &= NpcBankTablesBase::Create(heap, num, num, toolNum, num, name);
    return isAll;
}

// 0x006EF178 (name is ours)
bool NpcSpBankTables::Create(sead::Heap* heap, u32 num)
{
    bool isAll = true;
    u32 topsNum = 0;
    u32 toolNum = 0;
    u32 accessoryNum = 0;
    if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent())) {
        topsNum = 2;
    } else if (stage::IsKind(stage::KIND_TOUR, stage::GetCurrent()) || stage::GetCurrent() == stage::NAME_PLAYER_SELECT ||
               stage::IsKind(stage::KIND_CLUB, stage::GetCurrent()) || stage::GetCurrent() == stage::NAME_CAFE_ARBEIT ||
               stage::IsKind(stage::KIND_PLAYER_HOUSE, stage::GetCurrent())) {
        topsNum = 1;
    } else if (stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        topsNum = num;
    }
    if (stage::IsKind(stage::KIND_MINI_GAME, stage::GetCurrent())) {
        toolNum = num;
        topsNum = num;
        accessoryNum = num;
    } else if (stage::IsKind(stage::KIND_VILLAGE, stage::GetCurrent()) && BsNpcMgr::s_State.unk0B) {
        toolNum = 2;
    } else if (stage::IsKind(stage::KIND_AUTO_CAMP, stage::GetCurrent())) {
        toolNum = 1;
    }
    sead::SafeStringBase<char> name("NpcSp");
    m_ModelName.format("%sBody", name.getCString());
    isAll &= m_Model.Initialize(heap, num, m_ModelName.getCString());
    isAll &= NpcBankTablesBase::Create(heap, num, topsNum, toolNum, accessoryNum, name);
    return isAll;
}

// 0x001CCFB8
bool NpcBankTablesBase::Finalize()
{
    bool isAll = m_Accessory.FinalizeBanks();
    isAll &= m_MouthTextureAnim.FinalizeBanks();
    isAll &= m_EyeTextureAnim.FinalizeBanks();
    isAll &= m_Tops.FinalizeBanks();
    if (m_Tool.m_Size != 0) {
        isAll &= m_Tool.FinalizeBanks();
    }
    m_Num = 0;
    return isAll;
}

template <typename TModelBank>
NpcBankTables<TModelBank>::NpcBankTables()
{
}

template <typename TModelBank>
NpcBankTables<TModelBank>::~NpcBankTables()
{
    // (only the members are destroyed)
}

// 0x007CB6E0
template NpcBankTables<Bank<89600u, 1u, false, BankVramConfig<0u, 0u, 0u, 0u, false> > >::NpcBankTables();
// 0x007CB72C
template NpcBankTables<Bank<89600u, 1u, false, BankVramConfig<0u, 0u, 0u, 0u, false> > >::~NpcBankTables();
// 0x007CB650
template NpcBankTables<Bank<100096u, 1u, false, BankVramConfig<0u, 0u, 0u, 0u, false> > >::NpcBankTables();
// 0x007CB69C
template NpcBankTables<Bank<100096u, 1u, false, BankVramConfig<0u, 0u, 0u, 0u, false> > >::~NpcBankTables();

// the Thumb part of the file
#pragma thumb

// (Thumb: the constructors that BsNpcMgr calls for its tables)
// 0x00116F44
NpcNmlBankTables::NpcNmlBankTables()
{
}

// 0x00118A74
NpcSpBankTables::NpcSpBankTables()
{
}

#pragma arm

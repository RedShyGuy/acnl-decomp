#include "Other/dMapIcon.h"

#include <cstdio>

#include "demo/demo_Api.h"
#include "nw/lyt/lyt_Pane.h"
#include "stage/stage_Api.h"
#include "ssys/ma/lyt/dArcResAccReader.h"
#include "ssys/ma/lyt/dLayoutMgr.h"
#include "Sv/dSvApi.h"
#include "Sv/dSvGardenPlus.h"

namespace {
// the command cache size of the layout
const u32 CMD_CACHE_SIZE = 0x1000;
// the location adjust scale of the icons of the upper screen
const f32 UPPER_SCREEN_SCALE_X = 0.8f;
// the icon types that face the ocean
const u8 TYPE_OCEAN_A = 13;
const u8 TYPE_OCEAN_B = 14;
// SvTownDataUnk5C::oceanSide: the ocean is on the right
const u8 OCEAN_RIGHT = 1;
} // namespace

// 0x00954400
u8 MapIcon::s_FirstTypes[LAYOUT_KIND_NUM] = {0, 15, 22};

// 0x00954430
const char* MapIcon::s_LayoutNames[LAYOUT_KIND_NUM] = {"map_icon_00", "map_icon_exb_00", "map_icon_01"};

// 0x0095443C
const char* MapIcon::s_BoundingNames[TYPE_NUM] = {
    "B_mpi", "B_mpi", "B_mpi", "B_mpi", "B_mpi", "B_mpi", "B_mpi", "B_mpi", "B_mpi", "B_mpi", NULL,    "B_mpi", "B_mpi",
    "B_mpi", "B_mpi", "B_mpi", "B_mpi", "B_mpi", "B_mpi", "B_mpi", "B_mpi", "B_mpi", NULL,    NULL,    NULL,    NULL,
    NULL,    NULL,    NULL,    NULL,    NULL,    NULL,    NULL,    NULL,    NULL,    NULL,    NULL,    NULL,
};

// 0x009544D4
const char* MapIcon::s_GroupNames[TYPE_NUM] = {
    "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00",
    "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00",
    "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00", NULL,       NULL,
    NULL,       NULL,       NULL,       "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00",
    "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00", "G_mpi_00",
};

// 0x0060E8E4 (name is ours)
void MapIcon::GetPosition(nn::math::VEC3* pos) const
{
    *pos = m_pIconPane->m_Translate;
}

// 0x0060E8F8 (name is ours)
void MapIcon::SetPosition(const nn::math::VEC3& pos)
{
    m_pIconPane->SetTranslate(pos);
}

// 0x0060E908 (name is ours)
void MapIcon::SetType(u8 type)
{
    nw::lyt::Group* kindGroup = m_Layout.FindGroup("G_mpi_00");
    if (m_Kind >= LAYOUT_KIND_NUM) {
        m_Frame = 0;
    } else {
        m_Frame = type - s_FirstTypes[m_Kind];
    }
    m_Layout.BindAnimation(&m_KindAnim, kindGroup, false);
    m_KindAnim.SetFrame(static_cast<f32>(m_Frame));
    m_pIconPane->m_Flag = (m_pIconPane->m_Flag & ~nw::lyt::Pane::FLAG_VISIBLE) | nw::lyt::Pane::FLAG_VISIBLE;
    static_cast<ssys::ma::lyt::Base2D&>(m_Layout).Animate();
    if (s_BoundingNames[type] == NULL) {
        m_pBoundingPane = NULL;
    } else {
        m_pBoundingPane = m_Layout.FindPane(s_BoundingNames[type]);
    }
    nw::lyt::Pane* iconPane = m_Layout.FindPane("N_mpi_00");
    f32 scaleX = 1.0f;
    if ((type == TYPE_OCEAN_A || type == TYPE_OCEAN_B) &&
        GetGardenPlus()->data.townData.unk_0x5C.oceanSide != OCEAN_RIGHT) {
        scaleX = -1.0f;
    }
    iconPane->SetScale(nn::math::VEC2(scaleX, 1.0f));
    m_pGroup = NULL;
    if (s_GroupNames[type] != NULL) {
        m_pGroup = m_Layout.FindGroup(s_GroupNames[type]);
    }
    m_Layout.BindAnimation(&m_PositionAnim, m_Layout.FindGroup("G_mpi_00"), false);
    m_PositionAnim.SetFrame(static_cast<f32>(m_Frame));
    static_cast<ssys::ma::lyt::Base2D&>(m_Layout).Animate();
    m_Layout.UnbindAnimation(&m_KindAnim, kindGroup, false);
    m_Layout.UnbindAnimation(&m_PositionAnim, m_Layout.FindGroup("G_mpi_00"), false);
}

// 0x0060EAE4 (name is ours)
void MapIcon::SetSize(f32 frame)
{
    m_Layout.BindAnimation(&m_SizeAnim, m_Layout.FindGroup("G_mpi_00"), false);
    m_SizeAnim.SetFrame(frame);
    static_cast<ssys::ma::lyt::Base2D&>(m_Layout).Animate();
    m_Layout.UnbindAnimation(&m_SizeAnim, m_Layout.FindGroup("G_mpi_00"), false);
}

// 0x0060EB6C (name is ours)
void MapIcon::StartLoop()
{
    m_Layout.BindAnimation(&m_LoopAnim, m_pGroup, false);
    m_LoopAnim.SetFrame(0.0f);
    m_IsLoop = 1;
}

// 0x0060EBA4 (name is ours)
void MapIcon::StopLoop()
{
    m_LoopAnim.SetFrame(m_LoopAnim.GetFrameCount() - 1.0f);
    static_cast<ssys::ma::lyt::Base2D&>(m_Layout).Animate();
    m_Layout.UnbindAnimation(&m_LoopAnim, m_pGroup, false);
    m_IsDecided = 0;
    m_IsLoop = 0;
}

// 0x0060EBF8 (name is ours)
void MapIcon::UpdateFlip(u8 type)
{
    nw::lyt::Pane* iconPane = m_Layout.FindPane("N_mpi_00");
    f32 scaleX = 1.0f;
    if ((type == TYPE_OCEAN_A || type == TYPE_OCEAN_B) &&
        GetGardenPlus()->data.townData.unk_0x5C.oceanSide != OCEAN_RIGHT) {
        scaleX = -1.0f;
    }
    iconPane->SetScale(nn::math::VEC2(scaleX, 1.0f));
}

// 0x0060EC68 slot 0x0C
void MapIcon::Animate()
{
    if (m_IsLoop == 1) {
        m_LoopAnim.IncreaseFrame();
    }
    m_Layout.Animate();
}

// 0x0060EC8C slot 0x18
void MapIcon::Setup(ssys::ma::lyt::ArcResAccReader* reader, u8 kind, u8 isUpperScreen)
{
    char name[64];
    m_Kind = kind < LAYOUT_KIND_NUM ? kind : 0;
    m_Layout.m_pArcReader = reader;
    m_IsUpperScreen = isUpperScreen;
    if (isUpperScreen == 1) {
        m_Layout.m_DrawInfo.m_LocationAdjustScale = nn::math::VEC2(UPPER_SCREEN_SCALE_X, 1.0f);
        m_Layout.m_DrawInfo.m_Flag.isLocationAdjust = true;
    }
    std::sprintf(name, "%s.bclyt", s_LayoutNames[m_Kind]);
    static_cast<ssys::ma::lyt::Base2D&>(m_Layout).Build(name, NULL, CMD_CACHE_SIZE);
    std::sprintf(name, "%s_kind.bclan", s_LayoutNames[m_Kind]);
    m_KindAnim.Initialize(name, reader);
    std::sprintf(name, "%s_loop.bclan", s_LayoutNames[m_Kind]);
    m_LoopAnim.Initialize(name, reader);
    if (m_Kind != LAYOUT_ICON_01) {
        std::sprintf(name, "%s_touch.bclan", s_LayoutNames[m_Kind]);
        m_TouchAnim.Initialize(name, reader);
        std::sprintf(name, "%s_touch_ok.bclan", s_LayoutNames[m_Kind]);
        m_TouchOkAnim.Initialize(name, reader);
        std::sprintf(name, "%s_select.bclan", s_LayoutNames[m_Kind]);
        m_SelectAnim.Initialize(name, reader);
        std::sprintf(name, "%s_select_ok.bclan", s_LayoutNames[m_Kind]);
        m_SelectOkAnim.Initialize(name, reader);
        if (m_Kind == LAYOUT_EXB) {
            std::sprintf(name, "%s_size.bclan", s_LayoutNames[LAYOUT_EXB]);
            m_SizeAnim.Initialize(name, reader);
        }
    }
    std::sprintf(name, "%s_pos.bclan", s_LayoutNames[m_Kind]);
    m_PositionAnim.Initialize(name, reader);
    nw::lyt::Pane* root = m_Layout.GetRootPane();
    root->m_Flag = (root->m_Flag & ~nw::lyt::Pane::FLAG_INFLUENCED_ALPHA) | nw::lyt::Pane::FLAG_INFLUENCED_ALPHA;
    m_pAllPane = root;
    if (root != NULL) {
        root->m_Flag &= ~nw::lyt::Pane::FLAG_VISIBLE;
    }
    m_pIconPane = m_Layout.FindPane("N_All");
    m_pIconPane->m_Flag &= ~nw::lyt::Pane::FLAG_VISIBLE;
    m_IsSoundEnabled = 1;
    m_TouchSe = SE_SYS_MAP_ICON_ACTIVE;
    m_DecideSe = SE_SYS_MAP_ICON_SELECTED;
}

// 0x0060EF54 slot 0x10
void MapIcon::Draw()
{
    if (m_IsUpperScreen == 1) {
        ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, false);
        return;
    }
    ssys::ma::lyt::LayoutMgr::Get()->Register(&m_Layout, true);
}

// 0x0060EF94 slot 0x14
void MapIcon::Update()
{
    if ((!demo::CheckOrder(demo::REVOKED_PLAYER_CONTROL, false) &&
         !stage::IsKind(stage::KIND_SCREEN, stage::GetCurrent())) ||
        stage::GetCurrent() == stage::NAME_AMIIBO_CAMERA) {
        if (!m_IsUpperScreen && m_Kind != LAYOUT_ICON_01) {
            IconBase::Update();
        }
    }
    if (m_IsLoop == 1) {
        if (!m_LoopAnim.m_IsBound) {
            m_Layout.BindAnimation(&m_LoopAnim, m_pGroup, false);
            m_LoopAnim.SetFrame(0.0f);
            m_IsLoop = 1;
        }
    } else if (m_LoopAnim.m_IsBound) {
        m_LoopAnim.SetFrame(m_LoopAnim.GetFrameCount() - 1.0f);
        static_cast<ssys::ma::lyt::Base2D&>(m_Layout).Animate();
        m_Layout.UnbindAnimation(&m_LoopAnim, m_pGroup, false);
        m_IsDecided = 0;
        m_IsLoop = 0;
    }
}

// 0x0060F098 (name after the RTTI)
MapIcon::MapIcon()
    : m_Frame(0), m_IsVillager(0), m_Kind(0), m_IsLoop(0), m_IsUpperScreen(0), m_pIconPane(NULL)
{
}

// 0x0060F1DC slot 0x00
// 0x0060F160 (deleting dtor)
MapIcon::~MapIcon()
{
    // (only the members are destroyed)
}

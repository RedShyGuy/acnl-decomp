#include "field/dJmpBlock.h"

#include "nn/nstd/nstd_String.h"

// 0x0060DBA0 (name is ours)
void JmpUnit::SetAttribute(FieldAttribute attribute)
{
    m_Attribute = attribute;
}

// 0x0060DCE4
// 0x0060DD60 (copy)
JmpUnit& JmpUnit::operator=(const JmpUnit& other)
{
    m_Heights[SIDE_NORTH] = other.m_Heights[SIDE_NORTH];
    m_Heights[SIDE_WEST] = other.m_Heights[SIDE_WEST];
    m_Heights[SIDE_SOUTH] = other.m_Heights[SIDE_SOUTH];
    m_Heights[SIDE_EAST] = other.m_Heights[SIDE_EAST];
    m_Attribute = other.m_Attribute;
    m_Flags = other.m_Flags;
    return *this;
}

// 0x0075E8A4
bool JmpUnit::IsFlat() const
{
    return (m_Flags & FLAG_FLAT) >> 6;
}

// 0x0075E844
s32 JmpUnit::GetHeightNorth() const
{
    return (m_Heights[SIDE_NORTH] & 0x1F) << 3;
}

// 0x0075E874
s32 JmpUnit::GetHeightEast() const
{
    return (m_Heights[SIDE_EAST] & 0x1F) << 3;
}

// 0x0075E864
s32 JmpUnit::GetHeightWest() const
{
    return (m_Heights[SIDE_WEST] & 0x1F) << 3;
}

// 0x0075E854
s32 JmpUnit::GetHeightSouth() const
{
    return (m_Heights[SIDE_SOUTH] & 0x1F) << 3;
}

// 0x0060DC04
void JmpUnit::AddHeight(s32 height)
{
    m_Heights[SIDE_NORTH] = AddCornerHeights(m_Heights[SIDE_NORTH], height);
    m_Heights[SIDE_WEST] = AddCornerHeights(m_Heights[SIDE_WEST], height);
    m_Heights[SIDE_SOUTH] = AddCornerHeights(m_Heights[SIDE_SOUTH], height);
    m_Heights[SIDE_EAST] = AddCornerHeights(m_Heights[SIDE_EAST], height);
}

// 0x0060DD38
JmpUnit::~JmpUnit()
{
    // empty (in the original too)
}

// 0x0075E644
FieldAttribute JmpUnit::GetAttribute() const
{
    return m_Attribute;
}

// 0x0075E838
u8 JmpUnit::GetKind() const
{
    return m_Flags & FLAG_KIND_MASK;
}

// 0x0075E8D4
bool JmpUnit::IsUnknownFlag80() const
{
    return (m_Flags & FLAG_UNKNOWN_80) >> 7;
}

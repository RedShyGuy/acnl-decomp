#include "field/dFieldRect.h"

// 0x0052F798
Vector2i::~Vector2i()
{
    // empty (in the original too)
}

// 0x0052F720 (name is ours)
const Vector2i& Vector2i::Zero()
{
    // 0x00953BA4 (guard 0x00953BA0)
    static Vector2i s_Zero(0, 0);
    return s_Zero;
}

// 0x0052F76C
Vector2i::Vector2i(const Vector2i& other) : x(other.x), y(other.y)
{
}

// 0x0052F788
Vector2i::Vector2i() : x(0), y(0)
{
}

// 0x0052F7D4
FieldRect::iterator::iterator() : m_pRect(NULL), m_pEnd(NULL), m_Position(0, 0)
{
}

// 0x0052F7EC
FieldRect::iterator::~iterator()
{
    // empty (in the original too)
}

// 0x0052F7F0 | libgarden [tier A]
FieldRect::iterator& FieldRect::iterator::operator++()
{
    if (m_pRect != NULL && m_pEnd != NULL) {
        if (m_pEnd->x > m_Position.x) {
            m_Position.x++;
        } else {
            m_Position.x = m_pRect->min.x;
            m_Position.y++;
        }
    }
    return *this;
}

// 0x0052F858 (name is ours)
void FieldRect::Include(const Vector2i& pos)
{
    min.x = min.x < pos.x ? min.x : pos.x;
    min.y = min.y < pos.y ? min.y : pos.y;
    max.x = max.x > pos.x ? max.x : pos.x;
    max.y = max.y > pos.y ? max.y : pos.y;
}

// 0x0052F8AC
FieldRect::FieldRect(const Vector2i& min_, const Vector2i& max_) : min(min_.x, min_.y), max(max_.x, max_.y)
{
}

// 0x0052F8D0
FieldRect::FieldRect(const FieldRect& other) : min(other.min.x, other.min.y), max(other.max.x, other.max.y)
{
}

// 0x00748EA4 | libgarden [tier A]
bool operator!=(const FieldRect::iterator& left, const FieldRect::iterator& right)
{
    bool isEqual = false;
    if (left.m_pRect != NULL && left.m_pEnd != NULL && right.m_pRect != NULL && right.m_pEnd != NULL &&
        right.m_Position.x == left.m_Position.x && right.m_Position.y == left.m_Position.y) {
        isEqual = true;
    }
    return !isEqual;
}

// 0x00748EFC
Vector2i& FieldRect::iterator::operator*()
{
    return m_Position;
}

// 0x00748F04 | libgarden [tier A]
FieldRect::iterator FieldRect::end() const
{
    // one past the maximum
    iterator it(this, &max);
    it.m_Position.x = max.x;
    it.m_Position.y = max.y;
    if (it.m_pEnd != NULL) {
        if (it.m_pEnd->x > it.m_Position.x) {
            it.m_Position.x++;
        } else {
            it.m_Position.x = min.x;
            it.m_Position.y++;
        }
    }
    return it;
}

// 0x00748F3C | libgarden [tier A]
FieldRect::iterator FieldRect::begin() const
{
    iterator it(this, &max);
    it.m_Position.x = min.x;
    it.m_Position.y = min.y;
    return it;
}

// 0x00748F88
bool FieldRect::Contains(const Vector2i& pos) const
{
    if (min.x <= pos.x && pos.x <= max.x && min.y <= pos.y && pos.y <= max.y) {
        return true;
    }
    return false;
}

// 0x00748F64
const Vector2i& FieldRect::iterator::operator*() const
{
    return m_Position;
}

// 0x00748F74
s32 FieldRect::GetWidth() const
{
    return (max.x - min.x) + 1;
}

// 0x0052F8F4
FieldRect::FieldRect() : min(0, 0), max(0, 0)
{
}

// 0x0052F954
FieldRect& FieldRect::operator+=(const Vector2i& offset)
{
    min.x += offset.x;
    min.y += offset.y;
    max.x += offset.x;
    max.y += offset.y;
    return *this;
}

// 0x00748FC8
s32 FieldRect::GetHeight() const
{
    return (max.y - min.y) + 1;
}

// 0x0052F834
void FieldRect::Set(const Vector2i& min_, const Vector2i& max_)
{
    min.x = min_.x;
    min.y = min_.y;
    max.x = max_.x;
    max.y = max_.y;
}

// 0x00749024
FieldRect operator+(const FieldRect& rect, const Vector2i& offset)
{
    FieldRect result;
    result.min.x = rect.min.x + offset.x;
    result.min.y = rect.min.y + offset.y;
    result.max.x = rect.max.x + offset.x;
    result.max.y = rect.max.y + offset.y;
    return result;
}

// 0x0052F79C
Vector2i& Vector2i::operator=(const Vector2i& other)
{
    x = other.x;
    y = other.y;
    return *this;
}

// 0x00748E1C
Vector2i Vector2i::operator-(const Vector2i& other) const
{
    return Vector2i(x - other.x, y - other.y);
}

// 0x00748E44
bool Vector2i::operator!=(const Vector2i& other) const
{
    return !(other.x == x && other.y == y);
}

// 0x0052F930
FieldRect& FieldRect::operator=(const FieldRect& other)
{
    min.x = other.min.x;
    min.y = other.min.y;
    max.x = other.max.x;
    max.y = other.max.y;
    return *this;
}

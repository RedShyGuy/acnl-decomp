#include "net/nex/dError.h"

namespace net {
namespace nex {
// 0x0051B790 (name is ours)
net::nex::Error::Error()
{
    Clear();
}

// 0x0051B740 | libgarden
void net::nex::Error::Set(Command::ID command, u8 type)
{
    m_Command = command;
    m_Type = type;
    if (m_Level < 1) {
        m_Level = 1;
        m_ErrorCode = 0;
    }
}

// 0x0051B764 (name is ours)
void net::nex::Error::Raise(u8 level, u32 errorCode)
{
    if (m_Level < level) {
        m_Level = level;
        m_ErrorCode = errorCode;
    } else if (m_Level == level && m_ErrorCode == 0 && errorCode != 0) {
        m_ErrorCode = errorCode;
    }
}

// 0x00138874
void net::nex::Error::Clear()
{
    m_Level = 0;
    m_ErrorCode = 0;
    m_Command = Command::NONE;
    m_Type = 6;
}

// 0x0013884C
void net::nex::Error::ClearRecoverable()
{
    if (m_Level < 4) {
        Clear();
    }
}

// 0x00132B88
void net::nex::Error::Merge(const Error& other)
{
    if (other.m_Level > m_Level) {
        m_Level = other.m_Level;
        m_ErrorCode = other.m_ErrorCode;
        m_Command = other.m_Command;
        m_Type = other.m_Type;
    }
}

} // namespace nex
} // namespace net

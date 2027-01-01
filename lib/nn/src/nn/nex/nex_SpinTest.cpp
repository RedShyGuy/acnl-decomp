#include "nn/nex/nex_SpinTest.h"
#include "nn/nex/nex_Sleep.h"
#include "nn/os/os_Api.h"

namespace nn {
namespace nex {
// 0x003D5E20 | fefates:bytes-fuzzy [tier B]
bool nn::nex::SpinTest::SpinOnce(wchar_t* pFile, unsigned int line, wchar_t* pCondition)
{
    Sleep(m_SleepMilliseconds);
    Time now = SystemClock::GetTime();
    Time time = now - m_StartTime;
    u32 elapsed = static_cast<u32>(time.m_Value);
    u32 timeout = m_Timeout;
    bool isOver = elapsed > timeout;
    m_Elapsed = elapsed;
    if (isOver && m_Timeout != static_cast<u32>(-1)) {
        m_IsTimedOut = true;
        switch (m_Mode) {
        case MODE_CONTINUE:
            break;
        case MODE_STOP:
            return false;
        }
    }
    return true;
}

// 0x003D5EAC | fefates:bytes [tier B]
nn::nex::SpinTest::SpinTest(unsigned int sleepMilliseconds, unsigned int timeout)
{
    m_SleepMilliseconds = sleepMilliseconds;
    m_Timeout = timeout;
    m_StartTime = SystemClock::GetTime();
    m_Elapsed = 0;
    m_Unknown0x20 = 1000;
    m_Mode = MODE_CONTINUE;
    m_Unknown0x28 = 0;
    m_Unknown0x2C = 8;
    m_IsTimedOut = false;
}

// 0x003D5F48
// 0x003D5F24 (deleting dtor)
nn::nex::SpinTest::~SpinTest()
{
    // nothing to do: the members and bases are destroyed / constructed by the compiler
}

} // namespace nex
} // namespace nn

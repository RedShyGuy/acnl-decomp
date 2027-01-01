#pragma once

#include "decomp.h"
#include "state/dBase.h"

namespace state {
// A sequence of steps: the current step (a member function of T1) is called each frame; the steps of a sequence are a
// table of named entries, Next goes to the entry after the current one. Class name from the RTTI; member names are ours
// (after state::Mode).
// Instantiations found in the binary:
//   state::Step<BsSvMgr, BsSvMgr::SaveStep>  typeinfo 0x008D3668  vtable 0x00909324
template <typename T0, typename T1>
class Step : public ::state::Base<T1>
{
public:
    typedef typename ::state::Base<T1>::Func Func;

    // a named step (the names are debug strings)
    struct Info
    {
        const char* name;
        Func func;
    };
    // the steps of a sequence
    struct Table
    {
        const Info* pInfos;  // 0x0
        u32 num;             // 0x4
    };

    Step() : m_Func(NULL), m_Counter(0), m_pOwner(NULL)
    {
        m_Table.pInfos = NULL;
        m_Table.num = 0;
    }
    virtual ~Step() {}
    // the name of a step (the last match; none when disabled)
    virtual const char* GetName(Func func) const
    {
        if (!this->m_Enabled) {
            return NULL;
        }
        const char* name = NULL;
        const Table& table = m_Table;
        const Info* info = table.pInfos;
        for (u32 i = 0; i < table.num; i++, info++) {
            if (info->func == func) {
                name = info->name;
            }
        }
        return name;
    }

    // (inline) a sequence starts with its first step (enabled: the names are looked up)
    void Set(T0* owner, const char* name, const Info* infos, u32 count, bool enabled)
    {
        m_pOwner = owner;
        m_Table.num = count;
        m_Table.pInfos = infos;
        this->m_pName = name;
        this->m_Enabled = enabled;
        m_Func = infos[0].func;
    }
    // the step after the current one (nothing at the end)
    void Next()
    {
        const Table& table = m_Table;
        const Info* info = table.pInfos;
        for (u32 i = 0; i < table.num; i++, info++) {
            if (info->func == m_Func && static_cast<s32>(i + 1) < static_cast<s32>(table.num)) {
                m_Func = info[1].func;
                return;
            }
        }
    }
    // the current step is called; the counter counts the frames in the same step
    void Exec()
    {
        Func func = m_Func;
        if (func != NULL) {
            (static_cast<T1*>(this)->*func)();
        }
        if (m_Func == func) {
            m_Counter++;
        } else {
            m_Counter = 0;
        }
    }

    Func m_Func;            // 0x0C
    s32 m_Counter;          // 0x14
    T0* m_pOwner;           // 0x18
    Table m_Table;          // 0x1C
};
} // namespace state

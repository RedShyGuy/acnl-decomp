#pragma once

#include "decomp.h"

// The state machine of an object (class name after the RTTI, the rest is ours): the states of T are the table
// T::s_States (State<T>: a name and the member functions to enter, update and exit the state); ChangeState exits the old
// state, enters the new one and resets the frames in the state, UpdateState calls the update function of the state and
// counts the frames.
// Instantiations found in the binary:
//   ObjectState<AcFsFdShadow>  typeinfo 0x008CB308  vtable 0x008ECC6C
template <typename T>
class ObjectState
{
public:
    // a state of T::s_States (NULL functions are skipped by ChangeState)
    struct State
    {
        const char* name;    // 0x00
        void (T::*enter)();  // 0x04
        void (T::*update)(); // 0x0C
        void (T::*exit)();   // 0x14
    };

    ObjectState() : m_State(STATE_NONE), m_StateFrames(0) {}
    virtual ~ObjectState() {}

    DECOMP_NOINLINE void ChangeState(s32 state);

    // (inline) the update of the state, then the frame count (unless it is FRAMES_STOPPED)
    void UpdateState()
    {
        T* owner = static_cast<T*>(this);
        if (m_State > STATE_NONE) {
            (owner->*T::s_States[m_State].update)();
        }
        if (m_StateFrames != FRAMES_STOPPED) {
            m_StateFrames++;
        }
    }

    // (inline) the name of the state ("DefaultEmpty" without one)
    const char* GetStateName() const
    {
        if (m_State == STATE_NONE) {
            return "DefaultEmpty";
        }
        return T::s_States[m_State].name;
    }

    static const s32 STATE_NONE = -1;
    static const s32 FRAMES_STOPPED = -1;

    s32 m_State;       // 0x04 the index in T::s_States (STATE_NONE after the constructor)
    s32 m_StateFrames; // 0x08 the frames in the state
};

template <typename T>
inline void ObjectState<T>::ChangeState(s32 state)
{
    if (m_State == state) {
        return;
    }
    T* owner = static_cast<T*>(this);
    if (m_State > STATE_NONE) {
        const State& old = T::s_States[m_State];
        if (old.exit) {
            (owner->*old.exit)();
        }
    }
    m_State = state;
    if (state > STATE_NONE) {
        const State& next = T::s_States[state];
        if (next.enter) {
            (owner->*next.enter)();
        }
    }
    m_StateFrames = 0;
}

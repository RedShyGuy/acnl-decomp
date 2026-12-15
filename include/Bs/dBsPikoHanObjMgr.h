#pragma once

#include "decomp.h"
#include "g3d/dResourceLoader.h"
#include "Other/dBase.h"
#include "ssys/ma/dHeapAllocator.h"

class AcPikoHanObj;

// The object of the hammer tour (pikohan = toy hammer; class, s_pInstance, m_Loader and m_pPikoHanObj after libgarden,
// the other names are ours): it loads RC_car/RC_car.bcres and creates the AcPikoHanObj of ModuleTour. A frame counter
// runs from the start of the tour; the object goes through five phases (STATE_*), whose start times the stage control
// sends to the others (netgame::PACKET_PIKO_HAN_TIME). Hits in the waiting phases count towards the next phase, a hit of
// the own player before the time limit scores a point.
// RTTI 15BsPikoHanObjMgr @ 0x008CBFA8
// vtable 0x008F15B8 (vptr 0x008F15C0), offset_to_top 0, 16 entries
class BsPikoHanObjMgr : public ::Base
{
public:
    // the phases of the object (the meanings of the phases of AcPikoHanObj are not known)
    enum State : u8
    {
        STATE_WAIT_1 = 0,   // the hits count; after 20 the time of phase 1 is sent
        STATE_UNKNOWN_1 = 1,
        STATE_WAIT_2 = 2,   // the hits count; after 20 the time of phase 3 is sent
        STATE_UNKNOWN_3 = 3,
        STATE_UNKNOWN_4 = 4, // 200 frames after the time of phase 3 back to STATE_WAIT_1
    };

    // the kinds of PACKET_PIKO_HAN_TIME
    enum TimeKind : u8
    {
        TIME_KIND_1 = 1, // m_Time1
        TIME_KIND_3 = 3, // m_Time3
    };

    // the hits that end a waiting phase
    static const u16 HIT_NUM = 20;

    BsPikoHanObjMgr(); // 0x0028E13C
    virtual ~BsPikoHanObjMgr(); // slot 0x00 (deleting: slot 0x04)
    oml::framework::Result Initialize() override; // 0x0028DE04 slot 0x0C
    oml::framework::Result Finalize() override; // 0x0028E078 slot 0x18
    oml::framework::Result Calc() override; // 0x0028E000 slot 0x24
    oml::framework::Result Draw() override; // 0x0028DDFC slot 0x30

    g3d::ResourceLoader* GetLoader(); // 0x0028D92C
    // a hit of the object by player
    void OnHit(u8 player); // 0x0028D934
    // the phase changes on the stage control (the others only follow the received times)
    DECOMP_NOINLINE void UpdateState(); // 0x0028D9B8
    // the object of the tour is in the cylinder (ModuleTour; name is ours)
    bool IsHit(const nn::math::VEC3* center, u32 unknown, f32 radius); // 0x0028DB24
    // the frames of the elapsed time go to the counter and to the object
    DECOMP_NOINLINE void UpdateTime(); // 0x0028DB2C
    // a received time (PACKET_PIKO_HAN_TIME)
    void ReceiveTime(u8 kind, u32 time); // 0x0028DD98
    // the start time of a phase (750 frames from now) to time and to the others
    DECOMP_NOINLINE void SendTime(u32* time, u8 kind); // 0x0028E0B8

    static BsPikoHanObjMgr* s_pInstance;

    ssys::ma::HeapAllocator m_Allocator; // 0x014 "BsPikoHanObjMgr"
    g3d::ResourceLoader m_Loader;        // 0x01C RC_car/RC_car.bcres
    AcPikoHanObj* m_pPikoHanObj;         // 0x124
    u32 m_Count;                         // 0x128 the frames of the tour
    u32 m_Time1;                         // 0x12C
    u32 m_Time3;                         // 0x130
    u32 m_TimeLimit;                     // 0x134 hits score only before it (the tour value * 1800)
    u16 m_HitNum;                        // 0x138
    u16 m_Unknown13A;                    // 0x13A
    u8 m_State;                          // 0x13C State
    u8 m_InitState;                      // 0x13D
    u8 m_Unknown13E;                     // 0x13E
    u8 m_IsStarted;                      // 0x13F the tour runs (g_Unknown951718)
};
ASSERT_OFFSET(BsPikoHanObjMgr, m_pPikoHanObj, 0x124);
ASSERT_OFFSET(BsPikoHanObjMgr, m_HitNum, 0x138);
ASSERT_SIZE(BsPikoHanObjMgr, 0x140);

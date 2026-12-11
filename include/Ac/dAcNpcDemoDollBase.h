#pragma once

#include "decomp.h"
#include "Ac/dAcNpc.h"

class NpcDemoDollTalkRecept;

// A NPC of a demo or a ceremony: a doll without a will of its own that the sequence of the demo moves (class name after
// the RTTI, all other names are ours). One of the dolls of a demo owns the recept of the sequence (a class of the module
// of the demo, derived from NpcDemoDollTalkRecept): it starts the talk when the fade is done and updates the sequence.
// RTTI 17AcNpcDemoDollBase @ 0x008CC444
// vtable 0x008F31C8 (vptr 0x008F31D0), offset_to_top 0, 91 entries
class AcNpcDemoDollBase : public ::AcNpc
{
public:
    // the sequence of the demo
    struct Sequence
    {
        bool isRequested;                                     // 0x0 the next doll gets the recept of the sequence
        u16 nextDemoIndex;                                    // 0x2 the index of the next doll of a special character
        NpcTalkRecept* (*createRecept)(AcNpcDemoDollBase*);   // 0x4 makes the recept (set by the module of the demo)
        NpcDemoDollTalkRecept* pRecept;                       // 0x8 (NULL: none)
    };
    // m_SequenceStep
    enum SequenceStep : u16
    {
        SEQUENCE_STEP_WAIT = 0, // the talk starts after the fade
        SEQUENCE_STEP_TALK = 1,
        SEQUENCE_STEP_DONE = 2,
    };
    // the index of the record of NpcNetPacketMgr of the doll with the sequence (there is none)
    static const u8 SEQUENCE_NET_INDEX = 63;

    AcNpcDemoDollBase(HumanModel* model, NpcTalkRecept* recept); // 0x002C522C
    virtual ~AcNpcDemoDollBase(); // 0x002C52D8 slot 0x00
    // 0x002C52C8 slot 0x04 (deleting dtor)
    virtual oml::framework::Result Calc(); // 0x002C5204 slot 0x24
    bool StartInitialize() override; // 0x0010B92D slot 0x78
    oml::framework::Result UpdateInitialize() override; // 0x0010B8D9 slot 0x7C
    bool EndInitialize() override; // 0x0010B869 slot 0x80
    oml::framework::Result UpdateFinalize() override; // 0x0010B965 slot 0x88
    virtual void* vf_0x10C(); // 0x002C51A8 slot 0x10C
    virtual void* vf_0x110(); // 0x0071F900 slot 0x110
    virtual void vf_0x120(); // 0x002C5068 slot 0x120
    // the model loads (true: done) / is given back (true: done)
    virtual bool LoadModel() = 0; // slot 0x164
    virtual bool UnloadModel() = 0; // slot 0x168

    // the indices of the dolls start again
    static void ResetDemoIndex(); // 0x002C50A0
    // after the NPCs of the stage are created: the sequence learns their list (not in the amiibo camera)
    static void OnNpcsCreated(); // 0x002C51B0
    // the talk of the sequence starts and ends
    DECOMP_NOINLINE void UpdateSequence(); // 0x002C50B4

    static Sequence s_Sequence;

    nn::math::VEC3 m_StartPosition; // 0xB0C
    u16 m_SequenceStep;             // 0xB18 SequenceStep
    bool m_HasSequence;             // 0xB1A the doll owns the recept of the sequence
    bool m_IsSitting;               // 0xB1B on a chair (EndInitialize of the derived classes)
    bool m_IsState27;               // 0xB1C starts with the state 27 of NpcAction
    bool m_IsTurnedToPlayer;        // 0xB1D starts turned to the own player
    bool m_IsLookingAtNothing;      // 0xB1E the head does not follow anybody
    bool m_IsHeadHalfPitch;         // 0xB1F (NpcHeadCtrl::m_IsHalfPitch)
    bool m_UnknownB20;              // 0xB20 (the talk waits for AcNpc::Func57BABC)
    bool m_UnknownB21;              // 0xB21 (AcNpc::Func579CAC was called for it)
    u8 _B22[2];
};
ASSERT_OFFSET(AcNpcDemoDollBase, m_StartPosition, 0xB0C);
ASSERT_OFFSET(AcNpcDemoDollBase, m_IsLookingAtNothing, 0xB1E);
ASSERT_SIZE(AcNpcDemoDollBase, 0xB24);

#pragma once

#include "decomp.h"
#include "sead/seadUlcdDoubleCmdGameFrameworkCtrNw4c.h"

// RTTI 13UlcdFramework @ 0x008CBB10
// vtable 0x008EF870 (vptr 0x008EF878), offset_to_top 0, 38 entries
class UlcdFramework : public ::sead::UlcdDoubleCmdGameFrameworkCtrNw4c
{
public:
    // the instance is kept in s_pInstance (name is ours)
    explicit UlcdFramework(const CreateArg& arg); // 0x0011D148
    // whether the class is the one of typeInfo or derives from it (the sead pattern; names are ours)
    virtual bool isKindOf(const sead::RuntimeTypeInfo::Interface* typeInfo) const // 0x00718F28
    {
        if (typeInfo == getTypeInfoStatic()) {
            return true;
        }
        return UlcdDoubleCmdGameFrameworkCtrNw4c::isKindOf(typeInfo);
    }
    virtual const sead::RuntimeTypeInfo::Interface* getTypeInfo() const // 0x00718EDC
    {
        return getTypeInfoStatic();
    }
    // the type information of the class (inline everywhere; name is ours)
    static const sead::RuntimeTypeInfo::Interface* getTypeInfoStatic()
    {
        // 0x00983290 (guard 0x0098328C)
        static const sead::RuntimeTypeInfo::Derive<sead::UlcdDoubleCmdGameFrameworkCtrNw4c> s_TypeInfo;
        return &s_TypeInfo;
    }
    virtual ~UlcdFramework(); // 0x0024F380 slot 0x08
    // 0x0024F354 slot 0x0C (deleting dtor)
    // a command list of its own for the drawing between two frames (128 bytes of commands, 8 requests)
    virtual void initRun_(sead::Heap* heap); // 0x0024F1D4 slot 0x28
    // (in the code of sead: a nop that falls into the function of the base)
    virtual void waitStartDisplayLoop_(); // 0x00543044 slot 0x58
    virtual void procFrame_(); // 0x0054DAEC slot 0x64
    virtual void procDraw_(); // 0x0024F238 slot 0x68
    // like the one of sead, but not while the applet closes the game or holds it (Func5CF6F8), and with the shadow
    // map, the Mii library and the own command list between the frames, then the screens of the TV furniture
    virtual void swapBuffer_(); // 0x0024EFF4 slot 0x78
    // a requested display mode is set (m_RequestedDisplayMode)
    virtual void waitForVBlank_(); // 0x0024F18C slot 0x7C
    // the frame buffers are cleared only while m_IsRendering3D is set
    virtual void clearFrameBuffers_(int methodType); // 0x0024F1C0 slot 0x80

    // the own command list is run between two frames, to the frame buffer of the method type 3 (inline; name is ours)
    void runOwnCmdlist_();

    // (names are ours) the instance
    static UlcdFramework* GetInstance(); // 0x0024F17C

    bool m_IsRendering3D;         // 0x168 set by g3d::BeginRender (1 at the start)
    u8 m_Unknown169;              // 0x169
    GLuint m_Cmdlist;             // 0x16C the command list of initRun_
    s32 m_RequestedDisplayMode;   // 0x170 for the next V-Blank: > 0 the 3D mode, < 0 the 2D mode, 0 none (name is ours)

    static UlcdFramework* s_pInstance; // 0x009539D8
};

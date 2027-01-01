#include "sead/seadThread.h"
#include "qrdecode/dThread.h"
#include "mw/qrd/QRDecoder.h"

namespace qrdecode {
namespace {
struct CameraState {
    u8 m_State;                 // 0x00
    u8 m_Frame;                 // 0x01
    u8 m_Unknown02[5];          // 0x02
    u8 m_DecodeStatus;          // 0x07
    void* m_Heap;               // 0x08
    mw::qrd::QRDecoder* m_pDecoder; // 0x0C
};
} // namespace

// 0x009581BC
extern CameraState s_QRState;
// 0x00AB711C
extern mw::qrd::DecodeResult s_DecodeResult;
// 0x00AB8CF4
extern mw::qrd::ImageInfo s_DecodeImage;

// 0x006CAD0C slot 0x00 | slot vf_0x00 of sead::IDisposer
qrdecode::Thread::~Thread()
{
}

// 0x006CACC4 slot 0x40 | virtual slot, introduced by sead::Thread
void qrdecode::Thread::vf_0x40()
{
    mw::qrd::ImageInfo* pImage = &s_DecodeImage;
    mw::qrd::DecodeResult* pResult = &s_DecodeResult;
    s_QRState.m_DecodeStatus = s_QRState.m_pDecoder->Decode(pResult, pImage);
    s_QRState.m_Frame++;
}

} // namespace qrdecode

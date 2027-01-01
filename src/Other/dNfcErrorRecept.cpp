#include "script/dITalkRecept.h"
#include "script/dIFlowRecept.h"
#include "Other/dNfcErrorRecept.h"
#include "Other/dSystemTaskExtern.h"
#include "libms/FlowNodeBranch.h"
#include "libms/FlowNodeEvent.h"

namespace {
// the id of the event node of the errors, and of the two branch nodes (names are ours)
const u16 EVENT_NFC_ERROR = 7;
const u16 BRANCH_NFC_RESULT = 96;
const u16 BRANCH_NFC_KIND = 104;
// unk_0xF8 is a copy of the 8 bytes at this offset of the object 0x00A837E8
const u32 UNKNOWN_A837E8_VALUE = 0xA0;
} // namespace

// ctor candidate(s) 0x00270A28 (unverified)
NfcErrorRecept::NfcErrorRecept() : IFlowRecept(this)
{
}

// 0x00270AA0 slot 0x00 | slot vf_0x00 of script::ITalkRecept
// 0x00773810 (thunk 124)
// 0x007737F8 (deleting thunk 124)
NfcErrorRecept::~NfcErrorRecept()
{
}

// 0x0027054C slot 0xFC | slot 0x10 of script::IFlowRecept
// 0x00270544 (thunk 124)
// (differs in 5 instructions: the order of the branches of the inner switch of the error 0 and the registers of the
// call of m_pEndCallback)
s32 NfcErrorRecept::OnEvent(libms::Flow* flow, const libms::FlowNodeEvent& node)
{
    s32 result = IFlowRecept::OnEvent(flow, node);
    if (result != RESULT_NONE) {
        return result;
    }
    if (node.GetId() != EVENT_NFC_ERROR) {
        return result;
    }
    u16 error;
    u16 param;
    node.GetParams(&error, &param);
    m_Work.error = error;
    // (the reference gives the address of m_Work the register of the original)
    Work& work = m_Work;
    if (work.isEnabled) {
        if (m_pStartCallback != NULL && !m_pStartCallback->Call(error, param)) {
            return RESULT_WAIT;
        }
        m_Work.isEnabled = 0;
    }
    switch (error) {
    case 0:
        result = RESULT_WAIT;
        switch (m_Work.state) {
        case 0:
            Func20418C();
            m_Work.unk_0xC = 0;
            m_Work.state++;
            break;
        case 1:
            if (Func20420C()) {
                m_Work.state++;
            }
            break;
        default:
            result = RESULT_DONE;
            break;
        }
        break;
    case 1:
    case 2:
        result = RESULT_WAIT;
        switch (m_Work.state) {
        case 0:
            Func2041F0();
            m_Work.state++;
            break;
        case 1:
            m_Work.unk_0x4 = Func203F04(work.unk_0xC);
            if (m_Work.unk_0x4 != 0) {
                m_Work.state++;
                if (m_Work.unk_0x4 == 2) {
                    unk_0xF8 = *reinterpret_cast<const u64*>(
                        reinterpret_cast<const u8*>(&g_UnknownA837E8) + UNKNOWN_A837E8_VALUE);
                }
            }
            break;
        default:
            result = RESULT_DONE;
            break;
        }
        break;
    }
    if (result != RESULT_WAIT) {
        if (m_pEndCallback != NULL) {
            m_pEndCallback->Call(error, param);
        }
        m_Work.error = -1;
    }
    return result;
}

// 0x00270810 slot 0x100 | slot 0x0C of script::IFlowRecept
// 0x00773728 (thunk 124)
s32 NfcErrorRecept::OnBranch(u32* index, const libms::FlowNodeBranch& node)
{
    s32 result = IFlowRecept::OnBranch(index, node);
    if (result != RESULT_NONE) {
        return result;
    }
    u32 param = node.GetParam();
    switch (node.GetId()) {
    case BRANCH_NFC_RESULT:
        switch (param) {
        case 0:
            *index = m_Work.unk_0x4 != 1;
            result = RESULT_DONE;
            break;
        case 1:
            *index = m_Work.unk_0x4 == 3;
            result = RESULT_DONE;
            break;
        }
        break;
    case BRANCH_NFC_KIND:
        *index = Func20409C(&unk_0xF8, param);
        result = RESULT_DONE;
        break;
    }
    return result;
}

// 0x002709FC slot 0x104 | slot 0x1C of script::IFlowRecept
// 0x007737D0 (thunk 124)
void NfcErrorRecept::OnNode(const libms::FlowNode& node)
{
    IFlowRecept::OnNode(node);
    m_Work.state = 0;
    m_Work.error = -1;
    m_Work.isEnabled = 1;
}

// 0x005DA264 slot 0x108 | slot 0x24 of script::IFlowRecept
// 0x00773724 (thunk 124)
void NfcErrorRecept::OnFlowEnd()
{
    IFlowRecept::OnFlowEnd();
}

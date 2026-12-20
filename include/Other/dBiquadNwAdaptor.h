#pragma once

#include "decomp.h"
#include "nw/snd/snd_BiquadFilterCallback.h"

// A biquad filter of the sound library with fixed coefficients (the class name is from the RTTI 15BiquadNwAdaptor
// @ 0x008CBECC, the rest is ours): GetCoefficients gives the stored coefficients whatever the type and the value.
// vtable 0x008F121C (vptr 0x008F1224)
class BiquadNwAdaptor : public ::nw::snd::BiquadFilterCallback
{
public:
    // the coefficients are zero
    BiquadNwAdaptor(); // 0x00283D8C
    virtual ~BiquadNwAdaptor();

    // (inline; the copy is in the collection of inline functions)
    virtual void GetCoefficients(int, f32, nn::snd::CTR::BiquadFilterCoefficients* pCoefficients) const // 0x0071B6E0
    {
        *pCoefficients = m_Coefficients;
    }

    nn::snd::CTR::BiquadFilterCoefficients m_Coefficients; // 0x4
};
ASSERT_SIZE(BiquadNwAdaptor, 0x10);

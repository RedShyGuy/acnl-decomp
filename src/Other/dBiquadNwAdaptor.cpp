#include "Other/dBiquadNwAdaptor.h"

// 0x00283D8C (name is ours)
BiquadNwAdaptor::BiquadNwAdaptor()
{
    for (u32 i = 0; i < 5; i++) {
        m_Coefficients.m_Values[i] = 0;
    }
}

// 0x00283DB8
// 0x00283DB4 (deleting dtor)
BiquadNwAdaptor::~BiquadNwAdaptor()
{
    // empty (in the original too)
}

#include "Other/dBiquadNwAdaptor.h"

// 0x00283D8C (name is ours)
BiquadNwAdaptor::BiquadNwAdaptor()
{
    u32 i = 0;
    do {
        m_Coefficients.m_Values[i] = 0;
        i++;
    } while (i < 5);
}

// 0x00283DB8
// 0x00283DB4 (deleting dtor)
BiquadNwAdaptor::~BiquadNwAdaptor()
{
    // empty (in the original too)
}

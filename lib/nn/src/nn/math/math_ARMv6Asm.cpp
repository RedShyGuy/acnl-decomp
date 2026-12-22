// The assembly functions of nn::math (ARMv6 *Asm): hand-written assembly in the original, so the
// bodies are copied from ACNL USA 1.5 (orig/0004000000086300/code.elf) as naked functions (like
// the system calls in svc_Api.cpp). Literal loads and branches use local labels.

#include "nn/math/math_ARMv6.h"
#include "nn/math/math_MTX34.h"

namespace nn {
namespace math {

// 0x00135C3C | nintendogs:bytes [tier A]
__asm void nn::math::ARMv6::MTX34CopyAsm(nn::math::MTX34*, const nn::math::MTX34*)
{
    cmp r1, r0
    bxeq lr
    vldmia r1!, {s0-s5}
    mov r2, r0
    vldmia r1, {s6-s11}
    vstmia r2!, {s0-s5}
    vstmia r2, {s6-s11}
    bx lr
}

// 0x0014892C | nintendogs:callgraph [tier A]
__asm void nn::math::ARMv6::VEC3TransformAsm(nn::math::VEC3*, const nn::math::MTX33*, const nn::math::VEC3*)
{
    vldmia r1, {s0-s8}
    vldmia r2, {s9-s11}
    vmul.f32 s12, s0, s9
    vmul.f32 s13, s3, s9
    vmul.f32 s14, s6, s9
    vmla.f32 s12, s1, s10
    vmla.f32 s13, s4, s10
    vmla.f32 s14, s7, s10
    vmla.f32 s12, s2, s11
    vmla.f32 s13, s5, s11
    vmla.f32 s14, s8, s11
    vstmia r0, {s12-s14}
    bx lr
}

// 0x00148960 | nintendogs:callgraph [tier A]
__asm void nn::math::ARMv6::MTX34MultAsm(nn::math::MTX34*, const nn::math::MTX34*, const nn::math::MTX34*)
{
    vpush {d8-d10}
    vldr s3, [r1, #12]
    vldr s7, [r1, #28]
    vldr s11, [r1, #44]
    vldmia r2!, {s12-s15}
    vldr s20, [r1]
    vldr s21, [r1, #16]
    vmul.f32 s0, s12, s20
    vmul.f32 s1, s13, s20
    vmul.f32 s2, s14, s20
    vmla.f32 s3, s15, s20
    vldr s20, [r1, #32]
    vmul.f32 s4, s12, s21
    vmul.f32 s5, s13, s21
    vmul.f32 s6, s14, s21
    vmla.f32 s7, s15, s21
    vldmia r2!, {s16-s19}
    vldr s21, [r1, #4]
    vmul.f32 s8, s12, s20
    vmul.f32 s9, s13, s20
    vmul.f32 s10, s14, s20
    vmla.f32 s11, s15, s20
    vldmia r2, {s12-s15}
    vldr s20, [r1, #20]
    vmla.f32 s0, s16, s21
    vmla.f32 s1, s17, s21
    vmla.f32 s2, s18, s21
    vmla.f32 s3, s19, s21
    vldr s21, [r1, #36]
    vmla.f32 s4, s16, s20
    vmla.f32 s5, s17, s20
    vmla.f32 s6, s18, s20
    vmla.f32 s7, s19, s20
    vldr s20, [r1, #8]
    vmla.f32 s8, s16, s21
    vmla.f32 s9, s17, s21
    vmla.f32 s10, s18, s21
    vmla.f32 s11, s19, s21
    vldr s21, [r1, #24]
    vmla.f32 s0, s12, s20
    vmla.f32 s1, s13, s20
    vmla.f32 s2, s14, s20
    vmla.f32 s3, s15, s20
    vldr s20, [r1, #40]
    vmla.f32 s4, s12, s21
    vmla.f32 s5, s13, s21
    vmla.f32 s6, s14, s21
    vmla.f32 s7, s15, s21
    vmla.f32 s8, s12, s20
    vmla.f32 s9, s13, s20
    vmla.f32 s10, s14, s20
    vmla.f32 s11, s15, s20
    vpop {d8-d10}
    mov r1, r0
    vstmia r1!, {s0-s3}
    vstmia r1, {s4-s11}
    bx lr
}

// 0x00148A44 | nintendogs:bytes [tier A]
__asm void nn::math::ARMv6::MTX34MultScaleAsm(nn::math::MTX34*, const nn::math::MTX34*, const nn::math::VEC3*)
{
    vldmia r1, {s0-s11}
    vldmia r2, {s12-s14}
    vmul.f32 s0, s0, s12
    vmul.f32 s1, s1, s13
    vmul.f32 s2, s2, s14
    vmul.f32 s4, s4, s12
    vmul.f32 s5, s5, s13
    vmul.f32 s6, s6, s14
    vmul.f32 s8, s8, s12
    vmul.f32 s9, s9, s13
    vmul.f32 s10, s10, s14
    vstmia r0, {s0-s11}
    bx lr
}

// 0x00148A78 | nintendogs:bytes [tier A]
__asm u32 nn::math::ARMv6::MTX34InverseAsm(nn::math::MTX34*, const nn::math::MTX34*)
{
    vldmia r1, {s0-s2}
    add r1, r1, #16
    vldmia r1, {s3-s5}
    add r1, r1, #16
    vldmia r1, {s6-s8}
    vmul.f32 s10, s0, s4
    vmul.f32 s11, s1, s5
    vmul.f32 s12, s2, s3
    vmul.f32 s13, s6, s4
    vmul.f32 s14, s3, s1
    vmul.f32 s15, s0, s7
    vmul.f32 s10, s10, s8
    vmul.f32 s11, s11, s6
    vmul.f32 s12, s12, s7
    vmls.f32 s10, s13, s2
    vmls.f32 s11, s14, s8
    vmls.f32 s12, s15, s5
    vadd.f32 s10, s10, s11
    vldr s15, L_148b90
    vadd.f32 s10, s10, s12
    vmov r2, s10
    cmp r2, #-2147483648
    cmpne r2, #0
    moveq r0, #0
    bxeq lr
    vpush {d8-d12}
    vdiv.f32 s15, s15, s10
    vmul.f32 s16, s4, s8
    vmul.f32 s17, s1, s8
    vmul.f32 s18, s1, s5
    vmul.f32 s19, s3, s8
    vmul.f32 s20, s0, s8
    vmul.f32 s21, s0, s5
    vmul.f32 s22, s3, s7
    vmul.f32 s23, s0, s7
    vmul.f32 s24, s0, s4
    vmls.f32 s16, s7, s5
    vmls.f32 s17, s7, s2
    vmls.f32 s18, s4, s2
    vmls.f32 s19, s6, s5
    vmls.f32 s20, s6, s2
    vmls.f32 s21, s3, s2
    vmls.f32 s22, s6, s4
    vmls.f32 s23, s6, s1
    vmls.f32 s24, s3, s1
    vmul.f32 s0, s16, s15
    vnmul.f32 s1, s17, s15
    vmul.f32 s2, s18, s15
    vnmul.f32 s4, s19, s15
    vmul.f32 s5, s20, s15
    vnmul.f32 s6, s21, s15
    vmul.f32 s8, s22, s15
    vldr s12, [r1, #-20]
    vnmul.f32 s9, s23, s15
    vmul.f32 s10, s24, s15
    vnmul.f32 s3, s0, s12
    vldr s13, [r1, #-4]
    vnmul.f32 s7, s4, s12
    vnmul.f32 s11, s8, s12
    vmls.f32 s3, s1, s13
    vldr s14, [r1, #12]
    vmls.f32 s7, s5, s13
    vmls.f32 s11, s9, s13
    vmls.f32 s3, s2, s14
    vmls.f32 s7, s6, s14
    vmls.f32 s11, s10, s14
    vpop {d8-d12}
    vstmia r0, {s0-s11}
    mov r0, #1
    bx lr
L_148b90
    DCD 0x3f800000
}

// 0x00148B94 | nintendogs:bytes [tier A]
__asm u32 nn::math::ARMv6::MTX34InvTransposeAsm(nn::math::MTX34*, const nn::math::MTX34*)
{
    vldmia r1, {s0-s2}
    add r1, r1, #16
    vldmia r1, {s3-s5}
    add r1, r1, #16
    vldmia r1, {s6-s8}
    vmul.f32 s10, s0, s4
    vmul.f32 s11, s1, s5
    vmul.f32 s12, s2, s3
    vmul.f32 s13, s6, s4
    vmul.f32 s14, s3, s1
    vmul.f32 s15, s0, s7
    vmul.f32 s10, s10, s8
    vmul.f32 s11, s11, s6
    vmul.f32 s12, s12, s7
    vmls.f32 s10, s13, s2
    vmls.f32 s11, s14, s8
    vmls.f32 s12, s15, s5
    vadd.f32 s10, s10, s11
    vldr s15, L_148c88
    vadd.f32 s10, s10, s12
    vmov r2, s10
    cmp r2, #-2147483648
    cmpne r2, #0
    moveq r0, #0
    bxeq lr
    vpush {d8-d12}
    vdiv.f32 s15, s15, s10
    vmul.f32 s16, s4, s8
    vmul.f32 s17, s3, s8
    vmul.f32 s18, s3, s7
    vmul.f32 s19, s1, s8
    vmul.f32 s20, s0, s8
    vmul.f32 s21, s0, s7
    vmul.f32 s22, s1, s5
    vmul.f32 s23, s0, s5
    vmul.f32 s24, s0, s4
    vmls.f32 s16, s7, s5
    vmls.f32 s17, s6, s5
    vmls.f32 s18, s6, s4
    vmls.f32 s19, s7, s2
    vmls.f32 s20, s6, s2
    vmls.f32 s21, s6, s1
    vmls.f32 s22, s4, s2
    vmls.f32 s23, s3, s2
    vmls.f32 s24, s3, s1
    vmul.f32 s0, s16, s15
    vnmul.f32 s1, s17, s15
    vmul.f32 s2, s18, s15
    vnmul.f32 s4, s19, s15
    vmul.f32 s5, s20, s15
    vnmul.f32 s6, s21, s15
    vmul.f32 s8, s22, s15
    vnmul.f32 s9, s23, s15
    vmul.f32 s10, s24, s15
    vldr s3, L_148c8c
    vldr s7, L_148c8c
    vldr s11, L_148c8c
    vpop {d8-d12}
    vstmia r0, {s0-s11}
    mov r0, #1
    bx lr
L_148c88
    DCD 0x3f800000
L_148c8c
    DCD 0x00000000
}

// 0x00148C90 | nintendogs:bytes [tier A]
__asm void nn::math::ARMv6::MTX34MultTranslateAsm(nn::math::MTX34*, const nn::math::MTX34*, const nn::math::VEC3*)
{
    vldmia r1, {s0-s11}
    vldmia r2, {s12-s14}
    vmla.f32 s3, s0, s12
    vmla.f32 s7, s4, s12
    vmla.f32 s11, s8, s12
    vmla.f32 s3, s1, s13
    vmla.f32 s7, s5, s13
    vmla.f32 s11, s9, s13
    vmla.f32 s3, s2, s14
    vmla.f32 s7, s6, s14
    vmla.f32 s11, s10, s14
    vstmia r0, {s0-s11}
    bx lr
}

// 0x00148CC4 | nintendogs:callgraph [tier A]
__asm void nn::math::ARMv6::VEC3TransformAsm(nn::math::VEC3*, const nn::math::MTX34*, const nn::math::VEC3*)
{
    vldmia r1, {s0-s11}
    vldmia r2, {s12-s14}
    vmla.f32 s3, s0, s12
    vmla.f32 s7, s4, s12
    vmla.f32 s11, s8, s12
    vmla.f32 s3, s1, s13
    vmla.f32 s7, s5, s13
    vmla.f32 s11, s9, s13
    vmla.f32 s3, s2, s14
    vmla.f32 s7, s6, s14
    vmla.f32 s11, s10, s14
    vstr s3, [r0]
    vstr s7, [r0, #4]
    vstr s11, [r0, #8]
    bx lr
}

// 0x00148D00 | nintendogs:bytes [tier A]
__asm void nn::math::ARMv6::MTX34TransposeAsm(nn::math::MTX34*, const nn::math::MTX34*)
{
    vldr s0, [r1]
    vldr s1, [r1, #16]
    vldr s2, [r1, #32]
    vldr s3, L_148d38
    vldr s4, [r1, #4]
    vldr s5, [r1, #20]
    vldr s6, [r1, #36]
    vldr s7, L_148d38
    vldr s8, [r1, #8]
    vldr s9, [r1, #24]
    vldr s10, [r1, #40]
    vldr s11, L_148d38
    vstmia r0, {s0-s11}
    bx lr
L_148d38
    DCD 0x00000000
}

// 0x00148D44 | nintendogs:bytes [tier A]
__asm void nn::math::ARMv6::MTX44CopyAsm(nn::math::MTX44*, const nn::math::MTX44*)
{
    cmp r1, r0
    bxeq lr
    vldmia r1, {s0-s15}
    vstmia r0, {s0-s15}
    bx lr
}

// 0x00148D58 | nintendogs:bytes [tier A]
__asm void nn::math::ARMv6::MTX34ToMTX33Asm(nn::math::MTX33*, const nn::math::MTX34*)
{
    vldmia r1, {s0-s11}
    mov r2, r0
    vstmia r2!, {s0-s2}
    vstmia r2!, {s4-s6}
    vstmia r2, {s8-s10}
    bx lr
}

// 0x007E53F4 | nintendogs:bytes [tier A]
template <>__asm 
void nn::math::ARMv6::MTX33MultAsm<nn::math::MTX34>(nn::math::MTX34*, const nn::math::MTX34*, const nn::math::MTX34*)
{
    mov r3, #0
    add r1, r1, r3
    add r2, r2, r3
    mov r3, #16
    cmp r3, #12
    bne L_7e54b4
    vpush {d8}
    vldmia r2!, {s10-s15}
    vldr s16, [r1]
    vldr s17, [r1, #12]
    vmul.f32 s0, s10, s16
    vmul.f32 s1, s11, s16
    vmul.f32 s2, s12, s16
    vldr s16, [r1, #24]
    vmul.f32 s3, s10, s17
    vmul.f32 s4, s11, s17
    vmul.f32 s5, s12, s17
    vldr s17, [r1, #4]
    vmul.f32 s6, s10, s16
    vmul.f32 s7, s11, s16
    vmul.f32 s8, s12, s16
    vldr s16, [r1, #16]
    vldmia r2, {s10-s12}
    vmla.f32 s0, s13, s17
    vmla.f32 s1, s14, s17
    vmla.f32 s2, s15, s17
    vldr s17, [r1, #28]
    vmla.f32 s3, s13, s16
    vmla.f32 s4, s14, s16
    vmla.f32 s5, s15, s16
    vldr s16, [r1, #8]
    vmla.f32 s6, s13, s17
    vmla.f32 s7, s14, s17
    vmla.f32 s8, s15, s17
    vldr s17, [r1, #20]
    vmla.f32 s0, s10, s16
    vmla.f32 s1, s11, s16
    vmla.f32 s2, s12, s16
    vldr s16, [r1, #32]
    vmla.f32 s3, s10, s17
    vmla.f32 s4, s11, s17
    vmla.f32 s5, s12, s17
    vmla.f32 s6, s10, s16
    vmla.f32 s7, s11, s16
    vmla.f32 s8, s12, s16
    vpop {d8}
    vstmia r0, {s0-s8}
    bx lr
L_7e54b4
    vpush {d8-d13}
    vldmia r2, {s9-s11}
    vldmia r1, {s18-s20}
    add r1, r1, r3
    add r2, r2, r3
    vldmia r2, {s12-s14}
    vldmia r1, {s21-s23}
    add r1, r1, r3
    add r2, r2, r3
    vldmia r2, {s15-s17}
    vldmia r1, {s24-s26}
    vmul.f32 s0, s9, s18
    vmul.f32 s1, s10, s18
    vmul.f32 s2, s11, s18
    vmul.f32 s3, s9, s21
    vmul.f32 s4, s10, s21
    vmul.f32 s5, s11, s21
    vmul.f32 s6, s9, s24
    vmul.f32 s7, s10, s24
    vmul.f32 s8, s11, s24
    vmla.f32 s0, s12, s19
    vmla.f32 s1, s13, s19
    vmla.f32 s2, s14, s19
    vmla.f32 s3, s12, s22
    vmla.f32 s4, s13, s22
    vmla.f32 s5, s14, s22
    vmla.f32 s6, s12, s25
    vmla.f32 s7, s13, s25
    vmla.f32 s8, s14, s25
    vmla.f32 s0, s15, s20
    vmla.f32 s1, s16, s20
    vmla.f32 s2, s17, s20
    vmla.f32 s3, s15, s23
    vmla.f32 s4, s16, s23
    vmla.f32 s5, s17, s23
    vmla.f32 s6, s15, s26
    vmla.f32 s7, s16, s26
    vmla.f32 s8, s17, s26
    vpop {d8-d13}
    add r1, r0, r3
    add r2, r1, r3
    vstmia r0, {s0-s2}
    vstmia r1, {s3-s5}
    vstmia r2, {s6-s8}
    bx lr
}

} // namespace math
} // namespace nn

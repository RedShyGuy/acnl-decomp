; The hand-written VFP assembly of sead's math (the *CalcCtr functions on the nn::math types): the
; bodies are copied from ACNL USA 1.5 (orig/0004000000086300/code.elf) for armasm. All functions are one
; section, so a literal load can use a literal of an earlier pool like in the original.

        ARM
        PRESERVE8

        IMPORT  |_ZN4sead17s_MathSinCosTableE|

        AREA    |.text|, CODE, READONLY, ALIGN=2

; 0x0014EEA4 (name is ours)
; void sead::Matrix33CalcCtr<float>::copy(nn::math::MTX33&, const nn::math::MTX33&)
        EXPORT  |_ZN4sead15Matrix33CalcCtrIfE4copyERN2nn4math5MTX33ERKS4_|
|_ZN4sead15Matrix33CalcCtrIfE4copyERN2nn4math5MTX33ERKS4_| PROC
    vldmia r1, {s0-s8}
    vstmia r0, {s0-s8}
    bx lr
        ENDP

; 0x0014EEB0 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix33CalcCtr<float>::copy(nn::math::MTX33&, const nn::math::MTX34&)
        EXPORT  |_ZN4sead15Matrix33CalcCtrIfE4copyERN2nn4math5MTX33ERKNS3_5MTX34E|
|_ZN4sead15Matrix33CalcCtrIfE4copyERN2nn4math5MTX33ERKNS3_5MTX34E| PROC
    vldmia r1, {s0-s11}
    vstmia r0!, {s0-s2}
    vstmia r0!, {s4-s6}
    vstmia r0!, {s8-s10}
    bx lr
        ENDP

; 0x0014EEC4 | mk7dlp:callgraph [tier C]
; void sead::Matrix34CalcCtr<float>::copy(nn::math::MTX34&, const nn::math::MTX34&)
        EXPORT  |_ZN4sead15Matrix34CalcCtrIfE4copyERN2nn4math5MTX34ERKS4_|
|_ZN4sead15Matrix34CalcCtrIfE4copyERN2nn4math5MTX34ERKS4_| PROC
    vldmia r1, {s0-s11}
    vstmia r0, {s0-s11}
    bx lr
        ENDP

; 0x0014EED0 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix34CalcCtr<float>::copy(nn::math::MTX34&, const nn::math::MTX33&, const nn::math::VEC3&)
        EXPORT  |_ZN4sead15Matrix34CalcCtrIfE4copyERN2nn4math5MTX34ERKNS3_5MTX33ERKNS3_4VEC3E|
|_ZN4sead15Matrix34CalcCtrIfE4copyERN2nn4math5MTX34ERKNS3_5MTX33ERKNS3_4VEC3E| PROC
    vldmia r1!, {s0-s2}
    vldmia r1!, {s4-s6}
    vldmia r1!, {s8-s10}
    vldr s3, [r2]
    vldr s7, [r2, #4]
    vldr s11, [r2, #8]
    vstmia r0, {s0-s11}
    bx lr
        ENDP

; 0x0014EEF0 (name is ours)
; void sead::Matrix34CalcCtr<float>::copy(nn::math::MTX34&, const nn::math::MTX44&)
        EXPORT  |_ZN4sead15Matrix34CalcCtrIfE4copyERN2nn4math5MTX34ERKNS3_5MTX44E|
|_ZN4sead15Matrix34CalcCtrIfE4copyERN2nn4math5MTX34ERKNS3_5MTX44E| PROC
    vldmia r1, {s0-s11}
    vstmia r0, {s0-s11}
    bx lr
        ENDP

; 0x0014EEFC (name is ours)
; void sead::Matrix44CalcCtr<float>::copy(nn::math::MTX44&, const nn::math::MTX44&)
        EXPORT  |_ZN4sead15Matrix44CalcCtrIfE4copyERN2nn4math5MTX44ERKS4_|
|_ZN4sead15Matrix44CalcCtrIfE4copyERN2nn4math5MTX44ERKS4_| PROC
    vldmia r1!, {s0-s11}
    vldmia r1, {s12-s15}
    vstmia r0!, {s0-s15}
    bx lr
        ENDP

; 0x0014EF0C (name is ours)
; void sead::Matrix44CalcCtr<float>::copy(nn::math::MTX44&, const nn::math::MTX34&, const nn::math::VEC4&)
        EXPORT  |_ZN4sead15Matrix44CalcCtrIfE4copyERN2nn4math5MTX44ERKNS3_5MTX34ERKNS3_4VEC4E|
|_ZN4sead15Matrix44CalcCtrIfE4copyERN2nn4math5MTX44ERKNS3_5MTX34ERKNS3_4VEC4E| PROC
    vldmia r1!, {s0-s11}
    vldmia r2, {s12-s15}
    vstmia r0, {s0-s15}
    bx lr
        ENDP

; 0x0014EF1C | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix44CalcCtr<float>::copy(nn::math::MTX44&, const nn::math::MTX33&, const nn::math::VEC3&, const nn::math::VEC4&)
        EXPORT  |_ZN4sead15Matrix44CalcCtrIfE4copyERN2nn4math5MTX44ERKNS3_5MTX33ERKNS3_4VEC3ERKNS3_4VEC4E|
|_ZN4sead15Matrix44CalcCtrIfE4copyERN2nn4math5MTX44ERKNS3_5MTX33ERKNS3_4VEC3ERKNS3_4VEC4E| PROC
    vldmia r1!, {s0-s2}
    vldmia r1!, {s4-s6}
    vldmia r1!, {s8-s10}
    vldr s3, [r2]
    vldr s7, [r2, #4]
    vldr s11, [r2, #8]
    vldmia r3, {s12-s15}
    vstmia r0, {s0-s15}
    bx lr
        ENDP

; 0x0014EF40 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix22CalcCtr<float>::multiply(nn::math::MTX22&, const nn::math::MTX22&, const nn::math::MTX22&)
        EXPORT  |_ZN4sead15Matrix22CalcCtrIfE8multiplyERN2nn4math5MTX22ERKS4_S7_|
|_ZN4sead15Matrix22CalcCtrIfE8multiplyERN2nn4math5MTX22ERKS4_S7_| PROC
    vldmia r1, {s0-s3}
    vldmia r2!, {s4-s5}
    vmul.f32 s8, s0, s4
    vmul.f32 s9, s0, s5
    vmul.f32 s10, s2, s4
    vmul.f32 s11, s2, s5
    vldmia r2, {s6-s7}
    vmla.f32 s8, s1, s6
    vmla.f32 s9, s1, s7
    vmla.f32 s10, s3, s6
    vmla.f32 s11, s3, s7
    vstmia r0, {s8-s11}
    bx lr
        ENDP

; 0x0014EF74 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix33CalcCtr<float>::inverse(nn::math::MTX33&, const nn::math::MTX33&)
        EXPORT  |_ZN4sead15Matrix33CalcCtrIfE7inverseERN2nn4math5MTX33ERKS4_|
|_ZN4sead15Matrix33CalcCtrIfE7inverseERN2nn4math5MTX33ERKS4_| PROC
    vldmia r1, {s0-s8}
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
    vldr s15, L_14f070
    vadd.f32 s10, s10, s12
    vmov r2, s10
    cmp r2, #-2147483648
    cmpne r2, #0
    bne L_14eff0
    vmov.f32 s0, s15
    vldr s1, L_14f074
    vldr s2, L_14f074
    vldr s3, L_14f074
    vmov.f32 s4, s15
    vldr s5, L_14f074
    vldr s6, L_14f074
    vldr s7, L_14f074
    vmov.f32 s8, s15
    vstmia r0, {s0-s8}
    bx lr
L_14eff0
    vpush {d8-d11}
    vdiv.f32 s15, s15, s10
    vmul.f32 s16, s4, s8
    vmul.f32 s17, s1, s8
    vmul.f32 s18, s1, s5
    vmul.f32 s19, s3, s8
    vmul.f32 s20, s0, s8
    vmul.f32 s21, s0, s5
    vmul.f32 s9, s3, s7
    vmul.f32 s10, s0, s7
    vmul.f32 s11, s0, s4
    vmls.f32 s16, s7, s5
    vmls.f32 s17, s7, s2
    vmls.f32 s18, s4, s2
    vmls.f32 s19, s6, s5
    vmls.f32 s20, s6, s2
    vmls.f32 s21, s3, s2
    vmls.f32 s9, s6, s4
    vmls.f32 s10, s6, s1
    vmls.f32 s11, s3, s1
    vmul.f32 s0, s16, s15
    vnmul.f32 s1, s17, s15
    vmul.f32 s2, s18, s15
    vnmul.f32 s3, s19, s15
    vmul.f32 s4, s20, s15
    vnmul.f32 s5, s21, s15
    vmul.f32 s6, s9, s15
    vnmul.f32 s7, s10, s15
    vmul.f32 s8, s11, s15
    vpop {d8-d11}
    vstmia r0, {s0-s8}
    bx lr
L_14f070
    DCD 0x3f800000
L_14f074
    DCD 0x00000000
        ENDP

; 0x0014F078 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix33CalcCtr<float>::inverseTranspose(nn::math::MTX33&, const nn::math::MTX33&)
        EXPORT  |_ZN4sead15Matrix33CalcCtrIfE16inverseTransposeERN2nn4math5MTX33ERKS4_|
|_ZN4sead15Matrix33CalcCtrIfE16inverseTransposeERN2nn4math5MTX33ERKS4_| PROC
    vldmia r1, {s0-s8}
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
    vldr s15, L_14f070
    vadd.f32 s10, s10, s12
    vmov r2, s10
    cmp r2, #-2147483648
    cmpne r2, #0
    bne L_14f0f4
    vmov.f32 s0, s15
    vldr s1, L_14f074
    vldr s2, L_14f074
    vldr s3, L_14f074
    vmov.f32 s4, s15
    vldr s5, L_14f074
    vldr s6, L_14f074
    vldr s7, L_14f074
    vmov.f32 s8, s15
    vstmia r0, {s0-s8}
    bx lr
L_14f0f4
    vpush {d8-d11}
    vdiv.f32 s15, s15, s10
    vmul.f32 s16, s4, s8
    vmul.f32 s17, s3, s8
    vmul.f32 s18, s3, s7
    vmul.f32 s19, s1, s8
    vmul.f32 s20, s0, s8
    vmul.f32 s21, s0, s7
    vmul.f32 s9, s1, s5
    vmul.f32 s10, s0, s5
    vmul.f32 s11, s0, s4
    vmls.f32 s16, s7, s5
    vmls.f32 s17, s6, s5
    vmls.f32 s18, s6, s4
    vmls.f32 s19, s7, s2
    vmls.f32 s20, s6, s2
    vmls.f32 s21, s6, s1
    vmls.f32 s9, s4, s2
    vmls.f32 s10, s3, s2
    vmls.f32 s11, s3, s1
    vmul.f32 s0, s16, s15
    vnmul.f32 s1, s17, s15
    vmul.f32 s2, s18, s15
    vnmul.f32 s3, s19, s15
    vmul.f32 s4, s20, s15
    vnmul.f32 s5, s21, s15
    vmul.f32 s6, s9, s15
    vnmul.f32 s7, s10, s15
    vmul.f32 s8, s11, s15
    vpop {d8-d11}
    vstmia r0, {s0-s8}
    bx lr
        ENDP

; 0x0014F174 (name is ours)
; void sead::Matrix33CalcCtr<float>::multiply(nn::math::MTX33&, const nn::math::MTX33&, const nn::math::MTX33&)
        EXPORT  |_ZN4sead15Matrix33CalcCtrIfE8multiplyERN2nn4math5MTX33ERKS4_S7_|
|_ZN4sead15Matrix33CalcCtrIfE8multiplyERN2nn4math5MTX33ERKS4_S7_| PROC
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
        ENDP

; 0x0014F21C | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix33CalcCtr<float>::transposeTo(nn::math::MTX33&, const nn::math::MTX33&)
        EXPORT  |_ZN4sead15Matrix33CalcCtrIfE11transposeToERN2nn4math5MTX33ERKS4_|
|_ZN4sead15Matrix33CalcCtrIfE11transposeToERN2nn4math5MTX33ERKS4_| PROC
    vldmia r1, {s0-s8}
    vstr s0, [r0]
    vstr s1, [r0, #12]
    vstr s2, [r0, #24]
    vstr s3, [r0, #4]
    vstr s4, [r0, #16]
    vstr s5, [r0, #28]
    vstr s6, [r0, #8]
    vstr s7, [r0, #20]
    vstr s8, [r0, #32]
    bx lr
        ENDP

; 0x0014F248 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix33CalcCtr<float>::makeZero(nn::math::MTX33&)
        EXPORT  |_ZN4sead15Matrix33CalcCtrIfE8makeZeroERN2nn4math5MTX33E|
|_ZN4sead15Matrix33CalcCtrIfE8makeZeroERN2nn4math5MTX33E| PROC
    mov r1, #0
    mov r2, #0
    mov r3, #0
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stm r0, {r1, r2, r3}
    bx lr
        ENDP

; 0x0014F264 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix34CalcCtr<float>::inverse(nn::math::MTX34&, const nn::math::MTX34&)
        EXPORT  |_ZN4sead15Matrix34CalcCtrIfE7inverseERN2nn4math5MTX34ERKS4_|
|_ZN4sead15Matrix34CalcCtrIfE7inverseERN2nn4math5MTX34ERKS4_| PROC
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
    vldr s15, L_14f070
    vadd.f32 s10, s10, s12
    vmov r2, s10
    cmp r2, #-2147483648
    cmpne r2, #0
    bne L_14f2fc
    vmov.f32 s0, s15
    vldr s1, L_14f074
    vldr s2, L_14f074
    vldr s3, L_14f074
    vldr s4, L_14f074
    vmov.f32 s5, s15
    vldr s6, L_14f074
    vldr s7, L_14f074
    vldr s8, L_14f074
    vldr s9, L_14f074
    vmov.f32 s10, s15
    vldr s11, L_14f074
    vstmia r0, {s0-s11}
    bx lr
L_14f2fc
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
    bx lr
        ENDP

; 0x0014F3AC | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix34CalcCtr<float>::inverseTranspose(nn::math::MTX34&, const nn::math::MTX34&)
        EXPORT  |_ZN4sead15Matrix34CalcCtrIfE16inverseTransposeERN2nn4math5MTX34ERKS4_|
|_ZN4sead15Matrix34CalcCtrIfE16inverseTransposeERN2nn4math5MTX34ERKS4_| PROC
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
    vldr s15, L_14f070
    vadd.f32 s10, s10, s12
    vmov r2, s10
    cmp r2, #-2147483648
    cmpne r2, #0
    bne L_14f444
    vmov.f32 s0, s15
    vldr s1, L_14f074
    vldr s2, L_14f074
    vldr s3, L_14f074
    vldr s4, L_14f074
    vmov.f32 s5, s15
    vldr s6, L_14f074
    vldr s7, L_14f074
    vldr s8, L_14f074
    vldr s9, L_14f074
    vmov.f32 s10, s15
    vldr s11, L_14f074
    vstmia r0, {s0-s11}
    bx lr
L_14f444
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
    vldr s3, L_14f4d0
    vldr s7, L_14f4d0
    vldr s11, L_14f4d0
    vpop {d8-d12}
    vstmia r0, {s0-s11}
    bx lr
L_14f4d0
    DCD 0x00000000
        ENDP

; 0x0014F4D4 | mk7dlp:callseq-callee [tier C]
; void sead::Matrix34CalcCtr<float>::multiply(nn::math::MTX34&, const nn::math::MTX34&, const nn::math::MTX34&)
        EXPORT  |_ZN4sead15Matrix34CalcCtrIfE8multiplyERN2nn4math5MTX34ERKS4_S7_|
|_ZN4sead15Matrix34CalcCtrIfE8multiplyERN2nn4math5MTX34ERKS4_S7_| PROC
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
        ENDP

; 0x0014F5B8 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix34CalcCtr<float>::transposeTo(nn::math::MTX34&, const nn::math::MTX34&)
        EXPORT  |_ZN4sead15Matrix34CalcCtrIfE11transposeToERN2nn4math5MTX34ERKS4_|
|_ZN4sead15Matrix34CalcCtrIfE11transposeToERN2nn4math5MTX34ERKS4_| PROC
    vldmia r1, {s0-s10}
    vldr s11, L_14f4d0
    vstr s0, [r0]
    vstr s1, [r0, #16]
    vstr s2, [r0, #32]
    vstr s11, [r0, #12]
    vstr s4, [r0, #4]
    vstr s5, [r0, #20]
    vstr s6, [r0, #36]
    vstr s11, [r0, #28]
    vstr s8, [r0, #8]
    vstr s9, [r0, #24]
    vstr s10, [r0, #40]
    vstr s11, [r0, #44]
    bx lr
        ENDP

; 0x0014F5F4 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix34CalcCtr<float>::makeZero(nn::math::MTX34&)
        EXPORT  |_ZN4sead15Matrix34CalcCtrIfE8makeZeroERN2nn4math5MTX34E|
|_ZN4sead15Matrix34CalcCtrIfE8makeZeroERN2nn4math5MTX34E| PROC
    mov r1, #0
    mov r2, #0
    mov r3, #0
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stm r0, {r1, r2, r3}
    bx lr
        ENDP

; 0x0014F614 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix34CalcCtr<float>::makeIdentity(nn::math::MTX34&)
        EXPORT  |_ZN4sead15Matrix34CalcCtrIfE12makeIdentityERN2nn4math5MTX34E|
|_ZN4sead15Matrix34CalcCtrIfE12makeIdentityERN2nn4math5MTX34E| PROC
    mov r1, #1065353216
    mov r2, #0
    mov r3, #0
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r2}
    bx lr
        ENDP

; 0x0014F638 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix44CalcCtr<float>::multiply(nn::math::MTX44&, const nn::math::MTX44&, const nn::math::MTX44&)
        EXPORT  |_ZN4sead15Matrix44CalcCtrIfE8multiplyERN2nn4math5MTX44ERKS4_S7_|
|_ZN4sead15Matrix44CalcCtrIfE8multiplyERN2nn4math5MTX44ERKS4_S7_| PROC
    vpush {d8-d15}
    vldmia r2, {s8-s23}
    vldmia r1!, {s0-s7}
    vmul.f32 s24, s8, s0
    vmul.f32 s25, s9, s0
    vmul.f32 s26, s10, s0
    vmul.f32 s27, s11, s0
    vmul.f32 s28, s8, s4
    vmul.f32 s29, s9, s4
    vmul.f32 s30, s10, s4
    vmul.f32 s31, s11, s4
    vmla.f32 s24, s12, s1
    vmla.f32 s25, s13, s1
    vmla.f32 s26, s14, s1
    vmla.f32 s27, s15, s1
    vmla.f32 s28, s12, s5
    vmla.f32 s29, s13, s5
    vmla.f32 s30, s14, s5
    vmla.f32 s31, s15, s5
    vmla.f32 s24, s16, s2
    vmla.f32 s25, s17, s2
    vmla.f32 s26, s18, s2
    vmla.f32 s27, s19, s2
    vmla.f32 s28, s16, s6
    vmla.f32 s29, s17, s6
    vmla.f32 s30, s18, s6
    vmla.f32 s31, s19, s6
    vmla.f32 s24, s20, s3
    vmla.f32 s25, s21, s3
    vmla.f32 s26, s22, s3
    vmla.f32 s27, s23, s3
    vmla.f32 s28, s20, s7
    vmla.f32 s29, s21, s7
    vmla.f32 s30, s22, s7
    vmla.f32 s31, s23, s7
    vldmia r1!, {s0-s7}
    vstmia r0!, {s24-s27}
    vstmia r0!, {s28-s31}
    vmul.f32 s24, s8, s0
    vmul.f32 s25, s9, s0
    vmul.f32 s26, s10, s0
    vmul.f32 s27, s11, s0
    vmul.f32 s28, s8, s4
    vmul.f32 s29, s9, s4
    vmul.f32 s30, s10, s4
    vmul.f32 s31, s11, s4
    vmla.f32 s24, s12, s1
    vmla.f32 s25, s13, s1
    vmla.f32 s26, s14, s1
    vmla.f32 s27, s15, s1
    vmla.f32 s28, s12, s5
    vmla.f32 s29, s13, s5
    vmla.f32 s30, s14, s5
    vmla.f32 s31, s15, s5
    vmla.f32 s24, s16, s2
    vmla.f32 s25, s17, s2
    vmla.f32 s26, s18, s2
    vmla.f32 s27, s19, s2
    vmla.f32 s28, s16, s6
    vmla.f32 s29, s17, s6
    vmla.f32 s30, s18, s6
    vmla.f32 s31, s19, s6
    vmla.f32 s24, s20, s3
    vmla.f32 s25, s21, s3
    vmla.f32 s26, s22, s3
    vmla.f32 s27, s23, s3
    vmla.f32 s28, s20, s7
    vmla.f32 s29, s21, s7
    vmla.f32 s30, s22, s7
    vmla.f32 s31, s23, s7
    vpop {d8-d11}
    vstmia r0!, {s24-s27}
    vpop {d12-d13}
    vstmia r0, {s28-s31}
    vpop {d14-d15}
    bx lr
        ENDP

; 0x0014F768 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix44CalcCtr<float>::transpose(nn::math::MTX44&)
        EXPORT  |_ZN4sead15Matrix44CalcCtrIfE9transposeERN2nn4math5MTX44E|
|_ZN4sead15Matrix44CalcCtrIfE9transposeERN2nn4math5MTX44E| PROC
    vldmia r0, {s0-s14}
    vstr s1, [r0, #16]
    vstr s2, [r0, #32]
    vstr s3, [r0, #48]
    vstr s4, [r0, #4]
    vstr s6, [r0, #36]
    vstr s7, [r0, #52]
    vstr s8, [r0, #8]
    vstr s9, [r0, #24]
    vstr s11, [r0, #56]
    vstr s12, [r0, #12]
    vstr s13, [r0, #28]
    vstr s14, [r0, #44]
    bx lr
        ENDP

; 0x0014F7A0 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix44CalcCtr<float>::transposeTo(nn::math::MTX44&, const nn::math::MTX44&)
        EXPORT  |_ZN4sead15Matrix44CalcCtrIfE11transposeToERN2nn4math5MTX44ERKS4_|
|_ZN4sead15Matrix44CalcCtrIfE11transposeToERN2nn4math5MTX44ERKS4_| PROC
    vldmia r1!, {s0-s11}
    vldmia r1, {s12-s15}
    vstr s0, [r0]
    vstr s1, [r0, #16]
    vstr s2, [r0, #32]
    vstr s3, [r0, #48]
    vstr s4, [r0, #4]
    vstr s5, [r0, #20]
    vstr s6, [r0, #36]
    vstr s7, [r0, #52]
    vstr s8, [r0, #8]
    vstr s9, [r0, #24]
    vstr s10, [r0, #40]
    vstr s11, [r0, #56]
    vstr s12, [r0, #12]
    vstr s13, [r0, #28]
    vstr s14, [r0, #44]
    vstr s15, [r0, #60]
    bx lr
        ENDP

; 0x0014F7EC | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix44CalcCtr<float>::makeZero(nn::math::MTX44&)
        EXPORT  |_ZN4sead15Matrix44CalcCtrIfE8makeZeroERN2nn4math5MTX44E|
|_ZN4sead15Matrix44CalcCtrIfE8makeZeroERN2nn4math5MTX44E| PROC
    mov r1, #0
    mov r2, #0
    mov r3, #0
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r1, r2, r3}
    str r1, [r0]
    bx lr
        ENDP

; 0x0014F814 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Matrix44CalcCtr<float>::makeIdentity(nn::math::MTX44&)
        EXPORT  |_ZN4sead15Matrix44CalcCtrIfE12makeIdentityERN2nn4math5MTX44E|
|_ZN4sead15Matrix44CalcCtrIfE12makeIdentityERN2nn4math5MTX44E| PROC
    mov r1, #1065353216
    mov r2, #0
    mov r3, #0
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r2, r3}
    stmia r0!, {r1, r2, r3}
    stmia r0!, {r2, r3}
    str r1, [r0]
    bx lr
        ENDP

; 0x0014F840 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; bool sead::QuatCalcCtr<float>::makeVectorRotation(nn::math::QUAT&, const nn::math::VEC3&, const nn::math::VEC3&)
        EXPORT  |_ZN4sead11QuatCalcCtrIfE18makeVectorRotationERN2nn4math4QUATERKNS3_4VEC3ES8_|
|_ZN4sead11QuatCalcCtrIfE18makeVectorRotationERN2nn4math4QUATERKNS3_4VEC3ES8_| PROC
    vldr s9, L_14f8dc
    vldmia r1!, {s0}
    vldmia r2!, {s3}
    vmla.f32 s9, s0, s3
    vldmia r1, {s1-s2}
    vldmia r2, {s4-s5}
    vmla.f32 s9, s1, s4
    vmul.f32 s6, s1, s5
    vmul.f32 s7, s2, s3
    vmul.f32 s8, s0, s4
    vmla.f32 s9, s2, s5
    vldr s10, L_14f8cc
    vmls.f32 s6, s2, s4
    vmls.f32 s7, s0, s5
    vmls.f32 s8, s1, s3
    vcmpe.f32 s10, s9
    vmrs APSR_nzcv, fpscr
    ldrge r1, L_14f8e8
    vldmiage r1, {s0-s3}
    vstmiage r0, {s0-s3}
    movge r0, #0
    bxge lr
    vldr s10, L_14f8e0
    vmul.f32 s9, s9, s10
    vsqrt.f32 s9, s9
    vldr s10, L_14f8dc
    vldr s15, L_14f8e4
    vdiv.f32 s10, s10, s9
    vmul.f32 s14, s9, s15
    vmul.f32 s11, s6, s10
    vmul.f32 s12, s7, s10
    vmul.f32 s13, s8, s10
    vstmia r0, {s11-s14}
    mov r0, #1
    bx lr
L_14f8cc
    DCD 0x34000000
L_14f8d0
    DCD 0x00000000
L_14f8d4
    DCD 0x00000000
L_14f8d8
    DCD 0x00000000
L_14f8dc
    DCD 0x3f800000
L_14f8e0
    DCD 0x40000000
L_14f8e4
    DCD 0x3f000000
L_14f8e8
    DCD L_14f8d0
        ENDP

; 0x0014F8EC | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Vector2CalcCtr<float>::normalize(nn::math::VEC2&)
        EXPORT  |_ZN4sead14Vector2CalcCtrIfE9normalizeERN2nn4math4VEC2E|
|_ZN4sead14Vector2CalcCtrIfE9normalizeERN2nn4math4VEC2E| PROC
    vldmia r0, {s2-s3}
    vmul.f32 s6, s2, s2
    vmla.f32 s6, s3, s3
    vsqrt.f32 s0, s6
    vldr s1, L_14f928
    vcmpe.f32 s0, s1
    vmrs APSR_nzcv, fpscr
    bxle lr
    vldr s6, L_14f924
    vdiv.f32 s6, s6, s0
    vmul.f32 s4, s2, s6
    vmul.f32 s5, s3, s6
    vstmia r0, {s4-s5}
    bx lr
L_14f924
    DCD 0x3f800000
L_14f928
    DCD 0x00000000
        ENDP

; 0x0014F92C | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Vector3CalcCtr<float>::add(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&)
        EXPORT  |_ZN4sead14Vector3CalcCtrIfE3addERN2nn4math4VEC3ERKS4_S7_|
|_ZN4sead14Vector3CalcCtrIfE3addERN2nn4math4VEC3ERKS4_S7_| PROC
    vldmia r1, {s0-s2}
    vldmia r2, {s3-s5}
    vadd.f32 s6, s0, s3
    vadd.f32 s7, s1, s4
    vadd.f32 s8, s2, s5
    vstmia r0, {s6-s8}
    bx lr
        ENDP

; 0x0014F948 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Vector3CalcCtr<float>::sub(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&)
        EXPORT  |_ZN4sead14Vector3CalcCtrIfE3subERN2nn4math4VEC3ERKS4_S7_|
|_ZN4sead14Vector3CalcCtrIfE3subERN2nn4math4VEC3ERKS4_S7_| PROC
    vldmia r1, {s0-s2}
    vldmia r2, {s3-s5}
    vsub.f32 s6, s0, s3
    vsub.f32 s7, s1, s4
    vsub.f32 s8, s2, s5
    vstmia r0, {s6-s8}
    bx lr
        ENDP

; 0x0014F964 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Vector3CalcCtr<float>::mul(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&)
        EXPORT  |_ZN4sead14Vector3CalcCtrIfE3mulERN2nn4math4VEC3ERKS4_S7_|
|_ZN4sead14Vector3CalcCtrIfE3mulERN2nn4math4VEC3ERKS4_S7_| PROC
    vldmia r1, {s0-s2}
    vldmia r2, {s3-s5}
    vmul.f32 s6, s0, s3
    vmul.f32 s7, s1, s4
    vmul.f32 s8, s2, s5
    vstmia r0, {s6-s8}
    bx lr
        ENDP

; 0x0014F980 | mk7dlp:callgraph [tier C]
; void sead::Vector3CalcCtr<float>::mul(nn::math::VEC3&, const nn::math::MTX34&, const nn::math::VEC3&)
        EXPORT  |_ZN4sead14Vector3CalcCtrIfE3mulERN2nn4math4VEC3ERKNS3_5MTX34ERKS4_|
|_ZN4sead14Vector3CalcCtrIfE3mulERN2nn4math4VEC3ERKNS3_5MTX34ERKS4_| PROC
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
        ENDP

; 0x0014F9BC (name is ours)
; void sead::Vector3CalcCtr<float>::mul(nn::math::VEC3&, const nn::math::MTX33&, const nn::math::VEC3&)
        EXPORT  |_ZN4sead14Vector3CalcCtrIfE3mulERN2nn4math4VEC3ERKNS3_5MTX33ERKS4_|
|_ZN4sead14Vector3CalcCtrIfE3mulERN2nn4math4VEC3ERKNS3_5MTX33ERKS4_| PROC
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
        ENDP

; 0x0014F9F0 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Vector3CalcCtr<float>::rotate(nn::math::VEC3&, const nn::math::MTX34&, const nn::math::VEC3&)
        EXPORT  |_ZN4sead14Vector3CalcCtrIfE6rotateERN2nn4math4VEC3ERKNS3_5MTX34ERKS4_|
|_ZN4sead14Vector3CalcCtrIfE6rotateERN2nn4math4VEC3ERKNS3_5MTX34ERKS4_| PROC
    vldmia r1, {s0-s11}
    vldr s3, [r2]
    vldr s7, [r2, #4]
    vldr s11, [r2, #8]
    vmul.f32 s12, s0, s3
    vmul.f32 s13, s4, s3
    vmul.f32 s14, s8, s3
    vmla.f32 s12, s1, s7
    vmla.f32 s13, s5, s7
    vmla.f32 s14, s9, s7
    vmla.f32 s12, s2, s11
    vmla.f32 s13, s6, s11
    vmla.f32 s14, s10, s11
    vstmia r0, {s12-s14}
    bx lr
        ENDP

; 0x0014FA2C | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Vector3CalcCtr<float>::div(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&)
        EXPORT  |_ZN4sead14Vector3CalcCtrIfE3divERN2nn4math4VEC3ERKS4_S7_|
|_ZN4sead14Vector3CalcCtrIfE3divERN2nn4math4VEC3ERKS4_S7_| PROC
    vldmia r1, {s0-s2}
    vldmia r2, {s3-s5}
    vdiv.f32 s6, s0, s3
    vdiv.f32 s7, s1, s4
    vdiv.f32 s8, s2, s5
    vstmia r0, {s6-s8}
    bx lr
        ENDP

; 0x0014FA48 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Vector3CalcCtr<float>::multScalar(nn::math::VEC3&, const nn::math::VEC3&, float)
        EXPORT  |_ZN4sead14Vector3CalcCtrIfE10multScalarERN2nn4math4VEC3ERKS4_f|
|_ZN4sead14Vector3CalcCtrIfE10multScalarERN2nn4math4VEC3ERKS4_f| PROC
    vldmia r1, {s1-s3}
    vmul.f32 s4, s1, s0
    vmul.f32 s5, s2, s0
    vmul.f32 s6, s3, s0
    vstmia r0, {s4-s6}
    bx lr
        ENDP

; 0x0014FA60 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Vector3CalcCtr<float>::divScalar(nn::math::VEC3&, const nn::math::VEC3&, float)
        EXPORT  |_ZN4sead14Vector3CalcCtrIfE9divScalarERN2nn4math4VEC3ERKS4_f|
|_ZN4sead14Vector3CalcCtrIfE9divScalarERN2nn4math4VEC3ERKS4_f| PROC
    vldr s1, L_14fa80
    vdiv.f32 s2, s1, s0
    vldmia r1, {s3-s5}
    vmul.f32 s6, s3, s2
    vmul.f32 s7, s4, s2
    vmul.f32 s8, s5, s2
    vstmia r0, {s6-s8}
    bx lr
L_14fa80
    DCD 0x3f800000
        ENDP

; 0x0014FA84 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Vector3CalcCtr<float>::multScalarAdd(nn::math::VEC3&, float, const nn::math::VEC3&, const nn::math::VEC3&)
        EXPORT  |_ZN4sead14Vector3CalcCtrIfE13multScalarAddERN2nn4math4VEC3EfRKS4_S7_|
|_ZN4sead14Vector3CalcCtrIfE13multScalarAddERN2nn4math4VEC3EfRKS4_S7_| PROC
    vldmia r1, {s1-s3}
    vldmia r2, {s4-s6}
    vmla.f32 s4, s1, s0
    vmla.f32 s5, s2, s0
    vmla.f32 s6, s3, s0
    vstmia r0, {s4-s6}
    bx lr
        ENDP

; 0x0014FAA0 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Vector3CalcCtr<float>::normalize(nn::math::VEC3&)
        EXPORT  |_ZN4sead14Vector3CalcCtrIfE9normalizeERN2nn4math4VEC3E|
|_ZN4sead14Vector3CalcCtrIfE9normalizeERN2nn4math4VEC3E| PROC
    vldmia r0, {s2-s4}
    vmul.f32 s7, s2, s2
    vmla.f32 s7, s3, s3
    vmla.f32 s7, s4, s4
    vsqrt.f32 s0, s7
    vldr s1, L_14fae4
    vcmpe.f32 s0, s1
    vmrs APSR_nzcv, fpscr
    bxle lr
    vldr s7, L_14fae0
    vdiv.f32 s6, s7, s0
    vmul.f32 s8, s2, s6
    vmul.f32 s9, s3, s6
    vmul.f32 s10, s4, s6
    vstmia r0, {s8-s10}
    bx lr
L_14fae0
    DCD 0x3f800000
L_14fae4
    DCD 0x00000000
        ENDP

; 0x0014FAE8 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::Vector3CalcCtr<float>::cross(nn::math::VEC3&, const nn::math::VEC3&, const nn::math::VEC3&)
        EXPORT  |_ZN4sead14Vector3CalcCtrIfE5crossERN2nn4math4VEC3ERKS4_S7_|
|_ZN4sead14Vector3CalcCtrIfE5crossERN2nn4math4VEC3ERKS4_S7_| PROC
    vldmia r1, {s0-s2}
    vldmia r2, {s3-s5}
    vmul.f32 s6, s1, s5
    vmul.f32 s7, s2, s3
    vmul.f32 s8, s0, s4
    vmls.f32 s6, s2, s4
    vmls.f32 s7, s0, s5
    vmls.f32 s8, s1, s3
    vstmia r0, {s6-s8}
    bx lr
        ENDP

; 0x0014FB10 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; void sead::MathCtr<float>::sinCosIdx(float*, float*, u32)
        EXPORT  |_ZN4sead7MathCtrIfE9sinCosIdxEPfS2_j|
|_ZN4sead7MathCtrIfE9sinCosIdxEPfS2_j| PROC
    bic r3, r2, #-16777216
    vmov s4, r3
    lsr r3, r2, #24
    ldr r2, L_14fb4c
    vcvt.f32.u32 s4, s4
    add r2, r2, r3, lsl #4
    vldr s5, L_14fb48
    vmul.f32 s6, s4, s5
    vldmia r2, {s0-s3}
    vmla.f32 s0, s1, s6
    vmla.f32 s2, s3, s6
    vstr s0, [r0]
    vstr s2, [r1]
    bx lr
L_14fb48
    DCD 0x33800000
L_14fb4c
    DCD |_ZN4sead17s_MathSinCosTableE|
        ENDP

; 0x0014FB50 | nintendogs:bytes [confirmed by mk7dlp] [tier A]
; float sead::MathCtr<float>::tanIdx(u32)
        EXPORT  |_ZN4sead7MathCtrIfE6tanIdxEj|
|_ZN4sead7MathCtrIfE6tanIdxEj| PROC
    bic r1, r0, #-16777216
    vmov s4, r1
    lsr r1, r0, #24
    ldr r0, L_14fb4c
    vcvt.f32.u32 s4, s4
    add r0, r0, r1, lsl #4
    vldr s5, L_14fb84
    vmul.f32 s6, s4, s5
    vldmia r0, {s0-s3}
    vmla.f32 s0, s1, s6
    vmla.f32 s2, s3, s6
    vdiv.f32 s0, s0, s2
    bx lr
L_14fb84
    DCD 0x33800000
        ENDP

        END

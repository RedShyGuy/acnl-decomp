; The software floating point helpers of the ARM C library (fplib): hand-written assembly in the original, so the
; bodies are copied from ACNL USA 1.5 (orig/0004000000086300/code.elf) for armasm (see clib_MemoryAsm.s).
; Floats and doubles are passed in integer registers. The special cases branch to the shared NaN/infinity
; handlers; __fpl_fnaninf reads a data word behind its call and returns behind it.

        ARM
        PRESERVE8


        AREA    |.text.__fpl_dcheck_NaN1|, CODE, READONLY, ALIGN=2

; (the result for a NaN argument of a double function: the default NaN 0x7FF80000_00000000 or the
; quiet argument, by the flags in ip)
; 0x008394C0 | mk7dlp:callgraph [tier C]
; void __fpl_dcheck_NaN1()
        EXPORT  |__fpl_dcheck_NaN1|
|__fpl_dcheck_NaN1| PROC
        ldr r1, [pc, #4]
        mov r0, #0
        b __fpl_return_NaN
        DCD 0x7ff80000
        ENDP

; (float to unsigned int, rounding towards zero; the argument in r0)
; 0x008394D0 (name is ours)
; u32 _ffixu(f32 value)
        EXPORT  |_ffixu|
|_ffixu| PROC
        vmov s0, r0
        vcvt.u32.f32 s2, s0
        vmov r0, s2
        bx lr
        ENDP

; (unsigned long long to float: the code of _ll_sto_f without the sign; the result in r0)
; 0x008394E0 (name is ours)
; f32 _ll_uto_f(u64 value)
        EXPORT  |_ll_uto_f|
|_ll_uto_f| PROC
        mov r2, #1065353216
        b L_8394fc
        ENDP

; (long long to float; the result in r0)
; 0x008394E8 | nintendogs:bytes [tier A]
; f32 _ll_sto_f(s64 value)
        EXPORT  |_ll_sto_f|
|_ll_sto_f| PROC
        ands r2, r1, #-2147483648
        bpl L_8394f8
        rsbs r0, r0, #0
        rsc r1, r1, #0
L_8394f8
        orr r2, r2, #1065353216
L_8394fc
        movs r3, r1
        add r2, r2, #251658240
        movne r3, #32
        movseq r1, r0
        bxeq lr
        clz ip, r1
        sub r3, r3, ip
        lsl r1, r1, ip
        orr r1, r1, r0, lsr r3
        add r2, r2, r3, lsl #23
        rsb r3, r3, #32
        lsls ip, r0, r3
        orrs ip, ip, r1, lsl #25
        adc r0, r2, r1, lsr #8
        movsne ip, #67108864
        biccs r0, r0, #1
        bx lr
        ENDP

; (NaN and infinite arguments of a float function: the word behind the call holds three bits per
; case (NaN, +inf, -inf ...) that select a result or one of the returns behind that word)
; 0x00839540 | nintendogs:bytes [tier A]
; void __fpl_fnaninf()
        EXPORT  |__fpl_fnaninf|
|__fpl_fnaninf| PROC
        ldr r4, [lr], #4
        tst r4, r4
        bmi L_839558
        lsl r2, r1, #1
        cmp r2, #-16777216
        bhi L_839580
L_839558
        lsl r3, r0, #1
        cmp r3, #-16777216
        bhi L_839580
        bne L_839588
        lsr ip, r0, #31
        cmp r2, #-16777216
        add ip, ip, ip, lsl #1
        add ip, ip, #2
        adceq ip, ip, r1, lsr #31
        b L_83958c
L_839580
        mov ip, #8
        b L_83958c
L_839588
        lsr ip, r1, #31
L_83958c
        add r3, ip, ip, lsl #1
        lsr r4, r4, r3
        and r4, r4, #7
        subs ip, r4, #4
        bcs L_8395ac
        add ip, lr, r4, lsl #2
        pop {r4, lr}
        bx ip
L_8395ac
        add pc, pc, ip, lsl #2
        mov r0, r0
        b L_8395cc
        b L_8395d0
        b L_8395c0
L_8395c0
        mov r0, #-2147483648
        sub r0, r0, #4194304
        pop {r4, pc}
L_8395cc
        mov r0, r1
L_8395d0
        lsls r2, r0, #1
        rsbsne r2, r2, #16777216
        movhi r0, #0
        pop {r4, pc}
        ENDP

; (the IEEE remainder of float arguments in r0/r1)
; 0x008395E0 | nintendogs:bytes [tier A]
; f32 _frem(f32 x, f32 y)
        EXPORT  |_frem|
|_frem| PROC
        mov ip, #-16777216
        bics r3, ip, r1, lsl #1
        bicsne r2, ip, r0, lsl #1
        beq L_8396dc
        mov ip, #16711680
        tst r0, #-2147483648
        and r3, ip, r1, lsr #7
        orrne r3, r3, #5
        ands r2, ip, r0, lsr #7
        tstne r3, ip
        beq L_8396e8
        mov ip, #-2147483648
        orr r0, ip, r0, lsl #8
        orr r1, ip, r1, lsl #8
        sub r3, r3, #65536
L_83961c
        cmp r2, r3
        ble L_83964c
        cmp r0, #-2147483648
        bic r3, r3, #2
        bcc L_839640
        subs r0, r0, r1
        orr r3, r3, #2
        rsblt r0, r0, #0
        eorlt r3, r3, #1
L_839640
        lsl r0, r0, #1
        sub r2, r2, #65536
        b L_83961c
L_83964c
        asr ip, r2, #16
        cmp ip, r3, asr #16
        blt L_839670
        cmp r0, r1
        bcc L_839670
        beq L_8396ac
L_839664
        sub r0, r0, r1, lsl #1
        rsb r0, r0, #0
        eor r3, r3, #1
L_839670
        lsls r0, r0, #1
        bcs L_8396c4
        bmi L_8396b8
        beq L_8396a0
        clz ip, r0
        add ip, ip, #1
        lsl r0, r0, ip
        sub r2, r2, ip, lsl #16
L_839690
        rsbs ip, r2, #0
        blt L_8396cc
        mov r0, #0
        bx lr
L_8396a0
        lsl r0, r3, #29
        and r0, r0, #-2147483648
        bx lr
L_8396ac
        tst r3, #2
        beq L_839670
        b L_839664
L_8396b8
        subs r2, r2, #65536
        lsl r0, r0, #1
        ble L_839690
L_8396c4
        cmp r2, #0
        ble L_839690
L_8396cc
        lsl r2, r2, #7
        orr r0, r2, r0, lsr #9
        orr r0, r0, r3, lsl #31
        bx lr
L_8396dc
        push {r4, lr}
        bl __fpl_fnaninf
        DCD 0x3effffed
L_8396e8
        tst ip, r1, lsr #7
        beq L_8396fc
        bics ip, r0, #-2147483648
        movne r0, #0
        bx lr
L_8396fc
        ldr r0, [pc]
        bx lr
        DCD 0x7fc00000
        ENDP

; (float to unsigned long long; the argument in r0)
; 0x00839708 | nintendogs:bytes [tier A]
; u64 _ll_ufrom_f(f32 value)
        EXPORT  |_ll_ufrom_f|
|_ll_ufrom_f| PROC
        asrs r2, r0, #23
        lsl r3, r0, #8
        orrne r3, r3, #-2147483648
        bmi L_839738
        rsbs r2, r2, #190
        bcc L_839750
        lsr r1, r3, r2
        subs ip, r2, #32
        lsrcs r0, r3, ip
        rsbcc ip, r2, #32
        lslcc r0, r3, ip
        bx lr
L_839738
        lsl ip, r0, #1
        cmp ip, #2130706432
        bcs L_839750
        mov r0, #0
        mov r1, #0
        bx lr
L_839750
        push {r4, lr}
        bl __fpl_fnaninf
        DCD 0x806db6db
        mov r1, #0
        mov r0, #0
        bx lr
        mvn r0, r0, asr #31
        mov r1, r0
        bx lr
        ENDP

        AREA    |.text.__fpl_return_NaN|, CODE, READONLY, ALIGN=2

; 0x0083977C | mk7dlp:bytes [tier B]
; void __fpl_return_NaN()
        EXPORT  |__fpl_return_NaN|
|__fpl_return_NaN| PROC
        and r3, ip, #15
        cmp r3, #9
        moveq r0, #8
        beq __fpl_cmpreturn
        cmp r3, #10
        beq L_8397b0
        cmp r3, #8
        bxne lr
        tsteq ip, #64
        beq L_8397bc
        mov r0, #0
        mov r1, #0
        bx lr
L_8397b0
        tst ip, #64
        movne r0, #-2147483648
        bx lr
L_8397bc
        tst ip, #16
        beq L_8397d8
        bic r3, r0, #-268435456
        and r2, r0, #-16777216
        orr r1, r2, r3, lsr #3
        lsl r0, r3, #29
        bx lr
L_8397d8
        and r0, r0, #-536870912
        bic r2, r1, #-16777216
        orr r2, r2, r0
        and r0, r1, #-16777216
        orr r0, r0, r2, ror #29
        bx lr
        ENDP

; (value * 2^exponent; the double in r0/r1)
; 0x008397F0 | mk7dlp:bytes [tier B]
; f64 __ARM_scalbn(f64 value, int exponent)
        EXPORT  |__ARM_scalbn|
|__ARM_scalbn| PROC
        mov ip, #255
        orr ip, ip, #1792
        ands r3, ip, r1, lsr #20
        eorsne ip, ip, r3
        cmpne ip, r2
        cmngt r2, r3
        addgt r1, r1, r2, lsl #20
        bxgt lr
        cmp r3, #0
        beq L_83983c
        cmp ip, #0
        beq L_83984c
        mov r0, #0
        cmp r2, #0
        and r1, r1, #-2147483648
        orrge r1, r1, #1879048192
        orrge r1, r1, #267386880
        movlt r1, #0
        bx lr
L_83983c
        orrs r3, r0, r1, lsl #1
        mov r0, #0
        movne r1, #0
        bx lr
L_83984c
        orrs r3, r0, r1, lsl #12
        mov ip, #155
        orrne ip, ip, #67108864
        bne __fpl_dcheck_NaN1
        bx lr
        ENDP

        AREA    |.text.__fpl_cmpreturn|, CODE, READONLY, ALIGN=2

; (the result of a comparison with a NaN: the flags or 0, by ip)
; 0x00839864 | mk7dlp:bytes [tier B]
; void __fpl_cmpreturn()
        EXPORT  |__fpl_cmpreturn|
|__fpl_cmpreturn| PROC
        tst ip, #1048576
        beq L_839898
        tst ip, #458752
        beq L_839880
        mvn r1, ip, lsl #15
        lsls r1, r1, #1
        bx lr
L_839880
        mov r0, #805306368
        mrs r2, CPSR
        bic r2, r2, #-268435456
        orr r2, r2, r0
        msr CPSR_f, r2
        bx lr
L_839898
        mov r0, #0
        bx lr
        ENDP

        END

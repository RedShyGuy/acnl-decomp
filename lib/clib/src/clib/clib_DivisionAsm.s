; The integer division of the ARM C library: hand-written assembly in the original, so the bodies are copied
; from ACNL USA 1.5 (orig/0004000000086300/code.elf) for armasm (see clib_MemoryAsm.s). Division by 0
; returns 0 through the handlers __aeabi_idiv0/__aeabi_ldiv0, which do nothing.

        ARM
        PRESERVE8


        AREA    |.text._ll_udiv|, CODE, READONLY, ALIGN=2

; (the quotient in r0/r1, the remainder in r2/r3)
; 0x0012F3F0 | nintendogs:bytes [tier A]
; u64 _ll_udiv(u64 dividend, u64 divisor)
        EXPORT  |_ll_udiv|
|_ll_udiv| PROC
        push {r4, r5, r6, lr}
        mov r4, r3
        mov r5, r2
        mov r3, r1
        mov r2, r0
        ENDP

; (the dividend in r2/r3, the divisor in r5/r4: a reciprocal estimate from the table at the end,
; refined by Newton steps; small quotients by shift and subtract)
; 0x0012F404 | nintendogs:bytes [tier B]
; u64 _ll_udiv_donemoving(u64 dividend, u64 divisor)
        EXPORT  |_ll_udiv_donemoving|
|_ll_udiv_donemoving| PROC
        cmp r4, #0
        movne ip, r4
        moveq ip, r5
        clz lr, ip
        add r0, lr, #1
        lsl ip, ip, r0
        rsbsne lr, lr, #63
        rsbseq lr, lr, #31
        bmi L_12f640
        cmp r3, #0
        clzne r1, r3
        clzeq r1, r2
        rsbsne r1, r1, #63
        rsbseq r1, r1, #31
        subs r6, r1, lr
        bmi L_12f654
        rsbspl r0, r6, #4
        bpl L_12f660
        sub r0, lr, #32
        cmp r0, #4
        orrle ip, ip, r5, lsr r0
        lsr ip, ip, #28
        add r1, pc, #572
        ldr ip, [r1, ip, lsl #2]
        cmp lr, #31
        subhi lr, lr, #32
        rsb r6, lr, #32
        bhi L_12f578
        umull r0, r1, ip, r5
        lsl r1, r1, r6
        orr r1, r1, r0, lsr lr
        lsl r0, r0, r6
        rsbs r0, r0, #0
        rsc r1, r1, #0
        umull r0, r1, ip, r1
        add ip, ip, r1
        umull r0, r1, ip, r5
        lsl r1, r1, r6
        orr r1, r1, r0, lsr lr
        lsl r0, r0, r6
        rsbs r0, r0, #0
        rsc r1, r1, #0
        cmp r3, #0
        umull r0, r1, ip, r1
        add ip, ip, r1
        beq L_12f4dc
        umull r0, r1, ip, r5
        lsl r1, r1, r6
        orr r1, r1, r0, lsr lr
        lsl r0, r0, r6
        rsbs r0, r0, #0
        rsc r1, r1, #0
        umull r0, r1, ip, r1
        add ip, ip, r1
L_12f4dc
        umull r1, r0, ip, r2
        mov r1, #0
        umlal r0, r1, ip, r3
        lsr r0, r0, lr
        orr r0, r0, r1, lsl r6
        umull r6, r4, r0, r5
        lsr r1, r1, lr
        mla r4, r1, r5, r4
        subs r2, r2, r6
        sbc r3, r3, r4
        cmp r3, #1
        cmpcc r2, r5
        popcc {r4, r5, r6, pc}
        umull r4, r6, ip, r2
        mov r4, #0
        umlal r6, r4, ip, r3
        mov r3, #0
        rsb ip, lr, #32
        lsr r6, r6, lr
        orr r6, r6, r4, lsl ip
        lsr r4, r4, lr
        umull lr, ip, r6, r5
        adds r0, r0, r6
        adc r1, r1, r4
        sub r2, r2, lr
        cmp r2, r5
        popcc {r4, r5, r6, pc}
        adds r0, r0, #1
        adc r1, r1, #0
        sub r2, r2, r5
        subs ip, r2, r5
        movcs r2, ip
        adcs r0, r0, #0
        adc r1, r1, #0
        subs ip, r2, r5
        movcs r2, ip
        adcs r0, r0, #0
        adc r1, r1, #0
        pop {r4, r5, r6, pc}
L_12f578
        umull r1, r0, ip, r5
        mov r1, #0
        umlal r0, r1, ip, r4
        lsl r1, r1, r6
        orr r1, r1, r0, lsr lr
        lsl r0, r0, r6
        rsbs r0, r0, #0
        rsc r1, r1, #0
        umull r0, r1, ip, r1
        add ip, ip, r1
        umull r1, r0, ip, r5
        mov r1, #0
        umlal r0, r1, ip, r4
        lsl r1, r1, r6
        orr r1, r1, r0, lsr lr
        lsl r0, r0, r6
        rsbs r0, r0, #0
        rsc r1, r1, #0
        umull r0, r1, ip, r1
        add ip, ip, r1
        sub ip, ip, #1
        umull r1, r0, ip, r2
        mov r1, #0
        umlal r0, r1, ip, r3
        lsr r0, r1, lr
        umull r6, r1, r0, r5
        subs r2, r2, r6
        mla r1, r0, r4, r1
        sbc r3, r3, r1
        cmp r3, r4
        cmpeq r2, r5
        movcc r1, #0
        popcc {r4, r5, r6, pc}
        umull r6, r1, ip, r2
        mov r6, #0
        umlal r1, r6, ip, r3
        mov r1, #0
        lsr r6, r6, lr
        umull lr, ip, r6, r5
        add r0, r0, r6
        subs r2, r2, lr
        mla lr, r6, r4, ip
        sbc r3, r3, lr
        cmp r3, r4
        cmpeq r2, r5
        popcc {r4, r5, r6, pc}
        add r0, r0, #1
        subs r2, r2, r5
        sbc r3, r3, r4
        pop {r4, r5, r6, pc}
L_12f640
        push {r2, r3}
        mov r1, #0
        mov r0, #0
        bl __aeabi_ldiv0
        pop {r2, r3, r4, r5, r6, pc}
L_12f654
        mov r1, #0
        mov r0, #0
        pop {r4, r5, r6, pc}
L_12f660
        rsb lr, r6, #32
        mov r0, #0
        mov r1, #0
        lsl r4, r4, r6
        orr r4, r4, r5, lsr lr
        lsl r5, r5, r6
L_12f678
        subs lr, r2, r5
        sbcs ip, r3, r4
        adc r0, r0, r0
        movcs r3, ip
        movcs r2, lr
        subs r6, r6, #1
        popcc {r4, r5, r6, pc}
        lsrs r4, r4, #1
        rrx r5, r5
        b L_12f678
        DCD 0xf0f0f0f0
        DCD 0xe38e38e3
        DCD 0xd79435e5
        DCD 0xcccccccc
        DCD 0xc30c30c3
        DCD 0xba2e8ba2
        DCD 0xb21642c8
        DCD 0xaaaaaaaa
        DCD 0xa3d70a3d
        DCD 0x9d89d89d
        DCD 0x97b425ed
        DCD 0x92492492
        DCD 0x8d3dcb08
        DCD 0x88888888
        DCD 0x84210842
        DCD 0x80000000
        ENDP

; (the quotient in r0/r1, the remainder in r2/r3)
; 0x0012F6E0 | nintendogs:bytes [tier A]
; s64 _ll_sdiv(s64 dividend, s64 divisor)
        EXPORT  |_ll_sdiv|
|_ll_sdiv| PROC
        push {r4, lr}
        asrs r4, r1, #1
        eor r4, r4, r3, lsr #1
        bpl L_12f6f8
        rsbs r0, r0, #0
        rsc r1, r1, #0
L_12f6f8
        tst r3, r3
        bpl L_12f708
        rsbs r2, r2, #0
        rsc r3, r3, #0
L_12f708
        bl _ll_udiv
        tst r4, #1073741824
        beq L_12f71c
        rsbs r0, r0, #0
        rsc r1, r1, #0
L_12f71c
        tst r4, #-2147483648
        beq L_12f72c
        rsbs r2, r2, #0
        rsc r3, r3, #0
L_12f72c
        pop {r4, pc}
        ENDP

        AREA    |.text._ll_udiv10|, CODE, READONLY, ALIGN=2

; (the quotient in r0/r1, the remainder in r2)
; 0x002F7E98 | nintendogs:bytes [tier A]
; __value_in_regs clib::Quotient10 _ll_udiv10(u64 value)
        EXPORT  |_ll_udiv10|
|_ll_udiv10| PROC
        push {r4, r5, lr}
        subs r2, r0, #10
        lsr lr, r0, #2
        sbcs r3, r1, #0
        orr lr, lr, r1, lsl #30
        subs r0, r0, lr
        sbc r1, r1, r1, lsr #2
        lsr lr, r0, #4
        orr lr, lr, r1, lsl #28
        adds r0, r0, lr
        adc r1, r1, r1, lsr #4
        lsr lr, r0, #8
        orr lr, lr, r1, lsl #24
        adds r0, r0, lr
        adc r1, r1, r1, lsr #8
        lsr lr, r0, #16
        orr lr, lr, r1, lsl #16
        adds r0, r0, lr
        adc r1, r1, r1, lsr #16
        adds r0, r0, r1
        adc r1, r1, #0
        lsr r0, r0, #3
        orr r0, r0, r1, lsl #29
        lsr r1, r1, #3
        adds r5, r0, r0, lsl #2
        lsl r4, r1, #2
        orr r4, r4, r0, lsr #30
        adc r4, r4, r1
        adds r5, r5, r5
        adc r4, r4, r4
        subs r2, r2, r5
        sbcs r3, r3, r4
        mov r3, #0
        addmi r2, r2, #10
        popmi {r4, r5, pc}
        adds r0, r0, #1
        adc r1, r1, #0
        pop {r4, r5, pc}
        ENDP

        AREA    |.text._udiv10|, CODE, READONLY, ALIGN=2

; (value / 10 in r0, value % 10 in r1: multiplication by the reciprocal, corrected by one)
; 0x002F7DBC (name is ours)
; u64 _udiv10(u32 value)
        EXPORT  |_udiv10|
|_udiv10| PROC
        sub r1, r0, #10
        sub r0, r0, r0, lsr #2
        add r0, r0, r0, lsr #4
        add r0, r0, r0, lsr #8
        add r0, r0, r0, lsr #16
        lsr r0, r0, #3
        add r2, r0, r0, lsl #2
        subs r1, r1, r2, lsl #1
        addpl r0, r0, #1
        addmi r1, r1, #10
        bx lr
        ENDP

        AREA    |.text.__aeabi_lmul|, CODE, READONLY, ALIGN=2

; (the low 64 bits of the product)
; 0x002F94C8 (name is ours, after the ARM run-time ABI)
; u64 __aeabi_lmul(u64 a, u64 b)
        EXPORT  |__aeabi_lmul|
|__aeabi_lmul| PROC
        stmfd sp!, {lr}
        mov lr, r0
        umull r0, ip, r2, lr
        mla r1, r2, r1, ip
        mla r1, r3, lr, r1
        ldmfd sp!, {pc}
        ENDP

        AREA    |.text.__aeabi_llsl|, CODE, READONLY, ALIGN=2

; (value << shift; a shift of 64 or more gives 0)
; 0x002FA9F8 (name is ours, after the ARM run-time ABI)
; u64 __aeabi_llsl(u64 value, int shift)
        EXPORT  |__aeabi_llsl|
|__aeabi_llsl| PROC
        subs r3, r2, #32
        bpl L___aeabi_llsl_1
        rsb r3, r2, #32
        lsl r1, r1, r2
        orr r1, r1, r0, lsr r3
        lsl r0, r0, r2
        bx lr
L___aeabi_llsl_1
        lsl r1, r0, r3
        mov r0, #0
        bx lr
        ENDP

        AREA    |.text.__aeabi_uidiv|, CODE, READONLY, ALIGN=2

; (also __aeabi_uidivmod: the remainder in r1; goes on in the shared loop of __aeabi_idiv)
; 0x002F88A8 | nintendogs:bytes [tier A]
; u32 __aeabi_uidiv(u32 dividend, u32 divisor)
        EXPORT  |__aeabi_uidiv|
|__aeabi_uidiv| PROC
        movs r2, #0
        rsbs r3, r1, r0, lsr #2
        bcc L_2fa0d8
        rsbs r3, r1, r0, lsr #5
        bcc L_2fa0b4
        rsbs r3, r1, r0, lsr #8
        bcc L_2fa090
        rsbs r3, r1, r0, lsr #12
        bcc L_2fa05c
        rsbs r3, r1, r0, lsr #16
        bcc L_2fa02c
        b L_2fa004
        ENDP

        AREA    |.text.__aeabi_idiv|, CODE, READONLY, ALIGN=2

; (also __aeabi_idivmod: the remainder in r1; non-negative arguments take the unsigned loop,
; a divisor of 0 calls __aeabi_idiv0)
; 0x002F9FD0 | nintendogs:bytes [tier A]
; s32 __aeabi_idiv(s32 dividend, s32 divisor)
        EXPORT  |__aeabi_idiv|
|__aeabi_idiv| PROC
        orrs r3, r0, r1
        bmi L_2fa110
        rsbs r3, r1, r0, lsr #1
        bcc L_2fa0f4
        movs r2, #0
        rsbs r3, r1, r0, lsr #4
        bcc L_2fa0c0
        rsbs r3, r1, r0, lsr #8
        bcc L_2fa090
        rsbs r3, r1, r0, lsr #12
        bcc L_2fa05c
        rsbs r3, r1, r0, lsr #16
        bcc L_2fa02c
L_2fa004
        lsl r1, r1, #8
        rsbs r3, r1, r0, lsr #16
        orr r2, r2, #-16777216
        orrcs r2, r2, #16711680
        lslcs r1, r1, #8
        rsbs r3, r1, r0, lsr #12
        bcc L_2fa05c
        rsbs r3, r1, #0
        bcs L_2fa1ec
L_2fa028
        lsrcs r1, r1, #8
L_2fa02c
        rsbs r3, r1, r0, lsr #15
        subcs r0, r0, r1, lsl #15
        adcs r2, r2, r2
        rsbs r3, r1, r0, lsr #14
        subcs r0, r0, r1, lsl #14
        adcs r2, r2, r2
        rsbs r3, r1, r0, lsr #13
        subcs r0, r0, r1, lsl #13
        adcs r2, r2, r2
        rsbs r3, r1, r0, lsr #12
        subcs r0, r0, r1, lsl #12
        adcs r2, r2, r2
L_2fa05c
        rsbs r3, r1, r0, lsr #11
        subcs r0, r0, r1, lsl #11
        adcs r2, r2, r2
        rsbs r3, r1, r0, lsr #10
        subcs r0, r0, r1, lsl #10
        adcs r2, r2, r2
        rsbs r3, r1, r0, lsr #9
        subcs r0, r0, r1, lsl #9
        adcs r2, r2, r2
        rsbs r3, r1, r0, lsr #8
        subcs r0, r0, r1, lsl #8
        adcs r2, r2, r2
        bcs L_2fa028
L_2fa090
        rsbs r3, r1, r0, lsr #7
        subcs r0, r0, r1, lsl #7
        adcs r2, r2, r2
        rsbs r3, r1, r0, lsr #6
        subcs r0, r0, r1, lsl #6
        adcs r2, r2, r2
        rsbs r3, r1, r0, lsr #5
        subcs r0, r0, r1, lsl #5
        adcs r2, r2, r2
L_2fa0b4
        rsbs r3, r1, r0, lsr #4
        subcs r0, r0, r1, lsl #4
        adcs r2, r2, r2
L_2fa0c0
        rsbs r3, r1, r0, lsr #3
        subcs r0, r0, r1, lsl #3
        adcs r2, r2, r2
        rsbs r3, r1, r0, lsr #2
        subcs r0, r0, r1, lsl #2
        adcs r2, r2, r2
L_2fa0d8
        rsbs r3, r1, r0, lsr #1
        subcs r0, r0, r1, lsl #1
        adcs r2, r2, r2
        subs r1, r0, r1
        movcc r1, r0
        adc r0, r2, r2
        bx lr
L_2fa0f4
        subs r1, r0, r1
        bcc L_2fa104
        movs r0, #1
        bx lr
L_2fa104
        mov r1, r0
        movs r0, #0
        bx lr
L_2fa110
        ands r2, r1, #-2147483648
        rsbmi r1, r1, #0
        eors ip, r2, r0, asr #32
        rsbcs r0, r0, #0
        rsbs r3, r1, r0, lsr #4
        bcc L_2fa1a0
        rsbs r3, r1, r0, lsr #8
        bcc L_2fa170
        lsl r1, r1, #6
        rsbs r3, r1, r0, lsr #8
        orr r2, r2, #-67108864
        bcc L_2fa170
        lsl r1, r1, #6
        rsbs r3, r1, r0, lsr #8
        orr r2, r2, #66060288
        bcc L_2fa170
        lsl r1, r1, #6
        rsbs r3, r1, r0, lsr #8
        orr r2, r2, #1032192
        lslcs r1, r1, #6
        orrcs r2, r2, #16128
        rsbs r3, r1, #0
        bcs L_2fa1e4
L_2fa16c
        lsrcs r1, r1, #6
L_2fa170
        rsbs r3, r1, r0, lsr #7
        subcs r0, r0, r1, lsl #7
        adcs r2, r2, r2
        rsbs r3, r1, r0, lsr #6
        subcs r0, r0, r1, lsl #6
        adcs r2, r2, r2
        rsbs r3, r1, r0, lsr #5
        subcs r0, r0, r1, lsl #5
        adcs r2, r2, r2
        rsbs r3, r1, r0, lsr #4
        subcs r0, r0, r1, lsl #4
        adcs r2, r2, r2
L_2fa1a0
        rsbs r3, r1, r0, lsr #3
        subcs r0, r0, r1, lsl #3
        adcs r2, r2, r2
        rsbs r3, r1, r0, lsr #2
        subcs r0, r0, r1, lsl #2
        adcs r2, r2, r2
        bcs L_2fa16c
        rsbs r3, r1, r0, lsr #1
        subcs r0, r0, r1, lsl #1
        adcs r2, r2, r2
        subs r1, r0, r1
        movcc r1, r0
        adc r0, r2, r2
        asrs ip, ip, #31
        rsbmi r0, r0, #0
        rsbcs r1, r1, #0
        bx lr
L_2fa1e4
        asrs ip, ip, #31
        rsbmi r0, r0, #0
L_2fa1ec
        push {r0, lr}
        movs r0, #0
        bl __aeabi_idiv0
        pop {r1, pc}
        ENDP

        AREA    |.text.__aeabi_ldiv0|, CODE, READONLY, ALIGN=2

; 0x00140134 | mk7dlp:callgraph [tier C]
; void __aeabi_ldiv0()
        EXPORT  |__aeabi_ldiv0|
|__aeabi_ldiv0| PROC
        mov r0, r0
L_140138
        bx lr
        ENDP

        AREA    |.text.__aeabi_idiv0|, CODE, READONLY, ALIGN=2

; (nintendogs calls it __I$use$fp; it is what __aeabi_idiv calls for a divisor of 0)
; 0x00140200 | mk7dlp:callgraph [tier C]
; void __aeabi_idiv0()
        EXPORT  |__aeabi_idiv0|
|__aeabi_idiv0| PROC
        b L_140138
        ENDP

        END

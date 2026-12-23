; The decimal conversion helpers of the ARM C library (btod: extended precision arithmetic for strtod and the
; printf family): hand-written assembly in the original, so the bodies are copied from ACNL USA 1.5
; (orig/0004000000086300/code.elf) for armasm (see clib_MemoryAsm.s). An extended precision number is
; a sign/exponent word and a 64 bit mantissa.

        ARM
        PRESERVE8


        AREA    |.text.__btod_d2e|, CODE, READONLY, ALIGN=2

; (a double (high word in r0) as an extended precision number in r0-r2: sign and exponent, the
; mantissa with its leading one; denormals are normalized)
; 0x001511EC (name is ours)
; __value_in_regs clib::Extended __btod_d2e(u32 high, u32 low)
        EXPORT  |__btod_d2e|
|__btod_d2e| PROC
        lsls ip, r0, #1
        teqeq r1, #0
        lsr r0, ip, #20
        lsl r3, ip, #10
        lsl r2, r1, #11
        addne r0, r0, #30720
        orr r1, r3, r1, lsr #21
        rrx r0, r0
        orrne r1, r1, #-2147483648
        asrs ip, ip, #21
        beq L_151278
        cmn ip, #1
        orreq r0, r0, #1073741824
        bx lr
L_151224
        lsrs r3, r2, #16
        lsleq r2, r2, #16
        moveq ip, #16
        movne ip, #0
        sub r0, r0, #31
        lsrs r3, r2, #24
        lsleq r2, r2, #8
        addeq ip, ip, #8
        lsrs r3, r2, #28
        lsleq r2, r2, #4
        addeq ip, ip, #4
        lsrs r3, r2, #30
        lsleq r2, r2, #2
        addeq ip, ip, #2
        lsrs r3, r2, #31
        lsleq r2, r2, #1
        addeq ip, ip, #1
        mov r1, r2
        mov r2, #0
        sub r0, r0, ip
        bx lr
L_151278
        tst r1, #-2147483648
        bxeq lr
        bics r1, r1, #-2147483648
        beq L_151224
        lsrs r3, r1, #16
        lsleq r1, r1, #16
        moveq ip, #16
        movne ip, #0
        lsrs r3, r1, #24
        lsleq r1, r1, #8
        addeq ip, ip, #8
        lsrs r3, r1, #28
        lsleq r1, r1, #4
        addeq ip, ip, #4
        lsrs r3, r1, #30
        lsleq r1, r1, #2
        addeq ip, ip, #2
        lsrs r3, r1, #31
        addeq ip, ip, #1
        rsb r3, ip, #32
        lsleq r1, r1, #1
        orr r1, r1, r2, lsr r3
        lsl r2, r2, ip
        sub r0, r0, ip
        add r0, r0, #1
        bx lr
        ENDP

; (divides two extended precision numbers: sign and exponent in r0/r3, the 64 bit mantissas in
; r1:r2 and r4:r5; the first quotient digit comes from the reciprocal table of 128 bytes behind
; the code, indexed by the top byte of the divisor)
; 0x001512E0 | nintendogs:bytes-fuzzy [tier A]
; void __btod_div_common()
        EXPORT  |__btod_div_common|
|__btod_div_common| PROC
        bic ip, r0, #-16777216
        eor r0, r0, r3
        bic r7, r3, #-16777216
        sub r3, ip, r7
        add r3, r3, #16128
        and r0, r0, #-2147483648
        add r3, r3, #255
        push {r7, r8, fp, lr}
        add r6, pc, #544
        push {r0, r3}
        lsr r3, r4, #16
        lsr fp, r5, #16
        ldrb r6, [r6, r3, lsr #8]
        bic lr, r5, fp, lsl #16
        bic r8, r4, r3, lsl #16
        lsrs r1, r1, #1
        mla r7, r3, r6, r6
        rrxs r2, r2
        movcs r0, #-2147483648
        movcc r0, #0
        rsb r7, r7, #8388608
        mul r6, r7, r6
        lsr r7, r4, #13
        lsr r6, r6, #19
        add r6, r6, #2
        mla ip, r7, r6, r6
        rsb ip, ip, #536870912
        lsr r7, ip, #16
        bic ip, ip, r7, lsl #16
        mul r4, r7, r6
        mul r5, ip, r6
        lsr r7, r1, #15
        add r6, r4, r5, lsr #16
        lsr r6, r6, #6
        mul ip, r6, r7
        lsr ip, ip, #16
        mul r7, ip, fp
        lsl r4, ip, #16
        subs r2, r2, r7
        mul r7, r3, ip
        sbc r1, r1, r7
        mul r7, ip, lr
        subs r0, r0, r7, lsl #16
        sbcs r2, r2, r7, lsr #16
        mul r7, ip, r8
        subcc r2, r2, r7, lsl #16
        subscs r2, r2, r7, lsl #16
        sbc r1, r1, r7, lsr #16
        lsr r7, r1, #2
        mul ip, r6, r7
        lsr ip, ip, #16
        mul r7, ip, fp
        subs r0, r0, r7, lsl #19
        sbcs r2, r2, r7, lsr #13
        mul r7, r3, ip
        subcc r2, r2, r7, lsl #19
        subscs r2, r2, r7, lsl #19
        sbc r1, r1, r7, lsr #13
        mul r7, ip, lr
        add r4, r4, ip, lsl #3
        subs r0, r0, r7, lsl #3
        sbcs r2, r2, r7, lsr #29
        mul r7, ip, r8
        subcc r2, r2, r7, lsl #3
        subscs r2, r2, r7, lsl #3
        sbc r1, r1, r7, lsr #29
        ldr r7, [sp, #12]
        lsl r1, r1, #26
        orr r1, r1, r2, lsr #6
        lsl r2, r2, #26
        lsr r7, r1, #15
        orr r2, r2, r0, lsr #6
        mul ip, r6, r7
        lsl r0, r0, #26
        lsr ip, ip, #16
        mul r7, ip, fp
        lsl r5, ip, #22
        add r4, r4, ip, lsr #10
        subs r2, r2, r7
        mul r7, r3, ip
        sbc r1, r1, r7
        mul r7, ip, lr
        subs r0, r0, r7, lsl #16
        sbcs r2, r2, r7, lsr #16
        mul r7, ip, r8
        subcc r2, r2, r7, lsl #16
        subscs r2, r2, r7, lsl #16
        sbc r1, r1, r7, lsr #16
        lsr r7, r1, #2
        mul ip, r6, r7
        lsr ip, ip, #16
        mul r7, ip, fp
        subs r0, r0, r7, lsl #19
        sbcs r2, r2, r7, lsr #13
        mul r7, r3, ip
        subcc r2, r2, r7, lsl #19
        subscs r2, r2, r7, lsl #19
        sbc r1, r1, r7, lsr #13
        mul r7, ip, lr
        subs r0, r0, r7, lsl #3
        sbcs r2, r2, r7, lsr #29
        mul r7, ip, r8
        subcc r2, r2, r7, lsl #3
        subscs r2, r2, r7, lsl #3
        sbc r1, r1, r7, lsr #29
        lsl r1, r1, #26
        orr r1, r1, r2, lsr #6
        adds r5, r5, ip, lsl #9
        lsr r7, r1, #15
        lsl r2, r2, #26
        mul ip, r6, r7
        orr r2, r2, r0, lsr #6
        adc r4, r4, #0
        lsl r0, r0, #26
        lsr ip, ip, #16
        mul r7, ip, fp
        lsl r6, ip, #28
        subs r2, r2, r7
        mul r7, r3, ip
        sbc r1, r1, r7
        mul r7, ip, lr
        subs r0, r0, r7, lsl #16
        sbcs r2, r2, r7, lsr #16
        mul r7, ip, r8
        subcc r2, r2, r7, lsl #16
        subscs r2, r2, r7, lsl #16
        sbc r1, r1, r7, lsr #16
        adds r5, r5, ip, lsr #4
        lsl r1, r1, #14
        orr r1, r1, r2, lsr #18
        lsl r2, r2, #14
        orr r2, r2, r0, lsr #18
        lsl r0, r0, #14
        adc r4, r4, #0
        orr r3, r8, r3, lsl #16
        orr r8, lr, fp, lsl #16
        mov lr, #0
        mov fp, #0
        subs ip, r2, r8
        sbcs r7, r1, r3
        adc lr, lr, lr
        movcs r2, ip
        movcs r1, r7
        adds r0, r0, r0
        adcs r2, r2, r2
        adcs r1, r1, r1
        adc fp, fp, fp
        subs ip, r2, r8
        sbcs r7, r1, r3
        sbcs fp, fp, #0
        mov fp, #0
        adc lr, lr, lr
        movcs r2, ip
        movcs r1, r7
        adds r0, r0, r0
        adcs r2, r2, r2
        adcs r1, r1, r1
        adc fp, fp, fp
        subs ip, r2, r8
        sbcs r7, r1, r3
        sbcs fp, fp, #0
        movcs r2, ip
        movcs r1, r7
        adc lr, lr, lr
        orrs r7, r1, r2
        orrne r6, r6, #1
        adds r6, r6, lr, lsl #28
        adcs r2, r5, #0
        adcs r1, r4, #0
        popmi {r0, r3, r7, r8}
        popmi {fp, pc}
        adds r6, r6, r6
        pop {r0, r3, r7, r8}
        adcs r2, r2, r2
        pop {fp, lr}
        adc r1, r1, r1
        sub r3, r3, #1
        bx lr
        DCD 0x7e7f8080
        DCD 0x7a7b7c7d
        DCD 0x76777879
        DCD 0x73747576
        DCD 0x70717172
        DCD 0x6d6e6e6f
        DCD 0x6a6b6c6c
        DCD 0x6868696a
        DCD 0x65666667
        DCD 0x63636464
        DCD 0x60616162
        DCD 0x5e5f5f60
        DCD 0x5c5d5d5e
        DCD 0x5a5b5b5c
        DCD 0x5859595a
        DCD 0x56575758
        DCD 0x55555556
        DCD 0x53535454
        DCD 0x51525252
        DCD 0x50505051
        DCD 0x4e4f4f4f
        DCD 0x4d4d4d4e
        DCD 0x4b4c4c4c
        DCD 0x4a4a4b4b
        DCD 0x4949494a
        DCD 0x47484848
        DCD 0x46474747
        DCD 0x45454646
        DCD 0x44444445
        DCD 0x43434344
        DCD 0x42424243
        DCD 0x41414142
        ENDP

; (rounds the extended precision result to a double in r0/r1; overflow gives infinity)
; 0x00151628 | mk7dlp:bytes [tier B]
; f64 _e2d()
        EXPORT  |_e2d|
|_e2d| PROC
        orr r6, r6, r6, lsl #16
        sub r3, r3, #15360
        lsr r6, r6, #16
        orr r6, r6, r2, lsl #21
        lsr r2, r2, #11
        orr r2, r2, r1, lsl #21
        push {r4, lr}
        lsr r1, r1, #11
        sub r3, r3, #1
        bl _e2e
        bic r0, r0, #-2147483648
        add ip, r0, #1
        and r7, r0, #-2147483648
        add r0, r1, r0, lsl #20
        mov r1, r2
        cmp ip, #2048
        orr r0, r0, r7
        popcc {r4, pc}
        mov r1, #0
        ldr r0, [pc, #4]
        orr r0, r0, r7
        pop {r4, pc}
        DCD 0x7ff00000
        ENDP

; (rounds the extended precision mantissa, denormalizes a negative exponent)
; 0x00151684 | nintendogs:bytes-fuzzy [tier A]
; void _e2e()
        EXPORT  |_e2e|
|_e2e| PROC
        cmp r3, #0
        bmi L_1516e8
L_15168c
        lsls r7, r6, #1
        beq L_1516dc
L_151694
        push {r2, r3, r4, lr}
        rrx r7, r7
        push {r0, r1}
        mov r0, #16
        mov r1, #16
        mov r0, #0
        pop {r0, r1, r2, r3}
        add fp, fp, #1
        cmp fp, #1
        lsrseq r7, r7, #32
        pop {r4, lr}
        addscs r2, r2, #1
        addscs r1, r1, #1
        movcs r1, #-2147483648
        adc r3, r3, #0
L_1516d0
        and r0, r0, #-2147483648
        orr r0, r3, r0
        bx lr
L_1516dc
        bcc L_1516d0
        lsrs r7, r2, #1
        b L_151694
L_1516e8
        orr r6, r6, r6, lsl #16
        cmn r3, #64
        lsr r6, r6, #16
        ble L_151738
        cmn r3, #32
        orrle r6, r6, r2
        movle r2, r1
        movle r1, #0
        addle r3, r3, #32
        rsbs r3, r3, #0
        beq L_15168c
        orr r6, r6, r6, lsl #16
        rsb r7, r3, #32
        lsr r6, r6, #16
        orr r6, r6, r2, lsl r7
        lsr r2, r2, r3
        orr r2, r2, r1, lsl r7
        lsr r1, r1, r3
        mov r3, #0
        b L_15168c
L_151738
        orr r6, r6, r2
        mov r3, #0
        mov r2, #0
        orr r6, r6, r6, lsl #16
        lsr r6, r6, #16
        orr r6, r6, r1
        mov r1, #0
        orrlt r6, r6, r6, lsl #16
        lsrlt r6, r6, #16
        b L_15168c
        ENDP

; (the quotient of two extended precision numbers of three words, as a double)
; 0x00151760 (name is ours)
; __value_in_regs clib::BtodDouble __btod_div(const clib::Extended* pA, const clib::Extended* pB, int rounding)
        EXPORT  |__btod_div|
|__btod_div| PROC
        push {r6, r7, fp, lr}
        mov fp, r2
        push {r4, r5}
        ldm r1, {r3, r4, r5}
        ldm r0, {r0, r1, r2}
        bics ip, r1, r0, lsl #1
        bicsmi ip, r4, r3, lsl #1
        bpl L_151788
        bl __btod_div_common
        bl _e2d
L_151788
        pop {r4, r5, r6, r7}
        pop {fp, pc}
        ENDP

; (the product of two extended precision numbers of three words, as a double)
; 0x00151790 (name is ours)
; __value_in_regs clib::BtodDouble __btod_mult(const clib::Extended* pA, const clib::Extended* pB, int rounding)
        EXPORT  |__btod_mult|
|__btod_mult| PROC
        push {r6, r7, fp, lr}
        mov fp, r2
        push {r4, r5}
        ldm r1, {r3, r4, r5}
        ldm r0, {r0, r1, r2}
        tst r0, #1073741824
        tsteq r3, #1073741824
        bne L_1517b8
        bl __btod_mult_common
        bl _e2d
L_1517b8
        pop {r4, r5, r6, r7}
        pop {fp, pc}
        ENDP

        AREA    |.text.__btod_ediv|, CODE, READONLY, ALIGN=2

; (the quotient as an extended precision number in r0-r3: the code of __btod_div with _e2e)
; 0x002F8B14 (name is ours)
; __value_in_regs clib::Extended __btod_ediv(const clib::Extended* pA, const clib::Extended* pB, int rounding)
        EXPORT  |__btod_ediv|
|__btod_ediv| PROC
        push {r6, r7, fp, lr}
        mov fp, r2
        push {r4, r5}
        ldm r1, {r3, r4, r5}
        ldm r0, {r0, r1, r2}
        bics ip, r1, r0, lsl #1
        bicsmi ip, r4, r3, lsl #1
        bpl L_2f8b3c
        bl __btod_div_common
        bl _e2e
L_2f8b3c
        pop {r4, r5, r6, r7}
        pop {fp, pc}
        ENDP

        AREA    |.text.__btod_emul|, CODE, READONLY, ALIGN=2

; (the product as an extended precision number in r0-r3: the code of __btod_mult with _e2e)
; 0x002F8CB0 (name is ours)
; __value_in_regs clib::Extended __btod_emul(const clib::Extended* pA, const clib::Extended* pB, int rounding)
        EXPORT  |__btod_emul|
|__btod_emul| PROC
        push {r6, r7, fp, lr}
        mov fp, r2
        push {r4, r5}
        ldm r1, {r3, r4, r5}
        ldm r0, {r0, r1, r2}
        tst r0, #1073741824
        tsteq r3, #1073741824
        bne L_2f8cd8
        bl __btod_mult_common
        bl _e2e
L_2f8cd8
        pop {r4, r5, r6, r7}
        pop {fp, pc}
        ENDP

        AREA    |.text.__btod_mult_common|, CODE, READONLY, ALIGN=2

; (multiplies two extended precision numbers, registers as in __btod_div_common)
; 0x001517C0 | nintendogs:bytes-fuzzy [tier A]
; void __btod_mult_common()
        EXPORT  |__btod_mult_common|
|__btod_mult_common| PROC
        bic r7, r0, #-16777216
        eor r0, r0, r3
        bic ip, r3, #-16777216
        add r3, r7, ip
        sub r3, r3, #16128
        and r0, r0, #-2147483648
        sub r3, r3, #254
        teq r2, #0
        beq L_15195c
        teq r5, #0
        beq L_1518e4
        push {r0, r8, fp, lr}
        lsr r0, r1, #16
        lsr r6, r4, #16
        bic r8, r1, r0, lsl #16
        mul ip, r0, r6
        bic r7, r4, r6, lsl #16
        mul r6, r8, r6
        mul r8, r7, r8
        mul r7, r0, r7
        adds r8, r8, r6, lsl #16
        adc ip, ip, r6, lsr #16
        lsr fp, r2, #16
        adds r8, r8, r7, lsl #16
        lsr r6, r5, #16
        adc r0, ip, r7, lsr #16
        bic lr, r2, fp, lsl #16
        mul ip, fp, r6
        bic r7, r5, r6, lsl #16
        mul r6, lr, r6
        mul lr, r7, lr
        mul r7, fp, r7
        adds lr, lr, r6, lsl #16
        adc ip, ip, r6, lsr #16
        mov r6, #0
        adds lr, lr, r7, lsl #16
        adc fp, ip, r7, lsr #16
        adds r8, r8, fp
        adc r0, r0, #0
        adds fp, r8, lr
        adcs r8, r8, r0
        adc r0, r0, #0
        subs r7, r1, r2
        mov r1, #0
        mvncc r1, r1
        subcc r6, r4, r5
        subsne ip, r5, r4
        lsr r4, r7, #16
        moveq r1, #0
        subcc r6, r6, r7
        bic r5, r7, r4, lsl #16
        lsr r7, ip, #16
        mvncc r1, r1
        mla r2, r4, r7, r6
        bic ip, ip, r7, lsl #16
        mul r7, r5, r7
        mul r6, ip, r5
        mul ip, r4, ip
        adds r6, r6, r7, lsl #16
        adc r2, r2, r7, lsr #16
        adds r6, r6, ip, lsl #16
        adc r2, r2, ip, lsr #16
        adds r6, fp, r6
        orr lr, lr, lr, lsl #2
        adcs r2, r8, r2
        adcs r1, r0, r1
        orr r6, r6, lr, lsr #2
        popmi {r0, r8, fp, pc}
        adds r6, r6, r6
        adcs r2, r2, r2
        adc r1, r1, r1
        sub r3, r3, #1
        pop {r0, r8, fp, pc}
L_1518e4
        lsr r5, r4, #16
        lsr r7, r1, #16
        bic r6, r4, r5, lsl #16
        bic ip, r1, r7, lsl #16
        mul r4, r5, r7
        mul r7, r6, r7
        mul r1, ip, r6
        mul ip, r5, ip
        adds r1, r1, r7, lsl #16
        adc r4, r4, r7, lsr #16
        lsr r7, r2, #16
        adds r1, r1, ip, lsl #16
        adc r4, r4, ip, lsr #16
        bic ip, r2, r7, lsl #16
        mul r2, r5, r7
        mul r7, r6, r7
        mul r6, ip, r6
        mul ip, r5, ip
        adds r6, r6, r7, lsl #16
        adc r2, r2, r7, lsr #16
        adds r6, r6, ip, lsl #16
        adc r5, r2, ip, lsr #16
        adds r2, r5, r1
        adcs r1, r4, #0
        bxmi lr
        adds r6, r6, r6
        adcs r2, r2, r2
        adc r1, r1, r1
        sub r3, r3, #1
        bx lr
L_15195c
        teq r5, #0
        beq L_1519dc
        lsr r2, r1, #16
        lsr r7, r4, #16
        bic r6, r1, r2, lsl #16
        bic ip, r4, r7, lsl #16
        mul r1, r2, r7
        mul r7, r6, r7
        mul r4, ip, r6
        mul ip, r2, ip
        adds r4, r4, r7, lsl #16
        adc r1, r1, r7, lsr #16
        lsr r7, r5, #16
        adds r4, r4, ip, lsl #16
        adc r1, r1, ip, lsr #16
        bic ip, r5, r7, lsl #16
        mul r5, r2, r7
        mul r7, r6, r7
        mul r6, ip, r6
        mul ip, r2, ip
        adds r6, r6, r7, lsl #16
        adc r5, r5, r7, lsr #16
        adds r6, r6, ip, lsl #16
        adc r2, r5, ip, lsr #16
        adds r2, r2, r4
        adcs r1, r1, #0
        bxmi lr
        adds r6, r6, r6
        adcs r2, r2, r2
        adc r1, r1, r1
        sub r3, r3, #1
        bx lr
L_1519dc
        lsr r5, r4, #16
        lsr r7, r1, #16
        bic r6, r4, r5, lsl #16
        bic ip, r1, r7, lsl #16
        mul r1, r5, r7
        mul r7, r6, r7
        mul r2, ip, r6
        mov r6, #0
        mul ip, r5, ip
        adds r2, r2, r7, lsl #16
        adc r1, r1, r7, lsr #16
        adds r2, r2, ip, lsl #16
        adcs r1, r1, ip, lsr #16
        bxmi lr
        adds r2, r2, r2
        adc r1, r1, r1
        sub r3, r3, #1
        bx lr
        ENDP

        END

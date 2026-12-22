; The assembly functions of the JPEG decoder (nn::jpeg::CTR::detail::JpegMpDecoderAsm*).
; Hand-written assembly in the original: all functions lie in one code section, and a function may
; load a constant from the literal pool of an earlier one. The file name is ours; the bodies follow
; ACNL USA 1.5 (orig/0004000000086300/code.elf), the tables inside the functions are DCD data.

        AREA    |.text|, CODE, READONLY, ALIGN=2
        ARM
        PRESERVE8

; 0x00148F30 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmConvertWorkToAsm(nn::jpeg::CTR::JpegMpDecoderContext*)
        EXPORT  |_ZN2nn4jpeg3CTR6detail32JpegMpDecoderAsmConvertWorkToAsmEPNS1_20JpegMpDecoderContextE|
|_ZN2nn4jpeg3CTR6detail32JpegMpDecoderAsmConvertWorkToAsmEPNS1_20JpegMpDecoderContextE| PROC
        ldrsb ip, [r0, #42]
        ldr r1, [r0, #80]
        ldr r2, [r0]
        ldr r3, [r0, #84]
        orr r1, r1, #-2147483648
        ror r1, r1, ip
        rsb ip, ip, #31
        lsr r1, r1, ip
        lsl r1, r1, ip
        ldr ip, [r0, #56]
        str r1, [r0, #112]
        add r2, r2, r3
        str r2, [r0, #108]
        lsl r1, ip, #1
        str r1, [r0, #116]
        add r2, r1, ip
        str r2, [r0, #120]
        lsl r2, ip, #2
        str r2, [r0, #124]
        bx lr
        ENDP

; 0x00148F80 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmConvertWorkToC(nn::jpeg::CTR::JpegMpDecoderContext*)
        EXPORT  |_ZN2nn4jpeg3CTR6detail30JpegMpDecoderAsmConvertWorkToCEPNS1_20JpegMpDecoderContextE|
|_ZN2nn4jpeg3CTR6detail30JpegMpDecoderAsmConvertWorkToCEPNS1_20JpegMpDecoderContextE| PROC
        ldr r1, [r0, #112]
        ldr r2, [r0, #108]
        ldr r3, [r0]
        rsb ip, r1, #0
        and ip, r1, ip
        clz ip, ip
        strb ip, [r0, #42]
        rsb ip, ip, #32
        lsr ip, r1, ip
        str ip, [r0, #80]
        sub r2, r2, r3
        str r2, [r0, #84]
        bx lr
        ENDP

; 0x00148FB4 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmGetMatrix(nn::jpeg::CTR::JpegMpDecoderContext*, int, short*)
        EXPORT  |_ZN2nn4jpeg3CTR6detail25JpegMpDecoderAsmGetMatrixEPNS1_20JpegMpDecoderContextEiPs|
|_ZN2nn4jpeg3CTR6detail25JpegMpDecoderAsmGetMatrixEPNS1_20JpegMpDecoderContextEiPs| PROC
        mov ip, r2
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        cmp r1, #0
        moveq lr, #624
        movne lr, #2000
        add r8, r0, #512
        ldr sl, L_149410
        ldr r5, [r0, #88]
        ldr r4, [r0, #108]
        ldr r6, [r0, #112]
        ldrb r7, [r0, #43]
        add ip, r0, sl
        lsls sl, r6, #8
        bne L_14901c
        cmp r4, r5
        bcs L_1493b8
        ldrb r7, [r4], #1
        rsb sl, r6, #0
        and sl, r6, sl
        bic r6, r6, sl
        clz sl, sl
        add sl, sl, #8
        cmp r7, #255
        addeq r4, r4, #1
        orr fp, r7, #-2147483648
        orr r6, r6, fp, ror sl
L_14901c
        add sl, ip, lr
        add sl, sl, r6, lsr #24
        ldrb fp, [sl, #174]
        ldrb r9, [sl, #430]
        cmp fp, #0
        beq L_1490e4
        lsls r6, r6, fp
        beq L_1493f0
L_14903c
        movs r0, r9
        ldr r3, [sp, #32]
        beq L_149190
        mov r0, #1
        lsls r6, r6, #1
        bne L_149070
        cmp r4, r5
        bcs L_1493d0
        ldrb r7, [r4], #1
        mov sl, #16777216
        cmp r7, #255
        addeq r4, r4, #1
        orrs r6, sl, r7, lsl #25
L_149070
        rsbcc r1, r0, r0, lsl r9
        movcs r1, #0
        sbc r0, r0, #0
L_14907c
        subs r9, r9, #1
        ble L_14918c
        lsls r6, r6, #1
        adcne r0, r0, r0
        bne L_14907c
        cmp r4, r5
        bcs L_1493d0
        ldrb r7, [r4], #1
        mov sl, #16777216
        cmp r7, #255
        addeq r4, r4, #1
        orrs r6, sl, r7, lsl #25
        adc r0, r0, r0
        b L_14907c
L_1490b4
        cmp r4, r5
        bcs L_1493c0
        ldrb r7, [r4], #1
        rsb sl, r6, #0
        and sl, r6, sl
        bic r6, r6, sl
        clz sl, sl
        add sl, sl, #8
        cmp r7, #255
        addeq r4, r4, #1
        orr fp, r7, #-2147483648
        orr r6, r6, fp, ror sl
L_1490e4
        lsls sl, r6, #9
        beq L_1490b4
        add r2, ip, lr
        lsr fp, r6, #23
        ldr sl, [r2, #104]!
        lsl r6, r6, #9
        cmp fp, sl
        ble L_14914c
L_149104
        lsls r6, r6, #1
        bne L_149128
        cmp r4, r5
        bcs L_1493c8
        ldrb r7, [r4], #1
        mov sl, #16777216
        cmp r7, #255
        addeq r4, r4, #1
        orrs r6, sl, r7, lsl #25
L_149128
        ldr sl, [r2, #4]!
        adc fp, fp, fp
        cmp fp, sl
        ble L_14914c
        add sl, ip, lr
        sub sl, r2, sl
        cmp sl, #136
        blt L_149104
        b L_1493d8
L_14914c
        ldr sl, [r2, #-68]!
        add r9, ip, lr
        sub r2, r2, r9
        cmp r2, #64
        add r9, r9, r2, lsr #1
        bgt L_1493e0
        ldrshle r9, [r9, #140]
        cmp lr, #624
        addeq fp, fp, #20
        addne fp, fp, #332
        sub fp, fp, sl
        add fp, fp, r9
        cmp fp, #6144
        ldrbcc r9, [ip, fp]
        bcc L_14903c
        b L_1493e0
L_14918c
        sub r0, r0, r1
L_149190
        ldrsh r2, [r3]
        add lr, lr, #688
        add r2, r2, r0
        strh r2, [r3]
        strh r2, [r8], #2
        add r3, r8, #126
L_1491a8
        lsls sl, r6, #8
        bne L_1491e0
        cmp r4, r5
        bcs L_1493b8
        ldrb r7, [r4], #1
        rsb sl, r6, #0
        and sl, r6, sl
        bic r6, r6, sl
        clz sl, sl
        add sl, sl, #8
        cmp r7, #255
        addeq r4, r4, #1
        orr fp, r7, #-2147483648
        orr r6, r6, fp, ror sl
L_1491e0
        add sl, ip, lr
        add sl, sl, r6, lsr #24
        ldrb fp, [sl, #174]
        ldrb r9, [sl, #430]
        cmp fp, #0
        beq L_1492e8
        lsls r6, r6, fp
        beq L_1493f0
L_149200
        cmp r9, #0
        beq L_1492a0
        add r2, r8, r9, lsr #4
        add r2, r2, r9, lsr #4
        cmp r2, r3
        bcs L_1493e8
        mov sl, #0
L_14921c
        cmp r8, r2
        strhcc sl, [r8], #2
        bcc L_14921c
        ands r9, r9, #15
        mov r0, r9
        beq L_149394
        mov r0, #1
        lsls r6, r6, #1
        bne L_14925c
        cmp r4, r5
        bcs L_1493d0
        ldrb r7, [r4], #1
        mov sl, #16777216
        cmp r7, #255
        addeq r4, r4, #1
        orrs r6, sl, r7, lsl #25
L_14925c
        rsbcc r1, r0, r0, lsl r9
        movcs r1, #0
        sbc r0, r0, #0
L_149268
        subs r9, r9, #1
        ble L_149390
        lsls r6, r6, #1
        adcne r0, r0, r0
        bne L_149268
        cmp r4, r5
        bcs L_1493d0
        ldrb r7, [r4], #1
        mov sl, #16777216
        cmp r7, #255
        addeq r4, r4, #1
        orrs r6, sl, r7, lsl #25
        adc r0, r0, r0
        b L_149268
L_1492a0
        tst r8, #2
        strhne r9, [r8], #2
L_1492a8
        cmp r8, r3
        strcc r9, [r8], #4
        bcc L_1492a8
        b L_1493a0
L_1492b8
        cmp r4, r5
        bcs L_1493c0
        ldrb r7, [r4], #1
        rsb sl, r6, #0
        and sl, r6, sl
        bic r6, r6, sl
        clz sl, sl
        add sl, sl, #8
        cmp r7, #255
        addeq r4, r4, #1
        orr fp, r7, #-2147483648
        orr r6, r6, fp, ror sl
L_1492e8
        lsls sl, r6, #9
        beq L_1492b8
        add r2, ip, lr
        lsr fp, r6, #23
        ldr sl, [r2, #104]!
        lsl r6, r6, #9
        cmp fp, sl
        ble L_149350
L_149308
        lsls r6, r6, #1
        bne L_14932c
        cmp r4, r5
        bcs L_1493c8
        ldrb r7, [r4], #1
        mov sl, #16777216
        cmp r7, #255
        addeq r4, r4, #1
        orrs r6, sl, r7, lsl #25
L_14932c
        ldr sl, [r2, #4]!
        adc fp, fp, fp
        cmp fp, sl
        ble L_149350
        add sl, ip, lr
        sub sl, r2, sl
        cmp sl, #136
        blt L_149308
        b L_1493d8
L_149350
        ldr sl, [r2, #-68]!
        add r9, ip, lr
        sub r2, r2, r9
        cmp r2, #64
        add r9, r9, r2, lsr #1
        bgt L_1493e0
        ldrshle r9, [r9, #140]
        cmp lr, #1312
        addeq fp, fp, #56
        addne fp, fp, #368
        sub fp, fp, sl
        add fp, fp, r9
        cmp fp, #6144
        ldrbcc r9, [ip, fp]
        bcc L_149200
        b L_1493e0
L_149390
        sub r0, r0, r1
L_149394
        strh r0, [r8], #2
        cmp r8, r3
        bcc L_1491a8
L_1493a0
        ldr sl, L_149410
        sub r0, ip, sl
        str r4, [r0, #108]
        str r6, [r0, #112]
        strb r7, [r0, #43]
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
L_1493b8
        mvn sl, #91
        b L_1493f8
L_1493c0
        mvn sl, #92
        b L_1493f8
L_1493c8
        mvn sl, #93
        b L_1493f8
L_1493d0
        mvn sl, #94
        b L_1493f8
L_1493d8
        mvn sl, #112
        b L_1493f8
L_1493e0
        mvn sl, #113
        b L_1493f8
L_1493e8
        mvn sl, #114
        b L_1493f8
L_1493f0
        mvn sl, #119
        b L_1493f8
L_1493f8
        ldr fp, L_149410
        sub fp, ip, fp
        ldrsb r0, [fp, #68]
        cmp r0, #0
        strbeq sl, [fp, #68]
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
L_149410
        DCD 0x00000500
        ENDP

; 0x00149414 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmDecodeBlock(nn::jpeg::CTR::JpegMpDecoderContext*, unsigned char*, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmDecodeBlockEPNS1_20JpegMpDecoderContextEPhi|
|_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmDecodeBlockEPNS1_20JpegMpDecoderContextEPhi| PROC
        add r3, r0, #128
        add r3, r3, r2, lsl #7
        add ip, r0, #896
        push {r1, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r1, r0, #512
        add r0, r0, #640
        ldr lr, [r1, #40]
        ldr r7, [r1, #16]
        ldr r9, [r1, #4]
        ldr ip, [r1, #68]
        ldr r6, [r1, #20]
        ldr r8, [r1]
        ldr fp, [r1, #44]
        ldr sl, [r1, #8]
        pkhbt r2, lr, r7
        pkhbt r3, r9, ip
        pkhbt r4, r8, r6, lsl #16
        pkhtb r5, lr, r9, asr #16
        ldr lr, [r1, #72]
        ldr r9, [r1, #36]
        stmia r0!, {r2, r3, r4, r5}
        pkhbt r2, fp, r6
        pkhbt r3, sl, lr, lsl #16
        pkhtb r4, r9, r8, asr #16
        pkhbt r5, r7, ip, lsl #16
        ldr r6, [r1, #64]
        ldr r8, [r1, #12]
        ldr ip, [r1, #96]
        ldr r7, [r1, #24]
        ror r6, r6, #16
        ror r8, r8, #16
        stmia r0!, {r2, r3, r4, r5}
        pkhbt r2, r6, r9, lsl #16
        pkhbt r3, r8, ip, lsl #16
        pkhtb r4, fp, sl, asr #16
        pkhbt r5, r7, lr
        ldr lr, [r1, #48]
        ldr r9, [r1, #76]
        ldr sl, [r1, #32]
        ldr fp, [r1, #92]
        stmia r0!, {r2, r3, r4, r5}
        pkhbt r2, r9, lr, lsl #16
        pkhtb r3, ip, r7, asr #16
        pkhtb r4, r6, r8, asr #16
        pkhtb r5, fp, sl, asr #16
        ldr r6, [r1, #100]
        ldr r8, [r1, #60]
        ldr ip, [r1, #112]
        ldr r7, [r1, #28]
        ror r6, r6, #16
        stmia r0!, {r2, r3, r4, r5}
        pkhbt r2, fp, r8
        pkhbt r3, sl, ip
        pkhbt r4, r7, r9
        pkhtb r5, r6, lr, asr #16
        ldr r9, [r1, #80]
        ldr lr, [r1, #52]
        ldr sl, [r1, #116]
        ldr fp, [r1, #88]
        stmia r0!, {r2, r3, r4, r5}
        pkhbt r2, r6, r9, lsl #16
        pkhbt r3, lr, sl, lsl #16
        pkhtb r4, fp, r7, asr #16
        pkhbt r5, r8, ip, lsl #16
        ldr r8, [r1, #108]
        ldr r7, [r1, #124]
        ldr r6, [r1, #104]
        ldr ip, [r1, #56]
        ror r8, r8, #16
        ror r7, r7, #16
        ror r6, r6, #16
        stmia r0!, {r2, r3, r4, r5}
        pkhbt r2, r8, fp, lsl #16
        pkhtb r3, r7, ip, asr #16
        pkhtb r4, r6, lr, asr #16
        pkhtb r5, sl, r9, asr #16
        ldr r9, [r1, #120]
        ldr lr, [r1, #84]
        stmia r0!, {r2, r3, r4, r5}
        pkhbt r2, r9, r6, lsl #16
        pkhbt r3, lr, r7, lsl #16
        pkhbt r4, ip, r8
        pkhtb r5, r9, lr, asr #16
        stmia r0!, {r2, r3, r4, r5}
        sub lr, r0, #128
        ldr r1, [sp, #4]
        ldr sl, L_14993c
        ldr fp, L_149940
L_149574
        ldm lr!, {r2, r3, r4, r5}
        ldm r1!, {r6, r7, r8, r9}
        orr ip, r2, r3
        orr ip, ip, r5
        orrs ip, ip, r4, lsr #16
        beq L_149914
        smuad ip, r2, r6
        smusd r6, r2, r6
        smusd r2, r5, r9
        smuad r9, r5, r9
        smusd r5, r4, r8
        smuad r4, r4, r8
        smulbb r2, r2, sl
        smusd r8, r3, r7
        smuad r3, r3, r7
        sub r7, r4, r9
        add r4, r4, r9
        rsb r2, r9, r2, asr #8
        add r9, r5, r2
        sub r5, r5, r2
        sub r2, r3, ip
        add r3, r3, ip
        add ip, r6, r8
        smulbb r6, r6, fp
        smulbt ip, ip, fp
        smulbb r2, r2, sl
        smulbt r8, r8, sl
        rsb r6, r3, r6, asr #8
        add r6, r6, ip, asr #8
        rsb r2, r6, r2, asr #8
        add r8, r2, r8, asr #8
        sub r8, r8, ip, asr #8
        pkhbt ip, r4, r9, lsl #16
        pkhbt r4, r3, r6, lsl #16
        ssub16 r9, ip, r4
        sadd16 r3, ip, r4
        ror r9, r9, #16
        ldr ip, [sp, #40]
        pkhbt r6, r8, r5, lsl #16
        pkhbt r5, r2, r7, lsl #16
        ssax r7, r5, r6
        ssax r8, r6, r5
        stmia r0!, {r3, r7, r8, r9}
        cmp r0, ip
        bcc L_149574
L_149628
        sub lr, r0, #112
        str lr, [sp, #40]
        sub r0, r0, #128
        ldr r1, [sp]
L_149638
        ldr r3, [r0, #16]
        ldr r4, [r0, #32]
        ldr r5, [r0, #48]
        ldr r6, [r0, #64]
        ldr r7, [r0, #80]
        ldr r8, [r0, #96]
        ldr r9, [r0, #112]
        orr r2, r3, r4
        orr r2, r2, r5
        orr r2, r2, r6
        orr r2, r2, r7
        orr r2, r2, r8
        orrs r2, r2, r9
        beq L_149784
        lsls ip, r2, #16
        lsrsne r2, r2, #16
        ldr r2, [r0], #4
        bne L_1497c0
        cmp ip, #0
        pkhtbeq r4, r4, r8, asr #16
        pkhbtne r4, r8, r4, lsl #16
        pkhtbeq r8, r2, r6, asr #16
        pkhbtne r8, r6, r2, lsl #16
        lsleq r2, r2, #16
        add r2, r2, #536870912
        qsax r4, r4, r4
        qsax r8, r8, r8
        usat r2, #8, r2, asr #22
        pkhtbeq r7, r7, r5, asr #16
        pkhbtne r7, r5, r7, lsl #16
        smultb r6, r4, sl
        pkhtbeq r3, r3, r9, asr #16
        pkhbtne r3, r9, r3, lsl #16
        orr r2, r2, r2, lsl #8
        ssat r6, #16, r6, asr #8
        orr r2, r2, r2, lsl #16
        qsub16 r6, r6, r4
        mov ip, r2
        stmiaeq r1!, {r2, ip}
        pkhbt r6, r6, r4, lsl #16
        qsax r7, r7, r7
        qsax r3, r3, r3
        qasx r5, r8, r6
        qsax r6, r8, r6
        qadd16 r9, r3, r7
        qsub16 r8, r3, r7
        smultb r7, r7, fp
        smultt r4, r9, fp
        smulbb r8, r8, sl
        smultt r3, r3, sl
        asr r7, r7, #8
        add r7, r7, r4, asr #8
        qsub16 r7, r7, r9
        asr r8, r8, #8
        qsub16 r8, r8, r7
        asr r3, r3, #8
        sub r3, r3, r4, asr #8
        qadd16 r3, r3, r8
        pkhbt r9, r9, r8, lsl #16
        qadd16 r8, r6, r9
        pkhbt r4, r7, r3, lsl #16
        qsub16 r6, r6, r9
        qasx r9, r5, r4
        qsax r7, r5, r4
        ldr r3, L_149938
        ssat16 r8, #14, r8
        ssat16 r6, #14, r6
        ssat16 r9, #14, r9
        ssat16 r7, #14, r7
        and r8, r3, r8, lsr #6
        and r6, r3, r6, lsr #6
        and r9, r3, r9, lsr #6
        and r7, r3, r7, lsr #6
        eor r3, r3, r3, ror #1
        orr r7, r7, r6, ror #8
        orr r4, r8, r9, ror #8
        eor r7, r7, r3
        eor r4, r4, r3
        stmia r1!, {r4, r7}
        stmiane r1!, {r2, ip}
        cmp r0, lr
        bcc L_149638
        pop {r1, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
L_149784
        ldr r2, [r0], #4
        ldr r6, L_149938
        ssat16 r2, #14, r2
        eor r5, r6, r6, ror #1
        and r2, r6, r2, lsr #6
        eor r3, r2, r5
        eor r2, r3, r2, lsl #8
        cmp r0, lr
        pkhtb r4, r2, r2, asr #16
        pkhbt r2, r2, r2, lsl #16
        mov r5, r4
        mov r3, r2
        stmia r1!, {r2, r3, r4, r5}
        bcc L_149638
        pop {r1, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
L_1497c0
        qadd16 lr, r7, r5
        qadd16 ip, r3, r9
        qsub16 r5, r7, r5
        qsub16 r3, r3, r9
        qadd16 r9, ip, lr
        qsub16 r7, ip, lr
        qsub16 ip, r4, r8
        qadd16 r4, r4, r8
        qadd16 r8, r2, r6
        smulbb lr, ip, sl
        smultb ip, ip, sl
        qsub16 r6, r2, r6
        qadd16 r2, r5, r3
        asr lr, lr, #8
        pkhbt lr, lr, ip, lsl #8
        smulbt ip, r2, fp
        smultt r2, r2, fp
        qsub16 lr, lr, r4
        asr ip, ip, #8
        pkhbt ip, ip, r2, lsl #8
        smulbb r2, r5, fp
        smultb r5, r5, fp
        smulbt fp, r3, sl
        smultt r3, r3, sl
        asr r2, r2, #8
        pkhbt r2, r2, r5, lsl #8
        smulbb r5, r7, sl
        smultb r7, r7, sl
        asr fp, fp, #8
        pkhbt r3, fp, r3, lsl #8
        ldr fp, L_149940
        asr r5, r5, #8
        pkhbt r5, r5, r7, lsl #8
        qadd16 r2, r2, ip
        qsub16 r3, r3, ip
        qsub16 r2, r2, r9
        qadd16 ip, r8, r4
        qsub16 r8, r8, r4
        qsub16 r5, r5, r2
        qadd16 r4, r6, lr
        qsub16 r6, r6, lr
        qadd16 r3, r3, r5
        qadd16 lr, ip, r9
        qsub16 ip, ip, r9
        qadd16 r9, r4, r2
        qsub16 r4, r4, r2
        qadd16 r2, r6, r5
        qsub16 r6, r6, r5
        qadd16 r5, r8, r3
        qsub16 r8, r8, r3
        ldr r3, L_149938
        ssat16 lr, #14, lr
        ssat16 ip, #14, ip
        ssat16 r9, #14, r9
        ssat16 r4, #14, r4
        ssat16 r2, #14, r2
        ssat16 r6, #14, r6
        ssat16 r5, #14, r5
        ssat16 r8, #14, r8
        and lr, r3, lr, lsr #6
        and ip, r3, ip, lsr #6
        and r9, r3, r9, lsr #6
        and r4, r3, r4, lsr #6
        and r2, r3, r2, lsr #6
        and r6, r3, r6, lsr #6
        and r5, r3, r5, lsr #6
        and r8, r3, r8, lsr #6
        eor r3, r3, r3, ror #1
        orr lr, lr, r9, lsl #8
        orr r8, r2, r8, lsl #8
        orr r6, r5, r6, lsl #8
        orr ip, r4, ip, lsl #8
        pkhbt r2, lr, r8, lsl #16
        pkhbt r4, r6, ip, lsl #16
        pkhtb r5, r8, lr, asr #16
        pkhtb r7, ip, r6, asr #16
        ldr lr, [sp, #40]
        eor r2, r2, r3
        eor r4, r4, r3
        eor r5, r5, r3
        eor r7, r7, r3
        cmp r0, lr
        stmia r1!, {r2, r4, r5, r7}
        bcc L_149638
        pop {r1, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
L_149914
        smulbb r2, r4, r8
        ldr ip, [sp, #40]
        pkhbt r2, r2, r2, lsl #16
        mov r3, r2
        stmia r0!, {r2, r3}
        stmia r0!, {r2, r3}
        cmp r0, ip
        bcc L_149574
        b L_149628
L_149938
        DCD 0x00ff00ff
L_14993c
        DCD 0x0115016a
L_149940
        DCD 0x01d9fd63
        ENDP

; 0x00149944 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite11Yuyv8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite11Yuyv8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite11Yuyv8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #116]
        push {r4, r5, r6, r7}
        add ip, ip, r1, lsl #1
        mla r1, r3, r2, ip
        sub r3, r3, #16
        add r4, r0, #896
        mov r2, #128
L_149964
        ldrb r5, [r4, #64]
        ldrb r6, [r4], #2
        ldrb ip, [r4, #127]
        ldrb r0, [r4, #126]
        pkhbt r6, r6, r5, lsl #16
        adds r2, r2, #1073741824
        orr r6, r0, r6, lsl #8
        orr r6, r6, ip, lsl #16
        str r6, [r1], #4
        bcc L_149964
        lsrs r2, r2, #1
        addne r1, r1, r3
        bne L_149964
        pop {r4, r5, r6, r7}
        bx lr
        ENDP

; 0x001499A0 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite21Yuyv8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite21Yuyv8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite21Yuyv8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #116]
        push {r4, r5, r6, r7}
        add ip, ip, r1, lsl #1
        mla r1, r3, r2, ip
        sub r3, r3, #32
        add r4, r0, #896
        add r5, r0, #1024
        ldr r2, L_149a0c
L_1499c4
        ldrb r6, [r4, #64]
        ldrb r0, [r5], #2
        ldrb r7, [r4], #1
        ldrb ip, [r5, #-1]
        lsls r2, r2, #2
        addmi r5, r5, #56
        orr r0, r0, r6, lsl #24
        orr r0, r0, r7, lsl #8
        orr r0, r0, ip, lsl #16
        str r0, [r1], #4
        bcc L_1499c4
        lsrs r2, r2, #17
        orr r2, r2, #8454144
        sub r5, r5, #64
        add r1, r1, r3
        bne L_1499c4
        pop {r4, r5, r6, r7}
        bx lr
L_149a0c
        DCD 0x00810080
        ENDP

; 0x00149A10 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite12Yuyv8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite12Yuyv8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite12Yuyv8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #116]
        push {r4, r5, r6, r7}
        add ip, ip, r1, lsl #1
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        mov r2, #128
L_149a30
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #2
        ldrh ip, [r5, #8]
        ldrh r0, [r5], #2
        adds r2, r2, #1073741824
        lsl r6, r6, #24
        orr r6, r6, r7, lsl #8
        orr ip, ip, ip, lsl #8
        orr r0, r0, r0, lsl #8
        uxtab16 ip, r6, ip
        str ip, [r1, r3]
        uxtab16 r0, r6, r0
        str r0, [r1], #4
        bcc L_149a30
        lsrs r2, r2, #1
        add r5, r5, #8
        add r1, r1, r3, lsl #1
        sub r1, r1, #16
        bne L_149a30
        pop {r4, r5, r6, r7}
        bx lr
        ENDP

; 0x00149A84 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite22Yuyv8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite22Yuyv8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite22Yuyv8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #116]
        push {r4, r5, r6, r7, r8, r9}
        add ip, ip, r1, lsl #1
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        ldr r2, =0x00210088
        sub ip, r3, #16
L_149aa8
        ldrb r7, [r4, #64]
        ldrb r0, [r4], #1
        lsls r2, r2, #2
        addmi r5, r5, #56
        pkhbt r9, r0, r7, lsl #16
        ldrb r8, [r5, #9]
        ldrb r6, [r5, #1]
        ldrb r7, [r5, #8]
        ldrb r0, [r5], #2
        orr r8, r9, r8, lsl #8
        orr r6, r9, r6, lsl #8
        orr r8, r7, r8, lsl #8
        str r8, [r1, r3]
        orr r6, r0, r6, lsl #8
        str r6, [r1], #4
        bcc L_149aa8
        lsrs r2, r2, #17
        orr r2, r2, #2162688
        sub r5, r5, #56
        addcs r5, r5, #64
        add r1, r1, ip, lsl #1
        bne L_149aa8
        pop {r4, r5, r6, r7, r8, r9}
        bx lr
        LTORG
        ENDP

; 0x00149B0C | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite11CtrRgb565(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail32JpegMpDecoderAsmWrite11CtrRgb565EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail32JpegMpDecoderAsmWrite11CtrRgb565EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #116]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #1
        mla r1, r3, r2, ip
        add r4, r0, #896
        adr r0, L_149bd4
        sub r3, r3, #16
        str r3, [sp]
        mov r2, #128
L_149b34
        ldrh r6, [r4, #64]
        ldrh r7, [r4], #2
        ldm r0, {r8, r9, sl, fp, ip, lr}
        adds r2, r2, #1073741824
        orr r5, r7, r6, lsl #16
        ldrh r6, [r4, #126]
        uxtb16 r7, r5
        uxtb16 r5, r5, ror #8
        smlad r3, r7, r8, r9
        smlad r9, r5, r8, r9
        smlatt r8, r7, sl, fp
        smlatt fp, r5, sl, fp
        smlabb r7, r7, sl, ip
        smlabb r5, r5, sl, ip
        orr r6, r6, r6, lsl #8
        asr r3, r3, #15
        asr r8, r8, #14
        asr r7, r7, #14
        uxtb16 r6, r6
        pkhbt r3, r3, r9, lsl #1
        pkhbt r8, r8, fp, lsl #2
        pkhbt r7, r7, r5, lsl #2
        qadd16 r3, r3, r6
        qadd16 r8, r8, r6
        qadd16 r7, r7, r6
        usat16 r3, #8, r3
        usat16 r8, #8, r8
        usat16 r7, #8, r7
        and r3, lr, r3, lsr #2
        and r8, lr, r8, lsr #3
        and r7, lr, r7, lsr #3
        orr r7, r7, r3, lsl #5
        orr r7, r7, r8, lsl #11
        str r7, [r1], #4
        bcc L_149b34
        ldr r7, [sp]
        lsrs r2, r2, #1
        addne r1, r1, r7
        bne L_149b34
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_149bd4
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x003f003f
        ENDP

; 0x00149BEC | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite21CtrRgb565(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail32JpegMpDecoderAsmWrite21CtrRgb565EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail32JpegMpDecoderAsmWrite21CtrRgb565EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #116]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #1
        mla r1, r3, r2, ip
        sub r3, r3, #32
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_149ca8
        ldr r2, =0x00210080
L_149c14
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        smlatt fp, r7, sl, fp
        smlabb sl, r7, sl, ip
        ldrb r7, [r5, #1]
        ldrb r9, [r5], #2
        asr r6, r6, #15
        asr fp, fp, #14
        asr sl, sl, #14
        pkhbt r9, r9, r7, lsl #16
        pkhbt r6, r6, r6, lsl #16
        pkhbt fp, fp, fp, lsl #16
        pkhbt sl, sl, sl, lsl #16
        qadd16 r6, r6, r9
        qadd16 fp, fp, r9
        qadd16 sl, sl, r9
        usat16 r6, #8, r6
        usat16 fp, #8, fp
        usat16 sl, #8, sl
        and r6, lr, r6, lsr #2
        and fp, lr, fp, lsr #3
        and sl, lr, sl, lsr #3
        orr r9, sl, r6, lsl #5
        orr r9, r9, fp, lsl #11
        str r9, [r1], #4
        bcc L_149c14
        lsrs r2, r2, #17
        orr r2, r2, #2162688
        sub r5, r5, #64
        add r1, r1, r3
        bne L_149c14
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_149ca8
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x003f003f
        LTORG
        ENDP

; 0x00149CC4 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite12CtrRgb565(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail32JpegMpDecoderAsmWrite12CtrRgb565EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail32JpegMpDecoderAsmWrite12CtrRgb565EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #116]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #1
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_149d80
        mov r2, #128
L_149ce8
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        adds r2, r2, #536870912
        pkhbt r6, r7, r6, lsl #16
        ldrb r7, [r5], #1
        smlatt r9, r6, r8, r9
        smlabb r8, r6, r8, sl
        smlad r6, r6, fp, ip
        ldrb ip, [r5, #7]
        asr r9, r9, #14
        asr r8, r8, #14
        asr r6, r6, #15
        pkhbt ip, ip, r7, lsl #16
        pkhbt r9, r9, r9, lsl #16
        pkhbt r8, r8, r8, lsl #16
        pkhbt r6, r6, r6, lsl #16
        qadd16 r9, r9, ip
        qadd16 r8, r8, ip
        qadd16 r6, r6, ip
        usat16 r9, #8, r9
        usat16 r8, #8, r8
        usat16 r6, #8, r6
        and r9, lr, r9, lsr #3
        and r8, lr, r8, lsr #3
        and r6, lr, r6, lsr #2
        orr r8, r8, r9, lsl #11
        orr r8, r8, r6, lsl #5
        strh r8, [r1, r3]
        lsr r8, r8, #16
        strh r8, [r1], #2
        bcc L_149ce8
        lsrs r2, r2, #1
        add r5, r5, #8
        add r1, r1, r3, lsl #1
        sub r1, r1, #16
        bne L_149ce8
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_149d80
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x003f003f
        ENDP

; 0x00149D98 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite22CtrRgb565(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail32JpegMpDecoderAsmWrite22CtrRgb565EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail32JpegMpDecoderAsmWrite22CtrRgb565EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #116]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #1
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_149e94
        ldr r2, =0x00210088
L_149dbc
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        ldrb r8, [r5, #9]
        ldrb r9, [r5, #8]
        smlatt fp, r7, sl, fp
        smlabb ip, r7, sl, ip
        pkhbt r9, r9, r8, lsl #16
        ldrb r7, [r5, #1]
        ldrb r8, [r5], #2
        asr r6, r6, #15
        asr fp, fp, #14
        asr ip, ip, #14
        pkhbt r6, r6, r6, lsl #16
        pkhbt fp, fp, fp, lsl #16
        pkhbt ip, ip, ip, lsl #16
        pkhbt r8, r8, r7, lsl #16
        qadd16 sl, fp, r9
        qadd16 r7, r6, r9
        usat16 sl, #8, sl
        usat16 r7, #8, r7
        qadd16 fp, fp, r8
        qadd16 r6, r6, r8
        and sl, lr, sl, lsr #3
        and r7, lr, r7, lsr #2
        orr sl, r7, sl, lsl #6
        qadd16 r7, ip, r9
        qadd16 ip, ip, r8
        usat16 fp, #8, fp
        usat16 r6, #8, r6
        usat16 r8, #8, r7
        usat16 ip, #8, ip
        and fp, lr, fp, lsr #3
        and r6, lr, r6, lsr #2
        orr fp, r6, fp, lsl #6
        and r8, lr, r8, lsr #3
        and ip, lr, ip, lsr #3
        orr sl, r8, sl, lsl #5
        str sl, [r1, r3]
        orr fp, ip, fp, lsl #5
        str fp, [r1], #4
        bcc L_149dbc
        lsrs r2, r2, #17
        orr r2, r2, #2162688
        sub r5, r5, #56
        addcs r5, r5, #64
        add r1, r1, r3, lsl #1
        sub r1, r1, #32
        bne L_149dbc
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_149e94
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x003f003f
        ENDP

; 0x00149EAC | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite11CtrRgb565Block8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail38JpegMpDecoderAsmWrite11CtrRgb565Block8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail38JpegMpDecoderAsmWrite11CtrRgb565Block8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #116]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #4
        mla r1, r3, r2, ip
        add r4, r0, #896
        adr r0, L_149f6c
        adr r3, L_149f84
        mov r2, #128
L_149ed0
        ldrh r6, [r4, #64]
        ldrh r7, [r4], #2
        ldm r0, {r8, r9, sl, fp, ip, lr}
        adds r2, r2, #1073741824
        orr r6, r7, r6, lsl #16
        uxtb16 r7, r6
        uxtb16 r6, r6, ror #8
        smlad r5, r7, r8, r9
        smlad r8, r6, r8, r9
        smlatt r9, r7, sl, fp
        smlatt fp, r6, sl, fp
        smlabb r7, r7, sl, ip
        smlabb r6, r6, sl, ip
        ldrh sl, [r4, #126]
        asr r5, r5, #15
        asr r9, r9, #14
        asr r7, r7, #14
        orr sl, sl, sl, lsl #8
        pkhbt r5, r5, r8, lsl #1
        uxtb16 sl, sl
        pkhbt r9, r9, fp, lsl #2
        pkhbt r7, r7, r6, lsl #2
        qadd16 r5, r5, sl
        qadd16 r9, r9, sl
        qadd16 r7, r7, sl
        ldrb sl, [r3], #1
        usat16 r5, #8, r5
        usat16 r9, #8, r9
        usat16 r7, #8, r7
        and r5, lr, r5, lsr #2
        and r9, lr, r9, lsr #3
        and r7, lr, r7, lsr #3
        orr r7, r7, r5, lsl #5
        orr r7, r7, r9, lsl #11
        str r7, [r1, sl]
        bcc L_149ed0
        lsrs r2, r2, #1
        bne L_149ed0
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_149f6c
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x003f003f
L_149f84
        DCD 0x28200800
        DCD 0x2c240c04
        DCD 0x38301810
        DCD 0x3c341c14
        DCD 0x68604840
        DCD 0x6c644c44
        DCD 0x78705850
        DCD 0x7c745c54
        ENDP

; 0x00149FA4 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite21CtrRgb565Block8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail38JpegMpDecoderAsmWrite21CtrRgb565Block8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail38JpegMpDecoderAsmWrite21CtrRgb565Block8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #116]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #4
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14a060
        adr r3, L_14a078
        ldr r2, =0x00210080
L_149fcc
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        smlatt fp, r7, sl, fp
        smlabb sl, r7, sl, ip
        ldrb r7, [r5, #1]
        ldrb r9, [r5], #2
        asr r6, r6, #15
        asr fp, fp, #14
        asr sl, sl, #14
        pkhbt r9, r9, r7, lsl #16
        ldrb r7, [r3], #1
        pkhbt r6, r6, r6, lsl #16
        pkhbt fp, fp, fp, lsl #16
        pkhbt sl, sl, sl, lsl #16
        qadd16 r6, r6, r9
        qadd16 fp, fp, r9
        qadd16 sl, sl, r9
        usat16 r9, #8, r6
        usat16 fp, #8, fp
        usat16 sl, #8, sl
        and r9, lr, r9, lsr #2
        and fp, lr, fp, lsr #3
        and sl, lr, sl, lsr #3
        orr r9, sl, r9, lsl #5
        orr r9, r9, fp, lsl #11
        str r9, [r1, r7]
        bcc L_149fcc
        lsrs r2, r2, #17
        orr r2, r2, #2162688
        sub r5, r5, #64
        bne L_149fcc
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14a060
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x003f003f
L_14a078
        DCD 0x28200800
        DCD 0xa8a08880
        DCD 0x2c240c04
        DCD 0xaca48c84
        DCD 0x38301810
        DCD 0xb8b09890
        DCD 0x3c341c14
        DCD 0xbcb49c94
        DCD 0x68604840
        DCD 0xe8e0c8c0
        DCD 0x6c644c44
        DCD 0xece4ccc4
        DCD 0x78705850
        DCD 0xf8f0d8d0
        DCD 0x7c745c54
        DCD 0xfcf4dcd4
        ENDP

; 0x0014A0B8 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite12CtrRgb565Block8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail38JpegMpDecoderAsmWrite12CtrRgb565Block8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail38JpegMpDecoderAsmWrite12CtrRgb565Block8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #116]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #4
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14a184
        add r3, r1, r3, lsl #3
        str r3, [sp]
        adr r3, L_14a19c
        mov r2, #136
L_14a0e8
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        adds r2, r2, #536870912
        pkhbt r6, r7, r6, lsl #16
        ldrb r7, [r5, #8]
        smlatt r9, r6, r8, r9
        smlabb r8, r6, r8, sl
        smlad r6, r6, fp, ip
        ldrb ip, [r5], #1
        asr r9, r9, #14
        asr r8, r8, #14
        asr r6, r6, #15
        pkhbt ip, ip, r7, lsl #16
        pkhbt r9, r9, r9, lsl #16
        pkhbt r8, r8, r8, lsl #16
        pkhbt r6, r6, r6, lsl #16
        qadd16 r9, r9, ip
        qadd16 r8, r8, ip
        qadd16 r6, r6, ip
        ldrb ip, [r3], #1
        usat16 r9, #8, r9
        usat16 r8, #8, r8
        usat16 r6, #8, r6
        and r9, lr, r9, lsr #3
        and r8, lr, r8, lsr #3
        and r6, lr, r6, lsr #2
        orr r8, r8, r9, lsl #11
        orr r8, r8, r6, lsl #5
        strh r8, [ip, r1]!
        lsr r8, r8, #16
        strh r8, [ip, #4]
        bcc L_14a0e8
        lsrs r2, r2, #1
        ldrcs r1, [sp]
        add r5, r5, #8
        adrcs r3, L_14a19c
        bne L_14a0e8
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14a184
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x003f003f
L_14a19c
        DCD 0x0a080200
        DCD 0x2a282220
        DCD 0x1a181210
        DCD 0x3a383230
        DCD 0x4a484240
        DCD 0x6a686260
        DCD 0x5a585250
        DCD 0x7a787270
        ENDP

; 0x0014A1BC | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite22CtrRgb565Block8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail38JpegMpDecoderAsmWrite22CtrRgb565Block8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail38JpegMpDecoderAsmWrite22CtrRgb565Block8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #116]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #4
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14a2c4
        add r3, r1, r3, lsl #3
        str r3, [sp]
        adr r3, L_14a2dc
        ldr r2, =0x00210088
L_14a1ec
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        ldrb r8, [r5, #9]
        ldrb r9, [r5, #8]
        smlatt fp, r7, sl, fp
        smlabb ip, r7, sl, ip
        pkhbt r9, r9, r8, lsl #16
        ldrb r7, [r5, #1]
        ldrb r8, [r5], #2
        asr r6, r6, #15
        asr fp, fp, #14
        asr ip, ip, #14
        pkhbt r6, r6, r6, lsl #16
        pkhbt fp, fp, fp, lsl #16
        pkhbt ip, ip, ip, lsl #16
        pkhbt r8, r8, r7, lsl #16
        qadd16 r7, r6, r9
        qadd16 sl, fp, r9
        usat16 r7, #8, r7
        usat16 sl, #8, sl
        qadd16 r6, r6, r8
        qadd16 fp, fp, r8
        and sl, lr, sl, lsr #3
        and r7, lr, r7, lsr #2
        orr sl, r7, sl, lsl #6
        qadd16 r7, ip, r9
        qadd16 ip, ip, r8
        usat16 r6, #8, r6
        usat16 fp, #8, fp
        usat16 r8, #8, r7
        usat16 ip, #8, ip
        ldrb r7, [r3], #1
        and fp, lr, fp, lsr #3
        and r6, lr, r6, lsr #2
        orr fp, r6, fp, lsl #6
        and r8, lr, r8, lsr #3
        and ip, lr, ip, lsr #3
        orr r9, r8, sl, lsl #5
        orr r8, ip, fp, lsl #5
        strd r8, [r1, r7]
        bcc L_14a1ec
        lsrs r2, r2, #17
        ldrcs r1, [sp]
        orr r2, r2, #2162688
        sub r5, r5, #56
        addcs r5, r5, #64
        adrcs r3, L_14a2dc
        bne L_14a1ec
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14a2c4
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x003f003f
L_14a2dc
        DCD 0x28200800
        DCD 0xa8a08880
        DCD 0x38301810
        DCD 0xb8b09890
        DCD 0x68604840
        DCD 0xe8e0c8c0
        DCD 0x78705850
        DCD 0xf8f0d8d0
        ENDP

; 0x0014A2FC | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite11Rgb8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite11Rgb8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite11Rgb8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #120]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add r1, r1, r1, lsl #1
        add ip, ip, r1
        mla r1, r3, r2, ip
        add r4, r0, #896
        adr r0, L_14a3c4
        sub r3, r3, #24
        str r3, [sp]
        mov r2, #128
L_14a328
        ldrh r6, [r4, #64]
        ldrh r7, [r4], #2
        ldm r0, {r8, r9, sl, fp, ip}
        adds r2, r2, #1073741824
        orr r5, r7, r6, lsl #16
        ldrh r6, [r4, #126]
        uxtb16 r7, r5
        uxtb16 r5, r5, ror #8
        smlad r3, r7, r8, r9
        smlad r9, r5, r8, r9
        smlatt r8, r7, sl, fp
        smlatt fp, r5, sl, fp
        smlabb r7, r7, sl, ip
        smlabb r5, r5, sl, ip
        orr r6, r6, r6, lsl #8
        lsl r3, r3, #1
        lsl r8, r8, #2
        lsl r7, r7, #2
        uxtb16 r6, r6, ror #16
        pkhtb r3, r3, r5, asr #14
        pkhtb r8, r8, r9, asr #15
        pkhtb r7, r7, fp, asr #14
        qadd16 r3, r3, r6
        qadd16 r8, r8, r6
        qadd16 r7, r7, r6
        usat16 r3, #8, r3
        usat16 r8, #8, r8
        usat16 r7, #8, r7
        orr r3, r8, r3, lsl #8
        strh r3, [r1, #4]
        orr r7, r7, r7, lsl #24
        pkhtb r7, r7, r3, asr #16
        str r7, [r1], #6
        bcc L_14a328
        ldr r7, [sp]
        lsrs r2, r2, #1
        addne r1, r1, r7
        bne L_14a328
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14a3c4
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        ENDP

; 0x0014A3D8 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite21Rgb8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite21Rgb8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite21Rgb8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #120]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add r1, r1, r1, lsl #1
        add ip, ip, r1
        mla r1, r3, r2, ip
        sub r3, r3, #48
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14a494
        ldr r2, =0x00210080
L_14a404
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        smlatt fp, r7, sl, fp
        smlabb sl, r7, sl, ip
        ldrb r9, [r5], #2
        ldrb r7, [r5, #-1]
        asr r6, r6, #15
        asr fp, fp, #14
        asr sl, sl, #14
        pkhbt r9, r7, r9, lsl #16
        pkhbt r7, sl, r6, lsl #16
        pkhbt r6, r6, fp, lsl #16
        pkhbt fp, fp, sl, lsl #16
        qadd16 r7, r7, r9
        qadd16 r6, r6, r9
        qadd16 fp, fp, r9
        usat16 r7, #8, r7
        usat16 r6, #8, r6
        usat16 fp, #8, fp
        orr lr, r6, r7, lsl #8
        strh lr, [r1, #4]
        orr fp, fp, fp, lsl #24
        pkhtb fp, fp, lr, asr #16
        str fp, [r1], #6
        bcc L_14a404
        lsrs r2, r2, #17
        orr r2, r2, #2162688
        sub r5, r5, #64
        add r1, r1, r3
        bne L_14a404
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14a494
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        ENDP

; 0x0014A4A8 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite12Rgb8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite12Rgb8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite12Rgb8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #120]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add r1, r1, r1, lsl #1
        add ip, ip, r1
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14a56c
        mov r2, #128
L_14a4d0
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip}
        adds r2, r2, #536870912
        pkhbt r6, r7, r6, lsl #16
        ldrb r7, [r5], #1
        smlatt r9, r6, r8, r9
        smlabb r8, r6, r8, sl
        smlad r6, r6, fp, ip
        ldrb ip, [r5, #7]
        asr r9, r9, #14
        asr r8, r8, #14
        asr r6, r6, #15
        pkhbt r7, r7, r7, lsl #16
        pkhbt ip, ip, ip, lsl #16
        pkhbt r9, r9, r8, lsl #16
        pkhbt r8, r7, ip
        pkhbt r6, r6, r6, lsl #16
        qadd16 r6, r6, r8
        qadd16 ip, r9, ip
        qadd16 r7, r9, r7
        usat16 r6, #8, r6
        usat16 ip, #8, ip
        usat16 r7, #8, r7
        orr ip, ip, r6, lsr #8
        strh ip, [r1, r3]
        orr r7, r7, r6, lsl #8
        strh r7, [r1], #2
        lsr ip, ip, #16
        strb ip, [r1, r3]
        lsr r7, r7, #16
        strb r7, [r1], #1
        bcc L_14a4d0
        lsrs r2, r2, #1
        add r5, r5, #8
        add r1, r1, r3, lsl #1
        sub r1, r1, #24
        bne L_14a4d0
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14a56c
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0xa497d3f3
        DCD 0x0043fb00
        ENDP

; 0x0014A580 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite22Rgb8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite22Rgb8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite22Rgb8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #120]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add r1, r1, r1, lsl #1
        add ip, ip, r1
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14a67c
        ldr r2, =0x00210088
L_14a5a8
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        ldrb r9, [r5, #8]
        ldrb r8, [r5, #9]
        smlatt fp, r7, sl, fp
        smlabb ip, r7, sl, ip
        pkhbt r9, r8, r9, lsl #16
        ldrb r8, [r5], #2
        ldrb r7, [r5, #-1]
        asr r6, r6, #15
        asr fp, fp, #14
        asr ip, ip, #14
        pkhbt r8, r7, r8, lsl #16
        pkhbt lr, ip, r6, lsl #16
        pkhbt r6, r6, fp, lsl #16
        pkhbt fp, fp, ip, lsl #16
        qadd16 sl, lr, r9
        qadd16 r7, r6, r9
        qadd16 ip, fp, r9
        usat16 sl, #8, sl
        usat16 r7, #8, r7
        usat16 ip, #8, ip
        qadd16 lr, lr, r8
        qadd16 r6, r6, r8
        qadd16 fp, fp, r8
        usat16 lr, #8, lr
        usat16 r6, #8, r6
        usat16 fp, #8, fp
        orr r8, r7, sl, lsl #8
        add r7, r1, r3
        orr ip, ip, ip, lsl #24
        strh r8, [r7, #4]
        pkhtb ip, ip, r8, asr #16
        str ip, [r7]
        orr r8, r6, lr, lsl #8
        strh r8, [r1, #4]
        orr fp, fp, fp, lsl #24
        pkhtb fp, fp, r8, asr #16
        str fp, [r1], #6
        bcc L_14a5a8
        lsrs r2, r2, #17
        orr r2, r2, #2162688
        sub r5, r5, #56
        addcs r5, r5, #64
        add r1, r1, r3, lsl #1
        sub r1, r1, #48
        bne L_14a5a8
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14a67c
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        ENDP

; 0x0014A690 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite11CtrRgb8Block8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail36JpegMpDecoderAsmWrite11CtrRgb8Block8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail36JpegMpDecoderAsmWrite11CtrRgb8Block8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #120]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #4
        add ip, ip, r1, lsl #3
        mla r1, r3, r2, ip
        add r4, r0, #896
        adr r0, L_14a750
        adr r3, L_14a764
        mov r2, #128
L_14a6b8
        ldrh r6, [r4, #64]
        ldrh r7, [r4], #2
        ldm r0, {r8, r9, sl, fp, ip}
        adds r2, r2, #1073741824
        orr r6, r7, r6, lsl #16
        uxtb16 r7, r6
        uxtb16 r6, r6, ror #8
        smlad r5, r7, r8, r9
        smlad r8, r6, r8, r9
        smlatt r9, r7, sl, fp
        smlatt fp, r6, sl, fp
        smlabb r7, r7, sl, ip
        smlabb r6, r6, sl, ip
        ldrh sl, [r4, #126]
        lsl r5, r5, #1
        lsl r9, r9, #2
        lsl r7, r7, #2
        orr sl, sl, sl, lsl #8
        pkhtb r5, r5, fp, asr #14
        uxtb16 sl, sl, ror #16
        pkhtb r7, r7, r8, asr #15
        pkhtb r9, r9, r6, asr #14
        qadd16 r5, r5, sl
        qadd16 r7, r7, sl
        qadd16 r9, r9, sl
        ldrb sl, [r3], #1
        usat16 r5, #8, r5
        usat16 r7, #8, r7
        usat16 r9, #8, r9
        orr r5, r7, r5, lsl #8
        strh r5, [sl, r1]!
        orr r9, r9, r9, lsl #24
        pkhtb r9, r9, r5, asr #16
        str r9, [sl, #-4]
        bcc L_14a6b8
        lsrs r2, r2, #1
        bne L_14a6b8
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14a750
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
L_14a764
        DCD 0x40341004
        DCD 0x463a160a
        DCD 0x584c281c
        DCD 0x5e522e22
        DCD 0xa0947064
        DCD 0xa69a766a
        DCD 0xb8ac887c
        DCD 0xbeb28e82
        ENDP

; 0x0014A784 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite21CtrRgb8Block8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail36JpegMpDecoderAsmWrite21CtrRgb8Block8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail36JpegMpDecoderAsmWrite21CtrRgb8Block8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #120]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #4
        add ip, ip, r1, lsl #3
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14a840
        adr r3, L_14a854
        ldr r2, =0x00210080
L_14a7b0
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        smlatt fp, r7, sl, fp
        smlabb sl, r7, sl, ip
        ldrb r9, [r5], #2
        ldrb r7, [r5, #-1]
        asr r6, r6, #15
        asr fp, fp, #14
        asr sl, sl, #14
        pkhbt r9, r7, r9, lsl #16
        ldrh r7, [r3], #2
        pkhbt lr, fp, r6, lsl #16
        pkhbt r6, r6, sl, lsl #16
        pkhbt sl, sl, fp, lsl #16
        qadd16 lr, lr, r9
        qadd16 r6, r6, r9
        qadd16 sl, sl, r9
        usat16 lr, #8, lr
        usat16 r6, #8, r6
        usat16 sl, #8, sl
        orr r6, r6, lr, lsl #8
        strh r6, [r7, r1]!
        orr sl, sl, sl, lsl #24
        pkhtb sl, sl, r6, asr #16
        str sl, [r7, #-4]
        bcc L_14a7b0
        lsrs r2, r2, #17
        orr r2, r2, #2162688
        sub r5, r5, #64
        bne L_14a7b0
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14a840
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
L_14a854
        DCD 0x00100004
        DCD 0x00400034
        DCD 0x00d000c4
        DCD 0x010000f4
        DCD 0x0016000a
        DCD 0x0046003a
        DCD 0x00d600ca
        DCD 0x010600fa
        DCD 0x0028001c
        DCD 0x0058004c
        DCD 0x00e800dc
        DCD 0x0118010c
        DCD 0x002e0022
        DCD 0x005e0052
        DCD 0x00ee00e2
        DCD 0x011e0112
        DCD 0x00700064
        DCD 0x00a00094
        DCD 0x01300124
        DCD 0x01600154
        DCD 0x0076006a
        DCD 0x00a6009a
        DCD 0x0136012a
        DCD 0x0166015a
        DCD 0x0088007c
        DCD 0x00b800ac
        DCD 0x0148013c
        DCD 0x0178016c
        DCD 0x008e0082
        DCD 0x00be00b2
        DCD 0x014e0142
        DCD 0x017e0172
        ENDP

; 0x0014A8D4 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite12CtrRgb8Block8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail36JpegMpDecoderAsmWrite12CtrRgb8Block8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail36JpegMpDecoderAsmWrite12CtrRgb8Block8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #120]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #4
        add ip, ip, r1, lsl #3
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14a9a8
        add r3, r1, r3, lsl #3
        str r3, [sp]
        adr r3, L_14a9bc
        mov r2, #136
L_14a908
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip}
        adds r2, r2, #536870912
        pkhbt r6, r7, r6, lsl #16
        ldrb r7, [r5], #1
        smlatt r9, r6, r8, r9
        smlabb r8, r6, r8, sl
        smlad r6, r6, fp, ip
        ldrb ip, [r5, #7]
        asr r9, r9, #14
        asr r8, r8, #14
        asr r6, r6, #15
        pkhbt r7, r7, r7, lsl #16
        pkhbt ip, ip, ip, lsl #16
        pkhbt r9, r8, r9, lsl #16
        pkhbt r8, r7, ip
        pkhbt r6, r6, r6, lsl #16
        ldrb sl, [r3], #1
        qadd16 r6, r6, r8
        qadd16 ip, r9, ip
        qadd16 r7, r9, r7
        usat16 r6, #8, r6
        usat16 ip, #8, ip
        usat16 r7, #8, r7
        orr ip, ip, r6, lsr #8
        strh ip, [sl, r1]!
        lsr ip, ip, #16
        strb ip, [sl, #2]
        orr r7, r7, r6, lsl #8
        strh r7, [sl, #-6]
        lsr r7, r7, #16
        strb r7, [sl, #-4]
        bcc L_14a908
        lsrs r2, r2, #1
        ldrcs r1, [sp]
        add r5, r5, #8
        adrcs r3, L_14a9bc
        bne L_14a908
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14a9a8
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0xa497d3f3
        DCD 0x0043fb00
L_14a9bc
        DCD 0x15120906
        DCD 0x45423936
        DCD 0x2d2a211e
        DCD 0x5d5a514e
        DCD 0x75726966
        DCD 0xa5a29996
        DCD 0x8d8a817e
        DCD 0xbdbab1ae
        ENDP

; 0x0014A9DC | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite22CtrRgb8Block8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail36JpegMpDecoderAsmWrite22CtrRgb8Block8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail36JpegMpDecoderAsmWrite22CtrRgb8Block8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #120]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #4
        add ip, ip, r1, lsl #3
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14aae4
        add r3, r1, r3, lsl #3
        str r3, [sp]
        adr r3, L_14aaf8
        ldr r2, =0x00210088
L_14aa10
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        ldrb r9, [r5, #8]
        ldrb r8, [r5, #9]
        smlatt fp, r7, sl, fp
        smlabb ip, r7, sl, ip
        pkhbt r9, r8, r9, lsl #16
        ldrb r8, [r5], #2
        ldrb r7, [r5, #-1]
        asr r6, r6, #15
        asr fp, fp, #14
        asr ip, ip, #14
        pkhbt r8, r7, r8, lsl #16
        pkhbt lr, fp, r6, lsl #16
        pkhbt r6, r6, ip, lsl #16
        pkhbt ip, ip, fp, lsl #16
        qadd16 sl, lr, r8
        qadd16 r7, r6, r8
        qadd16 fp, ip, r8
        ldrh r8, [r3], #2
        usat16 sl, #8, sl
        usat16 r7, #8, r7
        usat16 fp, #8, fp
        qadd16 lr, lr, r9
        qadd16 r6, r6, r9
        qadd16 ip, ip, r9
        usat16 lr, #8, lr
        usat16 r6, #8, r6
        usat16 ip, #8, ip
        orr r7, r7, sl, lsl #8
        orr fp, fp, fp, lsl #24
        pkhtb r9, fp, r7, asr #16
        str r9, [r8, r1]!
        orr ip, ip, ip, lsl #24
        orr r6, r6, lr, lsl #8
        lsr ip, ip, #16
        pkhbt r9, r7, r6
        pkhbt lr, ip, r6, lsl #16
        stmib r8, {r9, lr}
        bcc L_14aa10
        lsrs r2, r2, #17
        ldrcs r1, [sp]
        orr r2, r2, #2162688
        sub r5, r5, #56
        addcs r5, r5, #64
        adrcs r3, L_14aaf8
        bne L_14aa10
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14aae4
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
L_14aaf8
        DCD 0x000c0000
        DCD 0x003c0030
        DCD 0x00cc00c0
        DCD 0x00fc00f0
        DCD 0x00240018
        DCD 0x00540048
        DCD 0x00e400d8
        DCD 0x01140108
        DCD 0x006c0060
        DCD 0x009c0090
        DCD 0x012c0120
        DCD 0x015c0150
        DCD 0x00840078
        DCD 0x00b400a8
        DCD 0x01440138
        DCD 0x01740168
        ENDP

; 0x0014AB38 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite11Rgba8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite11Rgba8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite11Rgba8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #124]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #2
        mla r1, r3, r2, ip
        add r4, r0, #896
        adr r0, L_14abf8
        sub r3, r3, #32
        str r3, [sp]
        mov r2, #128
L_14ab60
        ldrh r6, [r4, #64]
        ldrh r7, [r4], #2
        ldm r0, {r8, r9, sl, fp, ip, lr}
        adds r2, r2, #1073741824
        orr r5, r7, r6, lsl #16
        ldrb r6, [r4, #126]
        uxtb16 r7, r5
        uxtb16 r5, r5, ror #8
        smlad r3, r7, r8, r9
        smlad r9, r5, r8, r9
        smlatt r8, r7, sl, fp
        smlatt fp, r5, sl, fp
        smlabb r7, r7, sl, ip
        smlabb r5, r5, sl, ip
        add r3, r6, r3, asr #15
        add r8, r6, r8, asr #14
        add r7, r6, r7, asr #14
        ldrb r6, [r4, #127]
        pkhbt r3, r3, lr
        pkhbt r8, r8, r7, lsl #16
        add r9, r6, r9, asr #15
        add fp, r6, fp, asr #14
        add r5, r6, r5, asr #14
        pkhbt r9, r9, lr
        pkhbt fp, fp, r5, lsl #16
        usat16 r3, #8, r3
        usat16 r8, #8, r8
        usat16 r9, #8, r9
        usat16 fp, #8, fp
        orr r5, r8, r3, lsl #8
        orr r6, fp, r9, lsl #8
        stmia r1!, {r5, r6}
        bcc L_14ab60
        ldr r7, [sp]
        lsrs r2, r2, #1
        addne r1, r1, r7
        bne L_14ab60
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14abf8
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x00ff0000
        ENDP

; 0x0014AC10 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite21Rgba8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite21Rgba8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite21Rgba8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #124]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #2
        mla r1, r3, r2, ip
        sub r3, r3, #64
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14acc0
        ldr r2, =0x00210080
L_14ac38
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        ldrb r9, [r5], #2
        smlatt fp, r7, sl, fp
        smlabb sl, r7, sl, ip
        ldrb r7, [r5, #-1]
        pkhtb lr, lr, r6, asr #15
        asr fp, fp, #14
        pkhbt sl, fp, sl, lsl #2
        qadd16 ip, lr, r9
        qadd16 lr, lr, r7
        orr r9, r9, r9, lsl #16
        orr r7, r7, r7, lsl #16
        qadd16 r9, sl, r9
        qadd16 fp, sl, r7
        usat16 ip, #8, ip
        usat16 lr, #8, lr
        usat16 r9, #8, r9
        usat16 fp, #8, fp
        orr r9, r9, ip, lsl #8
        orr fp, fp, lr, lsl #8
        stmia r1!, {r9, fp}
        bcc L_14ac38
        lsrs r2, r2, #17
        orr r2, r2, #2162688
        sub r5, r5, #64
        add r1, r1, r3
        bne L_14ac38
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14acc0
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x00ff0000
        ENDP

; 0x0014ACD8 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite12Rgba8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite12Rgba8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite12Rgba8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #124]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #2
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14ad84
        mov r2, #128
L_14acfc
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        adds r2, r2, #536870912
        pkhbt r6, r7, r6, lsl #16
        ldrb r7, [r5], #1
        smlatt r9, r6, r8, r9
        smlabb r8, r6, r8, sl
        smlad r6, r6, fp, ip
        ldrb sl, [r5, #7]
        asr r9, r9, #14
        pkhbt r8, r9, r8, lsl #2
        pkhtb lr, lr, r6, asr #15
        qadd16 ip, lr, r7
        qadd16 lr, lr, sl
        orr r7, r7, r7, lsl #16
        orr sl, sl, sl, lsl #16
        qadd16 r7, r8, r7
        qadd16 r8, r8, sl
        usat16 ip, #8, ip
        usat16 lr, #8, lr
        usat16 r7, #8, r7
        usat16 r8, #8, r8
        orr r7, r7, ip, lsl #8
        orr r6, r8, lr, lsl #8
        str r6, [r1, r3]
        str r7, [r1], #4
        bcc L_14acfc
        lsrs r2, r2, #1
        add r5, r5, #8
        add r1, r1, r3, lsl #1
        sub r1, r1, #32
        bne L_14acfc
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14ad84
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x00ff0000
        ENDP

; 0x0014AD9C | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite22Rgba8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite22Rgba8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite22Rgba8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #124]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #2
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14ae90
        ldr r2, =0x00210088
L_14adc0
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        smlatt fp, r7, sl, fp
        smlabb ip, r7, sl, ip
        ldrb r9, [r5, #8]
        ldrb r8, [r5, #9]
        pkhtb lr, lr, r6, asr #15
        asr fp, fp, #14
        pkhbt ip, fp, ip, lsl #2
        qadd16 r7, lr, r9
        qadd16 r6, lr, r8
        orr r9, r9, r9, lsl #16
        orr r8, r8, r8, lsl #16
        qadd16 sl, ip, r9
        qadd16 fp, ip, r8
        usat16 r7, #8, r7
        usat16 r6, #8, r6
        usat16 sl, #8, sl
        usat16 fp, #8, fp
        ldrb r9, [r5], #2
        ldrb r8, [r5, #-1]
        orr sl, sl, r7, lsl #8
        add r7, r1, r3
        orr fp, fp, r6, lsl #8
        stm r7, {sl, fp}
        qadd16 r7, lr, r9
        qadd16 r6, lr, r8
        orr r9, r9, r9, lsl #16
        orr r8, r8, r8, lsl #16
        qadd16 sl, ip, r9
        qadd16 fp, ip, r8
        usat16 r7, #8, r7
        usat16 r6, #8, r6
        usat16 sl, #8, sl
        usat16 fp, #8, fp
        orr sl, sl, r7, lsl #8
        orr fp, fp, r6, lsl #8
        stmia r1!, {sl, fp}
        bcc L_14adc0
        lsrs r2, r2, #17
        orr r2, r2, #2162688
        sub r5, r5, #56
        addcs r5, r5, #64
        add r1, r1, r3, lsl #1
        sub r1, r1, #64
        bne L_14adc0
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14ae90
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x00ff0000
        LTORG
        ENDP

; 0x0014AEAC | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite11CtrRgba8Block8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail37JpegMpDecoderAsmWrite11CtrRgba8Block8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail37JpegMpDecoderAsmWrite11CtrRgba8Block8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #124]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #5
        mla r1, r3, r2, ip
        add r4, r0, #896
        adr r0, L_14af70
        adr r3, L_14af88
        mov r2, #128
L_14aed0
        ldrh r6, [r4, #64]
        ldrh r7, [r4], #2
        ldm r0, {r8, r9, sl, fp, ip, lr}
        adds r2, r2, #1073741824
        orr r6, r7, r6, lsl #16
        uxtb16 r7, r6
        uxtb16 r6, r6, ror #8
        smlad r5, r7, r8, r9
        smlad r8, r6, r8, r9
        smlatt r9, r7, sl, fp
        smlatt fp, r6, sl, fp
        smlabb r7, r7, sl, ip
        smlabb r6, r6, sl, ip
        ldrb sl, [r4, #126]
        ldrb ip, [r4, #127]
        pkhbt r5, lr, r5, lsl #1
        pkhbt r8, lr, r8, lsl #1
        asr r7, r7, #14
        asr r6, r6, #14
        pkhbt r9, r7, r9, lsl #2
        pkhbt fp, r6, fp, lsl #2
        orr sl, sl, sl, lsl #16
        orr ip, ip, ip, lsl #16
        qadd16 r9, r9, sl
        qadd16 r5, r5, sl
        qadd16 fp, fp, ip
        qadd16 r8, r8, ip
        ldrb sl, [r3], #1
        usat16 r9, #8, r9
        usat16 r5, #8, r5
        usat16 fp, #8, fp
        usat16 r8, #8, r8
        orr r9, r5, r9, lsl #8
        str r9, [sl, r1]!
        orr fp, r8, fp, lsl #8
        str fp, [sl, #4]
        bcc L_14aed0
        lsrs r2, r2, #1
        bne L_14aed0
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14af70
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x000000ff
L_14af88
        DCD 0x50401000
        DCD 0x58481808
        DCD 0x70603020
        DCD 0x78683828
        DCD 0xd0c09080
        DCD 0xd8c89888
        DCD 0xf0e0b0a0
        DCD 0xf8e8b8a8
        ENDP

; 0x0014AFA8 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite21CtrRgba8Block8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail37JpegMpDecoderAsmWrite21CtrRgba8Block8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail37JpegMpDecoderAsmWrite21CtrRgba8Block8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #124]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #5
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14b05c
        adr r3, L_14b074
        ldr r2, =0x00210080
L_14afd0
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        ldrb r9, [r5], #2
        ldrb r8, [r5, #-1]
        smlatt fp, r7, sl, fp
        smlabb sl, r7, sl, ip
        orr r9, r9, r9, lsl #16
        orr r7, r8, r8, lsl #16
        pkhbt r6, lr, r6, lsl #1
        asr sl, sl, #14
        pkhbt fp, sl, fp, lsl #2
        qadd16 r8, fp, r9
        qadd16 ip, r6, r9
        qadd16 fp, fp, r7
        qadd16 r6, r6, r7
        ldrb sl, [r3], #1
        usat16 r9, #8, r8
        usat16 r7, #8, ip
        usat16 fp, #8, fp
        usat16 r6, #8, r6
        add sl, r1, sl, lsl #2
        orr r9, r7, r9, lsl #8
        orr fp, r6, fp, lsl #8
        stm sl, {r9, fp}
        bcc L_14afd0
        lsrs r2, r2, #17
        orr r2, r2, #2162688
        sub r5, r5, #64
        bne L_14afd0
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14b05c
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x000000ff
L_14b074
        DCD 0x14100400
        DCD 0x54504440
        DCD 0x16120602
        DCD 0x56524642
        DCD 0x1c180c08
        DCD 0x5c584c48
        DCD 0x1e1a0e0a
        DCD 0x5e5a4e4a
        DCD 0x34302420
        DCD 0x74706460
        DCD 0x36322622
        DCD 0x76726662
        DCD 0x3c382c28
        DCD 0x7c786c68
        DCD 0x3e3a2e2a
        DCD 0x7e7a6e6a
        LTORG
        ENDP

; 0x0014B0B8 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite12CtrRgba8Block8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail37JpegMpDecoderAsmWrite12CtrRgba8Block8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail37JpegMpDecoderAsmWrite12CtrRgba8Block8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #124]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #5
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14b174
        add r3, r1, r3, lsl #3
        str r3, [sp]
        adr r3, L_14b18c
        mov r2, #136
L_14b0e8
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        adds r2, r2, #536870912
        pkhbt r6, r7, r6, lsl #16
        ldrb r7, [r5], #1
        smlatt r9, r6, r8, r9
        smlabb r8, r6, r8, sl
        smlad r6, r6, fp, ip
        ldrb ip, [r5, #7]
        orr r7, r7, r7, lsl #16
        asr r8, r8, #14
        pkhbt r9, r8, r9, lsl #2
        pkhbt r6, lr, r6, lsl #1
        orr ip, ip, ip, lsl #16
        qadd16 fp, r9, r7
        qadd16 sl, r6, r7
        qadd16 r9, r9, ip
        qadd16 r6, r6, ip
        ldrb r8, [r3], #1
        usat16 ip, #8, fp
        usat16 r7, #8, sl
        usat16 r9, #8, r9
        usat16 r6, #8, r6
        orr ip, r7, ip, lsl #8
        str ip, [r8, r1]!
        orr r9, r6, r9, lsl #8
        str r9, [r8, #8]
        bcc L_14b0e8
        lsrs r2, r2, #1
        ldrcs r1, [sp]
        add r5, r5, #8
        adrcs r3, L_14b18c
        bne L_14b0e8
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14b174
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x000000ff
L_14b18c
        DCD 0x14100400
        DCD 0x54504440
        DCD 0x34302420
        DCD 0x74706460
        DCD 0x94908480
        DCD 0xd4d0c4c0
        DCD 0xb4b0a4a0
        DCD 0xf4f0e4e0
        ENDP

; 0x0014B1AC | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite22CtrRgba8Block8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail37JpegMpDecoderAsmWrite22CtrRgba8Block8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail37JpegMpDecoderAsmWrite22CtrRgba8Block8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #124]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #5
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14b2b0
        add r3, r1, r3, lsl #3
        str r3, [sp]
        adr r3, L_14b2c8
        ldr r2, =0x00210088
L_14b1dc
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        ldrb r9, [r5], #2
        ldrb r8, [r5, #-1]
        smlatt fp, r7, sl, fp
        smlabb ip, r7, sl, ip
        orr r9, r9, r9, lsl #16
        orr r8, r8, r8, lsl #16
        pkhbt r6, lr, r6, lsl #1
        asr ip, ip, #14
        pkhbt fp, ip, fp, lsl #2
        qadd16 sl, fp, r9
        qadd16 r7, r6, r9
        qadd16 r9, fp, r8
        qadd16 r8, r6, r8
        ldrb lr, [r3], #1
        usat16 sl, #8, sl
        usat16 r7, #8, r7
        usat16 r9, #8, r9
        usat16 r8, #8, r8
        orr sl, r7, sl, lsl #8
        ldrb r7, [r5, #6]
        orr ip, r8, r9, lsl #8
        add lr, r1, lr, lsl #2
        ldrb r8, [r5, #7]
        stmia lr!, {sl, ip}
        orr r7, r7, r7, lsl #16
        orr r8, r8, r8, lsl #16
        qadd16 sl, fp, r7
        qadd16 r7, r6, r7
        qadd16 fp, fp, r8
        qadd16 r6, r6, r8
        usat16 sl, #8, sl
        usat16 r7, #8, r7
        usat16 fp, #8, fp
        usat16 r6, #8, r6
        orr sl, r7, sl, lsl #8
        orr fp, r6, fp, lsl #8
        stm lr, {sl, fp}
        bcc L_14b1dc
        lsrs r2, r2, #17
        ldrcs r1, [sp]
        orr r2, r2, #2162688
        sub r5, r5, #56
        addcs r5, r5, #64
        adrcs r3, L_14b2c8
        bne L_14b1dc
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14b2b0
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x000000ff
L_14b2c8
        DCD 0x14100400
        DCD 0x54504440
        DCD 0x1c180c08
        DCD 0x5c584c48
        DCD 0x34302420
        DCD 0x74706460
        DCD 0x3c382c28
        DCD 0x7c786c68
        ENDP

; 0x0014B2E8 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite11Bgr8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite11Bgr8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite11Bgr8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #120]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add r1, r1, r1, lsl #1
        add ip, ip, r1
        mla r1, r3, r2, ip
        add r4, r0, #896
        adr r0, L_14b3b0
        sub r3, r3, #24
        str r3, [sp]
        mov r2, #128
L_14b314
        ldrh r6, [r4, #64]
        ldrh r7, [r4], #2
        ldm r0, {r8, r9, sl, fp, ip}
        adds r2, r2, #1073741824
        orr r5, r7, r6, lsl #16
        ldrh r6, [r4, #126]
        uxtb16 r7, r5
        uxtb16 r5, r5, ror #8
        smlad r3, r7, r8, r9
        smlad r9, r5, r8, r9
        smlatt r8, r7, sl, fp
        smlatt fp, r5, sl, fp
        smlabb r7, r7, sl, ip
        smlabb r5, r5, sl, ip
        orr r6, r6, r6, lsl #8
        lsl r3, r3, #1
        lsl r8, r8, #2
        lsl r7, r7, #2
        uxtb16 r6, r6, ror #16
        pkhtb r3, r3, fp, asr #14
        pkhtb r7, r7, r9, asr #15
        pkhtb r8, r8, r5, asr #14
        qadd16 r3, r3, r6
        qadd16 r7, r7, r6
        qadd16 r8, r8, r6
        usat16 r3, #8, r3
        usat16 r7, #8, r7
        usat16 r8, #8, r8
        orr r3, r7, r3, lsl #8
        strh r3, [r1, #4]
        orr r8, r8, r8, lsl #24
        pkhtb r8, r8, r3, asr #16
        str r8, [r1], #6
        bcc L_14b314
        ldr r7, [sp]
        lsrs r2, r2, #1
        addne r1, r1, r7
        bne L_14b314
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14b3b0
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        ENDP

; 0x0014B3C4 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite21Bgr8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite21Bgr8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite21Bgr8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #120]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add r1, r1, r1, lsl #1
        add ip, ip, r1
        mla r1, r3, r2, ip
        sub r3, r3, #48
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14b480
        ldr r2, =0x00210080
L_14b3f0
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        smlatt fp, r7, sl, fp
        smlabb sl, r7, sl, ip
        ldrb r9, [r5], #2
        ldrb r7, [r5, #-1]
        asr r6, r6, #15
        asr fp, fp, #14
        asr sl, sl, #14
        pkhbt r9, r7, r9, lsl #16
        pkhbt lr, fp, r6, lsl #16
        pkhbt r6, r6, sl, lsl #16
        pkhbt sl, sl, fp, lsl #16
        qadd16 lr, lr, r9
        qadd16 r6, r6, r9
        qadd16 sl, sl, r9
        usat16 lr, #8, lr
        usat16 r6, #8, r6
        usat16 sl, #8, sl
        orr r6, r6, lr, lsl #8
        strh r6, [r1, #4]
        orr sl, sl, sl, lsl #24
        pkhtb sl, sl, r6, asr #16
        str sl, [r1], #6
        bcc L_14b3f0
        lsrs r2, r2, #17
        orr r2, r2, #2162688
        sub r5, r5, #64
        add r1, r1, r3
        bne L_14b3f0
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14b480
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        ENDP

; 0x0014B494 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite12Bgr8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite12Bgr8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite12Bgr8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #120]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add r1, r1, r1, lsl #1
        add ip, ip, r1
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14b558
        mov r2, #128
L_14b4bc
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip}
        adds r2, r2, #536870912
        pkhbt r6, r7, r6, lsl #16
        ldrb r7, [r5], #1
        smlatt r9, r6, r8, r9
        smlabb r8, r6, r8, sl
        smlad r6, r6, fp, ip
        ldrb ip, [r5, #7]
        asr r9, r9, #14
        asr r8, r8, #14
        asr r6, r6, #15
        pkhbt r7, r7, r7, lsl #16
        pkhbt ip, ip, ip, lsl #16
        pkhbt r9, r8, r9, lsl #16
        pkhbt r8, r7, ip
        pkhbt r6, r6, r6, lsl #16
        qadd16 r6, r6, r8
        qadd16 ip, r9, ip
        qadd16 r7, r9, r7
        usat16 r6, #8, r6
        usat16 ip, #8, ip
        usat16 r7, #8, r7
        orr ip, ip, r6, lsr #8
        strh ip, [r1, r3]
        orr r7, r7, r6, lsl #8
        strh r7, [r1], #2
        lsr ip, ip, #16
        strb ip, [r1, r3]
        lsr r7, r7, #16
        strb r7, [r1], #1
        bcc L_14b4bc
        lsrs r2, r2, #1
        add r5, r5, #8
        add r1, r1, r3, lsl #1
        sub r1, r1, #24
        bne L_14b4bc
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14b558
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0xa497d3f3
        DCD 0x0043fb00
        ENDP

; 0x0014B56C | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite22Bgr8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite22Bgr8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail27JpegMpDecoderAsmWrite22Bgr8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #120]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add r1, r1, r1, lsl #1
        add ip, ip, r1
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14b668
        ldr r2, =0x00210088
L_14b594
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        ldrb r9, [r5, #8]
        ldrb r8, [r5, #9]
        smlatt fp, r7, sl, fp
        smlabb ip, r7, sl, ip
        pkhbt r9, r8, r9, lsl #16
        ldrb r8, [r5], #2
        ldrb r7, [r5, #-1]
        asr r6, r6, #15
        asr fp, fp, #14
        asr ip, ip, #14
        pkhbt r8, r7, r8, lsl #16
        pkhbt lr, fp, r6, lsl #16
        pkhbt r6, r6, ip, lsl #16
        pkhbt ip, ip, fp, lsl #16
        qadd16 sl, lr, r9
        qadd16 r7, r6, r9
        qadd16 fp, ip, r9
        usat16 sl, #8, sl
        usat16 r7, #8, r7
        usat16 fp, #8, fp
        qadd16 lr, lr, r8
        qadd16 r6, r6, r8
        qadd16 ip, ip, r8
        usat16 lr, #8, lr
        usat16 r6, #8, r6
        usat16 ip, #8, ip
        orr r7, r7, sl, lsl #8
        add sl, r1, r3
        orr fp, fp, fp, lsl #24
        strh r7, [sl, #4]
        pkhtb r9, fp, r7, asr #16
        str r9, [sl]
        orr r8, r6, lr, lsl #8
        strh r8, [r1, #4]
        orr ip, ip, ip, lsl #24
        pkhtb ip, ip, r8, asr #16
        str ip, [r1], #6
        bcc L_14b594
        lsrs r2, r2, #17
        orr r2, r2, #2162688
        sub r5, r5, #56
        addcs r5, r5, #64
        add r1, r1, r3, lsl #1
        sub r1, r1, #48
        bne L_14b594
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14b668
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        ENDP

; 0x0014B67C | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite11Abgr8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite11Abgr8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite11Abgr8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #124]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #2
        mla r1, r3, r2, ip
        add r4, r0, #896
        adr r0, L_14b744
        sub r3, r3, #32
        str r3, [sp]
        mov r2, #128
L_14b6a4
        ldrh r6, [r4, #64]
        ldrh r7, [r4], #2
        ldm r0, {r8, r9, sl, fp, ip, lr}
        adds r2, r2, #1073741824
        orr r5, r7, r6, lsl #16
        ldrb r6, [r4, #126]
        uxtb16 r7, r5
        uxtb16 r5, r5, ror #8
        smlad r3, r7, r8, r9
        smlad r9, r5, r8, r9
        smlatt r8, r7, sl, fp
        smlatt fp, r5, sl, fp
        smlabb r7, r7, sl, ip
        smlabb r5, r5, sl, ip
        pkhbt r3, lr, r3, lsl #1
        pkhbt r9, lr, r9, lsl #1
        ldrb lr, [r4, #127]
        asr r7, r7, #14
        asr r5, r5, #14
        pkhbt r8, r7, r8, lsl #2
        pkhbt fp, r5, fp, lsl #2
        orr r6, r6, r6, lsl #16
        orr lr, lr, lr, lsl #16
        qadd16 r8, r8, r6
        qadd16 r3, r3, r6
        qadd16 fp, fp, lr
        qadd16 r9, r9, lr
        usat16 r8, #8, r8
        usat16 r3, #8, r3
        usat16 fp, #8, fp
        usat16 r9, #8, r9
        orr r5, r3, r8, lsl #8
        orr r6, r9, fp, lsl #8
        stmia r1!, {r5, r6}
        bcc L_14b6a4
        ldr r7, [sp]
        lsrs r2, r2, #1
        addne r1, r1, r7
        bne L_14b6a4
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14b744
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x000000ff
        ENDP

; 0x0014B75C | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite21Abgr8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite21Abgr8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite21Abgr8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #124]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #2
        mla r1, r3, r2, ip
        sub r3, r3, #64
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14b80c
        ldr r2, =0x00210080
L_14b784
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        ldrb r9, [r5], #2
        smlatt fp, r7, sl, fp
        smlabb sl, r7, sl, ip
        ldrb r7, [r5, #-1]
        pkhbt r6, lr, r6, lsl #1
        asr sl, sl, #14
        pkhbt fp, sl, fp, lsl #2
        orr r9, r9, r9, lsl #16
        orr r7, r7, r7, lsl #16
        qadd16 ip, fp, r9
        qadd16 lr, r6, r9
        qadd16 fp, fp, r7
        qadd16 r6, r6, r7
        usat16 ip, #8, ip
        usat16 lr, #8, lr
        usat16 fp, #8, fp
        usat16 r6, #8, r6
        orr r9, lr, ip, lsl #8
        orr fp, r6, fp, lsl #8
        stmia r1!, {r9, fp}
        bcc L_14b784
        lsrs r2, r2, #17
        orr r2, r2, #2162688
        sub r5, r5, #64
        add r1, r1, r3
        bne L_14b784
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14b80c
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x000000ff
        ENDP

; 0x0014B824 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite12Abgr8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite12Abgr8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite12Abgr8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #124]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #2
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14b8d0
        mov r2, #128
L_14b848
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        adds r2, r2, #536870912
        pkhbt r6, r7, r6, lsl #16
        ldrb r7, [r5], #1
        smlatt r9, r6, r8, r9
        smlabb r8, r6, r8, sl
        smlad r6, r6, fp, ip
        ldrb sl, [r5, #7]
        orr r7, r7, r7, lsl #16
        asr r8, r8, #14
        pkhbt r9, r8, r9, lsl #2
        pkhbt r6, lr, r6, lsl #1
        orr sl, sl, sl, lsl #16
        qadd16 ip, r9, r7
        qadd16 r7, r6, r7
        qadd16 r9, r9, sl
        qadd16 r6, r6, sl
        usat16 ip, #8, ip
        usat16 r7, #8, r7
        usat16 r9, #8, r9
        usat16 r6, #8, r6
        orr r7, r7, ip, lsl #8
        orr r6, r6, r9, lsl #8
        str r6, [r1, r3]
        str r7, [r1], #4
        bcc L_14b848
        lsrs r2, r2, #1
        add r5, r5, #8
        add r1, r1, r3, lsl #1
        sub r1, r1, #32
        bne L_14b848
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14b8d0
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x000000ff
        ENDP

; 0x0014B8E8 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::detail::JpegMpDecoderAsmWrite22Abgr8(nn::jpeg::CTR::JpegMpDecoderContext*, int, int)
        EXPORT  |_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite22Abgr8EPNS1_20JpegMpDecoderContextEii|
|_ZN2nn4jpeg3CTR6detail28JpegMpDecoderAsmWrite22Abgr8EPNS1_20JpegMpDecoderContextEii| PROC
        ldr ip, [r0, #20]
        ldr r3, [r0, #124]
        push {r0, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add ip, ip, r1, lsl #2
        mla r1, r3, r2, ip
        add r4, r0, #896
        add r5, r0, #1024
        adr r0, L_14b9dc
        ldr r2, =0x00210088
L_14b90c
        ldrb r6, [r4, #64]
        ldrb r7, [r4], #1
        ldm r0, {r8, r9, sl, fp, ip, lr}
        lsls r2, r2, #2
        pkhbt r7, r7, r6, lsl #16
        addmi r5, r5, #56
        smlad r6, r7, r8, r9
        smlatt fp, r7, sl, fp
        smlabb ip, r7, sl, ip
        ldrb r9, [r5, #8]
        ldrb r8, [r5, #9]
        pkhbt r6, lr, r6, lsl #1
        asr ip, ip, #14
        pkhbt lr, ip, fp, lsl #2
        orr r9, r9, r9, lsl #16
        orr r8, r8, r8, lsl #16
        qadd16 sl, lr, r9
        qadd16 r7, r6, r9
        qadd16 r9, lr, r8
        qadd16 r8, r6, r8
        usat16 sl, #8, sl
        usat16 r7, #8, r7
        usat16 r9, #8, r9
        usat16 r8, #8, r8
        orr sl, r7, sl, lsl #8
        orr fp, r8, r9, lsl #8
        ldrb r9, [r5], #2
        add r7, r1, r3
        ldrb r8, [r5, #-1]
        stm r7, {sl, fp}
        orr r9, r9, r9, lsl #16
        orr r8, r8, r8, lsl #16
        qadd16 sl, lr, r9
        qadd16 r7, r6, r9
        qadd16 r9, lr, r8
        qadd16 r8, r6, r8
        usat16 sl, #8, sl
        usat16 r7, #8, r7
        usat16 r9, #8, r9
        usat16 r8, #8, r8
        orr sl, r7, sl, lsl #8
        orr fp, r8, r9, lsl #8
        stmia r1!, {sl, fp}
        bcc L_14b90c
        lsrs r2, r2, #17
        orr r2, r2, #2162688
        sub r5, r5, #56
        addcs r5, r5, #64
        add r1, r1, r3, lsl #1
        sub r1, r1, #64
        bne L_14b90c
        pop {r0, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14b9dc
        DCD 0xa497d3f3
        DCD 0x0043fb00
        DCD 0x59bb7169
        DCD 0xffd34280
        DCD 0xffc76b80
        DCD 0x000000ff
        ENDP

        END

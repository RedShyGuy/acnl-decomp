; The assembly functions of the JPEG encoder (nn::jpeg::CTR::JpegMpEncoderAsm_*).
; Hand-written assembly in the original: all functions lie in one code section, and a function may
; load a constant from the literal pool of an earlier one. The file name is ours; the bodies follow
; ACNL USA 1.5 (orig/0004000000086300/code.elf), the tables inside the functions are DCD data.

        AREA    |.text|, CODE, READONLY, ALIGN=2
        ARM
        PRESERVE8

; 0x0014B9F4 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_ConvertWorkToAsm(nn::jpeg::CTR::JpegMpEncoderContext*)
        EXPORT  |_ZN2nn4jpeg3CTR33JpegMpEncoderAsm_ConvertWorkToAsmEPNS1_20JpegMpEncoderContextE|
|_ZN2nn4jpeg3CTR33JpegMpEncoderAsm_ConvertWorkToAsmEPNS1_20JpegMpEncoderContextE| PROC
        ldr ip, [r0, #784]
        ldr r1, [r0, #788]
        ldr r2, [r0, #792]
        ldr r3, [r0, #796]
        add r1, ip, r1
        add r2, ip, r2
        ldrb ip, [r0, #800]
        sub r2, r2, #1
        str r1, [r0, #852]
        str r2, [r0, #856]
        lsl r3, r3, #24
        str r3, [r0, #848]
        add ip, ip, #24
        str ip, [r0, #844]
        bx lr
        ENDP

; 0x0014BA30 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_ConvertWorkToC(nn::jpeg::CTR::JpegMpEncoderContext*)
        EXPORT  |_ZN2nn4jpeg3CTR31JpegMpEncoderAsm_ConvertWorkToCEPNS1_20JpegMpEncoderContextE|
|_ZN2nn4jpeg3CTR31JpegMpEncoderAsm_ConvertWorkToCEPNS1_20JpegMpEncoderContextE| PROC
        ldr ip, [r0, #784]
        ldr r1, [r0, #852]
        ldr r2, [r0, #848]
        ldr r3, [r0, #844]
        sub ip, r1, ip
        str ip, [r0, #788]
        lsr r2, r2, #24
        str r2, [r0, #796]
        sub r3, r3, #24
        strb r3, [r0, #800]
        bx lr
        ENDP

; 0x0014BA5C | nintendogs:bytes [tier B]
; bool nn::jpeg::CTR::JpegMpEncoderAsm_ComponentSequential(nn::jpeg::CTR::JpegMpEncoderContext*, nn::jpeg::CTR::JpegMpEncoderComponentStructure*)
        EXPORT  |_ZN2nn4jpeg3CTR36JpegMpEncoderAsm_ComponentSequentialEPNS1_20JpegMpEncoderContextEPNS1_31JpegMpEncoderComponentStructureE|
|_ZN2nn4jpeg3CTR36JpegMpEncoderAsm_ComponentSequentialEPNS1_20JpegMpEncoderContextEPNS1_31JpegMpEncoderComponentStructureE| PROC
        ldr ip, [r1, #132]
        push {r1, r4, r5, r6, r7, r8, r9, sl, fp, lr}
        add r2, r0, #844
        add r3, r1, #0
        add r4, ip, #0
        add r5, ip, #260
        ldr r8, [r1, #128]
        ldrsh r7, [r3]
        subs r8, r7, r8
        str r7, [r1, #128]
        rsbmi r8, r8, #0
        clz r9, r8
        rsb r9, r9, #32
        mvnmi r8, r8
        ldr r1, [r1, #136]
        ldrb r7, [r4, r9]
        ldr r6, [r5, r9, lsl #2]
        add r4, r1, #0
        add r5, r1, #260
        stmdb r2, {r3, r4, r5}
        mvn r1, #0
        bic r6, r6, r1, lsl r7
        ldm r2, {r3, r4, r5}
        bic r8, r8, r1, lsl r9
        bl L_14bbf4
        ldrsh sl, [r3, #2]
        adr fp, L_14bbac
        mov ip, #0
        cmp sl, #0
        bne L_14bb08
        b L_14bb58
        DCD 0xe35c0010
        DCD 0xba000009
L_14bae0
        ldrb r7, [r4, #240]
        ldr r6, [r5, #960]
        ldm r2, {r3, r4, r5}
        mvn r1, #0
        mov r9, #0
        bic r6, r6, r1, lsl r7
        bl L_14bbf4
        cmp ip, #32
        sub ip, ip, #16
        bge L_14bae0
L_14bb08
        movs r8, sl
        rsbmi r8, r8, #0
        clz r9, r8
        rsb r9, r9, #32
        orr lr, r9, ip, lsl #4
        mvnmi r8, r8
        ldrb r7, [r4, lr]
        ldr r6, [r5, lr, lsl #2]
        mvn r1, #0
        ldm r2, {r3, r4, r5}
        bic r6, r6, r1, lsl r7
        bic r8, r8, r1, lsl r9
        ldrb r1, [fp, #1]!
        bl L_14bbf4
        ldrsh sl, [r3, r1]
        cmp r1, #0
        beq L_14bb9c
        cmp sl, #0
        mov ip, #0
        bne L_14bb08
L_14bb58
        ldrb r1, [fp, #1]!
        add ip, ip, #1
        cmp r1, #0
        beq L_14bb80
        ldrsh sl, [r3, r1]
        cmp sl, #0
        beq L_14bb58
        cmp ip, #16
        blt L_14bb08
        b L_14bae0
L_14bb80
        ldrb r7, [r4]
        ldr r6, [r5]
        mvn r1, #0
        ldm r2, {r3, r4, r5}
        bic r6, r6, r1, lsl r7
        mov r9, #0
        bl L_14bbf4
L_14bb9c
        mov r0, #1
        pop {r1, r4, r5, r6, r7, r8, r9, sl, fp, pc}
L_14bba4
        mov r0, #0
        pop {r1, r4, r5, r6, r7, r8, r9, sl, fp, pc}
; the coefficient offsets (index * 2) in zigzag order
L_14bbac
        DCB 0x02, 0x10, 0x20, 0x12, 0x04, 0x06, 0x14, 0x22
        DCB 0x30, 0x40, 0x32, 0x24, 0x16, 0x08, 0x0a, 0x18
        DCB 0x26, 0x34, 0x42, 0x50, 0x60, 0x52, 0x44, 0x36
        DCB 0x28, 0x1a, 0x0c, 0x0e, 0x1c, 0x2a, 0x38, 0x46
        DCB 0x54, 0x62, 0x70, 0x72, 0x64, 0x56, 0x48, 0x3a
        DCB 0x2c, 0x1e, 0x2e, 0x3c, 0x4a, 0x58, 0x66, 0x74
        DCB 0x76, 0x68, 0x5a, 0x4c, 0x3e, 0x4e, 0x5c, 0x6a
        DCB 0x78, 0x7a, 0x6c, 0x5e, 0x6e, 0x7c, 0x7e, 0x00
; puts the code r6 of r7 bits and then the value r8 of r9 bits into the bit stream
L_14bbec
        mov r6, r8
        mov r9, #0
L_14bbf4
        sub r3, r3, r7
        cmp r3, #24
        orr r4, r4, r6, lsl r3
        bgt L_14bc58
        ldr r7, [r2, #12]
        lsr r6, r4, #24
        lsl r4, r4, #8
        strb r6, [r5], #1
        cmp r5, r7
        add r3, r3, #8
        bcc L_14bc24
        b L_14bba4
L_14bc24
        cmp r6, #255
        strbeq r4, [r5], #1
        cmp r3, #24
        bgt L_14bc58
        lsr r6, r4, #24
        lsl r4, r4, #8
        strb r6, [r5], #1
        cmp r5, r7
        add r3, r3, #8
        bcc L_14bc50
        b L_14bba4
L_14bc50
        cmp r6, #255
        strbeq r4, [r5], #1
L_14bc58
        movs r7, r9
        stm r2, {r3, r4, r5}
        bne L_14bbec
        ldmdb r2, {r3, r4, r5}
        bx lr
        ENDP

; 0x0014BC6C | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_Yuyv8ToYuv444(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Yuyv8ToYuv444EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Yuyv8ToYuv444EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #808]
        ldr r3, [r0, #776]
        add r0, r0, #0
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        lsl r2, r2, #4
        add r3, r3, r1, lsl #4
        mla r3, r2, ip, r3
        lsl ip, ip, #1
        add r4, r0, #128
        str r4, [sp, #32]
        add r1, r0, #512
L_14bc98
        ldr r8, [r3], ip
        ldr r9, [r3], ip
        ldr fp, [r3], ip
        ldr sl, [r3], ip
        ldr r6, [r3], ip
        ldr r4, [r3], ip
        pkhbt r7, sl, fp, lsl #16
        pkhtb fp, fp, sl, asr #16
        pkhtb sl, r4, r6, asr #16
        pkhbt r6, r6, r4, lsl #16
        uxtb16 r4, sl, ror #8
        uxtb16 r5, fp, ror #8
        strd r4, [r1, #136]
        strd r4, [r1, #152]
        uxtb16 r4, r6, ror #8
        uxtb16 r5, r7, ror #8
        strd r4, [r1, #8]
        strd r4, [r1, #24]
        pkhtb r4, r9, r8, asr #16
        pkhbt r5, r8, r9, lsl #16
        ldr r8, [r3], ip
        ldr r9, [r3], ip
        uxtb16 r6, r6
        uxtb16 r7, r7
        pkhbt lr, r9, r8, lsl #16
        pkhtb r2, r8, r9, asr #16
        uxtb16 r8, r4, ror #8
        uxtb16 r9, r2, ror #8
        strd r8, [r1, #128]
        strd r8, [r1, #144]
        uxtb16 r8, r5, ror #8
        uxtb16 r9, lr, ror #8
        strd r8, [r1], #16
        strd r8, [r1], #16
        uxtb16 r8, r4
        uxtb16 r4, r5
        uxtb16 r5, lr
        ldr lr, [sp, #32]
        uxtb16 r9, r2
        uxtb16 sl, sl
        uxtb16 fp, fp
        stmia r0!, {r4, r5, r6, r7, r8, r9, sl, fp}
        add r3, r3, #4
        sub r3, r3, ip, lsl #3
        cmp r0, lr
        pld [r3, #32]
        bne L_14bc98
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        ENDP

; 0x0014BD58 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_Yuyv8ToYuv420(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Yuyv8ToYuv420EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Yuyv8ToYuv420EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #808]
        ldr r3, [r0, #776]
        add r0, r0, #0
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        lsl r2, r2, #5
        add r3, r3, r1, lsl #5
        mla r3, r2, ip, r3
        lsl ip, ip, #1
        add r1, r0, #512
L_14bd7c
        ldr r6, [r3], ip
        ldr r7, [r3], ip
        ldr r8, [r3], ip
        ldr r9, [r3], ip
        ldr sl, [r3], ip
        ldr fp, [r3], ip
        ldr lr, [r3], ip
        ldr r2, [r3], ip
        pkhbt r4, r6, r7, lsl #16
        pkhtb r5, r7, r6, asr #16
        uxtb16 r4, r4
        uxtb16 r5, r5
        str r4, [r0], #16
        str r5, [r0], #16
        pkhbt r4, r2, lr, lsl #16
        pkhtb r5, lr, r2, asr #16
        uxtb16 r4, r4
        uxtb16 r5, r5
        str r4, [r0, #-28]
        str r5, [r0, #-12]
        pkhbt r4, sl, fp, lsl #16
        pkhtb r5, fp, sl, asr #16
        uxtb16 r4, r4
        uxtb16 r5, r5
        str r4, [r0, #-24]
        str r5, [r0, #-8]
        pkhbt r4, r9, r8, lsl #16
        pkhtb r5, r8, r9, asr #16
        uxtb16 r4, r4
        uxtb16 r5, r5
        str r4, [r0, #-20]
        str r5, [r0, #-4]
        pkhbt r4, r6, r8, lsl #16
        pkhtb r5, r8, r6, asr #16
        pkhbt r6, r7, r9, lsl #16
        pkhtb r7, r9, r7, asr #16
        pkhbt r8, lr, sl, lsl #16
        pkhtb r9, sl, lr, asr #16
        pkhbt sl, r2, fp, lsl #16
        pkhtb fp, fp, r2, asr #16
        uhadd8 lr, r8, sl
        uhadd8 r2, r9, fp
        uhadd8 sl, r4, r6
        uhadd8 fp, r5, r7
        uxtb16 lr, lr, ror #8
        str lr, [r1, #12]
        uxtb16 r2, r2, ror #8
        str r2, [r1, #140]
        uxtb16 fp, fp, ror #8
        str fp, [r1, #128]
        uxtb16 r5, sl, ror #8
        ldr r6, [r3], ip
        ldr r7, [r3], ip
        ldr r8, [r3], ip
        ldr r9, [r3], ip
        ldr sl, [r3], ip
        ldr fp, [r3], ip
        ldr lr, [r3], ip
        ldr r2, [r3], ip
        str r5, [r1], #16
        pkhbt r4, r6, r7, lsl #16
        pkhtb r5, r7, r6, asr #16
        uxtb16 r4, r4
        uxtb16 r5, r5
        str r4, [r0, #224]
        str r5, [r0, #240]
        pkhbt r4, r2, lr, lsl #16
        pkhtb r5, lr, r2, asr #16
        uxtb16 r4, r4
        uxtb16 r5, r5
        str r4, [r0, #228]
        str r5, [r0, #244]
        pkhbt r4, sl, fp, lsl #16
        pkhtb r5, fp, sl, asr #16
        uxtb16 r4, r4
        uxtb16 r5, r5
        str r4, [r0, #232]
        str r5, [r0, #248]
        pkhbt r4, r9, r8, lsl #16
        pkhtb r5, r8, r9, asr #16
        uxtb16 r4, r4
        uxtb16 r5, r5
        str r4, [r0, #236]
        str r5, [r0, #252]
        pkhbt r4, r6, r8, lsl #16
        pkhtb r5, r8, r6, asr #16
        pkhbt r6, r7, r9, lsl #16
        pkhtb r7, r9, r7, asr #16
        pkhbt r8, lr, sl, lsl #16
        pkhtb r9, sl, lr, asr #16
        pkhbt sl, r2, fp, lsl #16
        pkhtb fp, fp, r2, asr #16
        uhadd8 lr, r8, sl
        uhadd8 r2, r9, fp
        uhadd8 sl, r4, r6
        uhadd8 fp, r5, r7
        uxtb16 lr, lr, ror #8
        str lr, [r1, #-12]
        uxtb16 r2, r2, ror #8
        str r2, [r1, #116]
        uxtb16 fp, fp, ror #8
        str fp, [r1, #120]
        uxtb16 sl, sl, ror #8
        str sl, [r1, #-8]
        sub r4, r1, r0
        add r3, r3, #4
        sub r3, r3, ip, lsl #4
        cmp r4, #384
        pld [r3, #32]
        bne L_14bd7c
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        ENDP

; 0x0014BF38 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_Yuyv8ToYuv422(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Yuyv8ToYuv422EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Yuyv8ToYuv422EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #808]
        ldr r3, [r0, #776]
        add r0, r0, #0
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        lsl r2, r2, #4
        add r3, r3, r1, lsl #5
        mla r3, r2, ip, r3
        lsl ip, ip, #1
        add r1, r0, #512
L_14bf5c
        ldr r8, [r3], ip
        ldr r9, [r3], ip
        ldr fp, [r3], ip
        ldr sl, [r3], ip
        ldr r6, [r3], ip
        ldr r4, [r3], ip
        pkhbt r7, sl, fp, lsl #16
        pkhtb fp, fp, sl, asr #16
        pkhtb sl, r4, r6, asr #16
        pkhbt r6, r6, r4, lsl #16
        uxtb16 r4, sl, ror #8
        uxtb16 r5, fp, ror #8
        strd r4, [r1, #136]
        uxtb16 r4, r6, ror #8
        uxtb16 r5, r7, ror #8
        strd r4, [r1, #8]
        pkhtb r4, r9, r8, asr #16
        pkhbt r5, r8, r9, lsl #16
        ldr r8, [r3], ip
        ldr r9, [r3], ip
        uxtb16 r6, r6
        uxtb16 r7, r7
        pkhbt lr, r9, r8, lsl #16
        pkhtb r2, r8, r9, asr #16
        uxtb16 r8, r4, ror #8
        uxtb16 r9, r2, ror #8
        strd r8, [r1, #128]
        uxtb16 r8, r5, ror #8
        uxtb16 r9, lr, ror #8
        strd r8, [r1], #16
        uxtb16 r8, r4
        uxtb16 r4, r5
        uxtb16 r5, lr
        uxtb16 r9, r2
        uxtb16 sl, sl
        uxtb16 fp, fp
        stmia r0!, {r4, r5, r6, r7, r8, r9, sl, fp}
        sub r4, r1, r0
        add r3, r3, #4
        sub r3, r3, ip, lsl #3
        cmp r4, #384
        pld [r3, #32]
        bne L_14bf5c
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        ENDP

; 0x0014C00C | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_CtrRgb565ToYuv444(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR34JpegMpEncoderAsm_CtrRgb565ToYuv444EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR34JpegMpEncoderAsm_CtrRgb565ToYuv444EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #860]
        ldr r3, [r0, #776]
        lsl r2, r2, #3
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #4
        add r1, ip, #16
        mov r4, #16
        mla r3, r2, r1, r3
        adr r5, L_14c10c
        add r0, r0, #0
        ldr r1, [r3], #4
        ldmib r5, {sl, fp, ip, lr}
L_14c03c
        and r8, sl, r1, lsr #3
        and sl, sl, sl, lsl #1
        and r9, sl, r1, lsr #8
        pkhbt r7, r9, r8, lsl #16
        pkhtb r8, r8, r9, asr #16
        and r9, sl, r1, lsl #3
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        smlad r6, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        smlad r1, r8, ip, fp
        smlad r8, r8, sl, fp
        smlabb r6, r9, ip, r6
        smlabt r7, r9, lr, r7
        smlatb r8, r9, ip, r8
        smlatt r9, r9, lr, r1
        ldm r5, {r2, sl, fp, ip}
        usat r6, #8, r6, asr #12
        usat r7, #8, r7, asr #12
        usat r8, #8, r8, asr #12
        usat r9, #8, r9, asr #12
        adds r4, r4, #1073741824
        ldrcc r1, [r3], #4
        strh r6, [r2, r0]!
        strh r7, [r2, #128]
        strh r8, [r2, #16]
        strh r9, [r2, #144]
        pld [r3, #32]
        bcc L_14c03c
        ldr r1, [sp, #32]
        sub r2, r4, #30
        subs r4, r4, #2
        ldrshne r6, [r5, r2]
        ldrne r1, [r3, r1]!
        addne r3, r3, #4
        addne r0, r0, r6
        bne L_14c03c
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xff7eff7c
        DCD 0xff82ff7c
        DCD 0xff7eff7c
        DCD 0xff82ff8c
        DCD 0xfaa3fd3a
        DCD 0x00080000
        DCD 0xf939083a
L_14c10c
        DCD 0x000001e0
        DCD 0x00fc00fc
        DCD 0x098104eb
        DCD 0x00000800
        DCD 0xfeaa01e0
        ENDP

; 0x0014C120 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_CtrRgb565ToYuv420(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR34JpegMpEncoderAsm_CtrRgb565ToYuv420EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR34JpegMpEncoderAsm_CtrRgb565ToYuv420EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #860]
        ldr r3, [r0, #776]
        lsl r2, r2, #4
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #5
        add r1, ip, #16
        mov r4, #32
        mla r3, r2, r1, r3
        adr r5, L_14c29c
        add r2, r0, #0
        add r6, r2, #2
        ldr r7, [r3, r1]
        ldm r5, {sl, fp, ip, lr}
        add r0, r2, #512
        push {r0, r1, r2, r6}
        mov r1, r7
L_14c160
        str r0, [sp]
        pld [r3]
        and r8, sl, r1, lsr #3
        and r2, sl, sl, lsl #1
        and r9, r2, r1, lsr #8
        pkhbt r7, r9, r8, lsl #16
        pkhtb r8, r8, r9, asr #16
        and r9, r2, r1, lsl #3
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        ldr r0, [sp, #12]
        ldr r6, [r3], #4
        add r7, r7, r8
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #12]
        and r8, sl, r6, lsr #3
        and sl, sl, sl, lsl #1
        and r2, sl, r6, lsr #8
        and sl, sl, r6, lsl #3
        pkhbt r6, r2, r8, lsl #16
        pkhtb r8, r8, r2, asr #16
        smlad r1, r6, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, sl, lr, r1
        smlatb r2, sl, lr, r2
        add r7, r7, r6
        ldr r0, [sp, #8]
        ldmdb r5, {r6, fp, ip}
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        add r7, r7, r8
        add r9, r9, sl
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #8]
        add r9, r9, r9, lsr #16
        smlad r2, r7, ip, fp
        smlad r1, r7, r6, fp
        smlabt r2, r9, lr, r2
        smlabb r6, r9, ip, r1
        ldrd r0, [sp]
        ldm r5, {sl, fp, ip}
        adds r4, r4, #536870912
        usat r2, #8, r2, asr #14
        ldrcc r1, [r3, r1]
        usat r6, #8, r6, asr #14
        strh r2, [r0, #128]
        strh r6, [r0], #16
        bcc L_14c160
        ldr r6, [sp, #48]
        subs r4, r4, #4
        popeq {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        sub r2, r4, #44
        add r3, r3, r6, lsl #1
        ldr r2, [r5, r2]
        ldr r6, [sp, #8]
        ldr r1, [r3, r1]
        and r7, r2, #255
        add r6, r6, r2, asr #16
        sub r0, r0, r7
        sxtab r7, r6, r2, ror #8
        strd r6, [sp, #8]
        b L_14c160
        DCD 0xfdfa0284
        DCD 0xfefefe82
        DCD 0xfefa0284
        DCD 0xff0efe7e
        DCD 0xfffa0284
        DCD 0xfefefe82
        DCD 0xfefa0274
        DCD 0xff0efe7e
        DCD 0xfaa3fd3a
        DCD 0x00200000
        DCD 0xf939083a
L_14c29c
        DCD 0x00fc00fc
        DCD 0x098104eb
        DCD 0x00000800
        DCD 0xfeaa01e0
        ENDP

; 0x0014C2AC (name is ours, after the converter table)
; void nn::jpeg::CTR::JpegMpEncoderAsm_CtrRgb565ToYuv422(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR34JpegMpEncoderAsm_CtrRgb565ToYuv422EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR34JpegMpEncoderAsm_CtrRgb565ToYuv422EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #864]
        ldr r3, [r0, #776]
        lsl r2, r2, #3
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #5
        add r1, ip, #32
        add r0, r0, #0
        mla r3, r2, r1, r3
        adr r5, L_14c39c
        mov r4, #16
        add r6, r0, #512
        ldr r1, [r3], #4
        ldmib r5, {sl, fp, ip, lr}
L_14c2e0
        and r8, sl, r1, lsr #3
        and sl, sl, sl, lsl #1
        and r9, sl, r1, lsr #8
        pkhbt r7, r9, r8, lsl #16
        pkhtb r8, r8, r9, asr #16
        and r9, sl, r1, lsl #3
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        add r7, r7, r8
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        add r9, r9, r9, lsr #16
        smlad r8, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        smlabb r8, r9, ip, r8
        smlabt r7, r9, lr, r7
        ldm r5, {r2, sl, fp, ip}
        adds r4, r4, #536870912
        ldrcc r1, [r3], #4
        usat r7, #8, r7, asr #13
        usat r8, #8, r8, asr #13
        strh r7, [r6, #128]
        strh r8, [r6], #16
        pld [r3, #32]
        bcc L_14c2e0
        ldr r1, [sp, #32]
        ldrsh r6, [r2, r4]
        subs r4, r4, #2
        ldrne r1, [r3, r1]!
        addne r3, r3, #4
        addne r0, r0, r6
        addne r6, r0, #512
        bne L_14c2e0
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xfefc0000
        DCD 0xfefcfefe
        DCD 0xfefcff02
        DCD 0xff0cfefe
        DCD 0x0000ff02
        DCD 0xfaa3fd3a
        DCD 0x00100000
        DCD 0xf939083a
L_14c39c
        DCD 0x0014c37c
        DCD 0x00fc00fc
        DCD 0x098104eb
        DCD 0x00000800
        DCD 0xfeaa01e0
        ENDP

; 0x0014C3B0 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_CtrRgb565Block8ToYuv444(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR40JpegMpEncoderAsm_CtrRgb565Block8ToYuv444EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR40JpegMpEncoderAsm_CtrRgb565Block8ToYuv444EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr r3, [r0, #776]
        ldr ip, [r0, #808]
        lsl r2, r2, #4
        add r3, r3, r1, lsl #7
        add r0, r0, #0
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        mla r3, r2, ip, r3
        adr r5, L_14c4ac
        mov r4, #8
        ldr r1, [r3]
        ldmib r5, {sl, fp, ip, lr}
L_14c3dc
        and r8, sl, r1, lsr #3
        and sl, sl, sl, lsl #1
        and r9, sl, r1, lsr #8
        pkhbt r7, r9, r8, lsl #16
        pkhtb r8, r8, r9, asr #16
        and r9, sl, r1, lsl #3
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        smlad r6, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        smlad r1, r8, ip, fp
        smlad r8, r8, sl, fp
        smlabb r6, r9, ip, r6
        smlabt r7, r9, lr, r7
        smlatb r8, r9, ip, r8
        smlatt r9, r9, lr, r1
        adr r1, L_14c4bc
        ldm r5, {r2, sl, fp, ip}
        usat r6, #8, r6, asr #12
        usat r7, #8, r7, asr #12
        ldrb r1, [r1, r4, ror #30]
        usat r8, #8, r8, asr #12
        usat r9, #8, r9, asr #12
        adds r4, r4, #1073741824
        teq r1, #0
        ldrne r1, [r3, r1]
        strh r6, [r2, r0]!
        strh r7, [r2, #128]
        strh r8, [r2, #16]
        strh r9, [r2, #144]
        pld [r3, #32]
        bcc L_14c3dc
        add r2, r5, r4, lsl #1
        subs r4, r4, #1
        ldrshne r6, [r2, #-30]
        addne r0, r0, r6
        bne L_14c3dc
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xff7eff7c
        DCD 0xff82ff7c
        DCD 0xff7eff7c
        DCD 0xff82ff8c
        DCD 0xfaa3fd3a
        DCD 0x00080000
        DCD 0xf939083a
L_14c4ac
        DCD 0x000001e0
        DCD 0x00fc00fc
        DCD 0x098104eb
        DCD 0x00000800
L_14c4bc
        DCD 0xfeaa01e0
        DCD 0x007c745c
        DCD 0x54787058
        DCD 0x506c644c
        DCD 0x44686048
        DCD 0x403c341c
        DCD 0x14383018
        DCD 0x102c240c
        DCD 0x04282008
        ENDP

; 0x0014C4E0 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_CtrRgb565Block8ToYuv420(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR40JpegMpEncoderAsm_CtrRgb565Block8ToYuv420EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR40JpegMpEncoderAsm_CtrRgb565Block8ToYuv420EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr r3, [r0, #776]
        ldr ip, [r0, #808]
        lsl r2, r2, #5
        add r3, r3, r1, lsl #8
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        mla r3, r2, ip, r3
        mov r4, #8
        adr r5, L_14c678
        add ip, r3, ip, lsl #4
        str ip, [sp, #32]
        add r2, r0, #0
        ldr r7, [r3, #4]!
        ldm r5, {sl, fp, ip, lr}
        sub r1, r3, #4
        add r6, r2, #2
        push {r0, r1, r2, r6}
        add r0, r2, #512
        mov r1, r7
L_14c528
        str r0, [sp]
        pld [r3]
        and r8, sl, r1, lsr #3
        and r2, sl, sl, lsl #1
        and r9, r2, r1, lsr #8
        pkhbt r7, r9, r8, lsl #16
        pkhtb r8, r8, r9, asr #16
        and r9, r2, r1, lsl #3
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        ldr r0, [sp, #12]
        ldr r6, [r3, #-4]
        adr r3, L_14c680
        add r7, r7, r8
        ldrb r3, [r3, r4, ror #29]
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #12]
        and r8, sl, r6, lsr #3
        and sl, sl, sl, lsl #1
        and r2, sl, r6, lsr #8
        and sl, sl, r6, lsl #3
        pkhbt r6, r2, r8, lsl #16
        pkhtb r8, r8, r2, asr #16
        smlad r1, r6, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, sl, lr, r1
        smlatb r2, sl, lr, r2
        add r7, r7, r6
        ldr r0, [sp, #8]
        ldmdb r5, {r6, fp, ip}
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        add r7, r7, r8
        add r9, r9, sl
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #8]
        add r9, r9, r9, lsr #16
        smlad r2, r7, ip, fp
        smlad r1, r7, r6, fp
        smlabt r2, r9, lr, r2
        smlabb r6, r9, ip, r1
        ldrd r0, [sp]
        ldm r5, {sl, fp, ip}
        adds r4, r4, #536870912
        teq r3, #0
        ldrne r1, [r3, r1]!
        usat r2, #8, r2, asr #14
        usat r6, #8, r6, asr #14
        strh r2, [r0, #128]
        strh r6, [r0], #16
        bcc L_14c528
        subs r4, r4, #1
        addne r2, r5, r4, lsl #2
        ldrne r6, [sp, #8]
        ldrne r2, [r2, #-44]
        popeq {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        cmp r4, #4
        and r7, r2, #255
        add r6, r6, r2, asr #16
        sub r0, r0, r7
        sxtab r7, r6, r2, ror #8
        strd r6, [sp, #8]
        bne L_14c528
        ldr r3, [sp, #48]
        str r3, [sp, #4]
        ldr r1, [r3, #4]!
        b L_14c528
        DCD 0xfdfa0284
        DCD 0xfefefe82
        DCD 0xfefa0284
        DCD 0xff0efe7e
        DCD 0xfffa0284
        DCD 0xfefefe82
        DCD 0xfefa0274
        DCD 0xff0efe7e
        DCD 0xfaa3fd3a
        DCD 0x00200000
        DCD 0xf939083a
L_14c678
        DCD 0x00fc00fc
        DCD 0x098104eb
L_14c680
        DCD 0x00000800
        DCD 0xfeaa01e0
        DCD 0xd47c745c
        DCD 0x00fcf4dc
        DCD 0xc46c644c
        DCD 0x54ece4cc
        DCD 0x943c341c
        DCD 0x44bcb49c
        DCD 0x842c240c
        DCD 0x14aca48c
        DCD 0xd47c745c
        DCD 0x00fcf4dc
        DCD 0xc46c644c
        DCD 0x54ece4cc
        DCD 0x943c341c
        DCD 0x44bcb49c
        DCD 0x842c240c
        DCD 0x14aca48c
        ENDP

; 0x0014C6C8 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_CtrRgb565Block8ToYuv422(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR40JpegMpEncoderAsm_CtrRgb565Block8ToYuv422EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR40JpegMpEncoderAsm_CtrRgb565Block8ToYuv422EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr r3, [r0, #776]
        ldr ip, [r0, #808]
        lsl r2, r2, #4
        add r3, r3, r1, lsl #8
        add r0, r0, #0
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        mla r3, r2, ip, r3
        adr r5, L_14c7b0
        mov r4, #8
        add r6, r0, #512
        ldr r1, [r3]
        ldm r5, {sl, fp, ip, lr}
L_14c6f8
        and r8, sl, r1, lsr #3
        and sl, sl, sl, lsl #1
        and r9, sl, r1, lsr #8
        pkhbt r7, r9, r8, lsl #16
        pkhtb r8, r8, r9, asr #16
        and r9, sl, r1, lsl #3
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        add r7, r7, r8
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        add r9, r9, r9, lsr #16
        smlad r8, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        adr r1, L_14c7b8
        strh r2, [r0], #16
        ldrb r1, [r1, r4, ror #29]
        smlabb r8, r9, ip, r8
        smlabt r7, r9, lr, r7
        ldm r5, {sl, fp, ip}
        adds r4, r4, #536870912
        teq r1, #0
        ldrne r1, [r3, r1]
        usat r7, #8, r7, asr #13
        usat r8, #8, r8, asr #13
        strh r7, [r6, #128]
        strh r8, [r6], #16
        bcc L_14c6f8
        add r2, r5, r4, lsl #1
        subs r4, r4, #1
        ldrsh r6, [r2, #-30]
        addne r0, r0, r6
        addne r6, r0, #512
        bne L_14c6f8
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xfefefefc
        DCD 0xff02fefc
        DCD 0xfefefefc
        DCD 0xff02ff0c
        DCD 0xfaa3fd3a
        DCD 0x00100000
        DCD 0xf939083a
L_14c7b0
        DCD 0x00fc00fc
        DCD 0x098104eb
L_14c7b8
        DCD 0x00000800
        DCD 0xfeaa01e0
        DCD 0xd47c745c
        DCD 0x00fcf4dc
        DCD 0xd0787058
        DCD 0x54f8f0d8
        DCD 0xc46c644c
        DCD 0x50ece4cc
        DCD 0xc0686048
        DCD 0x44e8e0c8
        DCD 0x943c341c
        DCD 0x40bcb49c
        DCD 0x90383018
        DCD 0x14b8b098
        DCD 0x842c240c
        DCD 0x10aca48c
        DCD 0x80282008
        DCD 0x04a8a088
        ENDP

; 0x0014C800 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_Rgb8ToYuv444(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR29JpegMpEncoderAsm_Rgb8ToYuv444EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR29JpegMpEncoderAsm_Rgb8ToYuv444EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #868]
        ldr r3, [r0, #776]
        lsl r2, r2, #3
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #4
        add r3, r3, r1, lsl #3
        add r1, ip, #24
        add r0, r0, #0
        mla r3, r2, r1, r3
        adr r5, L_14c910
        mov r4, #16
        ldr r1, [r3], #2
        ldr sl, [r3], #4
        ldmib r5, {fp, ip, lr}
L_14c838
        pkhbt r7, r1, r1, lsl #8
        pkhbt r8, sl, sl, lsl #8
        pkhtb r9, r1, sl, asr #24
        uxtb16 r7, r7
        uxtb16 r8, r8, ror #8
        uxtb16 r9, r9, ror #16
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        smlad r6, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        smlad r1, r8, ip, fp
        smlad r8, r8, sl, fp
        smlabb r6, r9, ip, r6
        smlabt r7, r9, lr, r7
        smlatb r8, r9, ip, r8
        smlatt r9, r9, lr, r1
        ldm r5, {r2, fp, ip}
        usat r6, #8, r6, asr #12
        usat r7, #8, r7, asr #12
        usat r8, #8, r8, asr #12
        usat r9, #8, r9, asr #12
        adds r4, r4, #1073741824
        ldrcc r1, [r3], #2
        ldrcc sl, [r3], #4
        strh r6, [r2, r0]!
        strh r7, [r2, #128]
        strh r8, [r2, #16]
        strh r9, [r2, #144]
        pld [r3, #32]
        bcc L_14c838
        ldr r1, [sp, #32]
        sub r2, r4, #30
        subs r4, r4, #2
        ldrshne r6, [r5, r2]
        ldrne r1, [r3, r1]!
        ldrne sl, [r3, #2]
        addne r3, r3, #6
        addne r0, r0, r6
        bne L_14c838
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xff7eff7c
        DCD 0xff82ff7c
        DCD 0xff7eff7c
        DCD 0xff82ff8c
        DCD 0xfab3fd4d
        DCD 0x00080000
        DCD 0xf94d0800
L_14c910
        DCD 0x000001e0
        DCD 0x096404c9
        DCD 0x00000800
        DCD 0xfeb301d3
        ENDP

; 0x0014C920 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_Rgb8ToYuv420(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR29JpegMpEncoderAsm_Rgb8ToYuv420EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR29JpegMpEncoderAsm_Rgb8ToYuv420EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #868]
        ldr r3, [r0, #776]
        lsl r2, r2, #4
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #5
        add r3, r3, r1, lsl #4
        add r1, ip, #24
        adr r5, L_14cab0
        mla r3, r2, r1, r3
        add r2, r0, #0
        mov r4, #32
        add r8, r3, r1
        add r6, r2, #2
        ldr sl, [r8]
        ldr r8, [r8, #2]
        ldm r5, {fp, ip, lr}
        add r0, r2, #512
        push {r0, r1, r2, r6}
L_14c968
        str r0, [sp]
        pld [r3]
        pkhbt r7, sl, sl, lsl #8
        pkhtb r9, sl, r8, asr #24
        pkhbt r8, r8, r8, lsl #8
        uxtb16 r7, r7
        uxtb16 r8, r8, ror #8
        uxtb16 r9, r9, ror #16
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        ldr r0, [sp, #12]
        ldr sl, [r3], #2
        add r7, r7, r8
        ldr r8, [r3], #4
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #12]
        pkhbt r6, sl, sl, lsl #8
        pkhtb sl, sl, r8, asr #24
        pkhbt r8, r8, r8, lsl #8
        uxtb16 r6, r6
        uxtb16 r8, r8, ror #8
        uxtb16 sl, sl, ror #16
        smlad r1, r6, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, sl, lr, r1
        smlatb r2, sl, lr, r2
        add r7, r7, r6
        ldr r0, [sp, #8]
        ldmdb r5, {r6, fp, ip}
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        add r7, r7, r8
        add r9, r9, sl
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #8]
        add r9, r9, r9, lsr #16
        smlad r2, r7, ip, fp
        smlad r1, r7, r6, fp
        smlabt r2, r9, lr, r2
        smlabb r6, r9, ip, r1
        ldrd r0, [sp]
        ldm r5, {fp, ip}
        adds r4, r4, #536870912
        usat r2, #8, r2, asr #14
        ldrcc sl, [r1, r3]!
        usat r6, #8, r6, asr #14
        ldrcc r8, [r1, #2]
        strh r2, [r0, #128]
        strh r6, [r0], #16
        bcc L_14c968
        ldr r6, [sp, #48]
        subs r4, r4, #4
        popeq {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        sub r2, r4, #44
        add r3, r3, r6, lsl #1
        ldr r2, [r5, r2]
        ldr r6, [sp, #8]
        ldr sl, [r1, r3]!
        and r7, r2, #255
        ldr r8, [r1, #2]
        add r6, r6, r2, asr #16
        sub r0, r0, r7
        sxtab r7, r6, r2, ror #8
        strd r6, [sp, #8]
        b L_14c968
        DCD 0xfdfa0284
        DCD 0xfefefe82
        DCD 0xfefa0284
        DCD 0xff0efe7e
        DCD 0xfffa0284
        DCD 0xfefefe82
        DCD 0xfefa0274
        DCD 0xff0efe7e
        DCD 0xfab3fd4d
        DCD 0x00200000
        DCD 0xf94d0800
L_14cab0
        DCD 0x096404c9
        DCD 0x00000800
        DCD 0xfeb301d3
        ENDP

; 0x0014CABC (name is ours, after the converter table)
; void nn::jpeg::CTR::JpegMpEncoderAsm_Rgb8ToYuv422(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR29JpegMpEncoderAsm_Rgb8ToYuv422EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR29JpegMpEncoderAsm_Rgb8ToYuv422EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #872]
        ldr r3, [r0, #776]
        lsl r2, r2, #3
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #5
        add r3, r3, r1, lsl #4
        add r1, ip, #48
        add r0, r0, #0
        mla r3, r2, r1, r3
        adr r5, L_14cbbc
        mov r4, #16
        add r6, r0, #512
        ldr r1, [r3], #2
        ldr sl, [r3], #4
        ldmib r5, {fp, ip, lr}
L_14caf8
        pkhbt r7, r1, r1, lsl #8
        pkhbt r8, sl, sl, lsl #8
        pkhtb r9, r1, sl, asr #24
        uxtb16 r7, r7
        uxtb16 r8, r8, ror #8
        uxtb16 r9, r9, ror #16
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        add r7, r7, r8
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        add r9, r9, r9, lsr #16
        smlad r8, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        smlabb r8, r9, ip, r8
        smlabt r7, r9, lr, r7
        ldm r5, {r2, fp, ip}
        adds r4, r4, #536870912
        ldrcc r1, [r3], #2
        ldrcc sl, [r3], #4
        usat r7, #8, r7, asr #13
        usat r8, #8, r8, asr #13
        strh r7, [r6, #128]
        strh r8, [r6], #16
        pld [r3, #32]
        bcc L_14caf8
        ldr r1, [sp, #32]
        ldrsh r6, [r2, r4]
        subs r4, r4, #2
        ldrne r1, [r3, r1]!
        ldrne sl, [r3, #2]
        addne r3, r3, #6
        addne r0, r0, r6
        addne r6, r0, #512
        bne L_14caf8
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xfefc0000
        DCD 0xfefcfefe
        DCD 0xfefcff02
        DCD 0xff0cfefe
        DCD 0x0000ff02
        DCD 0xfab3fd4d
        DCD 0x00100000
        DCD 0xf94d0800
L_14cbbc
        DCD 0x0014cb9c
        DCD 0x096404c9
        DCD 0x00000800
        DCD 0xfeb301d3
        ENDP

; 0x0014CBCC | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_CtrRgb8Block8ToYuv444(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR38JpegMpEncoderAsm_CtrRgb8Block8ToYuv444EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR38JpegMpEncoderAsm_CtrRgb8Block8ToYuv444EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr r3, [r0, #776]
        ldr ip, [r0, #884]
        lsl r2, r2, #3
        add r3, r3, r1, lsl #7
        add r3, r3, r1, lsl #6
        add r0, r0, #0
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        mla r3, r2, ip, r3
        adr r5, L_14ccd0
        mov r4, #8
        ldr sl, [r3]
        ldr r1, [r3, #2]
        ldmib r5, {fp, ip, lr}
L_14cc00
        pkhbt r7, sl, sl, lsl #8
        pkhtb r8, r1, r1, asr #8
        pkhbt r9, sl, r1, lsl #8
        uxtb16 r7, r7, ror #24
        uxtb16 r8, r8, ror #24
        uxtb16 r9, r9
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        smlad r6, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        smlad r1, r8, ip, fp
        smlad r8, r8, sl, fp
        smlabb r6, r9, ip, r6
        smlabt r7, r9, lr, r7
        smlatb r8, r9, ip, r8
        smlatt r9, r9, lr, r1
        adr r1, L_14ccdc
        ldm r5, {r2, fp, ip}
        usat r6, #8, r6, asr #12
        usat r7, #8, r7, asr #12
        ldrb r1, [r1, r4, ror #30]
        usat r8, #8, r8, asr #12
        usat r9, #8, r9, asr #12
        adds r4, r4, #1073741824
        teq r1, #0
        ldrne sl, [r1, r3]!
        ldrne r1, [r1, #2]
        strh r6, [r2, r0]!
        strh r7, [r2, #128]
        strh r8, [r2, #16]
        strh r9, [r2, #144]
        bcc L_14cc00
        add r2, r5, r4, lsl #1
        subs r4, r4, #1
        ldrshne r6, [r2, #-30]
        addne r0, r0, r6
        bne L_14cc00
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xff7eff7c
        DCD 0xff82ff7c
        DCD 0xff7eff7c
        DCD 0xff82ff8c
        DCD 0xfab3fd4d
        DCD 0x00080000
        DCD 0xf94d0800
L_14ccd0
        DCD 0x000001e0
        DCD 0x096404c9
        DCD 0x00000800
L_14ccdc
        DCD 0xfeb301d3
        DCD 0x00baae8a
        DCD 0x7eb4a884
        DCD 0x78a29672
        DCD 0x669c906c
        DCD 0x605a4e2a
        DCD 0x1e544824
        DCD 0x18423612
        DCD 0x063c300c
        ENDP

; 0x0014CD00 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_CtrRgb8Block8ToYuv420(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR38JpegMpEncoderAsm_CtrRgb8Block8ToYuv420EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR38JpegMpEncoderAsm_CtrRgb8Block8ToYuv420EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr r3, [r0, #776]
        ldr ip, [r0, #884]
        lsl r2, r2, #4
        add r3, r3, r1, lsl #8
        add r3, r3, r1, lsl #7
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        mla r3, r2, ip, r3
        mov r4, #8
        adr r5, L_14ceac
        add ip, r3, ip, lsl #3
        str ip, [sp, #32]
        add r2, r0, #0
        ldr r7, [r3, #8]!
        ldr sl, [r3, #-2]!
        ldm r5, {fp, ip, lr}
        sub r1, r3, #6
        add r6, r2, #2
        push {r0, r1, r2, r6}
        add r0, r2, #512
        mov r1, r7
L_14cd50
        str r0, [sp]
        pkhbt r7, sl, sl, lsl #8
        pkhtb r8, r1, r1, asr #8
        pkhbt r9, sl, r1, lsl #8
        uxtb16 r7, r7, ror #24
        uxtb16 r8, r8, ror #24
        uxtb16 r9, r9
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        ldr r0, [sp, #12]
        ldr sl, [r3, #-6]
        ldr r6, [r3, #-4]
        adr r3, L_14ceb0
        add r7, r7, r8
        ldrb r3, [r3, r4, ror #29]
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #12]
        pkhbt r2, sl, sl, lsl #8
        pkhtb r8, r6, r6, asr #8
        pkhbt sl, sl, r6, lsl #8
        uxtb16 r6, r2, ror #24
        uxtb16 r8, r8, ror #24
        uxtb16 sl, sl
        smlad r1, r6, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, sl, lr, r1
        smlatb r2, sl, lr, r2
        add r7, r7, r6
        ldr r0, [sp, #8]
        ldmdb r5, {r6, fp, ip}
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        add r7, r7, r8
        add r9, r9, sl
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #8]
        add r9, r9, r9, lsr #16
        smlad r2, r7, ip, fp
        smlad r1, r7, r6, fp
        smlabt r2, r9, lr, r2
        smlabb r6, r9, ip, r1
        ldrd r0, [sp]
        ldm r5, {fp, ip}
        adds r4, r4, #536870912
        add r1, r1, r3, lsl #1
        teq r3, #0
        ldrne sl, [r3, r1]!
        ldrne r1, [r3, #2]
        usat r2, #8, r2, asr #14
        usat r6, #8, r6, asr #14
        strh r2, [r0, #128]
        strh r6, [r0], #16
        bcc L_14cd50
        subs r4, r4, #1
        addne r2, r5, r4, lsl #2
        ldrne r6, [sp, #8]
        ldrne r2, [r2, #-44]
        popeq {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        cmp r4, #4
        and r7, r2, #255
        add r6, r6, r2, asr #16
        sub r0, r0, r7
        sxtab r7, r6, r2, ror #8
        strd r6, [sp, #8]
        bne L_14cd50
        ldr r3, [sp, #48]
        str r3, [sp, #4]
        ldr sl, [r3, #6]!
        ldr r1, [r3, #2]
        b L_14cd50
        DCD 0xfdfa0284
        DCD 0xfefefe82
        DCD 0xfefa0284
        DCD 0xff0efe7e
        DCD 0xfffa0284
        DCD 0xfefefe82
        DCD 0xfefa0274
        DCD 0xff0efe7e
        DCD 0xfab3fd4d
        DCD 0x00200000
        DCD 0xf94d0800
L_14ceac
        DCD 0x096404c9
L_14ceb0
        DCD 0x00000800
        DCD 0xfeb301d3
        DCD 0x6a3e3a2e
        DCD 0x007e7a6e
        DCD 0x62363226
        DCD 0x2a767266
        DCD 0x4a1e1a0e
        DCD 0x225e5a4e
        DCD 0x42161206
        DCD 0x0a565246
        DCD 0x6a3e3a2e
        DCD 0x007e7a6e
        DCD 0x62363226
        DCD 0x2a767266
        DCD 0x4a1e1a0e
        DCD 0x225e5a4e
        DCD 0x42161206
        DCD 0x0a565246
        ENDP

; 0x0014CEF8 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_CtrRgb8Block8ToYuv422(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR38JpegMpEncoderAsm_CtrRgb8Block8ToYuv422EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR38JpegMpEncoderAsm_CtrRgb8Block8ToYuv422EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr r3, [r0, #776]
        ldr ip, [r0, #884]
        lsl r2, r2, #3
        add r3, r3, r1, lsl #8
        add r3, r3, r1, lsl #7
        add r0, r0, #0
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        mla r3, r2, ip, r3
        adr r5, L_14cff0
        mov r4, #8
        add r6, r0, #512
        ldr sl, [r3]
        ldr r1, [r3, #2]
        ldm r5, {fp, ip, lr}
L_14cf30
        pkhbt r7, sl, sl, lsl #8
        pkhtb r8, r1, r1, asr #8
        pkhbt r9, sl, r1, lsl #8
        uxtb16 r7, r7, ror #24
        uxtb16 r8, r8, ror #24
        uxtb16 r9, r9
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        add r7, r7, r8
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        add r9, r9, r9, lsr #16
        smlad r8, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        adr r1, L_14cff4
        strh r2, [r0], #16
        ldrb r1, [r1, r4, ror #29]
        smlabb r8, r9, ip, r8
        smlabt r7, r9, lr, r7
        ldm r5, {fp, ip}
        adds r4, r4, #536870912
        add r1, r1, r1, lsl #1
        teq r1, #0
        ldrne sl, [r1, r3]!
        ldrne r1, [r1, #2]
        usat r7, #8, r7, asr #13
        usat r8, #8, r8, asr #13
        strh r7, [r6, #128]
        strh r8, [r6], #16
        bcc L_14cf30
        add r2, r5, r4, lsl #1
        subs r4, r4, #1
        ldrsh r6, [r2, #-30]
        addne r0, r0, r6
        addne r6, r0, #512
        bne L_14cf30
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xfefefefc
        DCD 0xff02fefc
        DCD 0xfefefefc
        DCD 0xff02ff0c
        DCD 0xfab3fd4d
        DCD 0x00100000
        DCD 0xf94d0800
L_14cff0
        DCD 0x096404c9
L_14cff4
        DCD 0x00000800
        DCD 0xfeb301d3
        DCD 0x6a3e3a2e
        DCD 0x007e7a6e
        DCD 0x683c382c
        DCD 0x2a7c786c
        DCD 0x62363226
        DCD 0x28767266
        DCD 0x60343024
        DCD 0x22747064
        DCD 0x4a1e1a0e
        DCD 0x205e5a4e
        DCD 0x481c180c
        DCD 0x0a5c584c
        DCD 0x42161206
        DCD 0x08565246
        DCD 0x40141004
        DCD 0x02545044
        ENDP

; 0x0014D03C | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_Rgba8ToYuv444(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Rgba8ToYuv444EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Rgba8ToYuv444EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #876]
        ldr r3, [r0, #776]
        lsl r2, r2, #3
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #5
        add r1, ip, #32
        add r0, r0, #0
        mla r3, r2, r1, r3
        adr r5, L_14d140
        mov r4, #16
        ldm r3!, {r1, sl}
        ldmib r5, {fp, ip, lr}
L_14d06c
        pkhbt r7, r1, r1, lsl #8
        pkhbt r8, sl, sl, lsl #8
        pkhtb r9, sl, r1, asr #16
        uxtb16 r7, r7
        uxtb16 r8, r8
        uxtb16 r9, r9
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        smlad r6, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        smlad r1, r8, ip, fp
        smlad r8, r8, sl, fp
        smlabb r6, r9, ip, r6
        smlabt r7, r9, lr, r7
        smlatb r8, r9, ip, r8
        smlatt r9, r9, lr, r1
        ldm r5, {r2, fp, ip}
        usat r6, #8, r6, asr #12
        usat r7, #8, r7, asr #12
        usat r8, #8, r8, asr #12
        usat r9, #8, r9, asr #12
        adds r4, r4, #1073741824
        ldmcc r3!, {r1, sl}
        strh r6, [r2, r0]!
        strh r7, [r2, #128]
        strh r8, [r2, #16]
        strh r9, [r2, #144]
        pld [r3, #32]
        bcc L_14d06c
        ldr r1, [sp, #32]
        sub r2, r4, #30
        subs r4, r4, #2
        ldrshne r6, [r5, r2]
        ldrne r1, [r3, r1]!
        ldrne sl, [r3, #4]
        addne r3, r3, #8
        addne r0, r0, r6
        bne L_14d06c
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xff7eff7c
        DCD 0xff82ff7c
        DCD 0xff7eff7c
        DCD 0xff82ff8c
        DCD 0xfab3fd4d
        DCD 0x00080000
        DCD 0xf94d0800
L_14d140
        DCD 0x000001e0
        DCD 0x096404c9
        DCD 0x00000800
        DCD 0xfeb301d3
        ENDP

; 0x0014D150 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_Rgba8ToYuv420(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Rgba8ToYuv420EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Rgba8ToYuv420EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #876]
        ldr r3, [r0, #776]
        lsl r2, r2, #4
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #6
        add r1, ip, #32
        adr r5, L_14d2d4
        mla r3, r2, r1, r3
        add r2, r0, #0
        mov r4, #32
        add r8, r3, r1
        add r6, r2, #2
        ldm r8, {r8, sl}
        ldm r5, {fp, ip, lr}
        add r0, r2, #512
        push {r0, r1, r2, r6}
L_14d190
        str r0, [sp]
        pld [r3]
        pkhbt r7, r8, r8, lsl #8
        pkhtb r9, sl, r8, asr #16
        pkhbt r8, sl, sl, lsl #8
        uxtb16 r7, r7
        uxtb16 r8, r8
        uxtb16 r9, r9
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        ldr r0, [sp, #12]
        add r7, r7, r8
        ldm r3!, {r8, sl}
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #12]
        pkhbt r6, r8, r8, lsl #8
        pkhtb r0, sl, r8, asr #16
        pkhbt r8, sl, sl, lsl #8
        uxtb16 r6, r6
        uxtb16 r8, r8
        uxtb16 sl, r0
        smlad r1, r6, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, sl, lr, r1
        smlatb r2, sl, lr, r2
        add r7, r7, r6
        ldr r0, [sp, #8]
        ldmdb r5, {r6, fp, ip}
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        add r7, r7, r8
        add r9, r9, sl
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #8]
        add r9, r9, r9, lsr #16
        smlad r2, r7, ip, fp
        smlad r1, r7, r6, fp
        smlabt r2, r9, lr, r2
        smlabb r6, r9, ip, r1
        ldrd r0, [sp]
        ldm r5, {fp, ip}
        adds r4, r4, #536870912
        addcc r8, r3, r1
        usat r2, #8, r2, asr #14
        ldmcc r8, {r8, sl}
        usat r6, #8, r6, asr #14
        strh r2, [r0, #128]
        strh r6, [r0], #16
        bcc L_14d190
        ldr r6, [sp, #48]
        subs r4, r4, #4
        popeq {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        sub r2, r4, #44
        add r3, r3, r6, lsl #1
        ldr r2, [r5, r2]
        add r8, r3, r1
        ldr r6, [sp, #8]
        ldm r8, {r8, sl}
        and r7, r2, #255
        add r6, r6, r2, asr #16
        sub r0, r0, r7
        sxtab r7, r6, r2, ror #8
        strd r6, [sp, #8]
        b L_14d190
        DCD 0xfdfa0284
        DCD 0xfefefe82
        DCD 0xfefa0284
        DCD 0xff0efe7e
        DCD 0xfffa0284
        DCD 0xfefefe82
        DCD 0xfefa0274
        DCD 0xff0efe7e
        DCD 0xfab3fd4d
        DCD 0x00200000
        DCD 0xf94d0800
L_14d2d4
        DCD 0x096404c9
        DCD 0x00000800
        DCD 0xfeb301d3
        ENDP

; 0x0014D2E0 (name is ours, after the converter table)
; void nn::jpeg::CTR::JpegMpEncoderAsm_Rgba8ToYuv422(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Rgba8ToYuv422EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Rgba8ToYuv422EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #880]
        ldr r3, [r0, #776]
        lsl r2, r2, #3
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #6
        add r1, ip, #64
        add r0, r0, #0
        mla r3, r2, r1, r3
        adr r5, L_14d3d4
        mov r4, #16
        add r6, r0, #512
        ldm r3!, {r1, sl}
        ldmib r5, {fp, ip, lr}
L_14d314
        pkhbt r7, r1, r1, lsl #8
        pkhbt r8, sl, sl, lsl #8
        pkhtb r9, sl, r1, asr #16
        uxtb16 r7, r7
        uxtb16 r8, r8
        uxtb16 r9, r9
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        add r7, r7, r8
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        add r9, r9, r9, lsr #16
        smlad r8, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        smlabb r8, r9, ip, r8
        smlabt r7, r9, lr, r7
        ldm r5, {r2, fp, ip}
        adds r4, r4, #536870912
        ldmcc r3!, {r1, sl}
        usat r7, #8, r7, asr #13
        usat r8, #8, r8, asr #13
        strh r7, [r6, #128]
        strh r8, [r6], #16
        pld [r3, #32]
        bcc L_14d314
        ldr r1, [sp, #32]
        ldrsh r6, [r2, r4]
        subs r4, r4, #2
        ldrne r1, [r3, r1]!
        ldrne sl, [r3, #4]
        addne r3, r3, #8
        addne r0, r0, r6
        addne r6, r0, #512
        bne L_14d314
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xfefc0000
        DCD 0xfefcfefe
        DCD 0xfefcff02
        DCD 0xff0cfefe
        DCD 0x0000ff02
        DCD 0xfab3fd4d
        DCD 0x00100000
        DCD 0xf94d0800
L_14d3d4
        DCD 0x0014d3b4
        DCD 0x096404c9
        DCD 0x00000800
        DCD 0xfeb301d3
        ENDP

; 0x0014D3E4 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_CtrRgba8Block8ToYuv444(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR39JpegMpEncoderAsm_CtrRgba8Block8ToYuv444EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR39JpegMpEncoderAsm_CtrRgba8Block8ToYuv444EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr r3, [r0, #776]
        ldr ip, [r0, #808]
        lsl r2, r2, #5
        add r3, r3, r1, lsl #8
        add r0, r0, #0
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        mla r3, r2, ip, r3
        adr r5, L_14d4e0
        mov r4, #8
        ldm r3, {r1, sl}
        ldmib r5, {fp, ip, lr}
L_14d410
        pkhtb r7, r1, r1, asr #24
        pkhtb r8, sl, sl, asr #24
        pkhbt r9, r1, sl, lsl #16
        uxtb16 r7, r7
        uxtb16 r8, r8
        uxtb16 r9, r9, ror #8
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        smlad r6, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        smlad r1, r8, ip, fp
        smlad r8, r8, sl, fp
        smlabb r6, r9, ip, r6
        smlabt r7, r9, lr, r7
        smlatb r8, r9, ip, r8
        smlatt r9, r9, lr, r1
        adr r1, L_14d4ec
        ldm r5, {r2, fp, ip}
        usat r6, #8, r6, asr #12
        usat r7, #8, r7, asr #12
        ldrb r1, [r1, r4, ror #30]
        usat r8, #8, r8, asr #12
        usat r9, #8, r9, asr #12
        adds r4, r4, #1073741824
        add sl, r3, r1, lsl #2
        teq r1, #0
        ldmne sl, {r1, sl}
        strh r6, [r2, r0]!
        strh r7, [r2, #128]
        strh r8, [r2, #16]
        strh r9, [r2, #144]
        bcc L_14d410
        add r2, r5, r4, lsl #1
        subs r4, r4, #1
        ldrshne r6, [r2, #-30]
        addne r0, r0, r6
        bne L_14d410
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xff7eff7c
        DCD 0xff82ff7c
        DCD 0xff7eff7c
        DCD 0xff82ff8c
        DCD 0xfab3fd4d
        DCD 0x00080000
        DCD 0xf94d0800
L_14d4e0
        DCD 0x000001e0
        DCD 0x096404c9
        DCD 0x00000800
L_14d4ec
        DCD 0xfeb301d3
        DCD 0x003e3a2e
        DCD 0x2a3c382c
        DCD 0x28363226
        DCD 0x22343024
        DCD 0x201e1a0e
        DCD 0x0a1c180c
        DCD 0x08161206
        DCD 0x02141004
        ENDP

; 0x0014D510 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_CtrRgba8Block8ToYuv420(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR39JpegMpEncoderAsm_CtrRgba8Block8ToYuv420EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR39JpegMpEncoderAsm_CtrRgba8Block8ToYuv420EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr r3, [r0, #776]
        ldr ip, [r0, #808]
        lsl r2, r2, #6
        add r3, r3, r1, lsl #9
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        mla r3, r2, ip, r3
        mov r4, #8
        adr r5, L_14d6b0
        add ip, r3, ip, lsl #5
        str ip, [sp, #32]
        add r2, r0, #0
        ldr r7, [r3, #8]!
        ldr sl, [r3, #4]
        ldm r5, {fp, ip, lr}
        sub r1, r3, #8
        add r6, r2, #2
        push {r0, r1, r2, r6}
        add r0, r2, #512
        mov r1, r7
L_14d55c
        str r0, [sp]
        pkhtb r7, r1, r1, asr #24
        pkhtb r8, sl, sl, asr #24
        pkhbt r9, r1, sl, lsl #16
        uxtb16 r7, r7
        uxtb16 r8, r8
        uxtb16 r9, r9, ror #8
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        ldr r0, [sp, #12]
        ldmdb r3, {r6, sl}
        adr r3, L_14d6b4
        add r7, r7, r8
        ldrb r3, [r3, r4, ror #29]
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #12]
        pkhtb r2, r6, r6, asr #24
        pkhtb r8, sl, sl, asr #24
        pkhbt sl, r6, sl, lsl #16
        uxtb16 r6, r2
        uxtb16 r8, r8
        uxtb16 sl, sl, ror #8
        smlad r1, r6, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, sl, lr, r1
        smlatb r2, sl, lr, r2
        add r7, r7, r6
        ldr r0, [sp, #8]
        ldmdb r5, {r6, fp, ip}
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        add r7, r7, r8
        add r9, r9, sl
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #8]
        add r9, r9, r9, lsr #16
        smlad r2, r7, ip, fp
        smlad r1, r7, r6, fp
        smlabt r2, r9, lr, r2
        smlabb r6, r9, ip, r1
        ldrd r0, [sp]
        ldm r5, {fp, ip}
        adds r4, r4, #536870912
        add r3, r1, r3, lsl #2
        teq r3, r1
        ldmne r3, {r1, sl}
        usat r2, #8, r2, asr #14
        usat r6, #8, r6, asr #14
        strh r2, [r0, #128]
        strh r6, [r0], #16
        bcc L_14d55c
        subs r4, r4, #1
        addne r2, r5, r4, lsl #2
        ldrne r6, [sp, #8]
        ldrne r2, [r2, #-44]
        popeq {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        cmp r4, #4
        and r7, r2, #255
        add r6, r6, r2, asr #16
        sub r0, r0, r7
        sxtab r7, r6, r2, ror #8
        strd r6, [sp, #8]
        bne L_14d55c
        ldr r1, [sp, #48]
        add r3, r1, #8
        str r1, [sp, #4]
        ldm r3, {r1, sl}
        b L_14d55c
        DCD 0xfdfa0284
        DCD 0xfefefe82
        DCD 0xfefa0284
        DCD 0xff0efe7e
        DCD 0xfffa0284
        DCD 0xfefefe82
        DCD 0xfefa0274
        DCD 0xff0efe7e
        DCD 0xfab3fd4d
        DCD 0x00200000
        DCD 0xf94d0800
L_14d6b0
        DCD 0x096404c9
L_14d6b4
        DCD 0x00000800
        DCD 0xfeb301d3
        DCD 0x6a3e3a2e
        DCD 0x007e7a6e
        DCD 0x62363226
        DCD 0x2a767266
        DCD 0x4a1e1a0e
        DCD 0x225e5a4e
        DCD 0x42161206
        DCD 0x0a565246
        DCD 0x6a3e3a2e
        DCD 0x007e7a6e
        DCD 0x62363226
        DCD 0x2a767266
        DCD 0x4a1e1a0e
        DCD 0x225e5a4e
        DCD 0x42161206
        DCD 0x0a565246
        ENDP

; 0x0014D6FC | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_CtrRgba8Block8ToYuv422(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR39JpegMpEncoderAsm_CtrRgba8Block8ToYuv422EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR39JpegMpEncoderAsm_CtrRgba8Block8ToYuv422EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr r3, [r0, #776]
        ldr ip, [r0, #808]
        lsl r2, r2, #5
        add r3, r3, r1, lsl #9
        add r0, r0, #0
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        mla r3, r2, ip, r3
        adr r5, L_14d7e8
        mov r4, #8
        add r6, r0, #512
        ldm r3, {r1, sl}
        ldm r5, {fp, ip, lr}
L_14d72c
        pkhtb r7, r1, r1, asr #24
        pkhtb r8, sl, sl, asr #24
        pkhbt r9, r1, sl, lsl #16
        uxtb16 r7, r7
        uxtb16 r8, r8
        uxtb16 r9, r9, ror #8
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        add r7, r7, r8
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        add r9, r9, r9, lsr #16
        smlad r8, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        adr r1, L_14d7ec
        strh r2, [r0], #16
        ldrb r1, [r1, r4, ror #29]
        smlabb r8, r9, ip, r8
        smlabt r7, r9, lr, r7
        ldm r5, {fp, ip}
        adds r4, r4, #536870912
        add r1, r3, r1, lsl #2
        teq r1, r3
        ldmne r1, {r1, sl}
        usat r7, #8, r7, asr #13
        usat r8, #8, r8, asr #13
        strh r7, [r6, #128]
        strh r8, [r6], #16
        bcc L_14d72c
        add r2, r5, r4, lsl #1
        subs r4, r4, #1
        ldrsh r6, [r2, #-30]
        addne r0, r0, r6
        addne r6, r0, #512
        bne L_14d72c
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xfefefefc
        DCD 0xff02fefc
        DCD 0xfefefefc
        DCD 0xff02ff0c
        DCD 0xfab3fd4d
        DCD 0x00100000
        DCD 0xf94d0800
L_14d7e8
        DCD 0x096404c9
L_14d7ec
        DCD 0x00000800
        DCD 0xfeb301d3
        DCD 0x6a3e3a2e
        DCD 0x007e7a6e
        DCD 0x683c382c
        DCD 0x2a7c786c
        DCD 0x62363226
        DCD 0x28767266
        DCD 0x60343024
        DCD 0x22747064
        DCD 0x4a1e1a0e
        DCD 0x205e5a4e
        DCD 0x481c180c
        DCD 0x0a5c584c
        DCD 0x42161206
        DCD 0x08565246
        DCD 0x40141004
        DCD 0x02545044
        ENDP

; 0x0014D834 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_Bgr8ToYuv444(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR29JpegMpEncoderAsm_Bgr8ToYuv444EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR29JpegMpEncoderAsm_Bgr8ToYuv444EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #868]
        ldr r3, [r0, #776]
        lsl r2, r2, #3
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #4
        add r3, r3, r1, lsl #3
        add r1, ip, #24
        add r0, r0, #0
        mla r3, r2, r1, r3
        adr r5, L_14d944
        mov r4, #16
        ldr r1, [r3], #2
        ldr sl, [r3], #4
        ldmib r5, {fp, ip, lr}
L_14d86c
        pkhbt r7, r1, r1, lsl #8
        pkhtb r8, sl, sl, asr #8
        pkhbt r9, r1, sl, lsl #8
        uxtb16 r7, r7, ror #24
        uxtb16 r8, r8, ror #24
        uxtb16 r9, r9
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        smlad r6, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        smlad r1, r8, ip, fp
        smlad r8, r8, sl, fp
        smlabb r6, r9, ip, r6
        smlabt r7, r9, lr, r7
        smlatb r8, r9, ip, r8
        smlatt r9, r9, lr, r1
        ldm r5, {r2, fp, ip}
        usat r6, #8, r6, asr #12
        usat r7, #8, r7, asr #12
        usat r8, #8, r8, asr #12
        usat r9, #8, r9, asr #12
        adds r4, r4, #1073741824
        ldrcc r1, [r3], #2
        ldrcc sl, [r3], #4
        strh r6, [r2, r0]!
        strh r7, [r2, #128]
        strh r8, [r2, #16]
        strh r9, [r2, #144]
        pld [r3, #32]
        bcc L_14d86c
        ldr r1, [sp, #32]
        sub r2, r4, #30
        subs r4, r4, #2
        ldrshne r6, [r5, r2]
        ldrne r1, [r3, r1]!
        ldrne sl, [r3, #2]
        addne r3, r3, #6
        addne r0, r0, r6
        bne L_14d86c
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xff7eff7c
        DCD 0xff82ff7c
        DCD 0xff7eff7c
        DCD 0xff82ff8c
        DCD 0xfab3fd4d
        DCD 0x00080000
        DCD 0xf94d0800
L_14d944
        DCD 0x000001e0
        DCD 0x096404c9
        DCD 0x00000800
        DCD 0xfeb301d3
        ENDP

; 0x0014D954 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_Bgr8ToYuv420(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR29JpegMpEncoderAsm_Bgr8ToYuv420EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR29JpegMpEncoderAsm_Bgr8ToYuv420EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #868]
        ldr r3, [r0, #776]
        lsl r2, r2, #4
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #5
        add r3, r3, r1, lsl #4
        add r1, ip, #24
        adr r5, L_14dae4
        mla r3, r2, r1, r3
        add r2, r0, #0
        mov r4, #32
        add r8, r3, r1
        add r6, r2, #2
        ldr sl, [r8]
        ldr r8, [r8, #2]
        ldm r5, {fp, ip, lr}
        add r0, r2, #512
        push {r0, r1, r2, r6}
L_14d99c
        str r0, [sp]
        pld [r3]
        pkhbt r7, sl, sl, lsl #8
        pkhbt r9, sl, r8, lsl #8
        pkhtb r8, r8, r8, asr #8
        uxtb16 r7, r7, ror #24
        uxtb16 r8, r8, ror #24
        uxtb16 r9, r9
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        ldr r0, [sp, #12]
        ldr sl, [r3], #2
        add r7, r7, r8
        ldr r8, [r3], #4
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #12]
        pkhbt r6, sl, sl, lsl #8
        pkhbt sl, sl, r8, lsl #8
        pkhtb r8, r8, r8, asr #8
        uxtb16 r6, r6, ror #24
        uxtb16 r8, r8, ror #24
        uxtb16 sl, sl
        smlad r1, r6, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, sl, lr, r1
        smlatb r2, sl, lr, r2
        add r7, r7, r6
        ldr r0, [sp, #8]
        ldmdb r5, {r6, fp, ip}
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        add r7, r7, r8
        add r9, r9, sl
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #8]
        add r9, r9, r9, lsr #16
        smlad r2, r7, ip, fp
        smlad r1, r7, r6, fp
        smlabt r2, r9, lr, r2
        smlabb r6, r9, ip, r1
        ldrd r0, [sp]
        ldm r5, {fp, ip}
        adds r4, r4, #536870912
        usat r2, #8, r2, asr #14
        ldrcc sl, [r1, r3]!
        usat r6, #8, r6, asr #14
        ldrcc r8, [r1, #2]
        strh r2, [r0, #128]
        strh r6, [r0], #16
        bcc L_14d99c
        ldr r6, [sp, #48]
        subs r4, r4, #4
        popeq {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        sub r2, r4, #44
        add r3, r3, r6, lsl #1
        ldr r2, [r5, r2]
        ldr r6, [sp, #8]
        ldr sl, [r1, r3]!
        and r7, r2, #255
        ldr r8, [r1, #2]
        add r6, r6, r2, asr #16
        sub r0, r0, r7
        sxtab r7, r6, r2, ror #8
        strd r6, [sp, #8]
        b L_14d99c
        DCD 0xfdfa0284
        DCD 0xfefefe82
        DCD 0xfefa0284
        DCD 0xff0efe7e
        DCD 0xfffa0284
        DCD 0xfefefe82
        DCD 0xfefa0274
        DCD 0xff0efe7e
        DCD 0xfab3fd4d
        DCD 0x00200000
        DCD 0xf94d0800
L_14dae4
        DCD 0x096404c9
        DCD 0x00000800
        DCD 0xfeb301d3
        ENDP

; 0x0014DAF0 (name is ours, after the converter table)
; void nn::jpeg::CTR::JpegMpEncoderAsm_Bgr8ToYuv422(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR29JpegMpEncoderAsm_Bgr8ToYuv422EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR29JpegMpEncoderAsm_Bgr8ToYuv422EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #872]
        ldr r3, [r0, #776]
        lsl r2, r2, #3
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #5
        add r3, r3, r1, lsl #4
        add r1, ip, #48
        add r0, r0, #0
        mla r3, r2, r1, r3
        adr r5, L_14dbf0
        mov r4, #16
        add r6, r0, #512
        ldr r1, [r3], #2
        ldr sl, [r3], #4
        ldmib r5, {fp, ip, lr}
L_14db2c
        pkhbt r7, r1, r1, lsl #8
        pkhtb r8, sl, sl, asr #8
        pkhbt r9, r1, sl, lsl #8
        uxtb16 r7, r7, ror #24
        uxtb16 r8, r8, ror #24
        uxtb16 r9, r9
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        add r7, r7, r8
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        add r9, r9, r9, lsr #16
        smlad r8, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        smlabb r8, r9, ip, r8
        smlabt r7, r9, lr, r7
        ldm r5, {r2, fp, ip}
        adds r4, r4, #536870912
        ldrcc r1, [r3], #2
        ldrcc sl, [r3], #4
        usat r7, #8, r7, asr #13
        usat r8, #8, r8, asr #13
        strh r7, [r6, #128]
        strh r8, [r6], #16
        pld [r3, #32]
        bcc L_14db2c
        ldr r1, [sp, #32]
        ldrsh r6, [r2, r4]
        subs r4, r4, #2
        ldrne r1, [r3, r1]!
        ldrne sl, [r3, #2]
        addne r3, r3, #6
        addne r0, r0, r6
        addne r6, r0, #512
        bne L_14db2c
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xfefc0000
        DCD 0xfefcfefe
        DCD 0xfefcff02
        DCD 0xff0cfefe
        DCD 0x0000ff02
        DCD 0xfab3fd4d
        DCD 0x00100000
        DCD 0xf94d0800
L_14dbf0
        DCD 0x0014dbd0
        DCD 0x096404c9
        DCD 0x00000800
        DCD 0xfeb301d3
        ENDP

; 0x0014DC00 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_Abgr8ToYuv444(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Abgr8ToYuv444EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Abgr8ToYuv444EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #876]
        ldr r3, [r0, #776]
        lsl r2, r2, #3
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #5
        add r1, ip, #32
        add r0, r0, #0
        mla r3, r2, r1, r3
        adr r5, L_14dd04
        mov r4, #16
        ldm r3!, {r1, sl}
        ldmib r5, {fp, ip, lr}
L_14dc30
        pkhtb r7, r1, r1, asr #24
        pkhtb r8, sl, sl, asr #24
        pkhbt r9, r1, sl, lsl #16
        uxtb16 r7, r7
        uxtb16 r8, r8
        uxtb16 r9, r9, ror #8
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        smlad r6, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        smlad r1, r8, ip, fp
        smlad r8, r8, sl, fp
        smlabb r6, r9, ip, r6
        smlabt r7, r9, lr, r7
        smlatb r8, r9, ip, r8
        smlatt r9, r9, lr, r1
        ldm r5, {r2, fp, ip}
        usat r6, #8, r6, asr #12
        usat r7, #8, r7, asr #12
        usat r8, #8, r8, asr #12
        usat r9, #8, r9, asr #12
        adds r4, r4, #1073741824
        ldmcc r3!, {r1, sl}
        strh r6, [r2, r0]!
        strh r7, [r2, #128]
        strh r8, [r2, #16]
        strh r9, [r2, #144]
        pld [r3, #32]
        bcc L_14dc30
        ldr r1, [sp, #32]
        sub r2, r4, #30
        subs r4, r4, #2
        ldrshne r6, [r5, r2]
        ldrne r1, [r3, r1]!
        ldrne sl, [r3, #4]
        addne r3, r3, #8
        addne r0, r0, r6
        bne L_14dc30
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xff7eff7c
        DCD 0xff82ff7c
        DCD 0xff7eff7c
        DCD 0xff82ff8c
        DCD 0xfab3fd4d
        DCD 0x00080000
        DCD 0xf94d0800
L_14dd04
        DCD 0x000001e0
        DCD 0x096404c9
        DCD 0x00000800
        DCD 0xfeb301d3
        ENDP

; 0x0014DD14 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_Abgr8ToYuv420(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Abgr8ToYuv420EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Abgr8ToYuv420EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #876]
        ldr r3, [r0, #776]
        lsl r2, r2, #4
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #6
        add r1, ip, #32
        adr r5, L_14de98
        mla r3, r2, r1, r3
        add r2, r0, #0
        mov r4, #32
        add r8, r3, r1
        add r6, r2, #2
        ldm r8, {r8, sl}
        ldm r5, {fp, ip, lr}
        add r0, r2, #512
        push {r0, r1, r2, r6}
L_14dd54
        str r0, [sp]
        pld [r3]
        pkhtb r7, r8, r8, asr #24
        pkhtb r1, sl, sl, asr #24
        pkhbt r9, r8, sl, lsl #16
        uxtb16 r7, r7
        uxtb16 r8, r1
        uxtb16 r9, r9, ror #8
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        ldr r0, [sp, #12]
        add r7, r7, r8
        ldm r3!, {r8, sl}
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #12]
        pkhtb r6, r8, r8, asr #24
        pkhtb r2, sl, sl, asr #24
        pkhbt sl, r8, sl, lsl #16
        uxtb16 r6, r6
        uxtb16 r8, r2
        uxtb16 sl, sl, ror #8
        smlad r1, r6, fp, ip
        smlad r2, r8, fp, ip
        smlabb r1, sl, lr, r1
        smlatb r2, sl, lr, r2
        add r7, r7, r6
        ldr r0, [sp, #8]
        ldmdb r5, {r6, fp, ip}
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        add r7, r7, r8
        add r9, r9, sl
        strh r1, [r0], #16
        strh r2, [r0], #16
        str r0, [sp, #8]
        add r9, r9, r9, lsr #16
        smlad r2, r7, ip, fp
        smlad r1, r7, r6, fp
        smlabt r2, r9, lr, r2
        smlabb r6, r9, ip, r1
        ldrd r0, [sp]
        ldm r5, {fp, ip}
        adds r4, r4, #536870912
        addcc r8, r3, r1
        usat r2, #8, r2, asr #14
        ldmcc r8, {r8, sl}
        usat r6, #8, r6, asr #14
        strh r2, [r0, #128]
        strh r6, [r0], #16
        bcc L_14dd54
        ldr r6, [sp, #48]
        subs r4, r4, #4
        popeq {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        sub r2, r4, #44
        add r3, r3, r6, lsl #1
        ldr r2, [r5, r2]
        add r8, r3, r1
        ldr r6, [sp, #8]
        ldm r8, {r8, sl}
        and r7, r2, #255
        add r6, r6, r2, asr #16
        sub r0, r0, r7
        sxtab r7, r6, r2, ror #8
        strd r6, [sp, #8]
        b L_14dd54
        DCD 0xfdfa0284
        DCD 0xfefefe82
        DCD 0xfefa0284
        DCD 0xff0efe7e
        DCD 0xfffa0284
        DCD 0xfefefe82
        DCD 0xfefa0274
        DCD 0xff0efe7e
        DCD 0xfab3fd4d
        DCD 0x00200000
        DCD 0xf94d0800
L_14de98
        DCD 0x096404c9
        DCD 0x00000800
        DCD 0xfeb301d3
        ENDP

; 0x0014DEA4 (name is ours, after the converter table)
; void nn::jpeg::CTR::JpegMpEncoderAsm_Abgr8ToYuv422(nn::jpeg::CTR::JpegMpEncoderContext*, unsigned, unsigned)
        EXPORT  |_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Abgr8ToYuv422EPNS1_20JpegMpEncoderContextEjj|
|_ZN2nn4jpeg3CTR30JpegMpEncoderAsm_Abgr8ToYuv422EPNS1_20JpegMpEncoderContextEjj| PROC
        ldr ip, [r0, #880]
        ldr r3, [r0, #776]
        lsl r2, r2, #3
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        add r3, r3, r1, lsl #6
        add r1, ip, #64
        add r0, r0, #0
        mla r3, r2, r1, r3
        adr r5, L_14df98
        mov r4, #16
        add r6, r0, #512
        ldm r3!, {r1, sl}
        ldmib r5, {fp, ip, lr}
L_14ded8
        pkhtb r7, r1, r1, asr #24
        pkhtb r8, sl, sl, asr #24
        pkhbt r9, r1, sl, lsl #16
        uxtb16 r7, r7
        uxtb16 r8, r8
        uxtb16 r9, r9, ror #8
        smlad r1, r7, fp, ip
        smlad r2, r8, fp, ip
        ldmdb r5, {sl, fp, ip}
        add r7, r7, r8
        smlabb r1, r9, lr, r1
        smlatb r2, r9, lr, r2
        add r9, r9, r9, lsr #16
        smlad r8, r7, sl, fp
        smlad r7, r7, ip, fp
        usat r1, #8, r1, asr #12
        usat r2, #8, r2, asr #12
        strh r1, [r0], #16
        strh r2, [r0], #16
        smlabb r8, r9, ip, r8
        smlabt r7, r9, lr, r7
        ldm r5, {r2, fp, ip}
        adds r4, r4, #536870912
        ldmcc r3!, {r1, sl}
        usat r7, #8, r7, asr #13
        usat r8, #8, r8, asr #13
        strh r7, [r6, #128]
        strh r8, [r6], #16
        pld [r3, #32]
        bcc L_14ded8
        ldr r1, [sp, #32]
        ldrsh r6, [r2, r4]
        subs r4, r4, #2
        ldrne r1, [r3, r1]!
        ldrne sl, [r3, #4]
        addne r3, r3, #8
        addne r0, r0, r6
        addne r6, r0, #512
        bne L_14ded8
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
        DCD 0xfefc0000
        DCD 0xfefcfefe
        DCD 0xfefcff02
        DCD 0xff0cfefe
        DCD 0x0000ff02
        DCD 0xfab3fd4d
        DCD 0x00100000
        DCD 0xf94d0800
L_14df98
        DCD 0x0014df78
        DCD 0x096404c9
        DCD 0x00000800
        DCD 0xfeb301d3
        ENDP

; 0x0014DFA8 | nintendogs:bytes [tier B]
; void nn::jpeg::CTR::JpegMpEncoderAsm_ForwardDct(short*, const short*, short*)
        EXPORT  |_ZN2nn4jpeg3CTR27JpegMpEncoderAsm_ForwardDctEPsPKsS2_|
|_ZN2nn4jpeg3CTR27JpegMpEncoderAsm_ForwardDctEPsPKsS2_| PROC
        push {r4, r5, r6, r7, r8, r9, sl, fp, ip, lr}
        sub sp, sp, #256
        add r3, r0, #128
        adr r4, L_14e180
        push {r1, r2}
        adr r2, L_14e198
        add r1, sp, #8
        ldmdb r2, {r5, fp}
L_14dfc8
        ldm r0!, {r6, r7, r8, r9}
        mov ip, #16777216
        orr ip, ip, #256
        sadd16 sl, r6, r7
        ssub16 r7, r6, r7
        sadd16 lr, r9, r8
        ssub16 r8, r9, r8
        ssub16 r6, sl, lr
        sadd16 sl, sl, lr
        add lr, r6, r6, lsl #16
        smlad r9, sl, ip, r5
        smusd sl, sl, ip
        smuad ip, lr, fp
        smusd lr, lr, fp
        sadd16 r6, r8, r7
        add r8, r7, r7, lsl #16
        stmia r1!, {r9, sl, ip, lr}
        pkhbt r7, r7, r6
        add r6, r6, r6, asr #16
        ldm r2, {r9, sl, ip, lr}
        pkhbt r8, r6, r8
        smuad r6, r7, fp
        smusd r7, r7, fp
        smlad r9, r8, r9, r6
        smlad sl, r8, sl, r7
        smlad ip, r8, ip, r7
        smlad lr, r8, lr, r6
        ldrb r8, [r4], #1
        cmp r0, r3
        stm r1, {r9, sl, ip, lr}
        add r1, sp, r8
        bcc L_14dfc8
L_14e048
        ldr r6, [r1]
        ldr r7, [r1, #32]
        ldr r8, [r1, #64]
        ldr r9, [r1, #96]
        ldr sl, [r1, #128]
        ldr fp, [r1, #160]
        ldr ip, [r1, #192]
        ldr lr, [r1, #224]
        adr r2, L_14e1b0
        mov r3, #32768
        add r5, r6, r7
        sub r6, r6, r7
        add r7, r8, r9
        sub r8, r8, r9
        add r9, sl, fp
        sub sl, sl, fp
        add fp, ip, lr
        sub ip, ip, lr
        add lr, r5, fp
        sub fp, r5, fp
        sub r5, r7, r9
        add r7, r7, r9
        add r9, r5, fp
        add r5, lr, #128
        add lr, r5, r7
        sub r7, r5, r7
        asr lr, lr, #8
        pkhbt lr, lr, r7, lsl #8
        ldmdb r2, {r0, r1}
        add ip, ip, r6
        add sl, sl, r8
        add r8, r8, r6
        add ip, ip, sl
        mla r7, r0, r9, r3
        mla r9, r1, r9, r3
        mla r5, r0, sl, r3
        mla sl, r1, sl, r3
        ldm r2, {r0, r1, r2, r3}
        add r7, r7, fp, lsl #8
        add r9, r9, fp, lsl #8
        add fp, r5, r6, lsl #8
        add sl, sl, r6, lsl #8
        mul r6, r0, ip
        mul ip, r1, ip
        ldrd r0, [sp]
        mla r6, r2, r8, r6
        mla r8, r3, r8, ip
        ldm r0!, {r2, r3}
        mov r5, #2048
        add ip, fp, r6
        sub r6, fp, r6
        add fp, sl, r8
        sub r8, sl, r8
        smlatb r7, r7, r3, r5
        smlatt fp, fp, r3, r5
        smlabb sl, lr, r2, r5
        smlatt ip, ip, r2, r5
        ldm r0!, {r2, r3}
        asr r7, r7, #12
        asr sl, sl, #12
        pkhbt r7, r7, fp, lsl #4
        smlatb lr, lr, r2, r5
        smlatt r8, r8, r2, r5
        smlatb r9, r9, r3, r5
        smlatt r5, r6, r3, r5
        pkhbt r6, sl, ip, lsl #4
        ldrb sl, [r4], #1
        asr lr, lr, #12
        pkhbt r8, lr, r8, lsl #4
        asr r9, r9, #12
        pkhbt r9, r9, r5, lsl #4
        stmia r1!, {r6, r7, r8, r9}
        cmp sl, #255
        strd r0, [sp]
        add r1, sp, sl
        bne L_14e048
        add sp, sp, #264
        pop {r4, r5, r6, r7, r8, r9, sl, fp, ip, pc}
L_14e180
        DCD 0xe8c88848
        DCD 0x082868a8
        DCD 0x0c201018
        DCD 0xff24141c
        DCD 0xfffc0000
        DCD 0x00b50100
L_14e198
        DCD 0x008b0062
        DCD 0xfeb200ed
        DCD 0x014eff13
        DCD 0xff75ff9e
        DCD 0x000000b5
        DCD 0xffffff4b
L_14e1b0
        DCD 0x00000062
        DCD 0xffffff13
        DCD 0x0000008b
        DCD 0x0000014e
        ENDP

        END

; The string functions of the ARM C library: hand-written assembly for ARMv6 in the original (aligned strings by
; words, uqsub8 or the "(x - 0x01010101) & ~x & 0x80808080" test to find the terminating zero), so the bodies are
; copied from ACNL USA 1.5 (orig/0004000000086300/code.elf) for armasm (see clib_MemoryAsm.s).

        ARM
        PRESERVE8

        IMPORT  |__rt_memclr|
        IMPORT  |__rt_memmove|
        IMPORT  |memcpy|

        AREA    |.text.strncmp|, CODE, READONLY, ALIGN=2

; (aligned strings by words: uqsub8 finds the terminating zero)
; 0x00150F90 | nintendogs:callgraph [tier A]
; int strncmp(const char* a, const char* b, size_t size)
        EXPORT  |strncmp|
|strncmp| PROC
        orr r3, r0, r1
        push {r4, lr}
        tst r3, #3
        ldreq r4, [pc, #216]
        bne L_151028
L_150fa4
        cmp r2, #4
        bcc L_151028
        ldr r3, [r0], #4
        ldr ip, [r1], #4
        sub r2, r2, #4
        uqsub8 lr, r4, r3
        cmp lr, #0
        beq L_151008
        and r0, r3, #255
        and r1, ip, #255
        sub r0, r0, r1
        orrs r1, r0, lr, lsl #24
        popne {r4, pc}
        uxth r0, r3
        uxth r1, ip
        sub r0, r0, r1
        orrs r1, r0, lr, lsl #16
        popne {r4, pc}
        bic r0, r3, #-16777216
        bic r1, ip, #-16777216
        sub r0, r0, r1
        orrs r1, r0, lr, lsl #8
        lsreq r0, r3, #24
        subeq r0, r0, ip, lsr #24
        pop {r4, pc}
L_151008
        cmp r3, ip
        beq L_150fa4
        rev r0, r3
        rev r1, ip
        cmp r0, r1
        mvnls r0, #0
        movhi r0, #1
        pop {r4, pc}
L_151028
        cmp r2, #0
        moveq r0, #0
        popeq {r4, pc}
L_151034
        ldrb r3, [r0], #1
        ldrb ip, [r1], #1
        cmp r3, #0
        beq L_151074
        cmp r3, ip
        bne L_151074
        subs r2, r2, #1
        beq L_151074
        ldrb r3, [r0], #1
        ldrb ip, [r1], #1
        cmp r3, #0
        beq L_151074
        cmp r3, ip
        bne L_151074
        subs r2, r2, #1
        bne L_151034
L_151074
        sub r0, r3, ip
        pop {r4, pc}
        DCD 0x01010101
        ENDP

; (returns the length of source)
; 0x00151080 | nintendogs:callgraph [tier A]
; size_t strlcpy(char* destination, const char* source, size_t size)
        EXPORT  |strlcpy|
|strlcpy| PROC
        add r2, r2, r0
        ldr ip, [pc, #184]
        sub r3, r2, #1
        orr r2, r0, r1
        push {r4, r5, lr}
        mov lr, r1
        mov r5, #0
        tst r2, #3
        beq L_1510e0
L_1510a4
        cmp r3, r0
        bls L_1510c0
        ldrb r2, [r1]
        cmp r2, #0
        addne r1, r1, #1
        strbne r2, [r0], #1
        bne L_1510a4
L_1510c0
        cmp r0, r3
        strbls r5, [r0]
L_1510c8
        ldrb r0, [r1]
        cmp r0, #0
        addne r1, r1, #1
        bne L_1510c8
L_1510d8
        sub r0, r1, lr
        pop {r4, r5, pc}
L_1510e0
        ldr r2, [r1]
        add r4, r0, #4
        cmp r4, r3
        uqsub8ls r4, ip, r2
        cmpls r4, #0
        addeq r1, r1, #4
        streq r2, [r0], #4
        beq L_1510e0
L_151100
        ldr r4, [r1]
        uqsub8 r4, ip, r4
        cmp r4, #0
        addeq r1, r1, #4
        beq L_151100
L_151114
        ldrb ip, [r1]
        cmp ip, #0
        addne r1, r1, #1
        bne L_151114
L_151124
        cmp r0, r3
        strbeq r5, [r0]
        bcs L_1510d8
        ands ip, r2, #255
        lsrne r2, r2, #8
        strb ip, [r0], #1
        bne L_151124
        b L_1510d8
        DCD 0x01010101
        ENDP

        AREA    |.text.strncpy|, CODE, READONLY, ALIGN=2

; (clears the rest of destination with __rt_memclr)
; 0x00151174 | nintendogs:bytes [tier A]
; char* strncpy(char* destination, const char* source, size_t size)
        EXPORT  |strncpy|
|strncpy| PROC
        tst r0, #3
        push {r4, lr}
        mov r4, r0
        tsteq r1, #3
        bne L_1511b4
        ldr lr, [pc, #76]
L_15118c
        subs r2, r2, #4
        blt L_1511b0
        ldr r3, [r1], #4
        sub ip, r3, lr
        bic ip, ip, r3
        ands ip, ip, lr, lsl #7
        streq r3, [r0], #4
        beq L_15118c
        sub r1, r1, #4
L_1511b0
        add r2, r2, #4
L_1511b4
        subs r2, r2, #1
        blt L_1511d4
        ldrb r3, [r1], #1
        cmp r3, #0
        strb r3, [r0], #1
        bne L_1511b4
        mov r1, r2
        bl __rt_memclr
L_1511d4
        mov r0, r4
        pop {r4, pc}
        DCD 0x01010101
        ENDP

; (__rt_memmove that returns destination)
; 0x001511E0 (name is ours)
; void* memmoveWithResult(void* destination, const void* source, size_t size)
        EXPORT  |memmoveWithResult|
|memmoveWithResult| PROC
        push {r0, lr}
        bl __rt_memmove
        pop {r0, pc}
        ENDP

        AREA    |.text.memcpyWithResultEntry|, CODE, READONLY, ALIGN=2

; (falls into memcpyWithResult; the game calls this entry, the Thumb code the one behind it)
; 0x002F88D8 (name is ours)
; void* memcpyWithResultEntry(void* destination, const void* source, size_t size)
        EXPORT  |memcpyWithResultEntry|
|memcpyWithResultEntry| PROC
        b memcpyWithResult
        ENDP

        AREA    |.text.memcpyWithResult|, CODE, READONLY, ALIGN=2

; (memcpy that returns destination)
; 0x002F88DC (name is ours)
; void* memcpyWithResult(void* destination, const void* source, size_t size)
        EXPORT  |memcpyWithResult|
|memcpyWithResult| PROC
        push {r0, lr}
        bl memcpy
        pop {r0, pc}
        ENDP

        AREA    |.text.strcmp|, CODE, READONLY, ALIGN=2

; 0x002FA8D4 | nintendogs:bytes-fuzzy [tier A]
; int strcmp(const char* a, const char* b)
        EXPORT  |strcmp|
|strcmp| PROC
        tst r0, #3
        tsteq r1, #3
        bne L_2fa95c
        stmfd sp!, {lr}
        ldr lr, [pc, #160]
L_2fa8e8
        ldr r2, [r0], #4
        ldr r3, [r1], #4
        sub ip, r2, lr
        bic ip, ip, r2
        ands ip, ip, lr, lsl #7
        cmpeq r2, r3
        bne L_2fa920
        ldr r2, [r0], #4
        ldr r3, [r1], #4
        sub ip, r2, lr
        bic ip, ip, r2
        ands ip, ip, lr, lsl #7
        cmpeq r2, r3
        beq L_2fa8e8
L_2fa920
        ldmfd sp!, {lr}
        lsl r0, r3, #24
        subs r0, r0, r2, lsl #24
        tsteq ip, #4080
        bne L_2fa954
        lsl r0, r3, #16
        subs r0, r0, r2, lsl #16
        tsteq ip, #65280
        bne L_2fa954
        lsl r0, r3, #8
        subs r0, r0, r2, lsl #8
        tsteq ip, #16711680
        subseq r0, r3, r2
L_2fa954
        rrxne r0, r0
        bx lr
L_2fa95c
        ldrb r2, [r0], #1
        ldrb r3, [r1], #1
        cmp r2, #1
        cmpcs r2, r3
        bne L_2fa984
        ldrb r2, [r0], #1
        ldrb r3, [r1], #1
        cmp r2, #1
        cmpcs r2, r3
        beq L_2fa95c
L_2fa984
        sub r0, r2, r3
        bx lr
        DCD 0x01010101
        ENDP

        AREA    |.text.strlen|, CODE, READONLY, ALIGN=2

; 0x002FA998 | nintendogs:callgraph [tier A]
; size_t strlen(const char* string)
        EXPORT  |strlen|
|strlen| PROC
        add r3, r0, #1
        b L_2fa9b0
L_2fa9a0
        ldrb r1, [r0], #1
        cmp r1, #0
        subeq r0, r0, r3
        bxeq lr
L_2fa9b0
        tst r0, #3
        ldreq r2, [pc, #56]
        bne L_2fa9a0
L_2fa9bc
        ldr r1, [r0], #4
        uqsub8 r1, r2, r1
        cmp r1, #0
        beq L_2fa9bc
        lsls r2, r1, #24
        sub r0, r0, r3
        subne r0, r0, #3
        bxne lr
        lsls r2, r1, #16
        subne r0, r0, #2
        bxne lr
        lsls r1, r1, #8
        subne r0, r0, #1
        bx lr
        DCD 0x01010101
        ENDP

        AREA    |.text.strcpy|, CODE, READONLY, ALIGN=2

; 0x003079A0 | nintendogs:callgraph [tier C]
; char* strcpy(char* destination, const char* source)
        EXPORT  |strcpy|
|strcpy| PROC
        orr r3, r0, r1
        mov r2, r0
        tst r3, #3
        ldreq ip, [pc, #80]
        push {lr}
        bne L_3079e0
L_3079b8
        ldr r3, [r1], #4
        uqsub8 lr, ip, r3
        cmp lr, #0
        streq r3, [r2], #4
        beq L_3079b8
L_3079cc
        ands r1, r3, #255
        lsrne r3, r3, #8
        strb r1, [r2], #1
        bne L_3079cc
        pop {pc}
L_3079e0
        ldrb r3, [r1], #1
        cmp r3, #0
        strb r3, [r2], #1
        popeq {pc}
        ldrb r3, [r1], #1
        cmp r3, #0
        strb r3, [r2], #1
        bne L_3079e0
        pop {pc}
        DCD 0x01010101
        ENDP

        END

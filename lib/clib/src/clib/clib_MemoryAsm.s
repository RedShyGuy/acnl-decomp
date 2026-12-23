; The memory functions of the ARM C library: hand-written assembly in the original (copies and fills by
; words and blocks after aligning the destination), so the bodies are copied from ACNL USA 1.5
; (orig/0004000000086300/code.elf) for armasm. The library consists of pieces that branch into each other:
; pieces that fall through into the next one share an AREA; where the next piece is in its own section, the
; piece ends with a branch to it, which armlink replaced by a nop in the original.

        ARM
        PRESERVE8


        AREA    |.text.__rt_memclr_w|, CODE, READONLY, ALIGN=2

; 0x002F83C4 | nintendogs:callseq-callee [tier A]
; void __rt_memclr_w(void* destination, size_t size)
        EXPORT  |__rt_memclr_w|
|__rt_memclr_w| PROC
        mov r2, #0
        ENDP

; (fills a word-aligned area by words; the fill value is a word with the byte four times)
; 0x002F83C8 (name is ours)
; void _memset_w(void* destination, size_t size, int value)
        EXPORT  |_memset_w|
|_memset_w| PROC
        stmfd sp!, {lr}
        mov r3, r2
        mov ip, r2
        mov lr, r2
        subs r1, r1, #32
L_2f83dc
        stmiacs r0!, {r2, r3, ip, lr}
        stmiacs r0!, {r2, r3, ip, lr}
        subscs r1, r1, #32
        bcs L_2f83dc
        lsls r1, r1, #28
        stmiacs r0!, {r2, r3, ip, lr}
        stmiami r0!, {r2, r3}
        ldmfd sp!, {lr}
        lsls r1, r1, #2
        strcs r2, [r0], #4
        bxeq lr
        strhmi r2, [r0], #2
        tst r1, #1073741824
        strbne r2, [r0], #1
        bx lr
        ENDP

        AREA    |.text.memcpy|, CODE, READONLY, ALIGN=2

; (aligns the destination; an aligned source goes on in __rt_memcpy_w)
; 0x002F85E4 | libgarden [tier A]
; void* memcpy(void* destination, const void* source, size_t size)
        EXPORT  |memcpy|
|memcpy| PROC
        cmp r2, #3
        bls _memcpy_lastbytes
        ands ip, r0, #3
        beq L_2f8618
        ldrb r3, [r1], #1
        cmp ip, #2
        add r2, r2, ip
        ldrbls ip, [r1], #1
        strb r3, [r0], #1
        ldrbcc r3, [r1], #1
        strbls ip, [r0], #1
        sub r2, r2, #4
        strbcc r3, [r0], #1
L_2f8618
        ands r3, r1, #3
        beq __rt_memcpy_w
        subs r2, r2, #8
L_2f8624
        bcc L_2f863c
        ldr r3, [r1], #4
        subs r2, r2, #8
        ldr ip, [r1], #4
        stmia r0!, {r3, ip}
        b L_2f8624
L_2f863c
        adds r2, r2, #4
        ldrpl r3, [r1], #4
        strpl r3, [r0], #4
        b _memcpy_lastbytes
        ENDP

        AREA    |.text._memcpy_lastbytes|, CODE, READONLY, ALIGN=2

; 0x002F864C | nintendogs:bytes [tier B]
; void _memcpy_lastbytes(void* destination, const void* source, size_t size)
        EXPORT  |_memcpy_lastbytes|
|_memcpy_lastbytes| PROC
        lsls r2, r2, #31
        ldrbcs r3, [r1], #1
        ldrbcs ip, [r1], #1
        ldrbmi r2, [r1], #1
        strbcs r3, [r0], #1
        strbcs ip, [r0], #1
        strbmi r2, [r0], #1
        bx lr
        ENDP

        AREA    |.text.__rt_memcpy_w|, CODE, READONLY, ALIGN=2

; 0x002FBC00 | nintendogs:bytes [tier A]
; void __rt_memcpy_w(void* destination, const void* source, size_t size)
        EXPORT  |__rt_memcpy_w|
|__rt_memcpy_w| PROC
        push {r4, r5, r6, r7, r8, r9, sl, lr}
        subs r2, r2, #32
        bcc L_2fbc34
        ldm r1!, {r3, r4, r5, r6}
        pld [r1, #64]
        ldm r1!, {r7, r8, r9, sl}
L_2fbc18
        stmia r0!, {r3, r4, r5, r6}
        subs r2, r2, #32
        stmia r0!, {r7, r8, r9, sl}
        ldmcs r1!, {r3, r4, r5, r6}
        pld [r1, #64]
        ldmcs r1!, {r7, r8, r9, sl}
        bcs L_2fbc18
L_2fbc34
        lsls ip, r2, #28
        ldmcs r1!, {r3, r4, ip, lr}
        stmiacs r0!, {r3, r4, ip, lr}
        ldmmi r1!, {r3, r4}
        stmiami r0!, {r3, r4}
        pop {r4, r5, r6, r7, r8, r9, sl, lr}
        lsls ip, r2, #30
        ldrcs r3, [r1], #4
        strcs r3, [r0], #4
        bxeq lr
        lsls r2, r2, #31
        ldrhcs r3, [r1], #2
        ldrbmi r2, [r1], #1
        strhcs r3, [r0], #2
        strbmi r2, [r0], #1
        bx lr
        ENDP

        AREA    |.text.__rt_memclr|, CODE, READONLY, ALIGN=2

; 0x00301278 | nintendogs:callgraph [tier A]
; void __rt_memclr(void* destination, size_t size)
        EXPORT  |__rt_memclr|
|__rt_memclr| PROC
        mov r2, #0
        ENDP

; (the fill value is a word with the byte four times)
; 0x0030127C | nintendogs:bytes-fuzzy [tier B]
; void _memset(void* destination, size_t size, int value)
        EXPORT  |_memset|
|_memset| PROC
        cmp r1, #4
        bcc L_3012a4
        ands ip, r0, #3
        beq _memset_w
        rsb ip, ip, #4
        cmp ip, #2
        strbne r2, [r0], #1
        sub r1, r1, ip
        strhge r2, [r0], #2
        b _memset_w
L_3012a4
        lsls ip, r1, #31
        strbcs r2, [r0], #1
        strbcs r2, [r0], #1
        strbmi r2, [r0], #1
        bx lr
        ENDP

        AREA    |.text.memsetImpl|, CODE, READONLY, ALIGN=2

; (the body of memset)
; 0x0015114C (name is ours)
; void* memsetImpl(void* destination, int value, size_t size)
        EXPORT  |memsetImpl|
|memsetImpl| PROC
        and r3, r1, #255
        mov r1, r2
        push {r0, lr}
        orr r2, r3, r3, lsl #8
        orr r2, r2, r2, lsl #16
        bl _memset
        pop {r0, pc}
        ENDP

        AREA    |.text.__aeabi_memset|, CODE, READONLY, ALIGN=2

; 0x001401F0 | nintendogs:callgraph [tier A]
; void __aeabi_memset(void* destination, size_t size, int value)
        EXPORT  |__aeabi_memset|
|__aeabi_memset| PROC
        and r3, r2, #255
        orr r2, r3, r3, lsl #8
        orr r2, r2, r2, lsl #16
        b _memset
        ENDP

        AREA    |.text.__rt_memmove|, CODE, READONLY, ALIGN=2

; (copies backwards when the areas overlap)
; 0x0031C4E0 | nintendogs:bytes [tier A]
; void __rt_memmove(void* destination, const void* source, size_t size)
        EXPORT  |__rt_memmove|
|__rt_memmove| PROC
        subs r3, r0, r1
        cmpcs r2, r3
        bls memcpy
        cmp r2, #3
        add r0, r0, r2
        add r1, r1, r2
        bls __memmove_lastfew
        tst r0, #3
L_31c500
        ldrbne r3, [r1, #-1]!
        subne r2, r2, #1
        strbne r3, [r0, #-1]!
        tst r0, #3
        bne L_31c500
        ands r3, r1, #3
        beq __memmove_aligned
        subs r2, r2, #8
L_31c520
        bcc L_31c53c
        ldr r3, [r1, #-4]!
        subs r2, r2, #8
        ldr ip, [r1, #-4]!
        str r3, [r0, #-4]!
        str ip, [r0, #-4]!
        b L_31c520
L_31c53c
        adds r2, r2, #4
        ldrpl r3, [r1, #-4]!
        strpl r3, [r0, #-4]!
        b __memmove_lastfew
        ENDP

        AREA    |.text.__memmove_lastfew|, CODE, READONLY, ALIGN=2

; 0x0031C54C | nintendogs:bytes [tier B]
; void __memmove_lastfew(void* destinationEnd, const void* sourceEnd, size_t size)
        EXPORT  |__memmove_lastfew|
|__memmove_lastfew| PROC
        lsls r2, r2, #31
        ldrbcs r3, [r1, #-1]!
        ldrbcs ip, [r1, #-1]!
        ldrbmi r2, [r1, #-1]
        strbcs r3, [r0, #-1]!
        strbcs ip, [r0, #-1]!
        strbmi r2, [r0, #-1]
        bx lr
        ENDP

        AREA    |.text.__rt_memmove_w|, CODE, READONLY, ALIGN=2

; 0x0013A36C | nintendogs:bytes [tier A]
; void __rt_memmove_w(void* destination, const void* source, size_t size)
        EXPORT  |__rt_memmove_w|
|__rt_memmove_w| PROC
        subs r3, r0, r1
        cmpcs r2, r3
        bls __rt_memcpy_w
        add r0, r0, r2
        tst r0, #3
        add r1, r1, r2
L_13a384
        subne r2, r2, #1
        ldrbne r3, [r1, #-1]!
        strbne r3, [r0, #-1]!
        tst r0, #3
        bne L_13a384
        ENDP

; 0x0013A398 | nintendogs:callgraph [tier C]
; void __memmove_aligned(void* destinationEnd, const void* sourceEnd, size_t size)
        EXPORT  |__memmove_aligned|
|__memmove_aligned| PROC
        subs r2, r2, #16
        bcc L_13a3b8
        push {r4, lr}
L_13a3a4
        ldmdb r1!, {r3, r4, ip, lr}
        subs r2, r2, #16
        stmdb r0!, {r3, r4, ip, lr}
        bcs L_13a3a4
        pop {r4, lr}
L_13a3b8
        lsls r3, r2, #29
        ldmdbcs r1!, {r3, ip}
        stmdbcs r0!, {r3, ip}
        ldrmi r3, [r1, #-4]!
        strmi r3, [r0, #-4]!
        tst r2, #3
        bxeq lr
        lsls r2, r2, #31
        ldrhcs r3, [r1, #-2]!
        ldrbmi r2, [r1, #-1]
        strhcs r3, [r0, #-2]!
        strbmi r2, [r0, #-1]
        bx lr
        ENDP

        END

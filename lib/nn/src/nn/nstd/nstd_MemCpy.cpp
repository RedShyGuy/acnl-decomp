// nnnstdMemCpy and nnnstdMemMove: hand-written assembly in the original (copies by words and
// blocks of 32 bytes after aligning the destination), so the bodies are copied from ACNL USA 1.5
// (orig/0004000000086300/code.elf) as naked functions, like nn::jpeg's *Asm. Code was found by
// following the control flow; literal pools inside the functions are .word data.

#include "nn/nstd/nstd_String.h"

// 0x0012EC68 | nintendogs:bytes [tier A]
extern "C" __asm void* nnnstdMemCpy(void* destination, const void* source, size_t size)
{
    cmp r2, #8
    bhi L_12ed30
    beq L_12ed1c
    cmp r2, #4
    bhi L_12ecb4
    beq L_12ece8
    cmp r2, #2
    bcc L_12eca0
    beq L_12ecdc
    ldrh r2, [r1], #2
    ldrb r3, [r1], #1
    strh r2, [r0], #2
    strb r3, [r0], #1
    bx lr
L_12eca0
    cmp r2, #1
    bcc L_12ecb0
    ldrb r3, [r1], #1
    strb r3, [r0], #1
L_12ecb0
    bx lr
L_12ecb4
    cmp r2, #6
    beq L_12ed08
    bcc L_12ecf4
    ldr r2, [r1], #4
    ldrh r3, [r1], #2
    str r2, [r0], #4
    ldrb ip, [r1], #1
    strh r3, [r0], #2
    strb ip, [r0], #1
    bx lr
L_12ecdc
    ldrh r3, [r1], #2
    strh r3, [r0], #2
    bx lr
L_12ece8
    ldr r3, [r1], #4
    str r3, [r0], #4
    bx lr
L_12ecf4
    ldr r2, [r1], #4
    ldrb r3, [r1], #1
    str r2, [r0], #4
    strb r3, [r0], #1
    bx lr
L_12ed08
    ldr r2, [r1], #4
    ldrh r3, [r1], #2
    str r2, [r0], #4
    strh r3, [r0], #2
    bx lr
L_12ed1c
    ldr r2, [r1], #4
    ldr r3, [r1], #4
    str r2, [r0], #4
    str r3, [r0], #4
    bx lr
L_12ed30
    tst r1, #1
    subne r2, r2, #1
    ldrbne r3, [r1], #1
    strbne r3, [r0], #1
    tst r1, #2
    subne r2, r2, #2
    ldrbne r3, [r1], #1
    ldrbne ip, [r1], #1
    strbne r3, [r0], #1
    strbne ip, [r0], #1
    ands r3, r0, #3
    bne L_12edc8
    push {r4, r5, r6, r7, r8, r9, sl, lr}
    subs r2, r2, #32
    bcc L_12ed88
L_12ed6c
    ldm r1!, {r4, r5, r6, r7}
    ldm r1!, {r8, r9, sl, lr}
    pld [r1, #64]
    subs r2, r2, #32
    stmia r0!, {r4, r5, r6, r7}
    stmia r0!, {r8, r9, sl, lr}
    bcs L_12ed6c
L_12ed88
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
L_12edc8
    bic r0, r0, #3
    cmp r3, #2
    beq L_12ee74
    bhi L_12ef10
    ldr ip, [r0]
    lsl ip, ip, #24
    lsr ip, ip, #24
    subs r2, r2, #32
    blt L_12ee44
    push {r4, r5, r6, r7, r8, r9, sl, lr}
L_12edf0
    ldmge r1!, {r4, r5, r6, r7, r8, r9, sl, lr}
    lsrge r3, r4, #24
    orrge r4, ip, r4, lsl #8
    lsrge ip, r5, #24
    orrge r5, r3, r5, lsl #8
    lsrge r3, r6, #24
    orrge r6, ip, r6, lsl #8
    lsrge ip, r7, #24
    orrge r7, r3, r7, lsl #8
    lsrge r3, r8, #24
    orrge r8, ip, r8, lsl #8
    lsrge ip, r9, #24
    orrge r9, r3, r9, lsl #8
    lsrge r3, sl, #24
    orrge sl, ip, sl, lsl #8
    lsrge ip, lr, #24
    orrge lr, r3, lr, lsl #8
    stmiage r0!, {r4, r5, r6, r7, r8, r9, sl, lr}
    subsge r2, r2, #32
    bge L_12edf0
    pop {r4, r5, r6, r7, r8, r9, sl, lr}
L_12ee44
    add r2, r2, #32
    subs r2, r2, #4
L_12ee4c
    ldrge r3, [r1], #4
    orrge ip, ip, r3, lsl #8
    strge ip, [r0], #4
    lsrge ip, r3, #24
    subsge r2, r2, #4
    bge L_12ee4c
    add r2, r2, #4
    sub r1, r1, #1
    add r2, r2, #1
    b L_12efa8
L_12ee74
    ldr ip, [r0]
    lsl ip, ip, #16
    lsr ip, ip, #16
    subs r2, r2, #32
    blt L_12eee0
    push {r4, r5, r6, r7, r8, r9, sl, lr}
L_12ee8c
    ldmge r1!, {r4, r5, r6, r7, r8, r9, sl, lr}
    lsrge r3, r4, #16
    orrge r4, ip, r4, lsl #16
    lsrge ip, r5, #16
    orrge r5, r3, r5, lsl #16
    lsrge r3, r6, #16
    orrge r6, ip, r6, lsl #16
    lsrge ip, r7, #16
    orrge r7, r3, r7, lsl #16
    lsrge r3, r8, #16
    orrge r8, ip, r8, lsl #16
    lsrge ip, r9, #16
    orrge r9, r3, r9, lsl #16
    lsrge r3, sl, #16
    orrge sl, ip, sl, lsl #16
    lsrge ip, lr, #16
    orrge lr, r3, lr, lsl #16
    stmiage r0!, {r4, r5, r6, r7, r8, r9, sl, lr}
    subsge r2, r2, #32
    bge L_12ee8c
    pop {r4, r5, r6, r7, r8, r9, sl, lr}
L_12eee0
    add r2, r2, #32
    subs r2, r2, #4
L_12eee8
    ldrge r3, [r1], #4
    orrge ip, ip, r3, lsl #16
    strge ip, [r0], #4
    lsrge ip, r3, #16
    subsge r2, r2, #4
    bge L_12eee8
    add r2, r2, #4
    sub r1, r1, #2
    add r2, r2, #2
    b L_12efa8
L_12ef10
    ldr ip, [r0]
    lsl ip, ip, #8
    lsr ip, ip, #8
    subs r2, r2, #32
    blt L_12ef7c
    push {r4, r5, r6, r7, r8, r9, sl, lr}
L_12ef28
    ldmge r1!, {r4, r5, r6, r7, r8, r9, sl, lr}
    lsrge r3, r4, #8
    orrge r4, ip, r4, lsl #24
    lsrge ip, r5, #8
    orrge r5, r3, r5, lsl #24
    lsrge r3, r6, #8
    orrge r6, ip, r6, lsl #24
    lsrge ip, r7, #8
    orrge r7, r3, r7, lsl #24
    lsrge r3, r8, #8
    orrge r8, ip, r8, lsl #24
    lsrge ip, r9, #8
    orrge r9, r3, r9, lsl #24
    lsrge r3, sl, #8
    orrge sl, ip, sl, lsl #24
    lsrge ip, lr, #8
    orrge lr, r3, lr, lsl #24
    stmiage r0!, {r4, r5, r6, r7, r8, r9, sl, lr}
    subsge r2, r2, #32
    bge L_12ef28
    pop {r4, r5, r6, r7, r8, r9, sl, lr}
L_12ef7c
    add r2, r2, #32
    subs r2, r2, #4
L_12ef84
    ldrge r3, [r1], #4
    orrge ip, ip, r3, lsl #24
    strge ip, [r0], #4
    lsrge ip, r3, #8
    subsge r2, r2, #4
    bge L_12ef84
    add r2, r2, #4
    sub r1, r1, #3
    add r2, r2, #3
L_12efa8
    tst r2, #4
    ldrbne r3, [r1], #1
    ldrbne ip, [r1], #1
    strbne r3, [r0], #1
    strbne ip, [r0], #1
    ldrbne r3, [r1], #1
    ldrbne ip, [r1], #1
    strbne r3, [r0], #1
    strbne ip, [r0], #1
    tst r2, #2
    ldrbne r3, [r1], #1
    ldrbne ip, [r1], #1
    strbne r3, [r0], #1
    strbne ip, [r0], #1
    tst r2, #1
    ldrbne r3, [r1], #1
    strbne r3, [r0], #1
    bx lr
}

// 0x0012EFF0 | nintendogs:bytes [tier A]
extern "C" __asm void* nnnstdMemMove(void* destination, const void* source, size_t size)
{
    subs r3, r0, r1
    cmpcs r2, r3
    bls __cpp(nnnstdMemCpy)
    add r0, r0, r2
    add r1, r1, r2
    cmp r2, #8
    bhi L_12f0cc
    beq L_12f0b8
    cmp r2, #4
    bhi L_12f050
    beq L_12f084
    cmp r2, #2
    bcc L_12f03c
    beq L_12f078
    ldrh r2, [r1, #-2]!
    ldrb r3, [r1, #-1]!
    strh r2, [r0, #-2]!
    strb r3, [r0, #-1]!
    bx lr
L_12f03c
    cmp r2, #1
    bcc L_12f04c
    ldrb r3, [r1, #-1]!
    strb r3, [r0, #-1]!
L_12f04c
    bx lr
L_12f050
    cmp r2, #6
    beq L_12f0a4
    bcc L_12f090
    ldr r2, [r1, #-4]!
    ldrh r3, [r1, #-2]!
    str r2, [r0, #-4]!
    ldrb ip, [r1, #-1]!
    strh r3, [r0, #-2]!
    strb ip, [r0, #-1]!
    bx lr
L_12f078
    ldrh r3, [r1, #-2]!
    strh r3, [r0, #-2]!
    bx lr
L_12f084
    ldr r3, [r1, #-4]!
    str r3, [r0, #-4]!
    bx lr
L_12f090
    ldr r2, [r1, #-4]!
    ldrb r3, [r1, #-1]!
    str r2, [r0, #-4]!
    strb r3, [r0, #-1]!
    bx lr
L_12f0a4
    ldr r2, [r1, #-4]!
    ldrh r3, [r1, #-2]!
    str r2, [r0, #-4]!
    strh r3, [r0, #-2]!
    bx lr
L_12f0b8
    ldr r2, [r1, #-4]!
    ldr r3, [r1, #-4]!
    str r2, [r0, #-4]!
    str r3, [r0, #-4]!
    bx lr
L_12f0cc
    tst r1, #2
    subne r2, r2, #2
    ldrbne r3, [r1, #-1]!
    ldrbne ip, [r1, #-1]!
    strbne r3, [r0, #-1]!
    strbne ip, [r0, #-1]!
    tst r1, #1
    subne r2, r2, #1
    ldrbne r3, [r1, #-1]!
    strbne r3, [r0, #-1]!
    ands r3, r0, #3
    bne L_12f164
    push {r4, r5, r6, r7, r8, r9, sl, lr}
    subs r2, r2, #32
    bcc L_12f124
L_12f108
    ldmdb r1!, {r4, r5, r6, r7}
    ldmdb r1!, {r8, r9, sl, lr}
    pld [r1, #-64]
    subs r2, r2, #32
    stmdb r0!, {r4, r5, r6, r7}
    stmdb r0!, {r8, r9, sl, lr}
    bcs L_12f108
L_12f124
    lsls ip, r2, #28
    ldmdbcs r1!, {r3, r4, ip, lr}
    stmdbcs r0!, {r3, r4, ip, lr}
    ldmdbmi r1!, {r3, r4}
    stmdbmi r0!, {r3, r4}
    pop {r4, r5, r6, r7, r8, r9, sl, lr}
    lsls ip, r2, #30
    ldrcs r3, [r1, #-4]!
    strcs r3, [r0, #-4]!
    bxeq lr
    lsls r2, r2, #31
    ldrhcs r3, [r1, #-2]!
    ldrbmi r2, [r1, #-1]
    strhcs r3, [r0, #-2]!
    strbmi r2, [r0, #-1]
    bx lr
L_12f164
    bic r0, r0, #3
    cmp r3, #2
    beq L_12f210
    bhi L_12f2ac
    ldr ip, [r0]
    lsr ip, ip, #8
    lsl ip, ip, #8
    push {r4, r5, r6, r7, r8, r9, sl, lr}
    subs r2, r2, #32
L_12f188
    ldmdbge r1!, {r4, r5, r6, r7, r8, r9, sl, lr}
    lslge r3, lr, #8
    orrge lr, ip, lr, lsr #24
    lslge ip, sl, #8
    orrge sl, r3, sl, lsr #24
    lslge r3, r9, #8
    orrge r9, ip, r9, lsr #24
    lslge ip, r8, #8
    orrge r8, r3, r8, lsr #24
    lslge r3, r7, #8
    orrge r7, ip, r7, lsr #24
    lslge ip, r6, #8
    orrge r6, r3, r6, lsr #24
    lslge r3, r5, #8
    orrge r5, ip, r5, lsr #24
    lslge ip, r4, #8
    orrge r4, r3, r4, lsr #24
    stmdage r0!, {r4, r5, r6, r7, r8, r9, sl, lr}
    subsge r2, r2, #32
    bge L_12f188
    add r2, r2, #32
    pop {r4, r5, r6, r7, r8, r9, sl, lr}
    subs r2, r2, #4
L_12f1e4
    ldrge r3, [r1, #-4]!
    orrge ip, ip, r3, lsr #24
    strge ip, [r0], #-4
    lslge ip, r3, #8
    subsge r2, r2, #4
    bge L_12f1e4
    add r2, r2, #4
    add r0, r0, #4
    add r1, r1, #3
    add r2, r2, #3
    b L_12f344
L_12f210
    ldr ip, [r0]
    lsr ip, ip, #16
    lsl ip, ip, #16
    push {r4, r5, r6, r7, r8, r9, sl, lr}
    subs r2, r2, #32
L_12f224
    ldmdbge r1!, {r4, r5, r6, r7, r8, r9, sl, lr}
    lslge r3, lr, #16
    orrge lr, ip, lr, lsr #16
    lslge ip, sl, #16
    orrge sl, r3, sl, lsr #16
    lslge r3, r9, #16
    orrge r9, ip, r9, lsr #16
    lslge ip, r8, #16
    orrge r8, r3, r8, lsr #16
    lslge r3, r7, #16
    orrge r7, ip, r7, lsr #16
    lslge ip, r6, #16
    orrge r6, r3, r6, lsr #16
    lslge r3, r5, #16
    orrge r5, ip, r5, lsr #16
    lslge ip, r4, #16
    orrge r4, r3, r4, lsr #16
    stmdage r0!, {r4, r5, r6, r7, r8, r9, sl, lr}
    subsge r2, r2, #32
    bge L_12f224
    add r2, r2, #32
    pop {r4, r5, r6, r7, r8, r9, sl, lr}
    subs r2, r2, #4
L_12f280
    ldrge r3, [r1, #-4]!
    orrge ip, ip, r3, lsr #16
    strge ip, [r0], #-4
    lslge ip, r3, #16
    subsge r2, r2, #4
    bge L_12f280
    add r2, r2, #4
    add r0, r0, #4
    add r1, r1, #2
    add r2, r2, #2
    b L_12f344
L_12f2ac
    ldr ip, [r0]
    lsr ip, ip, #24
    lsl ip, ip, #24
    push {r4, r5, r6, r7, r8, r9, sl, lr}
    subs r2, r2, #32
L_12f2c0
    ldmdbge r1!, {r4, r5, r6, r7, r8, r9, sl, lr}
    lslge r3, lr, #24
    orrge lr, ip, lr, lsr #8
    lslge ip, sl, #24
    orrge sl, r3, sl, lsr #8
    lslge r3, r9, #24
    orrge r9, ip, r9, lsr #8
    lslge ip, r8, #24
    orrge r8, r3, r8, lsr #8
    lslge r3, r7, #24
    orrge r7, ip, r7, lsr #8
    lslge ip, r6, #24
    orrge r6, r3, r6, lsr #8
    lslge r3, r5, #24
    orrge r5, ip, r5, lsr #8
    lslge ip, r4, #24
    orrge r4, r3, r4, lsr #8
    stmdage r0!, {r4, r5, r6, r7, r8, r9, sl, lr}
    subsge r2, r2, #32
    bge L_12f2c0
    add r2, r2, #32
    pop {r4, r5, r6, r7, r8, r9, sl, lr}
    subs r2, r2, #4
L_12f31c
    ldrge r3, [r1, #-4]!
    orrge ip, ip, r3, lsr #8
    strge ip, [r0], #-4
    lslge ip, r3, #24
    subsge r2, r2, #4
    bge L_12f31c
    add r2, r2, #4
    add r0, r0, #4
    add r1, r1, #1
    add r2, r2, #1
L_12f344
    tst r2, #4
    ldrbne r3, [r1, #-1]!
    ldrbne ip, [r1, #-1]!
    strbne r3, [r0, #-1]!
    strbne ip, [r0, #-1]!
    ldrbne r3, [r1, #-1]!
    ldrbne ip, [r1, #-1]!
    strbne r3, [r0, #-1]!
    strbne ip, [r0, #-1]!
    tst r2, #2
    ldrbne r3, [r1, #-1]!
    ldrbne ip, [r1, #-1]!
    strbne r3, [r0, #-1]!
    strbne ip, [r0, #-1]!
    tst r2, #1
    ldrbne r3, [r1, #-1]!
    strbne r3, [r0, #-1]!
    bx lr
}

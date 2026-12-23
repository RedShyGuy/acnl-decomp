; The conversion dispatcher of printf: in the ARM C library one small piece of assembly per conversion
; ("cmp r1, #'d'; beq <formatter>"), which armlink puts together for the conversions the program uses; copied from
; ACNL USA 1.5 (orig/0004000000086300/code.elf) for armasm (see clib_MemoryAsm.s). The branches to
; the Thumb formatters go through veneers of the linker.

        ARM
        PRESERVE8

        IMPORT  |__printf_char|
        IMPORT  |__printf_count|
        IMPORT  |__printf_float|
        IMPORT  |__printf_hexfloat|
        IMPORT  |__printf_int_dec|
        IMPORT  |__printf_int_hex|
        IMPORT  |__printf_int_oct|
        IMPORT  |__printf_longlong_dec|
        IMPORT  |__printf_longlong_hex|
        IMPORT  |__printf_longlong_oct|
        IMPORT  |__printf_pointer|
        IMPORT  |__printf_string|
        IMPORT  |__printf_wchar|
        IMPORT  |__printf_wstring|

        AREA    |.text.__printf_dispatch|, CODE, READONLY, ALIGN=2

; (the formatter of the conversion c; ll sets bit 7 of the integer conversions, l bit 7 of c and s;
; armlink built it from one piece per conversion linked in; 0: not a conversion)
; 0x0011C700 (name is ours)
; int __printf_dispatch(clib::PrintfState* pState, int c, const u8* pArguments)
        EXPORT  |__printf_dispatch|
|__printf_dispatch| PROC
        cmp r1, #110
        beq __printf_count
        cmp r1, #112
        beq __printf_pointer
        cmp r1, #102
        beq __printf_float
        cmp r1, #101
        beq __printf_float
        cmp r1, #103
        beq __printf_float
        cmp r1, #97
        beq __printf_hexfloat
        ldr r3, [r0]
        lsrs r3, r3, #8
        orrcs r1, r1, #128
        cmp r1, #105
        beq __printf_int_dec
        cmp r1, #100
        beq __printf_int_dec
        cmp r1, #117
        beq __printf_int_dec
        cmp r1, #111
        beq __printf_int_oct
        cmp r1, #120
        beq __printf_int_hex
        cmp r1, #233
        beq __printf_longlong_dec
        cmp r1, #228
        beq __printf_longlong_dec
        cmp r1, #245
        beq __printf_longlong_dec
        cmp r1, #239
        beq __printf_longlong_oct
        cmp r1, #248
        beq __printf_longlong_hex
        ldr r3, [r0]
        lsrs r3, r3, #7
        orrcs r1, r1, #128
        cmp r1, #99
        beq __printf_char
        cmp r1, #115
        beq __printf_string
        cmp r1, #227
        beq __printf_wchar
        cmp r1, #243
        beq __printf_wstring
        movs r0, #0
        bx lr
        ENDP

        END

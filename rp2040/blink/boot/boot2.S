.syntax unified
.cpu cortex-m0plus
.thumb

.section .boot2, "ax"
.global _stage2_boot
.type _stage2_boot, %function
.thumb_func
_stage2_boot:
    ldr r3, =0x18000000

    movs r1, #0
    str r1, [r3, #0x08]

    movs r1, #4
    str r1, [r3, #0x14]

    ldr r1, =0x001f0300
    str r1, [r3, #0x00]

    ldr r1, =0x03000218
    ldr r0, =0x180000f4
    str r1, [r0]

    movs r1, #0
    str r1, [r3, #0x04]

    movs r1, #1
    str r1, [r3, #0x08]

    ldr r0, =0x10000100
    ldr r1, =0xe000ed08
    str r0, [r1]

    ldmia r0!, {r1, r2}
    msr msp, r1
    bx r2

.align 4
.ltorg
.org 252, 0
/* RP2040 ROM boot2 checksum */
/* Generated with the Pico SDK pad_checksum -s 0xffffffff. */
.word 0xdbcaebc5

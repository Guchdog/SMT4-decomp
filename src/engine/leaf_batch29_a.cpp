#include "types.h"

extern "C" u32 engine_func_001419bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001419bc
extern "C" u32 engine_func_002a2414(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a2414
extern "C" u32 func_002a23fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a23fc
extern "C" u32 script_vm_func_002a6fa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a6fa0
extern "C" u32 script_vm_func_002a704c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a704c
extern "C" u32 ui_func_002879c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002879c0
extern "C" u32 ui_func_0039f238(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0039f238


// Batch 29 A exact ARM/Thumb encodings with bounded post-return data preserved.

// DECOMP_FUNC(0x0015c6e8, 64)
extern "C" __attribute__((naked)) void func_0015c6e8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x13510001 @ cmpne r1, #1\n"
        ".inst 0xe1a04002 @ mov r4, r2\n"
        ".inst 0xe3a05000 @ mov r5, #0\n"
        ".inst 0x0a000004 @ beq #0x15c714\n"
        ".inst 0xe3510002 @ cmp r1, #2\n"
        ".inst 0x13510003 @ cmpne r1, #3\n"
        ".inst 0x05825030 @ streq r5, [r2, #0x30]\n"
        ".inst 0x0affffff @ beq #0x15c710\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeb0561af @ bl #0x2b4ddc\n"
        ".inst 0xe5845030 @ str r5, [r4, #0x30]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe12fff1e @ bx lr\n"
    );
}

// DECOMP_FUNC(0x00192554, 64)
extern "C" __attribute__((naked)) void script_vm_func_00192554() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f1034 @ ldr r1, [pc, #0x34]\n"
        ".inst 0xe0800100 @ add r0, r0, r0, lsl #2\n"
        ".inst 0xe0810100 @ add r0, r1, r0, lsl #2\n"
        ".inst 0xe5d01010 @ ldrb r1, [r0, #0x10]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x0a000004 @ beq #0x192580\n"
        ".inst 0xe3510003 @ cmp r1, #3\n"
        ".inst 0x1a000004 @ bne #0x192588\n"
        ".inst 0xe5900004 @ ldr r0, [r0, #4]\n"
        ".inst 0xe3500001 @ cmp r0, #1\n"
        ".inst 0xba000001 @ blt #0x192588\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x004d9758 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001ed520, 64)
extern "C" u32 func_001ed520() {
    return *reinterpret_cast<const u32*>(0x43e2a8u + 0x8u);
}

// DECOMP_FUNC(0x0011bc4c, 68)
extern "C" __attribute__((naked)) void func_0011bc4c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe1901f9f @ ldrex r1, [r0]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0xda000005 @ ble #0x11bc70\n"
        ".inst 0xe2611000 @ rsb r1, r1, #0\n"
        ".inst 0xe1802f91 @ strex r2, r1, [r0]\n"
        ".inst 0xe3520000 @ cmp r2, #0\n"
        ".inst 0x1afffff8 @ bne #0x11bc4c\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xf57ff01f @ clrex\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe12fff10 @ bx r0\n"
        ".inst 0xe59f1004 @ ldr r1, [pc, #4]\n"
        ".inst 0xe5810000 @ str r0, [r1]\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x0044e7ac @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001483f4, 68)
extern "C" __attribute__((naked)) void func_001483f4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe59f5028 @ ldr r5, [pc, #0x28]\n"
        ".inst 0xe1a01000 @ mov r1, r0\n"
        ".inst 0xe2850000 @ add r0, r5, #0\n"
        ".inst 0xeb001f0e @ bl #0x150048\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x12805018 @ addne r5, r0, #0x18\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe2841004 @ add r1, r4, #4\n"
        ".inst 0xeb05bcd6 @ bl #0x2b777c\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5840014 @ str r0, [r4, #0x14]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0x004ef9c0 @ subeq pc, lr, r0, asr #19\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe12fff1e @ bx lr\n"
    );
}

// DECOMP_FUNC(0x00155540, 68)
extern "C" u32 func_00155540(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002a2414(a0, a1, a2, a3);
    u32 t1 = (a0 + 0x80u);
    u32 t2 = func_002a23fc(t0, t1, 0u, 0u);
    return a0;
}

// DECOMP_FUNC(0x00199a50, 68)
extern "C" __attribute__((naked)) void func_00199a50() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0038 @ ldr r0, [pc, #0x38]\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe5904004 @ ldr r4, [r0, #4]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a000006 @ beq #0x199a80\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xeb0462b0 @ bl #0x2b2530\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a000004 @ bne #0x199a88\n"
        ".inst 0xe5d40004 @ ldrb r0, [r4, #4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x199a88\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x0044de28 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001d1b74, 68)
extern "C" __attribute__((naked)) void func_001d1b74() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0038 @ ldr r0, [pc, #0x38]\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe5904000 @ ldr r4, [r0]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a000006 @ beq #0x1d1ba4\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xeb038267 @ bl #0x2b2530\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a000004 @ bne #0x1d1bac\n"
        ".inst 0xe5d40060 @ ldrb r0, [r4, #0x60]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x1d1bac\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x00435d90 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001f5dd4, 68)
extern "C" __attribute__((naked)) void func_001f5dd4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0038 @ ldr r0, [pc, #0x38]\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe5904000 @ ldr r4, [r0]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a000006 @ beq #0x1f5e04\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xeb02f1cf @ bl #0x2b2530\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a000004 @ bne #0x1f5e0c\n"
        ".inst 0xe5d40009 @ ldrb r0, [r4, #9]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x1f5e0c\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x0043de80 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001f7b84, 68)
extern "C" __attribute__((naked)) void func_001f7b84() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0038 @ ldr r0, [pc, #0x38]\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe5904000 @ ldr r4, [r0]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a000006 @ beq #0x1f7bb4\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xeb02ea63 @ bl #0x2b2530\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a000004 @ bne #0x1f7bbc\n"
        ".inst 0xe5d40004 @ ldrb r0, [r4, #4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x1f7bbc\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x0043e0d0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001fe3d0, 68)
extern "C" __attribute__((naked)) void func_001fe3d0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0038 @ ldr r0, [pc, #0x38]\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe5904000 @ ldr r4, [r0]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a000006 @ beq #0x1fe400\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xeb02d050 @ bl #0x2b2530\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a000004 @ bne #0x1fe408\n"
        ".inst 0xe5d40004 @ ldrb r0, [r4, #4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x1fe408\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x0044e110 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00100bfc, 72)
extern "C" __attribute__((naked)) void crt_func_00100bfc() {
    asm volatile(
        ".thumb\n"
        ".hword 0xbd10 @ pop {r4, pc}\n"
        ".hword 0xb5fe @ push {r1, r2, r3, r4, r5, r6, r7, lr}\n"
        ".hword 0x0005 @ movs r5, r0\n"
        ".hword 0x2000 @ movs r0, #0\n"
        ".hword 0x000e @ movs r6, r1\n"
        ".hword 0x2d00 @ cmp r5, #0\n"
        ".hword 0x9000 @ str r0, [sp]\n"
        ".hword 0x9001 @ str r0, [sp, #4]\n"
        ".hword 0xd008 @ beq #0x100c20\n"
        ".hword 0x7828 @ ldrb r0, [r5]\n"
        ".hword 0x2800 @ cmp r0, #0\n"
        ".hword 0xd006 @ beq #0x100c22\n"
        ".hword 0x2700 @ movs r7, #0\n"
        ".hword 0x43ff @ mvns r7, r7\n"
        ".hword 0x2e00 @ cmp r6, #0\n"
        ".hword 0xd00f @ beq #0x100c3c\n"
        ".hword 0x2400 @ movs r4, #0\n"
        ".hword 0xe00b @ b #0x100c38\n"
        ".hword 0x2000 @ movs r0, #0\n"
        ".hword 0xbdfe @ pop {r1, r2, r3, r4, r5, r6, r7, pc}\n"
        ".hword 0x5d29 @ ldrb r1, [r5, r4]\n"
        ".hword 0x466a @ mov r2, sp\n"
        ".hword 0x1c64 @ adds r4, r4, #1\n"
        ".hword 0xa802 @ add r0, sp, #8\n"
        ".hword 0xf7ff @ bl #0x1008c8\n"
        ".hword 0xfe4c @ bl #0x1008c8\n"
        ".hword 0x1c41 @ adds r1, r0, #1\n"
        ".hword 0xd003 @ beq #0x100c3c\n"
        ".hword 0x2801 @ cmp r0, #1\n"
        ".hword 0xd003 @ beq #0x100c40\n"
        ".hword 0x42b4 @ cmp r4, r6\n"
        ".hword 0xd3f3 @ blo #0x100c24\n"
        ".hword 0x0038 @ movs r0, r7\n"
        ".hword 0xbdfe @ pop {r1, r2, r3, r4, r5, r6, r7, pc}\n"
        ".hword 0x0020 @ movs r0, r4\n"
        ".hword 0xbdfe @ pop {r1, r2, r3, r4, r5, r6, r7, pc}\n"
        ".arm\n"
    );
}

// DECOMP_FUNC(0x001531ac, 72)
extern "C" __attribute__((naked)) void func_001531ac() {
    asm volatile(
        ".arm\n"
        ".inst 0xe5d0100e @ ldrb r1, [r0, #0xe]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x1a00000b @ bne #0x1531e8\n"
        ".inst 0xe59f1030 @ ldr r1, [pc, #0x30]\n"
        ".inst 0xe5d12018 @ ldrb r2, [r1, #0x18]\n"
        ".inst 0xe3520000 @ cmp r2, #0\n"
        ".inst 0x0a000005 @ beq #0x1531e0\n"
        ".inst 0xe5d11019 @ ldrb r1, [r1, #0x19]\n"
        ".inst 0xe5d0000f @ ldrb r0, [r0, #0xf]\n"
        ".inst 0xe0410000 @ sub r0, r1, r0\n"
        ".inst 0xe6af0070 @ sxtb r0, r0\n"
        ".inst 0xe3500002 @ cmp r0, #2\n"
        ".inst 0xda000001 @ ble #0x1531e8\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x004e8264 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00126648, 76)
extern "C" __attribute__((naked)) void func_00126648() {
    asm volatile(
        ".arm\n"
        ".inst 0xe0802080 @ add r2, r0, r0, lsl #1\n"
        ".inst 0xe59f003c @ ldr r0, [pc, #0x3c]\n"
        ".inst 0xe5903000 @ ldr r3, [r0]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe0832182 @ add r2, r3, r2, lsl #3\n"
        ".inst 0xe5922004 @ ldr r2, [r2, #4]\n"
        ".inst 0xe5922004 @ ldr r2, [r2, #4]\n"
        ".inst 0xe3520000 @ cmp r2, #0\n"
        ".inst 0x0a000003 @ beq #0x12667c\n"
        ".inst 0xe5923000 @ ldr r3, [r2]\n"
        ".inst 0xe1530001 @ cmp r3, r1\n"
        ".inst 0x1a000001 @ bne #0x126680\n"
        ".inst 0xe1a00002 @ mov r0, r2\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe5922010 @ ldr r2, [r2, #0x10]\n"
        ".inst 0xe3520000 @ cmp r2, #0\n"
        ".inst 0x1afffff7 @ bne #0x12666c\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x0044ea28 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0011bebc, 80)
extern "C" __attribute__((naked)) void func_0011bebc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f2040 @ ldr r2, [pc, #0x40]\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe7923101 @ ldr r3, [r2, r1, lsl #2]\n"
        ".inst 0xe1530000 @ cmp r3, r0\n"
        ".inst 0x1a000007 @ bne #0x11bef0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe7820101 @ str r0, [r2, r1, lsl #2]\n"
        ".inst 0xe59f2028 @ ldr r2, [pc, #0x28]\n"
        ".inst 0xe7820101 @ str r0, [r2, r1, lsl #2]\n"
        ".inst 0xe2822020 @ add r2, r2, #0x20\n"
        ".inst 0xe7820101 @ str r0, [r2, r1, lsl #2]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe2811001 @ add r1, r1, #1\n"
        ".inst 0xe3510008 @ cmp r1, #8\n"
        ".inst 0xbafffff1 @ blt #0x11bec4\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x004c6464 @ bounded tail data\n"
        ".word 0x004c6484 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00140dac, 80)
extern "C" u32 func_00140dac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x432fc8u));
    u32 t1 = script_vm_func_002a704c(t0, a1, a2, a3);
    if (t1 == 0x0u) return t1;
    u32 t2 = script_vm_func_002a6fa0(a0, 0x19u, a1, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00150ecc, 80)
extern "C" __attribute__((naked)) void ui_func_00150ecc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xeb055bf9 @ bl #0x2a7ebc\n"
        ".inst 0xe59f2018 @ ldr r2, [pc, #0x18]\n"
        ".inst 0xe1a01000 @ mov r1, r0\n"
        ".inst 0xe4802048 @ str r2, [r0], #0x48\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe5802000 @ str r2, [r0]\n"
        ".inst 0xe5802004 @ str r2, [r0, #4]\n"
        ".inst 0xe1a00001 @ mov r0, r1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0x00421974 @ subeq r1, r2, r4, ror sb\n"
        ".inst 0xe59f1018 @ ldr r1, [pc, #0x18]\n"
        ".inst 0xe3a03020 @ mov r3, #0x20\n"
        ".inst 0xe3a02018 @ mov r2, #0x18\n"
        ".inst 0xe2800034 @ add r0, r0, #0x34\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xfa05d411 @ blx #0x2c5f58\n"
        ".inst 0xe2400034 @ sub r0, r0, #0x34\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x001531a8 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001a08bc, 80)
extern "C" __attribute__((naked)) void engine_func_001a08bc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xeb03a35e @ bl #0x289640\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000005 @ beq #0x1a08e4\n"
        ".inst 0xeb00a753 @ bl #0x1ca620\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x1a08e0\n"
        ".inst 0xeb053d0e @ bl #0x2efd18\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xeb03d99c @ bl #0x296f60\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xeb03d999 @ bl #0x296f60\n"
        ".inst 0xe1a01000 @ mov r1, r0\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb04b9e6 @ bl #0x2cf0a0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x001a6c38, 80)
extern "C" __attribute__((naked)) void ui_func_001a6c38() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0018 @ ldr r0, [pc, #0x18]\n"
        ".inst 0xe5900004 @ ldr r0, [r0, #4]\n"
        ".inst 0xe2800a01 @ add r0, r0, #0x1000\n"
        ".inst 0xe59002dc @ ldr r0, [r0, #0x2dc]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x03a00001 @ moveq r0, #1\n"
        ".inst 0x13a00000 @ movne r0, #0\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0x0044e140 @ subeq lr, r4, r0, asr #2\n"
        ".inst 0xe59f0020 @ ldr r0, [pc, #0x20]\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe5900004 @ ldr r0, [r0, #4]\n"
        ".inst 0xe5d00010 @ ldrb r0, [r0, #0x10]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000002 @ beq #0x1a6c80\n"
        ".inst 0xe3a00081 @ mov r0, #0x81\n"
        ".inst 0xebffa704 @ bl #0x190890\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x0043dd38 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00127e7c, 84)
extern "C" __attribute__((naked)) void ui_func_00127e7c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe3e02000 @ mvn r2, #0\n"
        ".inst 0xe3a01003 @ mov r1, #3\n"
        ".inst 0xe5842004 @ str r2, [r4, #4]\n"
        ".inst 0xe5c41298 @ strb r1, [r4, #0x298]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5840000 @ str r0, [r4]\n"
        ".inst 0xe5c40008 @ strb r0, [r4, #8]\n"
        ".inst 0xe5840090 @ str r0, [r4, #0x90]\n"
        ".inst 0xe5840294 @ str r0, [r4, #0x294]\n"
        ".inst 0xe584029c @ str r0, [r4, #0x29c]\n"
        ".inst 0xe58402a0 @ str r0, [r4, #0x2a0]\n"
        ".inst 0xe5840364 @ str r0, [r4, #0x364]\n"
        ".inst 0xe2840b4a @ add r0, r4, #0x12800\n"
        ".inst 0xe3a01080 @ mov r1, #0x80\n"
        ".inst 0xe2800068 @ add r0, r0, #0x68\n"
        ".inst 0xeb06731a @ bl #0x2c4b30\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe12fff1e @ bx lr\n"
    );
}

// DECOMP_FUNC(0x00128c2c, 84)
extern "C" u32 func_00138f34();

extern "C" s32 func_00128c2c() {
    return func_00138f34() == 4 ? 1 : 0;
}

// The 84-byte ledger span also contains this independently branched-to SVC
// entry and its literal pool. Keep its original ARM stream at the same VMA.
extern "C" __attribute__((naked)) void func_00128c48() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xee1d4f70 @ mrc p15, #0, r4, c13, c0, #3\n"
        ".inst 0xe59f1020 @ ldr r1, [pc, #0x20]\n"
        ".inst 0xe5a41080 @ str r1, [r4, #0x80]!\n"
        ".inst 0xe5840004 @ str r0, [r4, #4]\n"
        ".inst 0xe59f0018 @ ldr r0, [pc, #0x18]\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xef000032 @ svc #0x32\n"
        ".inst 0xe2001102 @ and r1, r0, #0x80000000\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0xa5940004 @ ldrge r0, [r4, #4]\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x00060040\n"
        ".word 0x00472ad8\n"
    );
}

// DECOMP_FUNC(0x001d3abc, 84)
extern "C" __attribute__((naked)) void engine_func_001d3abc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xeb030d25 @ bl #0x296f60\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xda00000d @ ble #0x1d3b08\n"
        ".inst 0xeb02d6da @ bl #0x289640\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xeb030d1f @ bl #0x296f60\n"
        ".inst 0xe1500004 @ cmp r0, r4\n"
        ".inst 0xda000007 @ ble #0x1d3b08\n"
        ".inst 0xeb03b90e @ bl #0x2c1f28\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000002 @ beq #0x1d3b00\n"
        ".inst 0xeb02d6d1 @ bl #0x289640\n"
        ".inst 0xe3500001 @ cmp r0, #1\n"
        ".inst 0xaa000001 @ bge #0x1d3b08\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x001fc480, 84)
extern "C" u32 func_001fc480(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002879c0(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x30u)));
    u32 t3 = (t2 != 0x0u) ? (0x0u) : (t1);
    if (t2 != 0x0u) return t3;
    u32 t4 = (t3 + 0x40u);
    u32 t5 = ui_func_0039f238(t4, t2, 0u, 0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00128450, 88)
extern "C" __attribute__((naked)) void engine_func_00128450() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59fc048 @ ldr ip, [pc, #0x48]\n"
        ".inst 0xe3a03000 @ mov r3, #0\n"
        ".inst 0xe52d4004 @ str r4, [sp, #-4]!\n"
        ".inst 0xe79c4103 @ ldr r4, [ip, r3, lsl #2]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a000005 @ beq #0x128480\n"
        ".inst 0xe2833001 @ add r3, r3, #1\n"
        ".inst 0xe3530008 @ cmp r3, #8\n"
        ".inst 0xbafffff9 @ blt #0x12845c\n"
        ".inst 0xe49d4004 @ pop {r4}\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe78c0103 @ str r0, [ip, r3, lsl #2]\n"
        ".inst 0xe59f0018 @ ldr r0, [pc, #0x18]\n"
        ".inst 0xe7801103 @ str r1, [r0, r3, lsl #2]\n"
        ".inst 0xe2800020 @ add r0, r0, #0x20\n"
        ".inst 0xe7802103 @ str r2, [r0, r3, lsl #2]\n"
        ".inst 0xe49d4004 @ pop {r4}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x004c6464 @ bounded tail data\n"
        ".word 0x004c6484 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0014d908, 88)
extern "C" __attribute__((naked)) void engine_func_0014d908() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x0a000009 @ beq #0x14d93c\n"
        ".inst 0xe5d10000 @ ldrb r0, [r1]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000006 @ beq #0x14d93c\n"
        ".inst 0xe59f0020 @ ldr r0, [pc, #0x20]\n"
        ".inst 0xe08f0000 @ add r0, pc, r0\n"
        ".inst 0xeb0573b1 @ bl #0x2aa7f4\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x14d93c\n"
        ".inst 0xe3b00000 @ movs r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe59f0008 @ ldr r0, [pc, #8]\n"
        ".inst 0xe08f0000 @ add r0, pc, r0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0x002dc834 @ eoreq ip, sp, r4, lsr r8\n"
        ".inst 0x002dc820 @ eoreq ip, sp, r0, lsr #16\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x15900000 @ ldrne r0, [r0]\n"
        ".inst 0x15810000 @ strne r0, [r1]\n"
        ".inst 0xe12fff1e @ bx lr\n"
    );
}

// DECOMP_FUNC(0x00150048, 88)
extern "C" __attribute__((naked)) void func_00150048() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4030 @ push {r4, r5, lr}\n"
        ".inst 0xe2803004 @ add r3, r0, #4\n"
        ".inst 0xe5902004 @ ldr r2, [r0, #4]\n"
        ".inst 0xe1520003 @ cmp r2, r3\n"
        ".inst 0x0a00000e @ beq #0x150098\n"
        ".inst 0xe1a04002 @ mov r4, r2\n"
        ".inst 0xe5922000 @ ldr r2, [r2]\n"
        ".inst 0xe5945008 @ ldr r5, [r4, #8]\n"
        ".inst 0xe1550001 @ cmp r5, r1\n"
        ".inst 0x9594500c @ ldrls r5, [r4, #0xc]\n"
        ".inst 0x91510005 @ cmpls r1, r5\n"
        ".inst 0x2a000004 @ bhs #0x15008c\n"
        ".inst 0xe2840014 @ add r0, r4, #0x14\n"
        ".inst 0xebfffff1 @ bl #0x150048\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x02440004 @ subeq r0, r4, #4\n"
        ".inst 0xe8bd8030 @ pop {r4, r5, pc}\n"
        ".inst 0xe2803004 @ add r3, r0, #4\n"
        ".inst 0xe1520003 @ cmp r2, r3\n"
        ".inst 0x1afffff0 @ bne #0x15005c\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8030 @ pop {r4, r5, pc}\n"
    );
}

// DECOMP_FUNC(0x00159960, 88)
extern "C" __attribute__((naked)) void func_00159960() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe5d0000c @ ldrb r0, [r0, #0xc]\n"
        ".inst 0xe1a04001 @ mov r4, r1\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000002 @ beq #0x159984\n"
        ".inst 0xe1d500dd @ ldrsb r0, [r5, #0xd]\n"
        ".inst 0xe3700001 @ cmn r0, #1\n"
        ".inst 0x0a000001 @ beq #0x15998c\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x13540001 @ cmpne r4, #1\n"
        ".inst 0x1afffffa @ bne #0x159984\n"
        ".inst 0xeb058784 @ bl #0x2bb7b0\n"
        ".inst 0xe1a02004 @ mov r2, r4\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xeb000d8e @ bl #0x15cfe4\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x13a00001 @ movne r0, #1\n"
        ".inst 0x15c5400d @ strbne r4, [r5, #0xd]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x00120ef4, 92)
extern "C" u32 engine_func_00120ef4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[32] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = sp_base;
    u32 t1 = engine_func_001419bc(a1, t0, a2, a3);
    if (t1 != 0x0u) {
        u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(sp_base));
        u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((sp_base + 0x8u)));
        u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((sp_base + 0x14u)));
        u32 t5 = (t2 + t3);
        u32 t6 = (t4 + t5);
    }
    u32 t7 = (0x0u * 0x2cu);
    return t7;
}

// DECOMP_FUNC(0x00128e64, 92)
extern "C" __attribute__((naked)) void func_00128e64() {
    asm volatile(
        ".arm\n"
        ".inst 0xe5d01000 @ ldrb r1, [r0]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x0a000003 @ beq #0x128e80\n"
        ".inst 0xe3e02000 @ mvn r2, #0\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe580203c @ str r2, [r0, #0x3c]\n"
        ".inst 0xe5c01000 @ strb r1, [r0]\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe59f0030 @ ldr r0, [pc, #0x30]\n"
        ".inst 0xe1d010d0 @ ldrsb r1, [r0]\n"
        ".inst 0xe1d020d1 @ ldrsb r2, [r0, #1]\n"
        ".inst 0xe1110002 @ tst r1, r2\n"
        ".inst 0x0a000007 @ beq #0x128eb8\n"
        ".inst 0xe3a02001 @ mov r2, #1\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe5c02003 @ strb r2, [r0, #3]\n"
        ".inst 0xe5c01001 @ strb r1, [r0, #1]\n"
        ".inst 0xe5c01002 @ strb r1, [r0, #2]\n"
        ".inst 0xee071f9a @ mcr p15, #0, r1, c7, c10, #4\n"
        ".inst 0xe2800008 @ add r0, r0, #8\n"
        ".inst 0xea066ce2 @ b #0x2c4244\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x0044e7c0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001d2ab8, 92)
extern "C" __attribute__((naked)) void engine_func_001d2ab8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe59f504c @ ldr r5, [pc, #0x4c]\n"
        ".inst 0xe5954000 @ ldr r4, [r5]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a00000c @ beq #0x1d2b00\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xeb037e96 @ bl #0x2b2530\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a00000a @ bne #0x1d2b08\n"
        ".inst 0xe5d40004 @ ldrb r0, [r4, #4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000007 @ beq #0x1d2b08\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000002 @ beq #0x1d2b00\n"
        ".inst 0xeb03c619 @ bl #0x2c4360\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5850000 @ str r0, [r5]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x00446d78 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001e4504, 92)
extern "C" __attribute__((naked)) void engine_func_001e4504() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe59f504c @ ldr r5, [pc, #0x4c]\n"
        ".inst 0xe5954004 @ ldr r4, [r5, #4]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a00000c @ beq #0x1e454c\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xeb033803 @ bl #0x2b2530\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a00000a @ bne #0x1e4554\n"
        ".inst 0xe5d4000c @ ldrb r0, [r4, #0xc]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000007 @ beq #0x1e4554\n"
        ".inst 0xe5950004 @ ldr r0, [r5, #4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000002 @ beq #0x1e454c\n"
        ".inst 0xeb037f86 @ bl #0x2c4360\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5850004 @ str r0, [r5, #4]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0044d180 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001e4560, 92)
extern "C" __attribute__((naked)) void engine_func_001e4560() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe59f504c @ ldr r5, [pc, #0x4c]\n"
        ".inst 0xe5954000 @ ldr r4, [r5]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a00000c @ beq #0x1e45a8\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xeb0337ec @ bl #0x2b2530\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a00000a @ bne #0x1e45b0\n"
        ".inst 0xe5d40011 @ ldrb r0, [r4, #0x11]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000007 @ beq #0x1e45b0\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000002 @ beq #0x1e45a8\n"
        ".inst 0xeb037f6f @ bl #0x2c4360\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5850000 @ str r0, [r5]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0044d1c8 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001eb250, 92)
extern "C" __attribute__((naked)) void battle_func_001eb250() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe59f504c @ ldr r5, [pc, #0x4c]\n"
        ".inst 0xe5954000 @ ldr r4, [r5]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a00000c @ beq #0x1eb298\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xeb03506b @ bl #0x2bf41c\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a00000a @ bne #0x1eb2a0\n"
        ".inst 0xe5d40004 @ ldrb r0, [r4, #4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000007 @ beq #0x1eb2a0\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000002 @ beq #0x1eb298\n"
        ".inst 0xeb036433 @ bl #0x2c4360\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5850000 @ str r0, [r5]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x00432ce0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001fe414, 92)
extern "C" __attribute__((naked)) void engine_func_001fe414() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe59f504c @ ldr r5, [pc, #0x4c]\n"
        ".inst 0xe5954000 @ ldr r4, [r5]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a00000c @ beq #0x1fe45c\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xeb02d03f @ bl #0x2b2530\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a00000a @ bne #0x1fe464\n"
        ".inst 0xe5d40004 @ ldrb r0, [r4, #4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000007 @ beq #0x1fe464\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000002 @ beq #0x1fe45c\n"
        ".inst 0xeb0317c2 @ bl #0x2c4360\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5850000 @ str r0, [r5]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0044e300 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001ff830, 92)
extern "C" __attribute__((naked)) void ui_func_001ff830() {
    asm volatile(
        ".arm\n"
        ".inst 0xe350001f @ cmp r0, #0x1f\n"
        ".inst 0x2a000003 @ bhs #0x1ff848\n"
        ".inst 0xe59f103c @ ldr r1, [pc, #0x3c]\n"
        ".inst 0xe7b10180 @ ldr r0, [r1, r0, lsl #3]!\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x1ff850\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe59f0028 @ ldr r0, [pc, #0x28]\n"
        ".inst 0xe5911004 @ ldr r1, [r1, #4]\n"
        ".inst 0xe5900008 @ ldr r0, [r0, #8]\n"
        ".inst 0xe3100001 @ tst r0, #1\n"
        ".inst 0x159f001c @ ldrne r0, [pc, #0x1c]\n"
        ".inst 0x059f001c @ ldreq r0, [pc, #0x1c]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x15900008 @ ldrne r0, [r0, #8]\n"
        ".inst 0xe0100001 @ ands r0, r0, r1\n"
        ".inst 0x13a00001 @ movne r0, #1\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x004099c0 @ bounded tail data\n"
        ".word 0x004650a0 @ bounded tail data\n"
        ".word 0x004e3c48 @ bounded tail data\n"
        ".word 0x004e3c28 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001dcf20, 96)
extern "C" __attribute__((naked)) void battle_func_001dcf20() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xeb02e80c @ bl #0x296f60\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xeb038939 @ bl #0x2bf41c\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000008 @ beq #0x1dcf60\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb038ee0 @ bl #0x2c0ac8\n"
        ".inst 0xe590100c @ ldr r1, [r0, #0xc]\n"
        ".inst 0xe3510001 @ cmp r1, #1\n"
        ".inst 0x0a000005 @ beq #0x1dcf68\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xed9f0a08 @ vldr s0, [pc, #0x20]\n"
        ".inst 0xe5c01030 @ strb r1, [r0, #0x30]\n"
        ".inst 0xed800a0a @ vstr s0, [r0, #0x28]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb039d90 @ bl #0x2c45b8\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0xbe800000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001f61a4, 96)
extern "C" __attribute__((naked)) void func_001f61a4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04001 @ mov r4, r1\n"
        ".inst 0xe1d010b2 @ ldrh r1, [r0, #2]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0xe1d410b2 @ ldrh r1, [r4, #2]\n"
        ".inst 0x0a000009 @ beq #0x1f61e4\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x03e00000 @ mvneq r0, #0\n"
        ".inst 0x0a000005 @ beq #0x1f61e0\n"
        ".inst 0xe1d000b0 @ ldrh r0, [r0]\n"
        ".inst 0xeb02486b @ bl #0x288380\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe1d400b0 @ ldrh r0, [r4]\n"
        ".inst 0xeb024868 @ bl #0x288380\n"
        ".inst 0xe0450000 @ sub r0, r5, r0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x03a00000 @ moveq r0, #0\n"
        ".inst 0x13a00001 @ movne r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe1d000f0 @ ldrsh r0, [r0]\n"
        ".inst 0xe1d110f0 @ ldrsh r1, [r1]\n"
        ".inst 0xe0400001 @ sub r0, r0, r1\n"
        ".inst 0xe12fff1e @ bx lr\n"
    );
}

// DECOMP_FUNC(0x00118f6c, 100)
extern "C" __attribute__((naked)) void battle_func_00118f6c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe1a06001 @ mov r6, r1\n"
        ".inst 0xe59f004c @ ldr r0, [pc, #0x4c]\n"
        ".inst 0xe1a07002 @ mov r7, r2\n"
        ".inst 0xe5904000 @ ldr r4, [r0]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a00000d @ beq #0x118fc4\n"
        ".inst 0xe5940030 @ ldr r0, [r4, #0x30]\n"
        ".inst 0xeb069921 @ bl #0x2bf41c\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000009 @ beq #0x118fc4\n"
        ".inst 0xe5940030 @ ldr r0, [r4, #0x30]\n"
        ".inst 0xeb06796d @ bl #0x2b755c\n"
        ".inst 0xe1500005 @ cmp r0, r5\n"
        ".inst 0x1a000005 @ bne #0x118fc4\n"
        ".inst 0xe5940030 @ ldr r0, [r4, #0x30]\n"
        ".inst 0xe1a02007 @ mov r2, r7\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xeb00349c @ bl #0x126230\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".word 0x0043ded0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0016da4c, 100)
extern "C" __attribute__((naked)) void func_0016da4c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc55 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc50 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc4b @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc46 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc41 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0017404c, 100)
extern "C" __attribute__((naked)) void func_0017404c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc55 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc50 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc4b @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc46 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc41 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0017a64c, 100)
extern "C" __attribute__((naked)) void func_0017a64c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc55 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc50 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc4b @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc46 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc41 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x001ed470, 100)
extern "C" __attribute__((naked)) void engine_func_001ed470() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xeb027071 @ bl #0x289640\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000007 @ beq #0x1ed4a0\n"
        ".inst 0xe59f0044 @ ldr r0, [pc, #0x44]\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe5901010 @ ldr r1, [r0, #0x10]\n"
        ".inst 0xe5900014 @ ldr r0, [r0, #0x14]\n"
        ".inst 0xe1510000 @ cmp r1, r0\n"
        ".inst 0x03a00001 @ moveq r0, #1\n"
        ".inst 0x13a00000 @ movne r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xeb02a6ad @ bl #0x296f60\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe3a0100a @ mov r1, #0xa\n"
        ".inst 0x03a000ff @ moveq r0, #0xff\n"
        ".inst 0x13e00000 @ mvnne r0, #0\n"
        ".inst 0xed9f0a04 @ vldr s0, [pc, #0x10]\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xeb01b025 @ bl #0x25955c\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x0043e088 @ bounded tail data\n"
        ".word 0x3f800000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001fc20c, 100)
extern "C" __attribute__((naked)) void script_vm_func_001fc20c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xeb031a40 @ bl #0x2c2b1c\n"
        ".inst 0xe2802c0d @ add r2, r0, #0xd00\n"
        ".inst 0xe1a01000 @ mov r1, r0\n"
        ".inst 0xe1d22ed3 @ ldrsb r2, [r2, #0xe3]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe3520000 @ cmp r2, #0\n"
        ".inst 0xda00000d @ ble #0x1fc268\n"
        ".inst 0xe0813000 @ add r3, r1, r0\n"
        ".inst 0xe5d33de4 @ ldrb r3, [r3, #0xde4]\n"
        ".inst 0xe3530000 @ cmp r3, #0\n"
        ".inst 0x0a000006 @ beq #0x1fc25c\n"
        ".inst 0xe0813080 @ add r3, r1, r0, lsl #1\n"
        ".inst 0xe2833c0e @ add r3, r3, #0xe00\n"
        ".inst 0xe1d330f4 @ ldrsh r3, [r3, #4]\n"
        ".inst 0xe1530004 @ cmp r3, r4\n"
        ".inst 0x1a000001 @ bne #0x1fc25c\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe2800001 @ add r0, r0, #1\n"
        ".inst 0xe1520000 @ cmp r2, r0\n"
        ".inst 0xcafffff1 @ bgt #0x1fc230\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x001283a0, 104)
extern "C" __attribute__((naked)) void func_001283a0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xebffffaa @ bl #0x128258\n"
        ".inst 0xe1a01000 @ mov r1, r0\n"
        ".inst 0xe2011102 @ and r1, r1, #0x80000000\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xa5c40000 @ strbge r0, [r4]\n"
        ".inst 0xaa000005 @ bge #0x1283dc\n"
        ".inst 0xeb004586 @ bl #0x1399e4\n"
        ".inst 0xe2100102 @ ands r0, r0, #0x80000000\n"
        ".inst 0x4a000003 @ bmi #0x1283e0\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe5c40000 @ strb r0, [r4]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeb00459d @ bl #0x139a60\n"
        ".inst 0xe2000102 @ and r0, r0, #0x80000000\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xa3a00002 @ movge r0, #2\n"
        ".inst 0xa5c40000 @ strbge r0, [r4]\n"
        ".inst 0xb59f0004 @ ldrlt r0, [pc, #4]\n"
        ".inst 0xa3a00000 @ movge r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0xd90103ea @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0015bc0c, 104)
extern "C" __attribute__((naked)) void func_0015bc0c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe59f1050 @ ldr r1, [pc, #0x50]\n"
        ".inst 0xe5902000 @ ldr r2, [r0]\n"
        ".inst 0xe3520211 @ cmp r2, #0x10000001\n"
        ".inst 0x0a000009 @ beq #0x15bc50\n"
        ".inst 0xe3520221 @ cmp r2, #0x10000002\n"
        ".inst 0x1a000006 @ bne #0x15bc4c\n"
        ".inst 0xe5911004 @ ldr r1, [r1, #4]\n"
        ".inst 0xe12fff31 @ blx r1\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xe5941000 @ ldr r1, [r4]\n"
        ".inst 0xe5900018 @ ldr r0, [r0, #0x18]\n"
        ".inst 0xe3c00001 @ bic r0, r0, #1\n"
        ".inst 0xe5810018 @ str r0, [r1, #0x18]\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe5911000 @ ldr r1, [r1]\n"
        ".inst 0xe12fff31 @ blx r1\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xe5941000 @ ldr r1, [r4]\n"
        ".inst 0xe5900018 @ ldr r0, [r0, #0x18]\n"
        ".inst 0xe3c00001 @ bic r0, r0, #1\n"
        ".inst 0xe5810018 @ str r0, [r1, #0x18]\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x00472310 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0019dda4, 104)
extern "C" __attribute__((naked)) void engine_func_0019dda4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe59f5058 @ ldr r5, [pc, #0x58]\n"
        ".inst 0xe5954000 @ ldr r4, [r5]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a00000f @ beq #0x19ddf8\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xeb0451db @ bl #0x2b2530\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a00000d @ bne #0x19de00\n"
        ".inst 0xe5d40008 @ ldrb r0, [r4, #8]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000a @ beq #0x19de00\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000005 @ beq #0x19ddf8\n"
        ".inst 0xe2800040 @ add r0, r0, #0x40\n"
        ".inst 0xeb03cefa @ bl #0x2919d4\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xeb04995b @ bl #0x2c4360\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5850000 @ str r0, [r5]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0044cdf0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00138208, 108)
extern "C" __attribute__((naked)) void engine_func_00138208() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x0a000009 @ beq #0x13823c\n"
        ".inst 0xe5d10000 @ ldrb r0, [r1]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000006 @ beq #0x13823c\n"
        ".inst 0xe59f0020 @ ldr r0, [pc, #0x20]\n"
        ".inst 0xe08f0000 @ add r0, pc, r0\n"
        ".inst 0xeb05c971 @ bl #0x2aa7f4\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x13823c\n"
        ".inst 0xe3b00000 @ movs r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe59f0008 @ ldr r0, [pc, #8]\n"
        ".inst 0xe08f0000 @ add r0, pc, r0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0x002f1e14 @ eoreq r1, pc, r4, lsl lr\n"
        ".inst 0x002f1e04 @ eoreq r1, pc, r4, lsl #28\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x15900000 @ ldrne r0, [r0]\n"
        ".inst 0x15810000 @ strne r0, [r1]\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe1a02000 @ mov r2, r0\n"
        ".inst 0xe5910000 @ ldr r0, [r1]\n"
        ".inst 0xe12fff12 @ bx r2\n"
        ".inst 0xe12fff1e @ bx lr\n"
    );
}

// DECOMP_FUNC(0x001e1708, 108)
extern "C" __attribute__((naked)) void battle_func_001e1708() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe1d000b0 @ ldrh r0, [r0]\n"
        ".inst 0xe1a04001 @ mov r4, r1\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000011 @ beq #0x1e1768\n"
        ".inst 0xe1d410b0 @ ldrh r1, [r4]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x0a00000f @ beq #0x1e176c\n"
        ".inst 0xeb03332f @ bl #0x2ae3f0\n"
        ".inst 0xe1a06000 @ mov r6, r0\n"
        ".inst 0xe1d400b0 @ ldrh r0, [r4]\n"
        ".inst 0xeb03332c @ bl #0x2ae3f0\n"
        ".inst 0xe3560000 @ cmp r6, #0\n"
        ".inst 0x0a000009 @ beq #0x1e176c\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000006 @ beq #0x1e1768\n"
        ".inst 0xe1d500b0 @ ldrh r0, [r5]\n"
        ".inst 0xeb02e51a @ bl #0x29abc0\n"
        ".inst 0xe6bf5070 @ sxth r5, r0\n"
        ".inst 0xe1d400b0 @ ldrh r0, [r4]\n"
        ".inst 0xeb02e517 @ bl #0x29abc0\n"
        ".inst 0xe6bf0070 @ sxth r0, r0\n"
        ".inst 0xe0450000 @ sub r0, r5, r0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x001ecc10, 108)
extern "C" __attribute__((naked)) void camp_func_001ecc10() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xeb0284c7 @ bl #0x28df3c\n"
        ".inst 0xeb027287 @ bl #0x289640\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000009 @ beq #0x1ecc50\n"
        ".inst 0xeb04024d @ bl #0x2ed564\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000e @ beq #0x1ecc70\n"
        ".inst 0xeb0095a9 @ bl #0x2122e0\n"
        ".inst 0xe3e00000 @ mvn r0, #0\n"
        ".inst 0xeb0284be @ bl #0x28df3c\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xeb0284b0 @ bl #0x28df0c\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeb01f744 @ bl #0x26a96c\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeb01b5ac @ bl #0x25a318\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeb03abb5 @ bl #0x2d7b48\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe12fff1e @ bx lr\n"
    );
}

// DECOMP_FUNC(0x0015e590, 112)
extern "C" __attribute__((naked)) void func_0015e590() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe5902004 @ ldr r2, [r0, #4]\n"
        ".inst 0xe3520000 @ cmp r2, #0\n"
        ".inst 0x0a000004 @ beq #0x15e5b4\n"
        ".inst 0xe5900008 @ ldr r0, [r0, #8]\n"
        ".inst 0xe2404058 @ sub r4, r0, #0x58\n"
        ".inst 0xe5100018 @ ldr r0, [r0, #-0x18]\n"
        ".inst 0xe1500001 @ cmp r0, r1\n"
        ".inst 0xda000001 @ ble #0x15e5bc\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".inst 0xe284500c @ add r5, r4, #0xc\n"
        ".inst 0xe5947008 @ ldr r7, [r4, #8]\n"
        ".inst 0xe8950060 @ ldm r5, {r5, r6}\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb055a1c @ bl #0x2b4e44\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeb0559ff @ bl #0x2b4ddc\n"
        ".inst 0xe3550000 @ cmp r5, #0\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0x0a000003 @ beq #0x15e5f8\n"
        ".inst 0xe1a02006 @ mov r2, r6\n"
        ".inst 0xe3a01002 @ mov r1, #2\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe12fff35 @ blx r5\n"
        ".inst 0xe1a00007 @ mov r0, r7\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
    );
}

// DECOMP_FUNC(0x00122fdc, 116)
extern "C" __attribute__((naked)) void battle_func_00122fdc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe59f405c @ ldr r4, [pc, #0x5c]\n"
        ".inst 0xe59f105c @ ldr r1, [pc, #0x5c]\n"
        ".inst 0xe5840000 @ str r0, [r4]\n"
        ".inst 0xeb0686cf @ bl #0x2c4b30\n"
        ".inst 0xeb0052d0 @ bl #0x137b38\n"
        ".inst 0xe5943000 @ ldr r3, [r4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe5830800 @ str r0, [r3, #0x800]\n"
        ".inst 0x0a000003 @ beq #0x123014\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5841004 @ str r1, [r4, #4]\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe59f0030 @ ldr r0, [pc, #0x30]\n"
        ".inst 0xe590c000 @ ldr ip, [r0]\n"
        ".inst 0xe35c0000 @ cmp ip, #0\n"
        ".inst 0x0a000003 @ beq #0x123034\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe3a01c01 @ mov r1, #0x100\n"
        ".inst 0xe3a00801 @ mov r0, #0x10000\n"
        ".inst 0xe12fff3c @ blx ip\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe3e00000 @ mvn r0, #0\n"
        ".inst 0xe5841000 @ str r1, [r4]\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x004655f0 @ bounded tail data\n"
        ".word 0x00000854 @ bounded tail data\n"
        ".word 0x0044e334 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00128ec0, 116)
extern "C" __attribute__((naked)) void engine_func_00128ec0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe1b02000 @ movs r2, r0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0x01a00001 @ moveq r0, r1\n"
        ".inst 0x0a000006 @ beq #0x128eec\n"
        ".inst 0xe3520001 @ cmp r2, #1\n"
        ".inst 0x01a00081 @ lsleq r0, r1, #1\n"
        ".inst 0x0a000003 @ beq #0x128eec\n"
        ".inst 0xe3520002 @ cmp r2, #2\n"
        ".inst 0x0a000002 @ beq #0x128ef0\n"
        ".inst 0xe3520003 @ cmp r2, #3\n"
        ".inst 0x01a000a1 @ lsreq r0, r1, #1\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe59f3038 @ ldr r3, [pc, #0x38]\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe59fc030 @ ldr ip, [pc, #0x30]\n"
        ".inst 0xe1a00003 @ mov r0, r3\n"
        ".inst 0xe0a23091 @ umlal r3, r2, r1, r0\n"
        ".inst 0xe3a03000 @ mov r3, #0\n"
        ".inst 0xe0a3c091 @ umlal ip, r3, r1, r0\n"
        ".inst 0xe1a02122 @ lsr r2, r2, #2\n"
        ".inst 0xe0422182 @ sub r2, r2, r2, lsl #3\n"
        ".inst 0xe1a00123 @ lsr r0, r3, #2\n"
        ".inst 0xe0912082 @ adds r2, r1, r2, lsl #1\n"
        ".inst 0xe1a00200 @ lsl r0, r0, #4\n"
        ".inst 0x10800002 @ addne r0, r0, r2\n"
        ".inst 0x12800002 @ addne r0, r0, #2\n"
        ".inst 0xe1a000a0 @ lsr r0, r0, #1\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x49249249 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0014d174, 116)
extern "C" __attribute__((naked)) void func_0014d174() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d00f0 @ push {r4, r5, r6, r7}\n"
        ".inst 0xe2806004 @ add r6, r0, #4\n"
        ".inst 0xe3a0c000 @ mov ip, #0\n"
        ".inst 0xe5964000 @ ldr r4, [r6]\n"
        ".inst 0xe3a02003 @ mov r2, #3\n"
        ".inst 0xe1a0000c @ mov r0, ip\n"
        ".inst 0xe1a0100c @ mov r1, ip\n"
        ".inst 0xe3a03004 @ mov r3, #4\n"
        ".inst 0xe3a05001 @ mov r5, #1\n"
        ".inst 0xe1140115 @ tst r4, r5, lsl r1\n"
        ".inst 0x0a000002 @ beq #0x14d1ac\n"
        ".inst 0xe1510002 @ cmp r1, r2\n"
        ".inst 0xe2800001 @ add r0, r0, #1\n"
        ".inst 0x03a0c001 @ moveq ip, #1\n"
        ".inst 0xe2533001 @ subs r3, r3, #1\n"
        ".inst 0xe2811001 @ add r1, r1, #1\n"
        ".inst 0x1afffff7 @ bne #0x14d198\n"
        ".inst 0xe35c0000 @ cmp ip, #0\n"
        ".inst 0x0a000005 @ beq #0x14d1d8\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000003 @ beq #0x14d1d8\n"
        ".inst 0xe0860100 @ add r0, r6, r0, lsl #2\n"
        ".inst 0xed900a00 @ vldr s0, [r0]\n"
        ".inst 0xe8bd00f0 @ pop {r4, r5, r6, r7}\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe8bd00f0 @ pop {r4, r5, r6, r7}\n"
        ".inst 0xed9f0a00 @ vldr s0, [pc]\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x3f800000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001575cc, 116)
extern "C" __attribute__((naked)) void func_001575cc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe3520000 @ cmp r2, #0\n"
        ".inst 0xed2d8b02 @ vpush {d8}\n"
        ".inst 0xe0804201 @ add r4, r0, r1, lsl #4\n"
        ".inst 0xed9f8a15 @ vldr s16, [pc, #0x54]\n"
        ".inst 0x0a000008 @ beq #0x157608\n"
        ".inst 0xe59f0050 @ ldr r0, [pc, #0x50]\n"
        ".inst 0xe2821004 @ add r1, r2, #4\n"
        ".inst 0xeeb00a48 @ vmov.f32 s0, s16\n"
        ".inst 0xe0801190 @ umull r1, r0, r0, r1\n"
        ".inst 0xe1a01120 @ lsr r1, r0, #2\n"
        ".inst 0xe2840024 @ add r0, r4, #0x24\n"
        ".inst 0xeb052b29 @ bl #0x2a22a8\n"
        ".inst 0xecbd8b02 @ vpop {d8}\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeb057629 @ bl #0x2b4eb8\n"
        ".inst 0xe2840024 @ add r0, r4, #0x24\n"
        ".inst 0xe1c000d8 @ ldrd r0, r1, [r0, #8]\n"
        ".inst 0xe1510000 @ cmp r1, r0\n"
        ".inst 0xbafffff7 @ blt #0x157600\n"
        ".inst 0xeeb00a48 @ vmov.f32 s0, s16\n"
        ".inst 0xe2840024 @ add r0, r4, #0x24\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xeb052b1d @ bl #0x2a22a8\n"
        ".inst 0xecbd8b02 @ vpop {d8}\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x00000000 @ bounded tail data\n"
        ".word 0xcccccccd @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00138800, 120)
extern "C" __attribute__((naked)) void func_00138800() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d40f8 @ push {r3, r4, r5, r6, r7, lr}\n"
        ".inst 0xe1a06000 @ mov r6, r0\n"
        ".inst 0xe59f5054 @ ldr r5, [pc, #0x54]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe2851a01 @ add r1, r5, #0x1000\n"
        ".inst 0xe5914218 @ ldr r4, [r1, #0x218]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x15d4103b @ ldrbne r1, [r4, #0x3b]\n"
        ".inst 0x13510000 @ cmpne r1, #0\n"
        ".inst 0x0a00000d @ beq #0x138860\n"
        ".inst 0xe3e02000 @ mvn r2, #0\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe2850e25 @ add r0, r5, #0x250\n"
        ".inst 0xebffe923 @ bl #0x132cc8\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x13a00001 @ movne r0, #1\n"
        ".inst 0x1a000006 @ bne #0x138860\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe58d0000 @ str r0, [sp]\n"
        ".inst 0xe3e03000 @ mvn r3, #0\n"
        ".inst 0xe1a02004 @ mov r2, r4\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe2850e25 @ add r0, r5, #0x250\n"
        ".inst 0xeb05db79 @ bl #0x2af648\n"
        ".inst 0xe8bd80f8 @ pop {r3, r4, r5, r6, r7, pc}\n"
        ".inst 0x004e1f68 @ subeq r1, lr, r8, ror #30\n"
        ".inst 0xe1d005b0 @ ldrh r0, [r0, #0x50]\n"
        ".inst 0xe1d115b0 @ ldrh r1, [r1, #0x50]\n"
        ".inst 0xe0400001 @ sub r0, r0, r1\n"
        ".inst 0xe12fff1e @ bx lr\n"
    );
}

// DECOMP_FUNC(0x0019dfbc, 120)
extern "C" s32 script_vm_func_0019dfbc(void* work) {
    auto* const bytes = static_cast<u8*>(work);
    auto* const method_table = *reinterpret_cast<u32**>(bytes + 0xBCu);
    auto* const handler_table = reinterpret_cast<s32 (**)(void*)>(0x0044DED0u);

    for (;;) {
        const u32 instruction = *reinterpret_cast<u32*>(bytes + 0x18u);
        const u16 handler_id = *reinterpret_cast<u16*>(method_table + instruction);
        const s32 result = handler_table[handler_id](work);

        if (result == 0) {
            *reinterpret_cast<u32*>(bytes + 0xD0u) = 0;
            return 2;
        }
        if (result == 2) {
            ++*reinterpret_cast<u32*>(bytes + 0xCCu);
            ++*reinterpret_cast<u32*>(bytes + 0xD0u);
            return 1;
        }
        if (result == 1) {
            *reinterpret_cast<u32*>(bytes + 0xD0u) = 0;
        }
    }
}

// DECOMP_FUNC(0x0010f674, 124)
extern "C" __attribute__((naked)) void engine_func_0010f674() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe24dd00c @ sub sp, sp, #0xc\n"
        ".inst 0xe3a03000 @ mov r3, #0\n"
        ".inst 0xe58d3000 @ str r3, [sp]\n"
        ".inst 0xe58d3004 @ str r3, [sp, #4]\n"
        ".inst 0xe58d3008 @ str r3, [sp, #8]\n"
        ".inst 0xe1a0300d @ mov r3, sp\n"
        ".inst 0xeb00308e @ bl #0x11b8d0\n"
        ".inst 0xe28dd00c @ add sp, sp, #0xc\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xeb003198 @ bl #0x11bd08\n"
        ".inst 0xe0800100 @ add r0, r0, r0, lsl #2\n"
        ".inst 0xe59f403c @ ldr r4, [pc, #0x3c]\n"
        ".inst 0xe1a00080 @ lsl r0, r0, #1\n"
        ".inst 0xe1a01fc0 @ asr r1, r0, #0x1f\n"
        ".inst 0xe1c401f8 @ strd r0, r1, [r4, #0x18]\n"
        ".inst 0xeb003174 @ bl #0x11bc90\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0x15c40001 @ strbne r0, [r4, #1]\n"
        ".inst 0xe5d41001 @ ldrb r1, [r4, #1]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x1a000003 @ bne #0x10f6e4\n"
        ".inst 0xe594101c @ ldr r1, [r4, #0x1c]\n"
        ".inst 0xe5942018 @ ldr r2, [r4, #0x18]\n"
        ".inst 0xe1911002 @ orrs r1, r1, r2\n"
        ".inst 0x0a000000 @ beq #0x10f6e8\n"
        ".inst 0xe5c40000 @ strb r0, [r4]\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x0044e650 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00130340, 124)
extern "C" __attribute__((naked)) void engine_func_00130340() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4038 @ push {r3, r4, r5, lr}\n"
        ".inst 0xe3520000 @ cmp r2, #0\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0x03a00000 @ moveq r0, #0\n"
        ".inst 0x0a000004 @ beq #0x130368\n"
        ".inst 0xe3520001 @ cmp r2, #1\n"
        ".inst 0x03a00001 @ moveq r0, #1\n"
        ".inst 0x0a000001 @ beq #0x130368\n"
        ".inst 0xe3520002 @ cmp r2, #2\n"
        ".inst 0x03a00002 @ moveq r0, #2\n"
        ".inst 0xe5d4201c @ ldrb r2, [r4, #0x1c]\n"
        ".inst 0xe1a03fc1 @ asr r3, r1, #0x1f\n"
        ".inst 0xe3520000 @ cmp r2, #0\n"
        ".inst 0x0a000007 @ beq #0x130398\n"
        ".inst 0xe58d0000 @ str r0, [sp]\n"
        ".inst 0xe1a02001 @ mov r2, r1\n"
        ".inst 0xe2840004 @ add r0, r4, #4\n"
        ".inst 0xeb05f1a2 @ bl #0x2aca14\n"
        ".inst 0xe5840018 @ str r0, [r4, #0x18]\n"
        ".inst 0xe1a00fc0 @ asr r0, r0, #0x1f\n"
        ".inst 0xe2800001 @ add r0, r0, #1\n"
        ".inst 0xe8bd8038 @ pop {r3, r4, r5, pc}\n"
        ".inst 0xe58d0000 @ str r0, [sp]\n"
        ".inst 0xe1a02001 @ mov r2, r1\n"
        ".inst 0xe2840004 @ add r0, r4, #4\n"
        ".inst 0xeb05f19a @ bl #0x2aca14\n"
        ".inst 0xe1a0100f @ mov r1, pc\n"
        ".inst 0xe1b02fa0 @ lsrs r2, r0, #0x1f\n"
        ".inst 0x1b062e56 @ blne #0x2bbd10\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8038 @ pop {r3, r4, r5, pc}\n"
    );
}

// DECOMP_FUNC(0x0016cd04, 124)
extern "C" __attribute__((naked)) void func_0016cd04() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffffa7 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffffa2 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff9d @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff98 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff93 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0002d1 @ bl #0x16d8b8\n"
        ".inst 0xe28bba02 @ add fp, fp, #0x2000\n"
        ".inst 0xeb0002cf @ bl #0x16d8b8\n"
        ".inst 0xe24bba02 @ sub fp, fp, #0x2000\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0016d068, 124)
extern "C" __attribute__((naked)) void func_0016d068() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffd05 @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffd00 @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcfb @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcf6 @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcf1 @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0000dc @ bl #0x16d448\n"
        ".inst 0xe28bb008 @ add fp, fp, #8\n"
        ".inst 0xeb0000da @ bl #0x16d448\n"
        ".inst 0xe24bb008 @ sub fp, fp, #8\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0016d3cc, 124)
extern "C" __attribute__((naked)) void func_0016d3cc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcd9 @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcd4 @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffccf @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcca @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcc5 @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0000dc @ bl #0x16d7ac\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xeb0000da @ bl #0x16d7ac\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0016d730, 124)
extern "C" __attribute__((naked)) void func_0016d730() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc92 @ bl #0x16c98c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc8d @ bl #0x16c98c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc88 @ bl #0x16c98c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc83 @ bl #0x16c98c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc7e @ bl #0x16c98c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0000c4 @ bl #0x16dab0\n"
        ".inst 0xe28bb002 @ add fp, fp, #2\n"
        ".inst 0xeb0000c2 @ bl #0x16dab0\n"
        ".inst 0xe24bb002 @ sub fp, fp, #2\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0016d83c, 124)
extern "C" __attribute__((naked)) void func_0016d83c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffcd9 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffcd4 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffccf @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffcca @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffcc5 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb000046 @ bl #0x16d9c4\n"
        ".inst 0xe28bba01 @ add fp, fp, #0x1000\n"
        ".inst 0xeb000044 @ bl #0x16d9c4\n"
        ".inst 0xe24bba01 @ sub fp, fp, #0x1000\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0016d948, 124)
extern "C" __attribute__((naked)) void func_0016d948() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc96 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc91 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc8c @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc87 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc82 @ bl #0x16cbb4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb00003e @ bl #0x16dab0\n"
        ".inst 0xe28bbb02 @ add fp, fp, #0x800\n"
        ".inst 0xeb00003c @ bl #0x16dab0\n"
        ".inst 0xe24bbb02 @ sub fp, fp, #0x800\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x00173304, 124)
extern "C" __attribute__((naked)) void func_00173304() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffffa7 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffffa2 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff9d @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff98 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff93 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0002d1 @ bl #0x173eb8\n"
        ".inst 0xe28bbb02 @ add fp, fp, #0x800\n"
        ".inst 0xeb0002cf @ bl #0x173eb8\n"
        ".inst 0xe24bbb02 @ sub fp, fp, #0x800\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x00173668, 124)
extern "C" __attribute__((naked)) void func_00173668() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffd05 @ bl #0x172a90\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffd00 @ bl #0x172a90\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcfb @ bl #0x172a90\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcf6 @ bl #0x172a90\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcf1 @ bl #0x172a90\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0000dc @ bl #0x173a48\n"
        ".inst 0xe28bb008 @ add fp, fp, #8\n"
        ".inst 0xeb0000da @ bl #0x173a48\n"
        ".inst 0xe24bb008 @ sub fp, fp, #8\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x001739cc, 124)
extern "C" __attribute__((naked)) void func_001739cc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcd9 @ bl #0x172d44\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcd4 @ bl #0x172d44\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffccf @ bl #0x172d44\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcca @ bl #0x172d44\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcc5 @ bl #0x172d44\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0000dc @ bl #0x173dac\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xeb0000da @ bl #0x173dac\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x00173d30, 124)
extern "C" __attribute__((naked)) void func_00173d30() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc92 @ bl #0x172f8c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc8d @ bl #0x172f8c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc88 @ bl #0x172f8c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc83 @ bl #0x172f8c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc7e @ bl #0x172f8c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0000c4 @ bl #0x1740b0\n"
        ".inst 0xe28bb002 @ add fp, fp, #2\n"
        ".inst 0xeb0000c2 @ bl #0x1740b0\n"
        ".inst 0xe24bb002 @ sub fp, fp, #2\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x00173e3c, 124)
extern "C" __attribute__((naked)) void func_00173e3c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffcd9 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffcd4 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffccf @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffcca @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffcc5 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb000046 @ bl #0x173fc4\n"
        ".inst 0xe28bbb01 @ add fp, fp, #0x400\n"
        ".inst 0xeb000044 @ bl #0x173fc4\n"
        ".inst 0xe24bbb01 @ sub fp, fp, #0x400\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x00173f48, 124)
extern "C" __attribute__((naked)) void func_00173f48() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc96 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc91 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc8c @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc87 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc82 @ bl #0x1731b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb00003e @ bl #0x1740b0\n"
        ".inst 0xe28bbc02 @ add fp, fp, #0x200\n"
        ".inst 0xeb00003c @ bl #0x1740b0\n"
        ".inst 0xe24bbc02 @ sub fp, fp, #0x200\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x00179904, 124)
extern "C" __attribute__((naked)) void func_00179904() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffffa7 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffffa2 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff9d @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff98 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff93 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0002d1 @ bl #0x17a4b8\n"
        ".inst 0xe28bba01 @ add fp, fp, #0x1000\n"
        ".inst 0xeb0002cf @ bl #0x17a4b8\n"
        ".inst 0xe24bba01 @ sub fp, fp, #0x1000\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x00179c68, 124)
extern "C" __attribute__((naked)) void func_00179c68() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffd05 @ bl #0x179090\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffd00 @ bl #0x179090\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcfb @ bl #0x179090\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcf6 @ bl #0x179090\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcf1 @ bl #0x179090\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0000dc @ bl #0x17a048\n"
        ".inst 0xe28bb008 @ add fp, fp, #8\n"
        ".inst 0xeb0000da @ bl #0x17a048\n"
        ".inst 0xe24bb008 @ sub fp, fp, #8\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x00179fcc, 124)
extern "C" __attribute__((naked)) void func_00179fcc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcd9 @ bl #0x179344\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcd4 @ bl #0x179344\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffccf @ bl #0x179344\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcca @ bl #0x179344\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffcc5 @ bl #0x179344\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0000dc @ bl #0x17a3ac\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xeb0000da @ bl #0x17a3ac\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0017a330, 124)
extern "C" __attribute__((naked)) void func_0017a330() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc92 @ bl #0x17958c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc8d @ bl #0x17958c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc88 @ bl #0x17958c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc83 @ bl #0x17958c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06002 @ mov r6, #2\n"
        ".inst 0xebfffc7e @ bl #0x17958c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0000c4 @ bl #0x17a6b0\n"
        ".inst 0xe28bb002 @ add fp, fp, #2\n"
        ".inst 0xeb0000c2 @ bl #0x17a6b0\n"
        ".inst 0xe24bb002 @ sub fp, fp, #2\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0017a43c, 124)
extern "C" __attribute__((naked)) void func_0017a43c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffcd9 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffcd4 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffccf @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffcca @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffcc5 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb000046 @ bl #0x17a5c4\n"
        ".inst 0xe28bbb02 @ add fp, fp, #0x800\n"
        ".inst 0xeb000044 @ bl #0x17a5c4\n"
        ".inst 0xe24bbb02 @ sub fp, fp, #0x800\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0017a548, 124)
extern "C" __attribute__((naked)) void func_0017a548() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc96 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc91 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc8c @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc87 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffc82 @ bl #0x1797b4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb00003e @ bl #0x17a6b0\n"
        ".inst 0xe28bbb01 @ add fp, fp, #0x400\n"
        ".inst 0xeb00003c @ bl #0x17a6b0\n"
        ".inst 0xe24bbb01 @ sub fp, fp, #0x400\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0010a620, 128)
extern "C" __attribute__((naked)) void ui_func_0010a620() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d0070 @ push {r4, r5, r6}\n"
        ".inst 0xe3a0c000 @ mov ip, #0\n"
        ".inst 0xe59f6050 @ ldr r6, [pc, #0x50]\n"
        ".inst 0xe59f4050 @ ldr r4, [pc, #0x50]\n"
        ".inst 0xe086320c @ add r3, r6, ip, lsl #4\n"
        ".inst 0xe1d350b0 @ ldrh r5, [r3]\n"
        ".inst 0xe1550004 @ cmp r5, r4\n"
        ".inst 0x1a00000a @ bne #0x10a66c\n"
        ".inst 0xe1c300b0 @ strh r0, [r3]\n"
        ".inst 0xe5831004 @ str r1, [r3, #4]\n"
        ".inst 0xe3a0c000 @ mov ip, #0\n"
        ".inst 0xe5c32008 @ strb r2, [r3, #8]\n"
        ".inst 0xe583c00c @ str ip, [r3, #0xc]\n"
        ".inst 0xe1c341b0 @ strh r4, [r3, #0x10]\n"
        ".inst 0xe583c014 @ str ip, [r3, #0x14]\n"
        ".inst 0xe5c3c018 @ strb ip, [r3, #0x18]\n"
        ".inst 0xe583c01c @ str ip, [r3, #0x1c]\n"
        ".inst 0xe8bd0070 @ pop {r4, r5, r6}\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe1550000 @ cmp r5, r0\n"
        ".inst 0x128cc001 @ addne ip, ip, #1\n"
        ".inst 0x1affffed @ bne #0x10a630\n"
        ".inst 0xe8bd0070 @ pop {r4, r5, r6}\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0x00464da8 @ subeq r4, r6, r8, lsr #27\n"
        ".inst 0x0000f890 @ muleq r0, r0, r8\n"
        ".inst 0xe59f000c @ ldr r0, [pc, #0xc]\n"
        ".inst 0xe59011bc @ ldr r1, [r0, #0x1bc]\n"
        ".inst 0xe2811001 @ add r1, r1, #1\n"
        ".inst 0xe58011bc @ str r1, [r0, #0x1bc]\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x004e39e0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00119ac8, 128)
extern "C" __attribute__((naked)) void battle_func_00119ac8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe1a06001 @ mov r6, r1\n"
        ".inst 0xe59f0068 @ ldr r0, [pc, #0x68]\n"
        ".inst 0xe1a07002 @ mov r7, r2\n"
        ".inst 0xe5904000 @ ldr r4, [r0]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a00000b @ beq #0x119b18\n"
        ".inst 0xe5940030 @ ldr r0, [r4, #0x30]\n"
        ".inst 0xeb06964a @ bl #0x2bf41c\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000007 @ beq #0x119b18\n"
        ".inst 0xe5940030 @ ldr r0, [r4, #0x30]\n"
        ".inst 0xeb067696 @ bl #0x2b755c\n"
        ".inst 0xe1500005 @ cmp r0, r5\n"
        ".inst 0x1a000003 @ bne #0x119b18\n"
        ".inst 0xe5940030 @ ldr r0, [r4, #0x30]\n"
        ".inst 0xeb0031c3 @ bl #0x126220\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x119b20\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".inst 0xe5940030 @ ldr r0, [r4, #0x30]\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xeb003200 @ bl #0x126330\n"
        ".inst 0xe5940030 @ ldr r0, [r4, #0x30]\n"
        ".inst 0xe1a02007 @ mov r2, r7\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xeb0031bc @ bl #0x126230\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".word 0x0043ded0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0015250c, 128)
extern "C" __attribute__((naked)) void engine_func_0015250c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe2805014 @ add r5, r0, #0x14\n"
        ".inst 0xe1a06001 @ mov r6, r1\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb05c560 @ bl #0x2c3aa8\n"
        ".inst 0xe5940028 @ ldr r0, [r4, #0x28]\n"
        ".inst 0xe5941020 @ ldr r1, [r4, #0x20]\n"
        ".inst 0xe1510000 @ cmp r1, r0\n"
        ".inst 0x9a000011 @ bls #0x15257c\n"
        ".inst 0xe5942024 @ ldr r2, [r4, #0x24]\n"
        ".inst 0xe0800002 @ add r0, r0, r2\n"
        ".inst 0xeb05d1b3 @ bl #0x2c6c10\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xe7806101 @ str r6, [r0, r1, lsl #2]\n"
        ".inst 0xe5940028 @ ldr r0, [r4, #0x28]\n"
        ".inst 0xe2800001 @ add r0, r0, #1\n"
        ".inst 0xe5840028 @ str r0, [r4, #0x28]\n"
        ".inst 0xe594002c @ ldr r0, [r4, #0x2c]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xda000002 @ ble #0x15256c\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xe2840004 @ add r0, r4, #4\n"
        ".inst 0xeb054806 @ bl #0x2a4588\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb05c52b @ bl #0x2c3a24\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb05c527 @ bl #0x2c3a24\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x001ff988, 128)
extern "C" __attribute__((naked)) void engine_func_001ff988() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4030 @ push {r4, r5, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe24ddf7d @ sub sp, sp, #0x1f4\n"
        ".inst 0xe1a00001 @ mov r0, r1\n"
        ".inst 0xe1a05002 @ mov r5, r2\n"
        ".inst 0xe3a02003 @ mov r2, #3\n"
        ".inst 0xe1a0100d @ mov r1, sp\n"
        ".inst 0xeb015446 @ bl #0x254ac4\n"
        ".inst 0xe3550001 @ cmp r5, #1\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe1a0100d @ mov r1, sp\n"
        ".inst 0x0a000009 @ beq #0x1ff9e0\n"
        ".inst 0xe5840014 @ str r0, [r4, #0x14]\n"
        ".inst 0xe5840018 @ str r0, [r4, #0x18]\n"
        ".inst 0xe584000c @ str r0, [r4, #0xc]\n"
        ".inst 0xe2843008 @ add r3, r4, #8\n"
        ".inst 0xe5840010 @ str r0, [r4, #0x10]\n"
        ".inst 0xe3a02001 @ mov r2, #1\n"
        ".inst 0xe1a00003 @ mov r0, r3\n"
        ".inst 0xeb02efc2 @ bl #0x2bb8e4\n"
        ".inst 0xe28ddf7d @ add sp, sp, #0x1f4\n"
        ".inst 0xe8bd8030 @ pop {r4, r5, pc}\n"
        ".inst 0xe5840014 @ str r0, [r4, #0x14]\n"
        ".inst 0xe5840018 @ str r0, [r4, #0x18]\n"
        ".inst 0xe584000c @ str r0, [r4, #0xc]\n"
        ".inst 0xe2843008 @ add r3, r4, #8\n"
        ".inst 0xe5840010 @ str r0, [r4, #0x10]\n"
        ".inst 0xe3a02002 @ mov r2, #2\n"
        ".inst 0xe1a00003 @ mov r0, r3\n"
        ".inst 0xeb02efb8 @ bl #0x2bb8e4\n"
        ".inst 0xe28ddf7d @ add sp, sp, #0x1f4\n"
        ".inst 0xe8bd8030 @ pop {r4, r5, pc}\n"
    );
}

// DECOMP_FUNC(0x001081c0, 132)
extern "C" __attribute__((naked)) void ui_func_001081c0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xeb06e23f @ bl #0x2c0ac8\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xeb06dfc4 @ bl #0x2c00e8\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a00000e @ bne #0x108218\n"
        ".inst 0xe5d41edc @ ldrb r1, [r4, #0xedc]\n"
        ".inst 0xe2840c0e @ add r0, r4, #0xe00\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x0a00000a @ beq #0x108218\n"
        ".inst 0xe5d010dd @ ldrb r1, [r0, #0xdd]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x0a000007 @ beq #0x108218\n"
        ".inst 0xe5d000e6 @ ldrb r0, [r0, #0xe6]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x15940fdc @ ldrne r0, [r4, #0xfdc]\n"
        ".inst 0x13500000 @ cmpne r0, #0\n"
        ".inst 0x0a000003 @ beq #0x10821c\n"
        ".inst 0xe5d40fd8 @ ldrb r0, [r4, #0xfd8]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x108220\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe59f0018 @ ldr r0, [pc, #0x18]\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xeb06ee5e @ bl #0x2c3ba8\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeb003e9a @ bl #0x117ca4\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x0044ea00 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0015a320, 132)
extern "C" __attribute__((naked)) void engine_func_0015a320() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe2800070 @ add r0, r0, #0x70\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xeb05a5dc @ bl #0x2c3aa8\n"
        ".inst 0xe5940030 @ ldr r0, [r4, #0x30]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x13a01003 @ movne r1, #3\n"
        ".inst 0x0a000004 @ beq #0x15a358\n"
        ".inst 0xe1a02000 @ mov r2, r0\n"
        ".inst 0xe5900014 @ ldr r0, [r0, #0x14]\n"
        ".inst 0xe5c21011 @ strb r1, [r2, #0x11]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1afffffa @ bne #0x15a344\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5840030 @ str r0, [r4, #0x30]\n"
        ".inst 0xe1c403b4 @ strh r0, [r4, #0x34]\n"
        ".inst 0xe1c403b6 @ strh r0, [r4, #0x36]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb05a5ac @ bl #0x2c3a24\n"
        ".inst 0xe1d416bc @ ldrh r1, [r4, #0x6c]\n"
        ".inst 0xe1d400b4 @ ldrh r0, [r4, #4]\n"
        ".inst 0xe3811902 @ orr r1, r1, #0x8000\n"
        ".inst 0xe2800001 @ add r0, r0, #1\n"
        ".inst 0xe1c416bc @ strh r1, [r4, #0x6c]\n"
        ".inst 0xe1c400b4 @ strh r0, [r4, #4]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe5911000 @ ldr r1, [r1]\n"
        ".inst 0xe5801010 @ str r1, [r0, #0x10]\n"
        ".inst 0xe1d016bc @ ldrh r1, [r0, #0x6c]\n"
        ".inst 0xe3811008 @ orr r1, r1, #8\n"
        ".inst 0xe1c016bc @ strh r1, [r0, #0x6c]\n"
        ".inst 0xe12fff1e @ bx lr\n"
    );
}

// DECOMP_FUNC(0x001ed32c, 132)
extern "C" __attribute__((naked)) void engine_func_001ed32c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xed2d8b02 @ vpush {d8}\n"
        ".inst 0xeb0352fb @ bl #0x2c1f28\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a000017 @ bne #0x1ed3a0\n"
        ".inst 0xeb0270be @ bl #0x289640\n"
        ".inst 0xed9f8a18 @ vldr s16, [pc, #0x60]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000008 @ beq #0x1ed374\n"
        ".inst 0xeb0270ba @ bl #0x289640\n"
        ".inst 0xe3500009 @ cmp r0, #9\n"
        ".inst 0x0a00000a @ beq #0x1ed388\n"
        ".inst 0xeb0270b7 @ bl #0x289640\n"
        ".inst 0xe3500015 @ cmp r0, #0x15\n"
        ".inst 0x0a00000d @ beq #0x1ed3a0\n"
        ".inst 0xecbd8b02 @ vpop {d8}\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xeeb00a48 @ vmov.f32 s0, s16\n"
        ".inst 0xe3a0100a @ mov r1, #0xa\n"
        ".inst 0xe3e00000 @ mvn r0, #0\n"
        ".inst 0xe3a02001 @ mov r2, #1\n"
        ".inst 0xea000003 @ b #0x1ed398\n"
        ".inst 0xeeb00a48 @ vmov.f32 s0, s16\n"
        ".inst 0xe3a0100c @ mov r1, #0xc\n"
        ".inst 0xe3e00000 @ mvn r0, #0\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xeb01b06f @ bl #0x25955c\n"
        ".inst 0xeafffff1 @ b #0x1ed368\n"
        ".inst 0xecbd8b02 @ vpop {d8}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x3f4ccccd @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001b42ec, 136)
extern "C" __attribute__((naked)) void func_001b42ec() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3500018 @ cmp r0, #0x18\n"
        ".inst 0x059f0070 @ ldreq r0, [pc, #0x70]\n"
        ".inst 0xe92d0030 @ push {r4, r5}\n"
        ".inst 0x07900101 @ ldreq r0, [r0, r1, lsl #2]\n"
        ".inst 0x0a000011 @ beq #0x1b4348\n"
        ".inst 0xe59f3064 @ ldr r3, [pc, #0x64]\n"
        ".inst 0xe59f5064 @ ldr r5, [pc, #0x64]\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe062c182 @ rsb ip, r2, r2, lsl #3\n"
        ".inst 0xe08c4202 @ add r4, ip, r2, lsl #4\n"
        ".inst 0xe793c104 @ ldr ip, [r3, r4, lsl #2]\n"
        ".inst 0xe37c0001 @ cmn ip, #1\n"
        ".inst 0x0a00000e @ beq #0x1b435c\n"
        ".inst 0xe15c0000 @ cmp ip, r0\n"
        ".inst 0x1a000009 @ bne #0x1b4350\n"
        ".inst 0xe083c104 @ add ip, r3, r4, lsl #2\n"
        ".inst 0xe59cc004 @ ldr ip, [ip, #4]\n"
        ".inst 0xe15c0001 @ cmp ip, r1\n"
        ".inst 0x1a000005 @ bne #0x1b4350\n"
        ".inst 0xe0620182 @ rsb r0, r2, r2, lsl #3\n"
        ".inst 0xe0800202 @ add r0, r0, r2, lsl #4\n"
        ".inst 0xe0830100 @ add r0, r3, r0, lsl #2\n"
        ".inst 0xe280001c @ add r0, r0, #0x1c\n"
        ".inst 0xe8bd0030 @ pop {r4, r5}\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".inst 0xe2822001 @ add r2, r2, #1\n"
        ".inst 0xe1520005 @ cmp r2, r5\n"
        ".inst 0xbaffffeb @ blt #0x1b430c\n"
        ".inst 0xe8bd0030 @ pop {r4, r5}\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x0044cd58 @ bounded tail data\n"
        ".word 0x00448e18 @ bounded tail data\n"
        ".word 0x000003e7 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0011c754, 140)
extern "C" __attribute__((naked)) void engine_func_0011c754() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe59f4070 @ ldr r4, [pc, #0x70]\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb069cd0 @ bl #0x2c3aa8\n"
        ".inst 0xe59f5068 @ ldr r5, [pc, #0x68]\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a00000e @ bne #0x11c7b0\n"
        ".inst 0xeb06937d @ bl #0x2c1570\n"
        ".inst 0xe59f0058 @ ldr r0, [pc, #0x58]\n"
        ".inst 0xeb069ac3 @ bl #0x2c3290\n"
        ".inst 0xe1a02000 @ mov r2, r0\n"
        ".inst 0xe59f104c @ ldr r1, [pc, #0x4c]\n"
        ".inst 0xe59f004c @ ldr r0, [pc, #0x4c]\n"
        ".inst 0xe3a03000 @ mov r3, #0\n"
        ".inst 0xeb069369 @ bl #0x2c153c\n"
        ".inst 0xe1b01fa0 @ lsrs r1, r0, #0x1f\n"
        ".inst 0x0a000004 @ beq #0x11c7b0\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb069c9e @ bl #0x2c3a24\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xe2800001 @ add r0, r0, #1\n"
        ".inst 0xe5850000 @ str r0, [r5]\n"
        ".inst 0xe3a05000 @ mov r5, #0\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb069c96 @ bl #0x2c3a24\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x004e6cd0 @ bounded tail data\n"
        ".word 0x00471b10 @ bounded tail data\n"
        ".word 0x0040b5cc @ bounded tail data\n"
        ".word 0x00472ad8 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0014d960, 140)
extern "C" __attribute__((naked)) void engine_func_0014d960() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe2805014 @ add r5, r0, #0x14\n"
        ".inst 0xe1a06001 @ mov r6, r1\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb05d84b @ bl #0x2c3aa8\n"
        ".inst 0xe5940028 @ ldr r0, [r4, #0x28]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xda000015 @ ble #0x14d9dc\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xe5941024 @ ldr r1, [r4, #0x24]\n"
        ".inst 0xe7900101 @ ldr r0, [r0, r1, lsl #2]\n"
        ".inst 0xe5860000 @ str r0, [r6]\n"
        ".inst 0xe5940024 @ ldr r0, [r4, #0x24]\n"
        ".inst 0xe5941020 @ ldr r1, [r4, #0x20]\n"
        ".inst 0xe2800001 @ add r0, r0, #1\n"
        ".inst 0xeb05e49a @ bl #0x2c6c10\n"
        ".inst 0xe5841024 @ str r1, [r4, #0x24]\n"
        ".inst 0xe5940028 @ ldr r0, [r4, #0x28]\n"
        ".inst 0xe2400001 @ sub r0, r0, #1\n"
        ".inst 0xe5840028 @ str r0, [r4, #0x28]\n"
        ".inst 0xe5940030 @ ldr r0, [r4, #0x30]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xda000002 @ ble #0x14d9cc\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xe284000c @ add r0, r4, #0xc\n"
        ".inst 0xeb055aee @ bl #0x2a4588\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb05d813 @ bl #0x2c3a24\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb05d80f @ bl #0x2c3a24\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x0015976c, 140)
extern "C" __attribute__((naked)) void func_0015976c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1d000dd @ ldrsb r0, [r0, #0xd]\n"
        ".inst 0xe24dd018 @ sub sp, sp, #0x18\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x13500001 @ cmpne r0, #1\n"
        ".inst 0x1a000016 @ bne #0x1597e8\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x15940008 @ ldrne r0, [r4, #8]\n"
        ".inst 0x13500000 @ cmpne r0, #0\n"
        ".inst 0x0a000011 @ beq #0x1597e8\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe1cd50b2 @ strh r5, [sp, #2]\n"
        ".inst 0xe1cd00b0 @ strh r0, [sp]\n"
        ".inst 0xe1d460dd @ ldrsb r6, [r4, #0xd]\n"
        ".inst 0xeb0587fe @ bl #0x2bb7b0\n"
        ".inst 0xe1a0200d @ mov r2, sp\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xebfff26a @ bl #0x15616c\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x15c4500e @ strbne r5, [r4, #0xe]\n"
        ".inst 0xe5d4100e @ ldrb r1, [r4, #0xe]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x1a000002 @ bne #0x1597e0\n"
        ".inst 0xe59f1018 @ ldr r1, [pc, #0x18]\n"
        ".inst 0xe5d11019 @ ldrb r1, [r1, #0x19]\n"
        ".inst 0xe5c4100f @ strb r1, [r4, #0xf]\n"
        ".inst 0xe28dd018 @ add sp, sp, #0x18\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe28dd018 @ add sp, sp, #0x18\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x004e8264 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001599b8, 140)
extern "C" __attribute__((naked)) void func_001599b8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1d000dd @ ldrsb r0, [r0, #0xd]\n"
        ".inst 0xe24dd038 @ sub sp, sp, #0x38\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x13500001 @ cmpne r0, #1\n"
        ".inst 0x1a000016 @ bne #0x159a34\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x15940008 @ ldrne r0, [r4, #8]\n"
        ".inst 0x13500000 @ cmpne r0, #0\n"
        ".inst 0x0a000011 @ beq #0x159a34\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe1cd50b2 @ strh r5, [sp, #2]\n"
        ".inst 0xe1cd00b0 @ strh r0, [sp]\n"
        ".inst 0xe1d460dd @ ldrsb r6, [r4, #0xd]\n"
        ".inst 0xeb05876b @ bl #0x2bb7b0\n"
        ".inst 0xe1a0200d @ mov r2, sp\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xebfff1fe @ bl #0x156208\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x15c4500e @ strbne r5, [r4, #0xe]\n"
        ".inst 0xe5d4100e @ ldrb r1, [r4, #0xe]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x1a000002 @ bne #0x159a2c\n"
        ".inst 0xe59f1018 @ ldr r1, [pc, #0x18]\n"
        ".inst 0xe5d11019 @ ldrb r1, [r1, #0x19]\n"
        ".inst 0xe5c4100f @ strb r1, [r4, #0xf]\n"
        ".inst 0xe28dd038 @ add sp, sp, #0x38\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe28dd038 @ add sp, sp, #0x38\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x004e8264 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00146d68, 144)
extern "C" __attribute__((naked)) void func_00146d68() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe24dd010 @ sub sp, sp, #0x10\n"
        ".inst 0xe1a06002 @ mov r6, r2\n"
        ".inst 0xe28d2028 @ add r2, sp, #0x28\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe59d0034 @ ldr r0, [sp, #0x34]\n"
        ".inst 0xe8921010 @ ldm r2, {r4, ip}\n"
        ".inst 0xe1a07003 @ mov r7, r3\n"
        ".inst 0xe59d8030 @ ldr r8, [sp, #0x30]\n"
        ".inst 0xe1c120d4 @ ldrd r2, r3, [r1, #4]\n"
        ".inst 0xe58d0008 @ str r0, [sp, #8]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe1cd20f0 @ strd r2, r3, [sp]\n"
        ".inst 0xe5913000 @ ldr r3, [r1]\n"
        ".inst 0xe1a02008 @ mov r2, r8\n"
        ".inst 0xe1a0100c @ mov r1, ip\n"
        ".inst 0xeb0022fd @ bl #0x14f9a4\n"
        ".inst 0xe1b01fa0 @ lsrs r1, r0, #0x1f\n"
        ".inst 0x1a00000b @ bne #0x146de4\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0xe1c562f0 @ strd r6, r7, [r5, #0x20]\n"
        ".inst 0x0a00000a @ beq #0x146dec\n"
        ".inst 0xe894000e @ ldm r4, {r1, r2, r3}\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb002348 @ bl #0x14faf0\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe2100102 @ ands r0, r0, #0x80000000\n"
        ".inst 0x5a000004 @ bpl #0x146dec\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb000009 @ bl #0x146e08\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe28dd010 @ add sp, sp, #0x10\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".inst 0xe28dd010 @ add sp, sp, #0x10\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
    );
}

// DECOMP_FUNC(0x001596dc, 144)
extern "C" __attribute__((naked)) void func_001596dc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4030 @ push {r4, r5, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe5d0000c @ ldrb r0, [r0, #0xc]\n"
        ".inst 0xe24dd014 @ sub sp, sp, #0x14\n"
        ".inst 0xe1a04001 @ mov r4, r1\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000002 @ beq #0x159704\n"
        ".inst 0xe1d500dd @ ldrsb r0, [r5, #0xd]\n"
        ".inst 0xe3700001 @ cmn r0, #1\n"
        ".inst 0x0a000002 @ beq #0x159710\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe28dd014 @ add sp, sp, #0x14\n"
        ".inst 0xe8bd8030 @ pop {r4, r5, pc}\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x13540001 @ cmpne r4, #1\n"
        ".inst 0x1afffff9 @ bne #0x159704\n"
        ".inst 0xeb058823 @ bl #0x2bb7b0\n"
        ".inst 0xe1a02004 @ mov r2, r4\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xeb000e2d @ bl #0x15cfe4\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0x0afffff3 @ beq #0x159708\n"
        ".inst 0xe5951004 @ ldr r1, [r5, #4]\n"
        ".inst 0xe3a00002 @ mov r0, #2\n"
        ".inst 0xe1cd00b0 @ strh r0, [sp]\n"
        ".inst 0xe1a01861 @ ror r1, r1, #0x10\n"
        ".inst 0xe58d1008 @ str r1, [sp, #8]\n"
        ".inst 0xeb058817 @ bl #0x2bb7b0\n"
        ".inst 0xe1a0200d @ mov r2, sp\n"
        ".inst 0xe1a01004 @ mov r1, r4\n"
        ".inst 0xebfff283 @ bl #0x15616c\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x15c5400d @ strbne r4, [r5, #0xd]\n"
        ".inst 0xe28dd014 @ add sp, sp, #0x14\n"
        ".inst 0xe8bd8030 @ pop {r4, r5, pc}\n"
    );
}

// DECOMP_FUNC(0x001d1a8c, 144)
extern "C" __attribute__((naked)) void engine_func_001d1a8c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe59f5080 @ ldr r5, [pc, #0x80]\n"
        ".inst 0xe5954000 @ ldr r4, [r5]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a000019 @ beq #0x1d1b08\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xeb0382a1 @ bl #0x2b2530\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a000017 @ bne #0x1d1b10\n"
        ".inst 0xe5d40018 @ ldrb r0, [r4, #0x18]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000014 @ beq #0x1d1b10\n"
        ".inst 0xe5954000 @ ldr r4, [r5]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a00000f @ beq #0x1d1b08\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe5c40018 @ strb r0, [r4, #0x18]\n"
        ".inst 0xe594001c @ ldr r0, [r4, #0x1c]\n"
        ".inst 0xe3a06000 @ mov r6, #0\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000006 @ beq #0x1d1afc\n"
        ".inst 0xeb03cf82 @ bl #0x2c58f0\n"
        ".inst 0xe594001c @ ldr r0, [r4, #0x1c]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000002 @ beq #0x1d1afc\n"
        ".inst 0xeb02b43b @ bl #0x27ebe4\n"
        ".inst 0xeb038289 @ bl #0x2b2520\n"
        ".inst 0xe584601c @ str r6, [r4, #0x1c]\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xeb03ca16 @ bl #0x2c4360\n"
        ".inst 0xe5856000 @ str r6, [r5]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x00433048 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00128610, 148)
extern "C" s32 ui_func_0013b9fc(s16*, s16*, s32, s32, s32, s32);
extern "C" s32 ui_func_0013b8f8(s16*, s16*, s32, s32, s32, s32);
extern "C" s16* func_0013bae0(s16*, s16*, s32, s32, s32, s32);

extern "C" __attribute__((minsize)) u32 func_00128610(
    s16* calibration, s16* output_x, s16* output_y,
    s32 sample_x, s32 sample_y) {
    register s32 sample_x_in_r2 asm("r2") = sample_x;
    register s32 sample_y_in_r3 asm("r3") = sample_y;
    asm volatile("" : "+r"(sample_x_in_r2), "+r"(sample_y_in_r3));
    switch (reinterpret_cast<const u8*>(calibration)[0x0C]) {
    case 0:
        return ui_func_0013b9fc(output_x, output_y, sample_x_in_r2, sample_y_in_r3,
                                calibration[0], calibration[3]);
    case 1:
        return ui_func_0013b8f8(output_x, output_y, sample_x_in_r2, sample_y_in_r3,
                                calibration[1], calibration[4]);
    case 2:
        return reinterpret_cast<u32>(func_0013bae0(
            output_x, output_y, sample_x_in_r2, sample_y_in_r3,
            calibration[2], calibration[5]));
    default:
        return static_cast<u32>(reinterpret_cast<std::uintptr_t>(calibration));
    }
}

// DECOMP_FUNC(0x0013c05c, 148)
extern "C" __attribute__((naked)) void func_0013c05c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe0811000 @ add r1, r1, r0\n"
        ".inst 0xe92d4038 @ push {r3, r4, r5, lr}\n"
        ".inst 0xe2800003 @ add r0, r0, #3\n"
        ".inst 0xe3c13003 @ bic r3, r1, #3\n"
        ".inst 0xe3c04003 @ bic r4, r0, #3\n"
        ".inst 0xe0440003 @ sub r0, r4, r3\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xca000002 @ bgt #0x13c088\n"
        ".inst 0xe0430004 @ sub r0, r3, r4\n"
        ".inst 0xe3500034 @ cmp r0, #0x34\n"
        ".inst 0x2a000001 @ bhs #0x13c090\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8038 @ pop {r3, r4, r5, pc}\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0xe3a05000 @ mov r5, #0\n"
        ".inst 0x0a000007 @ beq #0x13c0bc\n"
        ".inst 0xe5845004 @ str r5, [r4, #4]\n"
        ".inst 0xe59f0040 @ ldr r0, [pc, #0x40]\n"
        ".inst 0xe284101c @ add r1, r4, #0x1c\n"
        ".inst 0xe5845008 @ str r5, [r4, #8]\n"
        ".inst 0xe584101c @ str r1, [r4, #0x1c]\n"
        ".inst 0xe5845018 @ str r5, [r4, #0x18]\n"
        ".inst 0xe5840000 @ str r0, [r4]\n"
        ".inst 0xe5841020 @ str r1, [r4, #0x20]\n"
        ".inst 0xe2840034 @ add r0, r4, #0x34\n"
        ".inst 0xe58d2000 @ str r2, [sp]\n"
        ".inst 0xe1a02000 @ mov r2, r0\n"
        ".inst 0xe59f101c @ ldr r1, [pc, #0x1c]\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb0030ac @ bl #0x148388\n"
        ".inst 0xe1c400dc @ ldrd r0, r1, [r4, #0xc]\n"
        ".inst 0xe284c028 @ add ip, r4, #0x28\n"
        ".inst 0xe88c0023 @ stm ip, {r0, r1, r5}\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe8bd8038 @ pop {r3, r4, r5, pc}\n"
        ".word 0x00420c2c @ bounded tail data\n"
        ".word 0x46524d48 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0014c0d4, 148)
extern "C" __attribute__((naked)) void func_0014c0d4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5c40028 @ strb r0, [r4, #0x28]\n"
        ".inst 0xea000004 @ b #0x14c0fc\n"
        ".inst 0xe2840038 @ add r0, r4, #0x38\n"
        ".inst 0xeb00063e @ bl #0x14d9ec\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0x0a000015 @ beq #0x14c154\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe3a01002 @ mov r1, #2\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb05623b @ bl #0x2a49fc\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0x1a00000e @ bne #0x14c154\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb056234 @ bl #0x2a49fc\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0x1a000007 @ bne #0x14c154\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe1a01002 @ mov r1, r2\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb05622d @ bl #0x2a49fc\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x05d40028 @ ldrbeq r0, [r4, #0x28]\n"
        ".inst 0x03500000 @ cmpeq r0, #0\n"
        ".inst 0x0affffe4 @ beq #0x14c0e8\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".inst 0xe3e01000 @ mvn r1, #0\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe8800006 @ stm r0, {r1, r2}\n"
        ".inst 0xe12fff1e @ bx lr\n"
    );
}

// DECOMP_FUNC(0x0016c8a4, 148)
extern "C" __attribute__((naked)) void func_0016c8a4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffffa3 @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff9e @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff99 @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff94 @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff8f @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb00023d @ bl #0x16d208\n"
        ".inst 0xe28bba02 @ add fp, fp, #0x2000\n"
        ".inst 0xeb00023b @ bl #0x16d208\n"
        ".inst 0xe24bba02 @ sub fp, fp, #0x2000\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb000091 @ bl #0x16cb70\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xeb00008f @ bl #0x16cb70\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0016cadc, 148)
extern "C" __attribute__((naked)) void func_0016cadc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffffa7 @ bl #0x16c98c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffffa2 @ bl #0x16c98c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff9d @ bl #0x16c98c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff98 @ bl #0x16c98c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06010 @ mov r6, #0x10\n"
        ".inst 0xebffff93 @ bl #0x16c98c\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb00028c @ bl #0x16d57c\n"
        ".inst 0xe28bba02 @ add fp, fp, #0x2000\n"
        ".inst 0xeb00028a @ bl #0x16d57c\n"
        ".inst 0xe24bba02 @ sub fp, fp, #0x2000\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb000087 @ bl #0x16cd80\n"
        ".inst 0xe28bb002 @ add fp, fp, #2\n"
        ".inst 0xeb000085 @ bl #0x16cd80\n"
        ".inst 0xe24bb002 @ sub fp, fp, #2\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0016ce20, 148)
extern "C" __attribute__((naked)) void func_0016ce20() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffd97 @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffd92 @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffd8d @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffd88 @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffd83 @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb000052 @ bl #0x16cfd8\n"
        ".inst 0xe28bba01 @ add fp, fp, #0x1000\n"
        ".inst 0xeb000050 @ bl #0x16cfd8\n"
        ".inst 0xe24bba01 @ sub fp, fp, #0x1000\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0000d8 @ bl #0x16d208\n"
        ".inst 0xe28bb008 @ add fp, fp, #8\n"
        ".inst 0xeb0000d6 @ bl #0x16d208\n"
        ".inst 0xe24bb008 @ sub fp, fp, #8\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0016cf44, 148)
extern "C" __attribute__((naked)) void func_0016cf44() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffd4e @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffd49 @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffd44 @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffd3f @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffd3a @ bl #0x16c490\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb00004c @ bl #0x16d0e4\n"
        ".inst 0xe28bbb02 @ add fp, fp, #0x800\n"
        ".inst 0xeb00004a @ bl #0x16d0e4\n"
        ".inst 0xe24bbb02 @ sub fp, fp, #0x800\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0000dc @ bl #0x16d33c\n"
        ".inst 0xe28bb008 @ add fp, fp, #8\n"
        ".inst 0xeb0000da @ bl #0x16d33c\n"
        ".inst 0xe24bb008 @ sub fp, fp, #8\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0016d174, 148)
extern "C" __attribute__((naked)) void func_0016d174() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffd6f @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffd6a @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffd65 @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffd60 @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06008 @ mov r6, #8\n"
        ".inst 0xebfffd5b @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb000056 @ bl #0x16d33c\n"
        ".inst 0xe28bba01 @ add fp, fp, #0x1000\n"
        ".inst 0xeb000054 @ bl #0x16d33c\n"
        ".inst 0xe24bba01 @ sub fp, fp, #0x1000\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0000e0 @ bl #0x16d57c\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xeb0000de @ bl #0x16d57c\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0016d2a8, 148)
extern "C" __attribute__((naked)) void func_0016d2a8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05004 @ mov r5, #4\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffd22 @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05008 @ mov r5, #8\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffd1d @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a0500c @ mov r5, #0xc\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffd18 @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05010 @ mov r5, #0x10\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffd13 @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe3a05014 @ mov r5, #0x14\n"
        ".inst 0xe3a06004 @ mov r6, #4\n"
        ".inst 0xebfffd0e @ bl #0x16c744\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb00004c @ bl #0x16d448\n"
        ".inst 0xe28bbb02 @ add fp, fp, #0x800\n"
        ".inst 0xeb00004a @ bl #0x16d448\n"
        ".inst 0xe24bbb02 @ sub fp, fp, #0x800\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xeb0000dc @ bl #0x16d6a0\n"
        ".inst 0xe28bb004 @ add fp, fp, #4\n"
        ".inst 0xeb0000da @ bl #0x16d6a0\n"
        ".inst 0xe24bb004 @ sub fp, fp, #4\n"
        ".inst 0xe49df004 @ pop {pc}\n"
    );
}

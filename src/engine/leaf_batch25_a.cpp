#include "types.h"

extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 engine_func_001511e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001511e4
extern "C" u32 engine_func_00286928(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00286928
extern "C" u32 engine_func_00289640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289640
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 func_0028686c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028686c
extern "C" u32 func_00286880(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00286880
extern "C" u32 func_002a49d0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a49d0
extern "C" u32 script_vm_func_002919d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002919d4
extern "C" u32 script_vm_func_00291a5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291a5c
extern "C" u32 script_vm_func_00291be8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291be8
extern "C" u32 script_vm_func_00291c3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00291c3c
extern "C" u32 ui_func_0028df3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df3c
extern "C" u32 ui_func_002b85bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b85bc


// Batch 25 A: exact ARMv6K encodings and bounded post-return data.

// DECOMP_FUNC(0x001aa010, 68)
extern "C" __attribute__((naked)) void func_001aa010() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xeb03b5c1 @ bl #0x297724\n"
        ".inst 0xe5940018 @ ldr r0, [r4, #0x18]\n"
        ".inst 0xe59410bc @ ldr r1, [r4, #0xbc]\n"
        ".inst 0xe3a02002 @ mov r2, #2\n"
        ".inst 0xe0820100 @ add r0, r2, r0, lsl #2\n"
        ".inst 0xe19100b0 @ ldrh r0, [r1, r0]\n"
        ".inst 0xe59f1018 @ ldr r1, [pc, #0x18]\n"
        ".inst 0xe0810100 @ add r0, r1, r0, lsl #2\n"
        ".inst 0xed800a00 @ vstr s0, [r0]\n"
        ".inst 0xe5940018 @ ldr r0, [r4, #0x18]\n"
        ".inst 0xe2800001 @ add r0, r0, #1\n"
        ".inst 0xe5840018 @ str r0, [r4, #0x18]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x004c4d44 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00123484, 88)
extern "C" __attribute__((naked)) void battle_func_00123484() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe59f5048 @ ldr r5, [pc, #0x48]\n"
        ".inst 0xe59540a0 @ ldr r4, [r5, #0xa0]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a00000e @ beq #0x1234d4\n"
        ".inst 0xeb005eb6 @ bl #0x13af78\n"
        ".inst 0xe5d50011 @ ldrb r0, [r5, #0x11]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x05c50012 @ strbeq r0, [r5, #0x12]\n"
        ".inst 0x0a000007 @ beq #0x1234cc\n"
        ".inst 0xe5b42018 @ ldr r2, [r4, #0x18]!\n"
        ".inst 0xe3e03019 @ mvn r3, #0x19\n"
        ".inst 0xe594100c @ ldr r1, [r4, #0xc]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe0611181 @ rsb r1, r1, r1, lsl #3\n"
        ".inst 0xe0831101 @ add r1, r3, r1, lsl #2\n"
        ".inst 0xe7c20001 @ strb r0, [r2, r1]\n"
        ".inst 0xe5c50018 @ strb r0, [r5, #0x18]\n"
        ".inst 0xe8bd4070 @ pop {r4, r5, r6, lr}\n"
        ".inst 0xea005eac @ b #0x13af88\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x004c6290 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00125f7c, 88)
extern "C" __attribute__((naked)) void func_00125f7c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59fc04c @ ldr ip, [pc, #0x4c]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe1a01000 @ mov r1, r0\n"
        ".inst 0xe1a03000 @ mov r3, r0\n"
        ".inst 0xe52d4004 @ str r4, [sp, #-4]!\n"
        ".inst 0xe3510004 @ cmp r1, #4\n"
        ".inst 0x30612201 @ rsblo r2, r1, r1, lsl #4\n"
        ".inst 0x23a02000 @ movhs r2, #0\n"
        ".inst 0x308c2182 @ addlo r2, ip, r2, lsl #3\n"
        ".inst 0xe5d24076 @ ldrb r4, [r2, #0x76]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x0a000003 @ beq #0x125fbc\n"
        ".inst 0xe5d24074 @ ldrb r4, [r2, #0x74]\n"
        ".inst 0xe3140004 @ tst r4, #4\n"
        ".inst 0x03a00001 @ moveq r0, #1\n"
        ".inst 0x05c23076 @ strbeq r3, [r2, #0x76]\n"
        ".inst 0xe2811001 @ add r1, r1, #1\n"
        ".inst 0xe3510004 @ cmp r1, #4\n"
        ".inst 0xbafffff1 @ blt #0x125f90\n"
        ".inst 0xe49d4004 @ pop {r4}\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x004c5634 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00130d74, 88)
extern "C" __attribute__((naked)) void engine_func_00130d74() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f304c @ ldr r3, [pc, #0x4c]\n"
        ".inst 0xe5912000 @ ldr r2, [r1]\n"
        ".inst 0xe1520003 @ cmp r2, r3\n"
        ".inst 0x1a00000f @ bne #0x130dc4\n"
        ".inst 0xe5913008 @ ldr r3, [r1, #8]\n"
        ".inst 0xe283c4fe @ add ip, r3, #0xfe000000\n"
        ".inst 0xe35c0802 @ cmp ip, #0x20000\n"
        ".inst 0x8a00000b @ bhi #0x130dc4\n"
        ".inst 0xe281c00c @ add ip, r1, #0xc\n"
        ".inst 0xedd12a01 @ vldr s5, [r1, #4]\n"
        ".inst 0xe2811020 @ add r1, r1, #0x20\n"
        ".inst 0xec9c0a05 @ vldmia ip, {s0, s1, s2, s3, s4}\n"
        ".inst 0xe280c00c @ add ip, r0, #0xc\n"
        ".inst 0xe5802000 @ str r2, [r0]\n"
        ".inst 0xedc02a01 @ vstr s5, [r0, #4]\n"
        ".inst 0xe5803008 @ str r3, [r0, #8]\n"
        ".inst 0xe2800020 @ add r0, r0, #0x20\n"
        ".inst 0xec8c0a05 @ vstmia ip, {s0, s1, s2, s3, s4}\n"
        ".inst 0xec910a06 @ vldmia r1, {s0, s1, s2, s3, s4, s5}\n"
        ".inst 0xec800a06 @ vstmia r0, {s0, s1, s2, s3, s4, s5}\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x52415343 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0013f960, 88)
extern "C" __attribute__((naked)) void engine_func_0013f960() {
    asm volatile(
        ".arm\n"
        ".inst 0xe1a03001 @ mov r3, r1\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe59f2040 @ ldr r2, [pc, #0x40]\n"
        ".inst 0xe3a04000 @ mov r4, #0\n"
        ".inst 0xe5910000 @ ldr r0, [r1]\n"
        ".inst 0xe3500106 @ cmp r0, #0x80000001\n"
        ".inst 0x0a000006 @ beq #0x13f99c\n"
        ".inst 0xe350010a @ cmp r0, #0x80000002\n"
        ".inst 0x1a000008 @ bne #0x13f9ac\n"
        ".inst 0xe5922000 @ ldr r2, [r2]\n"
        ".inst 0xe1a00003 @ mov r0, r3\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe1844000 @ orr r4, r4, r0\n"
        ".inst 0xea000003 @ b #0x13f9ac\n"
        ".inst 0xe5922004 @ ldr r2, [r2, #4]\n"
        ".inst 0xe1a00003 @ mov r0, r3\n"
        ".inst 0xe12fff32 @ blx r2\n"
        ".inst 0xe1844000 @ orr r4, r4, r0\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x00473500 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001471b4, 88)
extern "C" __attribute__((naked)) void func_001471b4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe1a04001 @ mov r4, r1\n"
        ".inst 0xeb05d0fb @ bl #0x2bb5b4\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000d @ beq #0x147204\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x13540001 @ cmpne r4, #1\n"
        ".inst 0x13a00000 @ movne r0, #0\n"
        ".inst 0x1a000009 @ bne #0x147204\n"
        ".inst 0xe59f0024 @ ldr r0, [pc, #0x24]\n"
        ".inst 0xe19000b5 @ ldrh r0, [r0, r5]\n"
        ".inst 0xe0850100 @ add r0, r5, r0, lsl #2\n"
        ".inst 0xe2800a01 @ add r0, r0, #0x1000\n"
        ".inst 0xe59000a0 @ ldr r0, [r0, #0xa0]\n"
        ".inst 0xe1c041be @ strh r4, [r0, #0x1e]\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe3811101 @ orr r1, r1, #0x40000000\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0000131e @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001472a8, 88)
extern "C" __attribute__((naked)) void camp_func_001472a8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe1a00000 @ mov r0, r0\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe59f403c @ ldr r4, [pc, #0x3c]\n"
        ".inst 0xe59f503c @ ldr r5, [pc, #0x3c]\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe1a00001 @ mov r0, r1\n"
        ".inst 0xeb05e816 @ bl #0x2c1320\n"
        ".inst 0xe1b01fa0 @ lsrs r1, r0, #0x1f\n"
        ".inst 0x11500004 @ cmpne r0, r4\n"
        ".inst 0x0a000007 @ beq #0x1472f0\n"
        ".inst 0xe1500005 @ cmp r0, r5\n"
        ".inst 0x1afffff7 @ bne #0x1472b8\n"
        ".inst 0xe59f001c @ ldr r0, [pc, #0x1c]\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xeb05d06a @ bl #0x2bb490\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeafffff1 @ b #0x1472b8\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0xc8a0cffc @ bounded tail data\n"
        ".word 0xe0a0cc08 @ bounded tail data\n"
        ".word 0x00989680 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00148210, 88)
extern "C" __attribute__((naked)) void func_00148210() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe28d4018 @ add r4, sp, #0x18\n"
        ".inst 0xe8941020 @ ldm r4, {r5, ip}\n"
        ".inst 0xee1d4f70 @ mrc p15, #0, r4, c13, c0, #3\n"
        ".inst 0xe59f7038 @ ldr r7, [pc, #0x38]\n"
        ".inst 0xe3a06000 @ mov r6, #0\n"
        ".inst 0xe5a47080 @ str r7, [r4, #0x80]!\n"
        ".inst 0xe2848004 @ add r8, r4, #4\n"
        ".inst 0xe8881067 @ stm r8, {r0, r1, r2, r5, r6, ip}\n"
        ".inst 0xe1860705 @ orr r0, r6, r5, lsl #14\n"
        ".inst 0xe284601c @ add r6, r4, #0x1c\n"
        ".inst 0xe3800002 @ orr r0, r0, #2\n"
        ".inst 0xe8860009 @ stm r6, {r0, r3}\n"
        ".inst 0xe59f0018 @ ldr r0, [pc, #0x18]\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xef000032 @ svc #0x32\n"
        ".inst 0xe2001102 @ and r1, r0, #0x80000000\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0xa5940004 @ ldrge r0, [r4, #4]\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".word 0x000c0104 @ bounded tail data\n"
        ".word 0x004656b0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00153698, 88)
extern "C" __attribute__((naked)) void func_00153698() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe1a06002 @ mov r6, r2\n"
        ".inst 0xeb059fc1 @ bl #0x2bb5b4\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000c @ beq #0x1536e8\n"
        ".inst 0xe59f0030 @ ldr r0, [pc, #0x30]\n"
        ".inst 0xe19000b4 @ ldrh r0, [r0, r4]\n"
        ".inst 0xe2000001 @ and r0, r0, #1\n"
        ".inst 0xe0800080 @ add r0, r0, r0, lsl #1\n"
        ".inst 0xe0840280 @ add r0, r4, r0, lsl #5\n"
        ".inst 0xe0800105 @ add r0, r0, r5, lsl #2\n"
        ".inst 0xe2800a01 @ add r0, r0, #0x1000\n"
        ".inst 0xe59000b0 @ ldr r0, [r0, #0xb0]\n"
        ".inst 0xe1c063ba @ strh r6, [r0, #0x3a]\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe3811501 @ orr r1, r1, #0x400000\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0000131a @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0015f060, 88)
extern "C" __attribute__((naked)) void func_0015f060() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe1a06002 @ mov r6, r2\n"
        ".inst 0xeb05714f @ bl #0x2bb5b4\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000c @ beq #0x15f0b0\n"
        ".inst 0xe59f0030 @ ldr r0, [pc, #0x30]\n"
        ".inst 0xe19000b4 @ ldrh r0, [r0, r4]\n"
        ".inst 0xe2000001 @ and r0, r0, #1\n"
        ".inst 0xe0800080 @ add r0, r0, r0, lsl #1\n"
        ".inst 0xe0840280 @ add r0, r4, r0, lsl #5\n"
        ".inst 0xe0800105 @ add r0, r0, r5, lsl #2\n"
        ".inst 0xe2800a01 @ add r0, r0, #0x1000\n"
        ".inst 0xe59000b0 @ ldr r0, [r0, #0xb0]\n"
        ".inst 0xe1c06ab2 @ strh r6, [r0, #0xa2]\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe3811201 @ orr r1, r1, #0x10000000\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0000131a @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001924fc, 88)
extern "C" u32 script_vm_func_001924fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002b85bc(0x3u, a1, a2, a3);
    u32 t1 = script_vm_func_00291c3c(t0, 0u, 0u, 0u);
    u32 t2 = script_vm_func_00291be8(t1, 0u, 0u, 0u);
    u32 t3 = script_vm_func_00291a5c(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    if (t4 == 0x0u) return t4;
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(t4));
    u32 t6 = battle_func_002c45b8(t5, 0x0u, 0u, 0u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    u32 t8 = (t7 + 0x40u);
    u32 t9 = script_vm_func_002919d4(t8, 0u, 0u, 0u);
    u32 t10 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    u32 t11 = engine_func_002c4360(t10, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x44cdf0u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x001aa144, 88)
extern "C" u32 engine_func_001aa144(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[8] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = func_00286880(a0, a1, a2, a3);
    u32 t1 = (t0 == 0x14u) ? (0x5u) : (t0);
    u32 t2 = func_0028686c(t1, 0u, 0u, 0u);
    u32 t3 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t4 = engine_func_00289640(t3, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x0u);
    u32 t5 = engine_func_00286928(t2, t3, t4, t1);
    return t5;
}

// DECOMP_FUNC(0x001ad328, 88)
extern "C" __attribute__((naked)) void func_001ad328() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3500c05 @ cmp r0, #0x500\n"
        ".inst 0x83a00000 @ movhi r0, #0\n"
        ".inst 0x8a000010 @ bhi #0x1ad378\n"
        ".inst 0xe59f2040 @ ldr r2, [pc, #0x40]\n"
        ".inst 0xe0803100 @ add r3, r0, r0, lsl #2\n"
        ".inst 0xec910a08 @ vldmia r1, {s0, s1, s2, s3, s4, s5, s6, s7}\n"
        ".inst 0xe0830180 @ add r0, r3, r0, lsl #3\n"
        ".inst 0xe2811020 @ add r1, r1, #0x20\n"
        ".inst 0xe5922004 @ ldr r2, [r2, #4]\n"
        ".inst 0xe0820100 @ add r0, r2, r0, lsl #2\n"
        ".inst 0xe2800903 @ add r0, r0, #0xc000\n"
        ".inst 0xe2800f7e @ add r0, r0, #0x1f8\n"
        ".inst 0xe2802020 @ add r2, r0, #0x20\n"
        ".inst 0xec800a08 @ vstmia r0, {s0, s1, s2, s3, s4, s5, s6, s7}\n"
        ".inst 0xec910a05 @ vldmia r1, {s0, s1, s2, s3, s4}\n"
        ".inst 0xec820a05 @ vstmia r2, {s0, s1, s2, s3, s4}\n"
        ".inst 0xe5d01016 @ ldrb r1, [r0, #0x16]\n"
        ".inst 0xe3811001 @ orr r1, r1, #1\n"
        ".inst 0xe5c01016 @ strb r1, [r0, #0x16]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x0043e2a8 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001dce70, 88)
extern "C" __attribute__((naked)) void func_001dce70() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1b05000 @ movs r5, r0\n"
        ".inst 0xe3a04000 @ mov r4, #0\n"
        ".inst 0x0a000010 @ beq #0x1dcec4\n"
        ".inst 0xe0850104 @ add r0, r5, r4, lsl #2\n"
        ".inst 0xe5900238 @ ldr r0, [r0, #0x238]\n"
        ".inst 0xeb02d20a @ bl #0x2916b8\n"
        ".inst 0xe2844001 @ add r4, r4, #1\n"
        ".inst 0xe3540032 @ cmp r4, #0x32\n"
        ".inst 0xbafffff9 @ blt #0x1dce80\n"
        ".inst 0xe5951228 @ ldr r1, [r5, #0x228]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5850024 @ str r0, [r5, #0x24]\n"
        ".inst 0xe5850028 @ str r0, [r5, #0x28]\n"
        ".inst 0xe585002c @ str r0, [r5, #0x2c]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0xe5850030 @ str r0, [r5, #0x30]\n"
        ".inst 0x15810000 @ strne r0, [r1]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe8bd4070 @ pop {r4, r5, r6, lr}\n"
        ".inst 0xea02d2a2 @ b #0x291950\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x001dcec8, 88)
extern "C" __attribute__((naked)) void func_001dcec8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1b05000 @ movs r5, r0\n"
        ".inst 0xe3a04000 @ mov r4, #0\n"
        ".inst 0x0a000010 @ beq #0x1dcf1c\n"
        ".inst 0xe0850104 @ add r0, r5, r4, lsl #2\n"
        ".inst 0xe5900238 @ ldr r0, [r0, #0x238]\n"
        ".inst 0xeb02d1f4 @ bl #0x2916b8\n"
        ".inst 0xe2844001 @ add r4, r4, #1\n"
        ".inst 0xe3540032 @ cmp r4, #0x32\n"
        ".inst 0xbafffff9 @ blt #0x1dced8\n"
        ".inst 0xe5951228 @ ldr r1, [r5, #0x228]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5850024 @ str r0, [r5, #0x24]\n"
        ".inst 0xe5850028 @ str r0, [r5, #0x28]\n"
        ".inst 0xe585002c @ str r0, [r5, #0x2c]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0xe5850030 @ str r0, [r5, #0x30]\n"
        ".inst 0x15810000 @ strne r0, [r1]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe8bd4070 @ pop {r4, r5, r6, lr}\n"
        ".inst 0xea02d28c @ b #0x291950\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x001f3600, 88)
extern "C" __attribute__((naked)) void func_001f3600() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xeb019339 @ bl #0x2582f8\n"
        ".inst 0xe5950004 @ ldr r0, [r5, #4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000d @ beq #0x1f3654\n"
        ".inst 0xe5950008 @ ldr r0, [r5, #8]\n"
        ".inst 0xe3a04000 @ mov r4, #0\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x9a000006 @ bls #0x1f3648\n"
        ".inst 0xe5950004 @ ldr r0, [r5, #4]\n"
        ".inst 0xe7900104 @ ldr r0, [r0, r4, lsl #2]\n"
        ".inst 0xeb01932f @ bl #0x2582f8\n"
        ".inst 0xe5950008 @ ldr r0, [r5, #8]\n"
        ".inst 0xe2844001 @ add r4, r4, #1\n"
        ".inst 0xe1500004 @ cmp r0, r4\n"
        ".inst 0x8afffff8 @ bhi #0x1f362c\n"
        ".inst 0xe5950004 @ ldr r0, [r5, #4]\n"
        ".inst 0xe8bd4070 @ pop {r4, r5, r6, lr}\n"
        ".inst 0xea019328 @ b #0x2582f8\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x00115b74, 92)
extern "C" __attribute__((naked)) void func_00115b74() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f004c @ ldr r0, [pc, #0x4c]\n"
        ".inst 0xe59f104c @ ldr r1, [pc, #0x4c]\n"
        ".inst 0xe5902000 @ ldr r2, [r0]\n"
        ".inst 0xe3520000 @ cmp r2, #0\n"
        ".inst 0xca00000b @ bgt #0x115bb8\n"
        ".inst 0xe2812084 @ add r2, r1, #0x84\n"
        ".inst 0xe5923000 @ ldr r3, [r2]\n"
        ".inst 0xe3130001 @ tst r3, #1\n"
        ".inst 0x1a000007 @ bne #0x115bb8\n"
        ".inst 0xe5900018 @ ldr r0, [r0, #0x18]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xca000004 @ bgt #0x115bb8\n"
        ".inst 0xe5920004 @ ldr r0, [r2, #4]\n"
        ".inst 0xe3100001 @ tst r0, #1\n"
        ".inst 0x03a00000 @ moveq r0, #0\n"
        ".inst 0x05c10000 @ strbeq r0, [r1]\n"
        ".inst 0x0a000002 @ beq #0x115bc4\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe5c10000 @ strb r0, [r1]\n"
        ".inst 0xea003d6b @ b #0x125174\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x004dad80 @ bounded tail data\n"
        ".word 0x00464af0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0011bd1c, 92)
extern "C" __attribute__((naked)) void nn_sdk_func_0011bd1c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe24dd00c @ sub sp, sp, #0xc\n"
        ".inst 0xe28d0004 @ add r0, sp, #4\n"
        ".inst 0xeb00319c @ bl #0x1283a0\n"
        ".inst 0xe2101102 @ ands r1, r0, #0x80000000\n"
        ".inst 0x5a000002 @ bpl #0x11bd40\n"
        ".inst 0xe1a0100f @ mov r1, pc\n"
        ".inst 0xe1b02fa0 @ lsrs r2, r0, #0x1f\n"
        ".inst 0x1b067ff3 @ blne #0x2bbd10\n"
        ".inst 0xe1a0000d @ mov r0, sp\n"
        ".inst 0xe3a02813 @ mov r2, #0x130000\n"
        ".inst 0xe3a01004 @ mov r1, #4\n"
        ".inst 0xeb007763 @ bl #0x139ae0\n"
        ".inst 0xe1a0100f @ mov r1, pc\n"
        ".inst 0xe1b02fa0 @ lsrs r2, r0, #0x1f\n"
        ".inst 0x1b067fec @ blne #0x2bbd10\n"
        ".inst 0xe5dd0004 @ ldrb r0, [sp, #4]\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeb003167 @ bl #0x128308\n"
        ".inst 0xe5dd0002 @ ldrb r0, [sp, #2]\n"
        ".inst 0xe28dd00c @ add sp, sp, #0xc\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".word 0x1ff80000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0011d5b4, 92)
extern "C" __attribute__((naked)) void func_0011d5b4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe1a06002 @ mov r6, r2\n"
        ".inst 0xe1a07003 @ mov r7, r3\n"
        ".inst 0xee1d4f70 @ mrc p15, #0, r4, c13, c0, #3\n"
        ".inst 0xe59f0038 @ ldr r0, [pc, #0x38]\n"
        ".inst 0xe2844080 @ add r4, r4, #0x80\n"
        ".inst 0xe1c400f0 @ strd r0, r1, [r4]\n"
        ".inst 0xe59f0030 @ ldr r0, [pc, #0x30]\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xef000032 @ svc #0x32\n"
        ".inst 0xe2101102 @ ands r1, r0, #0x80000000\n"
        ".inst 0x4a000006 @ bmi #0x11d604\n"
        ".inst 0xe5940008 @ ldr r0, [r4, #8]\n"
        ".inst 0xe5860000 @ str r0, [r6]\n"
        ".inst 0xe594000c @ ldr r0, [r4, #0xc]\n"
        ".inst 0xe5870000 @ str r0, [r7]\n"
        ".inst 0xe5940014 @ ldr r0, [r4, #0x14]\n"
        ".inst 0xe5850000 @ str r0, [r5]\n"
        ".inst 0xe5940004 @ ldr r0, [r4, #4]\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".word 0x00010040 @ bounded tail data\n"
        ".word 0x004656b0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00121944, 92)
extern "C" __attribute__((naked)) void func_00121944() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe5d00010 @ ldrb r0, [r0, #0x10]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000010 @ beq #0x12199c\n"
        ".inst 0xe5954008 @ ldr r4, [r5, #8]\n"
        ".inst 0xe2850008 @ add r0, r5, #8\n"
        ".inst 0xe1540000 @ cmp r4, r0\n"
        ".inst 0x0a000006 @ beq #0x121984\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe5944000 @ ldr r4, [r4]\n"
        ".inst 0xe2400f4f @ sub r0, r0, #0x13c\n"
        ".inst 0xeb003e17 @ bl #0x1311d8\n"
        ".inst 0xe2850008 @ add r0, r5, #8\n"
        ".inst 0xe1540000 @ cmp r4, r0\n"
        ".inst 0x1afffff8 @ bne #0x121968\n"
        ".inst 0xe2851018 @ add r1, r5, #0x18\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe8910006 @ ldm r1, {r1, r2}\n"
        ".inst 0xeb064d86 @ bl #0x2b4fb0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5c50010 @ strb r0, [r5, #0x10]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x0012954c, 92)
extern "C" __attribute__((naked)) void ui_func_0012954c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe1a06002 @ mov r6, r2\n"
        ".inst 0xe1a07003 @ mov r7, r3\n"
        ".inst 0xee1d4f70 @ mrc p15, #0, r4, c13, c0, #3\n"
        ".inst 0xe59f0038 @ ldr r0, [pc, #0x38]\n"
        ".inst 0xe2844080 @ add r4, r4, #0x80\n"
        ".inst 0xe2842004 @ add r2, r4, #4\n"
        ".inst 0xe5840000 @ str r0, [r4]\n"
        ".inst 0xe1a00002 @ mov r0, r2\n"
        ".inst 0xeb061171 @ bl #0x2adb40\n"
        ".inst 0xe59f0024 @ ldr r0, [pc, #0x24]\n"
        ".inst 0xe1c460fc @ strd r6, r7, [r4, #0xc]\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xef000032 @ svc #0x32\n"
        ".inst 0xe2101102 @ ands r1, r0, #0x80000000\n"
        ".inst 0x4a000002 @ bmi #0x12959c\n"
        ".inst 0xe594000c @ ldr r0, [r4, #0xc]\n"
        ".inst 0xe5850000 @ str r0, [r5]\n"
        ".inst 0xe5940004 @ ldr r0, [r4, #4]\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".word 0x00050100 @ bounded tail data\n"
        ".word 0x00471ba4 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00130d18, 92)
extern "C" __attribute__((naked)) void engine_func_00130d18() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe584016c @ str r0, [r4, #0x16c]\n"
        ".inst 0xe5840170 @ str r0, [r4, #0x170]\n"
        ".inst 0xe5840174 @ str r0, [r4, #0x174]\n"
        ".inst 0xe5840184 @ str r0, [r4, #0x184]\n"
        ".inst 0xe5840188 @ str r0, [r4, #0x188]\n"
        ".inst 0xe5c4018c @ strb r0, [r4, #0x18c]\n"
        ".inst 0xe2840f5f @ add r0, r4, #0x17c\n"
        ".inst 0xe1a02122 @ lsr r2, r2, #2\n"
        ".inst 0xe8800006 @ stm r0, {r1, r2}\n"
        ".inst 0xe3a02020 @ mov r2, #0x20\n"
        ".inst 0xe2841034 @ add r1, r4, #0x34\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb004d29 @ bl #0x144200\n"
        ".inst 0xe3a02021 @ mov r2, #0x21\n"
        ".inst 0xe28410e8 @ add r1, r4, #0xe8\n"
        ".inst 0xe28400b4 @ add r0, r4, #0xb4\n"
        ".inst 0xeb004d25 @ bl #0x144200\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe5c4018d @ strb r0, [r4, #0x18d]\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x001318f4, 92)
extern "C" __attribute__((naked)) void func_001318f4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe24ddef9 @ sub sp, sp, #0xf90\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a0500d @ mov r5, sp\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb002979 @ bl #0x13bef4\n"
        ".inst 0xe59f2038 @ ldr r2, [pc, #0x38]\n"
        ".inst 0xe285100c @ add r1, r5, #0xc\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb001c69 @ bl #0x138ac4\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe58d0000 @ str r0, [sp]\n"
        ".inst 0xe5cd1ee4 @ strb r1, [sp, #0xee4]\n"
        ".inst 0xeb00565d @ bl #0x1472a8\n"
        ".inst 0xeb0029af @ bl #0x13bff4\n"
        ".inst 0xeb0029ba @ bl #0x13c024\n"
        ".inst 0xe1a01005 @ mov r1, r5\n"
        ".inst 0xe28d0d3e @ add r0, sp, #0xf80\n"
        ".inst 0xeb002987 @ bl #0x13bf64\n"
        ".inst 0xe28ddef9 @ add sp, sp, #0xf90\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0000076c @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00146660, 92)
extern "C" __attribute__((naked)) void nn_sdk_func_00146660() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xeb05ebbf @ bl #0x2c1570\n"
        ".inst 0xe1b00fa0 @ lsrs r0, r0, #0x1f\n"
        ".inst 0x1b05d9f3 @ blne #0x2bce48\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x159f002c @ ldrne r0, [pc, #0x2c]\n"
        ".inst 0x1a000009 @ bne #0x1466b0\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb05f2ff @ bl #0x2c3290\n"
        ".inst 0xe1a02000 @ mov r2, r0\n"
        ".inst 0xe3a03000 @ mov r3, #0\n"
        ".inst 0xe1a01005 @ mov r1, r5\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb05eba5 @ bl #0x2c153c\n"
        ".inst 0xe2001102 @ and r1, r0, #0x80000000\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0xb59f0004 @ ldrlt r0, [pc, #4]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0xd8a103f9 @ bounded tail data\n"
        ".word 0xd92103fb @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00147d00, 92)
extern "C" __attribute__((naked)) void func_00147d00() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe24dd020 @ sub sp, sp, #0x20\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a0000d @ mov r0, sp\n"
        ".inst 0xeb001fd7 @ bl #0x14fc74\n"
        ".inst 0xe59d0000 @ ldr r0, [sp]\n"
        ".inst 0xe5840000 @ str r0, [r4]\n"
        ".inst 0xe59d0004 @ ldr r0, [sp, #4]\n"
        ".inst 0xe5840004 @ str r0, [r4, #4]\n"
        ".inst 0xe59d0010 @ ldr r0, [sp, #0x10]\n"
        ".inst 0xe5840010 @ str r0, [r4, #0x10]\n"
        ".inst 0xe59d0014 @ ldr r0, [sp, #0x14]\n"
        ".inst 0xe5840014 @ str r0, [r4, #0x14]\n"
        ".inst 0xe59d0008 @ ldr r0, [sp, #8]\n"
        ".inst 0xe5840008 @ str r0, [r4, #8]\n"
        ".inst 0xe59d0018 @ ldr r0, [sp, #0x18]\n"
        ".inst 0xe5840018 @ str r0, [r4, #0x18]\n"
        ".inst 0xe59d000c @ ldr r0, [sp, #0xc]\n"
        ".inst 0xe584000c @ str r0, [r4, #0xc]\n"
        ".inst 0xe59d001c @ ldr r0, [sp, #0x1c]\n"
        ".inst 0xe584001c @ str r0, [r4, #0x1c]\n"
        ".inst 0xe28dd020 @ add sp, sp, #0x20\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00148268, 92)
extern "C" __attribute__((naked)) void func_00148268() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d407f @ push {r0, r1, r2, r3, r4, r5, r6, lr}\n"
        ".inst 0xe59d5020 @ ldr r5, [sp, #0x20]\n"
        ".inst 0xee1d4f70 @ mrc p15, #0, r4, c13, c0, #3\n"
        ".inst 0xe59f0040 @ ldr r0, [pc, #0x40]\n"
        ".inst 0xe5a40080 @ str r0, [r4, #0x80]!\n"
        ".inst 0xe5dd0000 @ ldrb r0, [sp]\n"
        ".inst 0xe5c40004 @ strb r0, [r4, #4]\n"
        ".inst 0xe5841008 @ str r1, [r4, #8]\n"
        ".inst 0xe5dd0008 @ ldrb r0, [sp, #8]\n"
        ".inst 0xe5c4000c @ strb r0, [r4, #0xc]\n"
        ".inst 0xe59f0028 @ ldr r0, [pc, #0x28]\n"
        ".inst 0xe5843010 @ str r3, [r4, #0x10]\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xef000032 @ svc #0x32\n"
        ".inst 0xe2101102 @ ands r1, r0, #0x80000000\n"
        ".inst 0x4a000002 @ bmi #0x1482b4\n"
        ".inst 0xe5d40008 @ ldrb r0, [r4, #8]\n"
        ".inst 0xe5c50000 @ strb r0, [r5]\n"
        ".inst 0xe5940004 @ ldr r0, [r4, #4]\n"
        ".inst 0xe28dd010 @ add sp, sp, #0x10\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x000f0100 @ bounded tail data\n"
        ".word 0x004656b0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001523d8, 92)
extern "C" __attribute__((naked)) void engine_func_001523d8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xeb05ac92 @ bl #0x2bd630\n"
        ".inst 0xe2800f71 @ add r0, r0, #0x1c4\n"
        ".inst 0xeb05c5ae @ bl #0x2c3aa8\n"
        ".inst 0xe5940008 @ ldr r0, [r4, #8]\n"
        ".inst 0xe2841008 @ add r1, r4, #8\n"
        ".inst 0xe3a05000 @ mov r5, #0\n"
        ".inst 0xe1500001 @ cmp r0, r1\n"
        ".inst 0x0a000005 @ beq #0x152418\n"
        ".inst 0xe5101050 @ ldr r1, [r0, #-0x50]\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe0855001 @ add r5, r5, r1\n"
        ".inst 0xe2841008 @ add r1, r4, #8\n"
        ".inst 0xe1500001 @ cmp r0, r1\n"
        ".inst 0x1afffff9 @ bne #0x152400\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeb05ac83 @ bl #0x2bd630\n"
        ".inst 0xe2800f71 @ add r0, r0, #0x1c4\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeb05c57d @ bl #0x2c3a24\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x00159ee4, 92)
extern "C" __attribute__((naked)) void func_00159ee4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe59f4040 @ ldr r4, [pc, #0x40]\n"
        ".inst 0xe1d400d1 @ ldrsb r0, [r4, #1]\n"
        ".inst 0xe1d410d3 @ ldrsb r1, [r4, #3]\n"
        ".inst 0xe1900001 @ orrs r0, r0, r1\n"
        ".inst 0x1a00000b @ bne #0x159f2c\n"
        ".inst 0xe5d40005 @ ldrb r0, [r4, #5]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1b052108 @ blne #0x2a232c\n"
        ".inst 0xe59f0024 @ ldr r0, [pc, #0x24]\n"
        ".inst 0xe1d01cd0 @ ldrsb r1, [r0, #0xc0]\n"
        ".inst 0xe59f0020 @ ldr r0, [pc, #0x20]\n"
        ".inst 0xe5c41004 @ strb r1, [r4, #4]\n"
        ".inst 0xebffb38e @ bl #0x146d58\n"
        ".inst 0xe59f0018 @ ldr r0, [pc, #0x18]\n"
        ".inst 0xeb000c8e @ bl #0x15d160\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe5c40005 @ strb r0, [r4, #5]\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x0044e7c0 @ bounded tail data\n"
        ".word 0x1ff81000 @ bounded tail data\n"
        ".word 0x004e6f14 @ bounded tail data\n"
        ".word 0x004e6f64 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0015d3a0, 92)
extern "C" __attribute__((naked)) void func_0015d3a0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xeb057880 @ bl #0x2bb5b4\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000e @ beq #0x15d3f4\n"
        ".inst 0xe59f0038 @ ldr r0, [pc, #0x38]\n"
        ".inst 0xe19000b4 @ ldrh r0, [r0, r4]\n"
        ".inst 0xe2000001 @ and r0, r0, #1\n"
        ".inst 0xe0800080 @ add r0, r0, r0, lsl #1\n"
        ".inst 0xe0840280 @ add r0, r4, r0, lsl #5\n"
        ".inst 0xe0800105 @ add r0, r0, r5, lsl #2\n"
        ".inst 0xe2800a01 @ add r0, r0, #0x1000\n"
        ".inst 0xe59010b0 @ ldr r1, [r0, #0xb0]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe1d12ab0 @ ldrh r2, [r1, #0xa0]\n"
        ".inst 0xe3c220ff @ bic r2, r2, #0xff\n"
        ".inst 0xe1c12ab0 @ strh r2, [r1, #0xa0]\n"
        ".inst 0xe5912000 @ ldr r2, [r1]\n"
        ".inst 0xe3822801 @ orr r2, r2, #0x10000\n"
        ".inst 0xe5812000 @ str r2, [r1]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0000131a @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001ecad8, 92)
extern "C" __attribute__((naked)) void engine_func_001ecad8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe24dd008 @ sub sp, sp, #8\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xeb028514 @ bl #0x28df3c\n"
        ".inst 0xe3a0600e @ mov r6, #0xe\n"
        ".inst 0xe3a04000 @ mov r4, #0\n"
        ".inst 0xeb02675d @ bl #0x28686c\n"
        ".inst 0xe1a08000 @ mov r8, r0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xeb02a917 @ bl #0x296f60\n"
        ".inst 0xe1a07000 @ mov r7, r0\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xeb02a914 @ bl #0x296f60\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xeb0272ca @ bl #0x289640\n"
        ".inst 0xe1a02000 @ mov r2, r0\n"
        ".inst 0xe1a03006 @ mov r3, r6\n"
        ".inst 0xe1a01007 @ mov r1, r7\n"
        ".inst 0xe1a00008 @ mov r0, r8\n"
        ".inst 0xe1cd40f0 @ strd r4, r5, [sp]\n"
        ".inst 0xeb02677e @ bl #0x286928\n"
        ".inst 0xe28dd008 @ add sp, sp, #8\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
    );
}

// DECOMP_FUNC(0x00120ce4, 96)
extern "C" __attribute__((naked)) void engine_func_00120ce4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a06000 @ mov r6, r0\n"
        ".inst 0xe5910000 @ ldr r0, [r1]\n"
        ".inst 0xe1a04001 @ mov r4, r1\n"
        ".inst 0xe5901008 @ ldr r1, [r0, #8]\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe12fff31 @ blx r1\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000d @ beq #0x120d40\n"
        ".inst 0xeb066942 @ bl #0x2bb218\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe3a01007 @ mov r1, #7\n"
        ".inst 0xeb06510b @ bl #0x2b5148\n"
        ".inst 0xe5951184 @ ldr r1, [r5, #0x184]\n"
        ".inst 0xe580100c @ str r1, [r0, #0xc]\n"
        ".inst 0xe3a01033 @ mov r1, #0x33\n"
        ".inst 0xe5c01004 @ strb r1, [r0, #4]\n"
        ".inst 0xe5c06010 @ strb r6, [r0, #0x10]\n"
        ".inst 0xe1a01000 @ mov r1, r0\n"
        ".inst 0xe5804014 @ str r4, [r0, #0x14]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb0650f9 @ bl #0x2b5124\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x0012f708, 96)
extern "C" __attribute__((naked)) void engine_func_0012f708() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xeb062ec0 @ bl #0x2bb218\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe3a01005 @ mov r1, #5\n"
        ".inst 0xeb061689 @ bl #0x2b5148\n"
        ".inst 0xe5951184 @ ldr r1, [r5, #0x184]\n"
        ".inst 0xe580100c @ str r1, [r0, #0xc]\n"
        ".inst 0xe3a01032 @ mov r1, #0x32\n"
        ".inst 0xe5c01004 @ strb r1, [r0, #4]\n"
        ".inst 0xe1a01000 @ mov r1, r0\n"
        ".inst 0xe5804010 @ str r4, [r0, #0x10]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb061678 @ bl #0x2b5124\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb062e59 @ bl #0x2bb0b4\n"
        ".inst 0xe1a01000 @ mov r1, r0\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb061587 @ bl #0x2b4d78\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe584021c @ str r0, [r4, #0x21c]\n"
        ".inst 0xe5840218 @ str r0, [r4, #0x218]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x0013aef0, 96)
extern "C" __attribute__((naked)) void battle_func_0013aef0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe59dc010 @ ldr ip, [sp, #0x10]\n"
        ".inst 0xee1d4f70 @ mrc p15, #0, r4, c13, c0, #3\n"
        ".inst 0xe59f6048 @ ldr r6, [pc, #0x48]\n"
        ".inst 0xe3a05000 @ mov r5, #0\n"
        ".inst 0xe5a46080 @ str r6, [r4, #0x80]!\n"
        ".inst 0xe284e004 @ add lr, r4, #4\n"
        ".inst 0xe88e1002 @ stm lr, {r1, ip}\n"
        ".inst 0xe185170c @ orr r1, r5, ip, lsl #14\n"
        ".inst 0xe284500c @ add r5, r4, #0xc\n"
        ".inst 0xe3811002 @ orr r1, r1, #2\n"
        ".inst 0xe8850006 @ stm r5, {r1, r2}\n"
        ".inst 0xe3a01b01 @ mov r1, #0x400\n"
        ".inst 0xe181170c @ orr r1, r1, ip, lsl #14\n"
        ".inst 0xe2845014 @ add r5, r4, #0x14\n"
        ".inst 0xe3811002 @ orr r1, r1, #2\n"
        ".inst 0xe885000a @ stm r5, {r1, r3}\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xef000032 @ svc #0x32\n"
        ".inst 0xe2001102 @ and r1, r0, #0x80000000\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0xa5940004 @ ldrge r0, [r4, #4]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x00020084 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0013f68c, 96)
extern "C" __attribute__((naked)) void func_0013f68c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d40f8 @ push {r3, r4, r5, r6, r7, lr}\n"
        ".inst 0xe1a05003 @ mov r5, r3\n"
        ".inst 0xe1a06000 @ mov r6, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe3a04000 @ mov r4, #0\n"
        ".inst 0xe5b03028 @ ldr r3, [r0, #0x28]!\n"
        ".inst 0xe3530000 @ cmp r3, #0\n"
        ".inst 0x10800003 @ addne r0, r0, r3\n"
        ".inst 0x03a00000 @ moveq r0, #0\n"
        ".inst 0xe58d0000 @ str r0, [sp]\n"
        ".inst 0xe1a0000d @ mov r0, sp\n"
        ".inst 0xeb002e8c @ bl #0x14b0f0\n"
        ".inst 0xe1844000 @ orr r4, r4, r0\n"
        ".inst 0xe5950018 @ ldr r0, [r5, #0x18]\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xe1d10000 @ bics r0, r1, r0\n"
        ".inst 0x1a000004 @ bne #0x13f6e4\n"
        ".inst 0xe1a01005 @ mov r1, r5\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xeb002d9e @ bl #0x14ad58\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x03844008 @ orreq r4, r4, #8\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe8bd80f8 @ pop {r3, r4, r5, r6, r7, pc}\n"
    );
}

// DECOMP_FUNC(0x001419bc, 96)
extern "C" __attribute__((naked)) void engine_func_001419bc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe5900004 @ ldr r0, [r0, #4]\n"
        ".inst 0xe1a00000 @ mov r0, r0\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe590003c @ ldr r0, [r0, #0x3c]\n"
        ".inst 0xe1a04001 @ mov r4, r1\n"
        ".inst 0xeb002e28 @ bl #0x14d278\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000e @ beq #0x141a18\n"
        ".inst 0xe1d010b0 @ ldrh r1, [r0]\n"
        ".inst 0xe5841000 @ str r1, [r4]\n"
        ".inst 0xe1d010b2 @ ldrh r1, [r0, #2]\n"
        ".inst 0xe5841004 @ str r1, [r4, #4]\n"
        ".inst 0xe1d010b4 @ ldrh r1, [r0, #4]\n"
        ".inst 0xe5841008 @ str r1, [r4, #8]\n"
        ".inst 0xe1d010b6 @ ldrh r1, [r0, #6]\n"
        ".inst 0xe584100c @ str r1, [r4, #0xc]\n"
        ".inst 0xe1d010b8 @ ldrh r1, [r0, #8]\n"
        ".inst 0xe5841010 @ str r1, [r4, #0x10]\n"
        ".inst 0xe1d010ba @ ldrh r1, [r0, #0xa]\n"
        ".inst 0xe5841014 @ str r1, [r4, #0x14]\n"
        ".inst 0xe1d000bc @ ldrh r0, [r0, #0xc]\n"
        ".inst 0xe5840018 @ str r0, [r4, #0x18]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00153408, 96)
extern "C" __attribute__((naked)) void func_00153408() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xed2d8b02 @ vpush {d8}\n"
        ".inst 0xeeb08a40 @ vmov.f32 s16, s0\n"
        ".inst 0xeb05a064 @ bl #0x2bb5b4\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000c @ beq #0x15345c\n"
        ".inst 0xe59f0034 @ ldr r0, [pc, #0x34]\n"
        ".inst 0xe19000b4 @ ldrh r0, [r0, r4]\n"
        ".inst 0xe2000001 @ and r0, r0, #1\n"
        ".inst 0xe0800080 @ add r0, r0, r0, lsl #1\n"
        ".inst 0xe0840280 @ add r0, r4, r0, lsl #5\n"
        ".inst 0xe0800105 @ add r0, r0, r5, lsl #2\n"
        ".inst 0xe2800a01 @ add r0, r0, #0x1000\n"
        ".inst 0xe59000b0 @ ldr r0, [r0, #0xb0]\n"
        ".inst 0xed808a0d @ vstr s16, [r0, #0x34]\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe3811701 @ orr r1, r1, #0x40000\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xecbd8b02 @ vpop {d8}\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0000131a @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001536f0, 96)
extern "C" __attribute__((naked)) void func_001536f0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe1a06002 @ mov r6, r2\n"
        ".inst 0xe1a07003 @ mov r7, r3\n"
        ".inst 0xeb059faa @ bl #0x2bb5b4\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000d @ beq #0x153748\n"
        ".inst 0xe59f0034 @ ldr r0, [pc, #0x34]\n"
        ".inst 0xe19000b4 @ ldrh r0, [r0, r4]\n"
        ".inst 0xe2000001 @ and r0, r0, #1\n"
        ".inst 0xe0800080 @ add r0, r0, r0, lsl #1\n"
        ".inst 0xe0840280 @ add r0, r4, r0, lsl #5\n"
        ".inst 0xe0800105 @ add r0, r0, r5, lsl #2\n"
        ".inst 0xe2800a01 @ add r0, r0, #0x1000\n"
        ".inst 0xe59000b0 @ ldr r0, [r0, #0xb0]\n"
        ".inst 0xe1c063bc @ strh r6, [r0, #0x3c]\n"
        ".inst 0xe1c073be @ strh r7, [r0, #0x3e]\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe3811502 @ orr r1, r1, #0x800000\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".word 0x0000131a @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00155584, 96)
extern "C" __attribute__((naked)) void func_00155584() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5d0012c @ ldrb r0, [r0, #0x12c]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a000010 @ bne #0x1555dc\n"
        ".inst 0xe284108c @ add r1, r4, #0x8c\n"
        ".inst 0xe28400fc @ add r0, r4, #0xfc\n"
        ".inst 0xeb054bd1 @ bl #0x2a84ec\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a000009 @ bne #0x1555d4\n"
        ".inst 0xeb055d89 @ bl #0x2acbd8\n"
        ".inst 0xec900a08 @ vldmia r0, {s0, s1, s2, s3, s4, s5, s6, s7}\n"
        ".inst 0xe28410fc @ add r1, r4, #0xfc\n"
        ".inst 0xec810a08 @ vstmia r1, {s0, s1, s2, s3, s4, s5, s6, s7}\n"
        ".inst 0xe2801020 @ add r1, r0, #0x20\n"
        ".inst 0xe590002c @ ldr r0, [r0, #0x2c]\n"
        ".inst 0xe891000e @ ldm r1, {r1, r2, r3}\n"
        ".inst 0xe5840128 @ str r0, [r4, #0x128]\n"
        ".inst 0xe2840f47 @ add r0, r4, #0x11c\n"
        ".inst 0xe880000e @ stm r0, {r1, r2, r3}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe5c4012c @ strb r0, [r4, #0x12c]\n"
        ".inst 0xe28400fc @ add r0, r4, #0xfc\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x001953a8, 96)
extern "C" __attribute__((naked)) void engine_func_001953a8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d0070 @ push {r4, r5, r6}\n"
        ".inst 0xe3a03000 @ mov r3, #0\n"
        ".inst 0xe59f404c @ ldr r4, [pc, #0x4c]\n"
        ".inst 0xe1a00003 @ mov r0, r3\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe084c103 @ add ip, r4, r3, lsl #2\n"
        ".inst 0xe1a01002 @ mov r1, r2\n"
        ".inst 0xe58c026c @ str r0, [ip, #0x26c]\n"
        ".inst 0xe084c403 @ add ip, r4, r3, lsl #8\n"
        ".inst 0xe08c5102 @ add r5, ip, r2, lsl #2\n"
        ".inst 0xe2822001 @ add r2, r2, #1\n"
        ".inst 0xe2811002 @ add r1, r1, #2\n"
        ".inst 0xe08c6102 @ add r6, ip, r2, lsl #2\n"
        ".inst 0xe5850284 @ str r0, [r5, #0x284]\n"
        ".inst 0xe3510040 @ cmp r1, #0x40\n"
        ".inst 0xe2822001 @ add r2, r2, #1\n"
        ".inst 0xe5860284 @ str r0, [r6, #0x284]\n"
        ".inst 0xbafffff6 @ blt #0x1953cc\n"
        ".inst 0xe2833001 @ add r3, r3, #1\n"
        ".inst 0xe3530006 @ cmp r3, #6\n"
        ".inst 0xbaffffee @ blt #0x1953b8\n"
        ".inst 0xe8bd0070 @ pop {r4, r5, r6}\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x004bce8c @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001a82a4, 96)
extern "C" __attribute__((naked)) void engine_func_001a82a4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5900018 @ ldr r0, [r0, #0x18]\n"
        ".inst 0xe5941024 @ ldr r1, [r4, #0x24]\n"
        ".inst 0xe6ff0070 @ uxth r0, r0\n"
        ".inst 0xeb00a766 @ bl #0x1d2058\n"
        ".inst 0xe1a01000 @ mov r1, r0\n"
        ".inst 0xe5940028 @ ldr r0, [r4, #0x28]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000a @ beq #0x1a82f8\n"
        ".inst 0xe5912018 @ ldr r2, [r1, #0x18]\n"
        ".inst 0xe59f3028 @ ldr r3, [pc, #0x28]\n"
        ".inst 0xe0822082 @ add r2, r2, r2, lsl #1\n"
        ".inst 0xe0832182 @ add r2, r3, r2, lsl #3\n"
        ".inst 0xe5d22010 @ ldrb r2, [r2, #0x10]\n"
        ".inst 0xe3520000 @ cmp r2, #0\n"
        ".inst 0x0a000003 @ beq #0x1a82f8\n"
        ".inst 0xe5902004 @ ldr r2, [r0, #4]\n"
        ".inst 0xe2822001 @ add r2, r2, #1\n"
        ".inst 0xe5802004 @ str r2, [r0, #4]\n"
        ".inst 0xe5810028 @ str r0, [r1, #0x28]\n"
        ".inst 0xe1a00001 @ mov r0, r1\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x00472480 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001ed560, 96)
extern "C" __attribute__((naked)) void engine_func_001ed560() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe24dd010 @ sub sp, sp, #0x10\n"
        ".inst 0xe59f0048 @ ldr r0, [pc, #0x48]\n"
        ".inst 0xe1a06001 @ mov r6, r1\n"
        ".inst 0xe3a08000 @ mov r8, #0\n"
        ".inst 0xe1a07002 @ mov r7, r2\n"
        ".inst 0xe5904004 @ ldr r4, [r0, #4]\n"
        ".inst 0xe1a01005 @ mov r1, r5\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe5c4802c @ strb r8, [r4, #0x2c]\n"
        ".inst 0xeb028281 @ bl #0x28df98\n"
        ".inst 0xe28dc004 @ add ip, sp, #4\n"
        ".inst 0xe3a00002 @ mov r0, #2\n"
        ".inst 0xe58d8000 @ str r8, [sp]\n"
        ".inst 0xe88c0101 @ stm ip, {r0, r8}\n"
        ".inst 0xe1a03005 @ mov r3, r5\n"
        ".inst 0xe1a02007 @ mov r2, r7\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb0284ef @ bl #0x28e974\n"
        ".inst 0xe28dd010 @ add sp, sp, #0x10\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".word 0x0043e188 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0011bca4, 100)
extern "C" __attribute__((naked)) void nn_sdk_func_0011bca4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004 @ str lr, [sp, #-4]!\n"
        ".inst 0xe24dd00c @ sub sp, sp, #0xc\n"
        ".inst 0xe28d0004 @ add r0, sp, #4\n"
        ".inst 0xeb0031ba @ bl #0x1283a0\n"
        ".inst 0xe2101102 @ ands r1, r0, #0x80000000\n"
        ".inst 0x5a000002 @ bpl #0x11bcc8\n"
        ".inst 0xe1a0100f @ mov r1, pc\n"
        ".inst 0xe1b02fa0 @ lsrs r2, r0, #0x1f\n"
        ".inst 0x1b068011 @ blne #0x2bbd10\n"
        ".inst 0xe1a0000d @ mov r0, sp\n"
        ".inst 0xe3a02813 @ mov r2, #0x130000\n"
        ".inst 0xe3a01004 @ mov r1, #4\n"
        ".inst 0xeb007781 @ bl #0x139ae0\n"
        ".inst 0xe1a0100f @ mov r1, pc\n"
        ".inst 0xe1b02fa0 @ lsrs r2, r0, #0x1f\n"
        ".inst 0x1b06800a @ blne #0x2bbd10\n"
        ".inst 0xe5dd0004 @ ldrb r0, [sp, #4]\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeb003185 @ bl #0x128308\n"
        ".inst 0xe5dd0001 @ ldrb r0, [sp, #1]\n"
        ".inst 0xe28dd00c @ add sp, sp, #0xc\n"
        ".inst 0xe2100001 @ ands r0, r0, #1\n"
        ".inst 0x13a00001 @ movne r0, #1\n"
        ".inst 0xe49df004 @ pop {pc}\n"
        ".word 0x1ff80000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001238f8, 100)
extern "C" __attribute__((naked)) void ui_func_001238f8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000007 @ beq #0x123924\n"
        ".inst 0xe3a0c000 @ mov ip, #0\n"
        ".inst 0xe580c008 @ str ip, [r0, #8]\n"
        ".inst 0xe580c00c @ str ip, [r0, #0xc]\n"
        ".inst 0xe3e04000 @ mvn r4, #0\n"
        ".inst 0xe5804014 @ str r4, [r0, #0x14]\n"
        ".inst 0xe580c010 @ str ip, [r0, #0x10]\n"
        ".inst 0xe580c004 @ str ip, [r0, #4]\n"
        ".inst 0xe580c000 @ str ip, [r0]\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe1a06002 @ mov r6, r2\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x05940004 @ ldreq r0, [r4, #4]\n"
        ".inst 0x03500000 @ cmpeq r0, #0\n"
        ".inst 0x1a000004 @ bne #0x123958\n"
        ".inst 0xe284000c @ add r0, r4, #0xc\n"
        ".inst 0xeb06806c @ bl #0x2c3b00\n"
        ".inst 0xe0850006 @ add r0, r5, r6\n"
        ".inst 0xe5840004 @ str r0, [r4, #4]\n"
        ".inst 0xe5845000 @ str r5, [r4]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x001286a4, 100)
extern "C" __attribute__((naked)) void func_001286a4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3a02028 @ mov r2, #0x28\n"
        ".inst 0xe3a03024 @ mov r3, #0x24\n"
        ".inst 0xe1c020b0 @ strh r2, [r0]\n"
        ".inst 0xe1c030b2 @ strh r3, [r0, #2]\n"
        ".inst 0xe3a01091 @ mov r1, #0x91\n"
        ".inst 0xe1c020b4 @ strh r2, [r0, #4]\n"
        ".inst 0xe1c010b6 @ strh r1, [r0, #6]\n"
        ".inst 0xe1c010b8 @ strh r1, [r0, #8]\n"
        ".inst 0xe1c010ba @ strh r1, [r0, #0xa]\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe5c0100c @ strb r1, [r0, #0xc]\n"
        ".inst 0xe3a0108d @ mov r1, #0x8d\n"
        ".inst 0xed9f0a08 @ vldr s0, [pc, #0x20]\n"
        ".inst 0xe1c010be @ strh r1, [r0, #0xe]\n"
        ".inst 0xed800a06 @ vstr s0, [r0, #0x18]\n"
        ".inst 0xed800a07 @ vstr s0, [r0, #0x1c]\n"
        ".inst 0xeddf0a05 @ vldr s1, [pc, #0x14]\n"
        ".inst 0xed9f1a05 @ vldr s2, [pc, #0x14]\n"
        ".inst 0xed800a08 @ vstr s0, [r0, #0x20]\n"
        ".inst 0xe2801010 @ add r1, r0, #0x10\n"
        ".inst 0xecc10a02 @ vstmia r1, {s1, s2}\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x00000000 @ bounded tail data\n"
        ".word 0x3fc00000 @ bounded tail data\n"
        ".word 0x430d0000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00132894, 100)
extern "C" __attribute__((naked)) void camp_func_00132894() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a06001 @ mov r6, r1\n"
        ".inst 0xe3a01003 @ mov r1, #3\n"
        ".inst 0xe3a00002 @ mov r0, #2\n"
        ".inst 0xeb063985 @ bl #0x2c0ec4\n"
        ".inst 0xe1a07000 @ mov r7, r0\n"
        ".inst 0xeb063979 @ bl #0x2c0e9c\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe1a00007 @ mov r0, r7\n"
        ".inst 0xeb063962 @ bl #0x2c0e4c\n"
        ".inst 0xe2501000 @ subs r1, r0, #0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xda000008 @ ble #0x1328f0\n"
        ".inst 0xe0852080 @ add r2, r5, r0, lsl #1\n"
        ".inst 0xe5d23000 @ ldrb r3, [r2]\n"
        ".inst 0xe1530004 @ cmp r3, r4\n"
        ".inst 0x05d22001 @ ldrbeq r2, [r2, #1]\n"
        ".inst 0x01520006 @ cmpeq r2, r6\n"
        ".inst 0x0a000003 @ beq #0x1328f4\n"
        ".inst 0xe2800001 @ add r0, r0, #1\n"
        ".inst 0xe1500001 @ cmp r0, r1\n"
        ".inst 0xbafffff6 @ blt #0x1328cc\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
    );
}

// DECOMP_FUNC(0x00147930, 100)
extern "C" __attribute__((naked)) void func_00147930() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d43f0 @ push {r4, r5, r6, r7, r8, sb, lr}\n"
        ".inst 0xe24dd024 @ sub sp, sp, #0x24\n"
        ".inst 0xe28d4040 @ add r4, sp, #0x40\n"
        ".inst 0xe89401e0 @ ldm r4, {r5, r6, r7, r8}\n"
        ".inst 0xe59f4048 @ ldr r4, [pc, #0x48]\n"
        ".inst 0xe1833805 @ orr r3, r3, r5, lsl #16\n"
        ".inst 0xe1865807 @ orr r5, r6, r7, lsl #16\n"
        ".inst 0xe5949004 @ ldr sb, [r4, #4]\n"
        ".inst 0xe599c000 @ ldr ip, [sb]\n"
        ".inst 0xe599901c @ ldr sb, [sb, #0x1c]\n"
        ".inst 0xe58dc000 @ str ip, [sp]\n"
        ".inst 0xe3a0c004 @ mov ip, #4\n"
        ".inst 0xe58d901c @ str sb, [sp, #0x1c]\n"
        ".inst 0xe5cdc000 @ strb ip, [sp]\n"
        ".inst 0xe5d4c000 @ ldrb ip, [r4]\n"
        ".inst 0xe28d4004 @ add r4, sp, #4\n"
        ".inst 0xe5cdc003 @ strb ip, [sp, #3]\n"
        ".inst 0xe884012f @ stm r4, {r0, r1, r2, r3, r5, r8}\n"
        ".inst 0xeb0596d4 @ bl #0x2ad4d0\n"
        ".inst 0xe1a0100d @ mov r1, sp\n"
        ".inst 0xe2800058 @ add r0, r0, #0x58\n"
        ".inst 0xeb0574ca @ bl #0x2a4cb4\n"
        ".inst 0xe28dd024 @ add sp, sp, #0x24\n"
        ".inst 0xe8bd83f0 @ pop {r4, r5, r6, r7, r8, sb, pc}\n"
        ".word 0x00472a88 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0014c818, 100)
extern "C" u32 func_0014c818(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_001511e4(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x44u);
    *reinterpret_cast<u32*>((t1 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t1 + 0x8u)) = static_cast<u32>(0x0u);
    u32 t2 = (0x4219c4u + 0x30u);
    *reinterpret_cast<u32*>((t0 + 0x54u)) = static_cast<u32>(0x0u);
    u32 t3 = (0x4219c4u + 0x44u);
    *reinterpret_cast<u32*>((t0 + 0x44u)) = static_cast<u32>(t2);
    *reinterpret_cast<u32*>((t0 + 0x50u)) = static_cast<u32>(t3);
    *reinterpret_cast<u32*>(t0) = static_cast<u32>(0x4219c4u);
    u32 t4 = (t0 + 0x78u);
    *reinterpret_cast<u32*>((t0 + 0x58u)) = static_cast<u32>(0x0u);
    u32 t5 = func_002a49d0(t4, t2, t3, 0x4219c4u);
    *reinterpret_cast<u8*>((t0 + 0x8cu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0x8du)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0x8eu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0x8fu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((t0 + 0x90u)) = static_cast<u8>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x0015dc64, 100)
extern "C" __attribute__((naked)) void engine_func_0015dc64() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d407f @ push {r0, r1, r2, r3, r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe28d0008 @ add r0, sp, #8\n"
        ".inst 0xeb0002d1 @ bl #0x15e7c0\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000f @ beq #0x15dcc0\n"
        ".inst 0xe5940754 @ ldr r0, [r4, #0x754]\n"
        ".inst 0xe3100008 @ tst r0, #8\n"
        ".inst 0x1a00000b @ bne #0x15dcbc\n"
        ".inst 0xe895100f @ ldm r5, {r0, r1, r2, r3, ip}\n"
        ".inst 0xe2846b01 @ add r6, r4, #0x400\n"
        ".inst 0xe2866fd6 @ add r6, r6, #0x358\n"
        ".inst 0xe886100f @ stm r6, {r0, r1, r2, r3, ip}\n"
        ".inst 0xe28d0008 @ add r0, sp, #8\n"
        ".inst 0xe5900004 @ ldr r0, [r0, #4]\n"
        ".inst 0xe5840d60 @ str r0, [r4, #0xd60]\n"
        ".inst 0xe5940754 @ ldr r0, [r4, #0x754]\n"
        ".inst 0xe3800009 @ orr r0, r0, #9\n"
        ".inst 0xe5840754 @ str r0, [r4, #0x754]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xeb059edf @ bl #0x2c583c\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe28dd010 @ add sp, sp, #0x10\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x001a9408, 100)
extern "C" __attribute__((naked)) void script_vm_func_001a9408() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f1054 @ ldr r1, [pc, #0x54]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xed9f0a14 @ vldr s0, [pc, #0x50]\n"
        ".inst 0xe1a02000 @ mov r2, r0\n"
        ".inst 0xe5913000 @ ldr r3, [r1]\n"
        ".inst 0xe5830000 @ str r0, [r3]\n"
        ".inst 0xe5830004 @ str r0, [r3, #4]\n"
        ".inst 0xe5c30008 @ strb r0, [r3, #8]\n"
        ".inst 0xe5c30009 @ strb r0, [r3, #9]\n"
        ".inst 0xe0831282 @ add r1, r3, r2, lsl #5\n"
        ".inst 0xe2822001 @ add r2, r2, #1\n"
        ".inst 0xe5e1000c @ strb r0, [r1, #0xc]!\n"
        ".inst 0xe3520020 @ cmp r2, #0x20\n"
        ".inst 0xed810a05 @ vstr s0, [r1, #0x14]\n"
        ".inst 0xed810a06 @ vstr s0, [r1, #0x18]\n"
        ".inst 0xed810a07 @ vstr s0, [r1, #0x1c]\n"
        ".inst 0xe5810004 @ str r0, [r1, #4]\n"
        ".inst 0xe5810008 @ str r0, [r1, #8]\n"
        ".inst 0xe581000c @ str r0, [r1, #0xc]\n"
        ".inst 0xe1c101b0 @ strh r0, [r1, #0x10]\n"
        ".inst 0xe1c101b2 @ strh r0, [r1, #0x12]\n"
        ".inst 0xbafffff2 @ blt #0x1a942c\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x00448c20 @ bounded tail data\n"
        ".word 0x00000000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001c1cc8, 100)
extern "C" __attribute__((naked)) void func_001c1cc8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe2802018 @ add r2, r0, #0x18\n"
        ".inst 0xe92d0030 @ push {r4, r5}\n"
        ".inst 0xe8921004 @ ldm r2, {r2, ip}\n"
        ".inst 0xe3a05002 @ mov r5, #2\n"
        ".inst 0xe59010bc @ ldr r1, [r0, #0xbc]\n"
        ".inst 0xe2804020 @ add r4, r0, #0x20\n"
        ".inst 0xe0852102 @ add r2, r5, r2, lsl #2\n"
        ".inst 0xe3a03001 @ mov r3, #1\n"
        ".inst 0xe19110b2 @ ldrh r1, [r1, r2]\n"
        ".inst 0xe59f2034 @ ldr r2, [pc, #0x34]\n"
        ".inst 0xe7921101 @ ldr r1, [r2, r1, lsl #2]\n"
        ".inst 0xe7cc3004 @ strb r3, [ip, r4]\n"
        ".inst 0xe590201c @ ldr r2, [r0, #0x1c]\n"
        ".inst 0xe0802102 @ add r2, r0, r2, lsl #2\n"
        ".inst 0xe582103c @ str r1, [r2, #0x3c]\n"
        ".inst 0xe590101c @ ldr r1, [r0, #0x1c]\n"
        ".inst 0xe2811001 @ add r1, r1, #1\n"
        ".inst 0xe580101c @ str r1, [r0, #0x1c]\n"
        ".inst 0xe5901018 @ ldr r1, [r0, #0x18]\n"
        ".inst 0xe2811001 @ add r1, r1, #1\n"
        ".inst 0xe5801018 @ str r1, [r0, #0x18]\n"
        ".inst 0xe8bd0030 @ pop {r4, r5}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x004c4d44 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001c1d84, 100)
extern "C" __attribute__((naked)) void func_001c1d84() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d0030 @ push {r4, r5}\n"
        ".inst 0xe590c018 @ ldr ip, [r0, #0x18]\n"
        ".inst 0xe59010bc @ ldr r1, [r0, #0xbc]\n"
        ".inst 0xe3a05002 @ mov r5, #2\n"
        ".inst 0xe590401c @ ldr r4, [r0, #0x1c]\n"
        ".inst 0xe085c10c @ add ip, r5, ip, lsl #2\n"
        ".inst 0xe2803020 @ add r3, r0, #0x20\n"
        ".inst 0xe19110bc @ ldrh r1, [r1, ip]\n"
        ".inst 0xe59fc038 @ ldr ip, [pc, #0x38]\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe79c1101 @ ldr r1, [ip, r1, lsl #2]\n"
        ".inst 0xe7c42003 @ strb r2, [r4, r3]\n"
        ".inst 0xe590201c @ ldr r2, [r0, #0x1c]\n"
        ".inst 0xe0802102 @ add r2, r0, r2, lsl #2\n"
        ".inst 0xe582103c @ str r1, [r2, #0x3c]\n"
        ".inst 0xe590101c @ ldr r1, [r0, #0x1c]\n"
        ".inst 0xe2811001 @ add r1, r1, #1\n"
        ".inst 0xe580101c @ str r1, [r0, #0x1c]\n"
        ".inst 0xe5901018 @ ldr r1, [r0, #0x18]\n"
        ".inst 0xe2811001 @ add r1, r1, #1\n"
        ".inst 0xe5801018 @ str r1, [r0, #0x18]\n"
        ".inst 0xe8bd0030 @ pop {r4, r5}\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x004c4744 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001c291c, 100)
extern "C" u32 engine_func_001c291c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[8] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? (0x14u) : (a1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0xa11u)) = static_cast<u8>(t1); }
    u32 t2 = func_0028686c(t0, t1, a2, a3);
    u32 t3 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t4 = engine_func_00289640(t3, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x0u);
    u32 t5 = engine_func_00286928(t2, t3, t4, 0x7u);
    return t5;
}

// DECOMP_FUNC(0x001d33ac, 100)
extern "C" __attribute__((naked)) void script_vm_func_001d33ac() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xeb03b2fb @ bl #0x2bffac\n"
        ".inst 0xe59f6044 @ ldr r6, [pc, #0x44]\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe1c040f8 @ strd r4, r5, [r0, #8]\n"
        ".inst 0xe59f003c @ ldr r0, [pc, #0x3c]\n"
        ".inst 0xe5d00018 @ ldrb r0, [r0, #0x18]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a00000a @ bne #0x1d3404\n"
        ".inst 0xe3a00016 @ mov r0, #0x16\n"
        ".inst 0xeb03b5f1 @ bl #0x2c0ba8\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000006 @ beq #0x1d3404\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a000002 @ bne #0x1d3404\n"
        ".inst 0xe8bd4070 @ pop {r4, r5, r6, lr}\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xea0432a0 @ b #0x2dfe88\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x00447a98 @ bounded tail data\n"
        ".word 0x0049f91c @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001dc808, 100)
extern "C" u32 engine_func_001dc808(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[12] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = ui_func_0028df3c(0x0u, a1, a2, a3);
    u32 t1 = func_00286880(t0, 0u, 0u, 0u);
    u32 t2 = (t1 == 0x14u) ? (0x5u) : (t1);
    u32 t3 = func_0028686c(t2, 0u, 0u, 0u);
    u32 t4 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t5 = engine_func_00289640(t4, 0u, 0u, 0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(0x1u);
    u32 t6 = engine_func_00286928(t3, t4, t5, t2);
    return t6;
}

// DECOMP_FUNC(0x001dfadc, 100)
extern "C" __attribute__((naked)) void ui_func_001dfadc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xeb0383f8 @ bl #0x2c0ac8\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe5911008 @ ldr r1, [r1, #8]\n"
        ".inst 0xe12fff31 @ blx r1\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe5911018 @ ldr r1, [r1, #0x18]\n"
        ".inst 0xe12fff31 @ blx r1\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000008 @ beq #0x1dfb34\n"
        ".inst 0xe2840004 @ add r0, r4, #4\n"
        ".inst 0xed9f1a08 @ vldr s2, [pc, #0x20]\n"
        ".inst 0xec900a02 @ vldmia r0, {s0, s1}\n"
        ".inst 0xee300a01 @ vadd.f32 s0, s0, s2\n"
        ".inst 0xed840a01 @ vstr s0, [r4, #4]\n"
        ".inst 0xeef40ac0 @ vcmpe.f32 s1, s0\n"
        ".inst 0xeef1fa10 @ vmrs apsr_nzcv, fpscr\n"
        ".inst 0x93e00000 @ mvnls r0, #0\n"
        ".inst 0x9a000000 @ bls #0x1dfb38\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x3f800000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001f63d8, 100)
extern "C" __attribute__((naked)) void battle_func_001f63d8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe1a06001 @ mov r6, r1\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xeb027377 @ bl #0x2931cc\n"
        ".inst 0xe1a07000 @ mov r7, r0\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe3a04000 @ mov r4, #0\n"
        ".inst 0xeb027373 @ bl #0x2931cc\n"
        ".inst 0xe1d71000 @ bics r1, r7, r0\n"
        ".inst 0x13a04001 @ movne r4, #1\n"
        ".inst 0xe1d00007 @ bics r0, r0, r7\n"
        ".inst 0x13e04000 @ mvnne r4, #0\n"
        ".inst 0x03540000 @ cmpeq r4, #0\n"
        ".inst 0x1a000007 @ bne #0x1f6434\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xeb02e0fe @ bl #0x2ae818\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xeb02e0fb @ bl #0x2ae818\n"
        ".inst 0xe1d002b4 @ ldrh r0, [r0, #0x24]\n"
        ".inst 0xe1d412b4 @ ldrh r1, [r4, #0x24]\n"
        ".inst 0xe0404001 @ sub r4, r0, r1\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
    );
}

// DECOMP_FUNC(0x0010f73c, 104)
extern "C" __attribute__((naked)) void engine_func_0010f73c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe59f004c @ ldr r0, [pc, #0x4c]\n"
        ".inst 0xe5d00000 @ ldrb r0, [r0]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000f @ beq #0x10f794\n"
        ".inst 0xe5940008 @ ldr r0, [r4, #8]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x1a00000c @ bne #0x10f794\n"
        ".inst 0xe2810c0f @ add r0, r1, #0xf00\n"
        ".inst 0xe28000ff @ add r0, r0, #0xff\n"
        ".inst 0xe1a01004 @ mov r1, r4\n"
        ".inst 0xe1a02620 @ lsr r2, r0, #0xc\n"
        ".inst 0xe59f0024 @ ldr r0, [pc, #0x24]\n"
        ".inst 0xe1a02602 @ lsl r2, r2, #0xc\n"
        ".inst 0xe3a03000 @ mov r3, #0\n"
        ".inst 0xeb06b0ea @ bl #0x2bbb2c\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x059f0014 @ ldreq r0, [pc, #0x14]\n"
        ".inst 0x0b06d736 @ bleq #0x2c5468\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5c40010 @ strb r0, [r4, #0x10]\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x00471b54 @ bounded tail data\n"
        ".word 0x004e6ef0 @ bounded tail data\n"
        ".word 0xd8601837 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001218dc, 104)
extern "C" __attribute__((naked)) void func_001218dc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe5d001f4 @ ldrb r0, [r0, #0x1f4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000004 @ beq #0x121904\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xe5c511f7 @ strb r1, [r5, #0x1f7]\n"
        ".inst 0xeb00953e @ bl #0x146df8\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe5c511f4 @ strb r1, [r5, #0x1f4]\n"
        ".inst 0xe59541e0 @ ldr r4, [r5, #0x1e0]\n"
        ".inst 0xe2850e1e @ add r0, r5, #0x1e0\n"
        ".inst 0xe1540000 @ cmp r4, r0\n"
        ".inst 0x0a000008 @ beq #0x121938\n"
        ".inst 0xe2441004 @ sub r1, r4, #4\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe8910012 @ ldm r1, {r1, r4}\n"
        ".inst 0xe2400004 @ sub r0, r0, #4\n"
        ".inst 0xe5911010 @ ldr r1, [r1, #0x10]\n"
        ".inst 0xe12fff31 @ blx r1\n"
        ".inst 0xe2850e1e @ add r0, r5, #0x1e0\n"
        ".inst 0xe1540000 @ cmp r4, r0\n"
        ".inst 0x1afffff6 @ bne #0x121914\n"
        ".inst 0xe3e00000 @ mvn r0, #0\n"
        ".inst 0xe58501cc @ str r0, [r5, #0x1cc]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x0012939c, 104)
extern "C" __attribute__((naked)) void func_0012939c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe59f404c @ ldr r4, [pc, #0x4c]\n"
        ".inst 0xe1d400d0 @ ldrsb r0, [r4]\n"
        ".inst 0xe1d410d1 @ ldrsb r1, [r4, #1]\n"
        ".inst 0xe1100001 @ tst r0, r1\n"
        ".inst 0x0a00000e @ beq #0x1293f0\n"
        ".inst 0xe59f003c @ ldr r0, [pc, #0x3c]\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xebffff5d @ bl #0x129138\n"
        ".inst 0xe59f0034 @ ldr r0, [pc, #0x34]\n"
        ".inst 0xe1d01cd0 @ ldrsb r1, [r0, #0xc0]\n"
        ".inst 0xe59f0030 @ ldr r0, [pc, #0x30]\n"
        ".inst 0xe5c41004 @ strb r1, [r4, #4]\n"
        ".inst 0xeb007660 @ bl #0x146d58\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5c40001 @ strb r0, [r4, #1]\n"
        ".inst 0xe5c40002 @ strb r0, [r4, #2]\n"
        ".inst 0xee070f9a @ mcr p15, #0, r0, c7, c10, #4\n"
        ".inst 0xe2840008 @ add r0, r4, #8\n"
        ".inst 0xe8bd4010 @ pop {r4, lr}\n"
        ".inst 0xea066b94 @ b #0x2c4244\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x0044e7c0 @ bounded tail data\n"
        ".word 0x004e6f64 @ bounded tail data\n"
        ".word 0x1ff81000 @ bounded tail data\n"
        ".word 0x004e6f14 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0013188c, 104)
extern "C" __attribute__((naked)) void engine_func_0013188c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe59f0054 @ ldr r0, [pc, #0x54]\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xe5840000 @ str r0, [r4]\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb003df5 @ bl #0x141080\n"
        ".inst 0xe594004c @ ldr r0, [r4, #0x4c]\n"
        ".inst 0xe3a05000 @ mov r5, #0\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x1318c0\n"
        ".inst 0xeb0654d0 @ bl #0x2c6c00\n"
        ".inst 0xe584504c @ str r5, [r4, #0x4c]\n"
        ".inst 0xe5940048 @ ldr r0, [r4, #0x48]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x1318d4\n"
        ".inst 0xeb064aa3 @ bl #0x2c4360\n"
        ".inst 0xe5845048 @ str r5, [r4, #0x48]\n"
        ".inst 0xe5940020 @ ldr r0, [r4, #0x20]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x1318e8\n"
        ".inst 0xeb064a9e @ bl #0x2c4360\n"
        ".inst 0xe5845020 @ str r5, [r4, #0x20]\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x00421e24 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00137138, 104)
extern "C" __attribute__((naked)) void battle_func_00137138() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f005c @ ldr r0, [pc, #0x5c]\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe590c000 @ ldr ip, [r0]\n"
        ".inst 0xe35c0000 @ cmp ip, #0\n"
        ".inst 0x03a00000 @ moveq r0, #0\n"
        ".inst 0x0a000011 @ beq #0x137198\n"
        ".inst 0xe3a03028 @ mov r3, #0x28\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe3a01c01 @ mov r1, #0x100\n"
        ".inst 0xe3a00801 @ mov r0, #0x10000\n"
        ".inst 0xe12fff3c @ blx ip\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000a @ beq #0x137198\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe5801004 @ str r1, [r0, #4]\n"
        ".inst 0xe5801008 @ str r1, [r0, #8]\n"
        ".inst 0xe580100c @ str r1, [r0, #0xc]\n"
        ".inst 0xe5801010 @ str r1, [r0, #0x10]\n"
        ".inst 0xe5801014 @ str r1, [r0, #0x14]\n"
        ".inst 0xe5801018 @ str r1, [r0, #0x18]\n"
        ".inst 0xe580101c @ str r1, [r0, #0x1c]\n"
        ".inst 0xe5801020 @ str r1, [r0, #0x20]\n"
        ".inst 0xe5801024 @ str r1, [r0, #0x24]\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x0044e330 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0013e5a4, 104)
extern "C" __attribute__((naked)) void func_0013e5a4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe3a02004 @ mov r2, #4\n"
        ".inst 0xe3a01020 @ mov r1, #0x20\n"
        ".inst 0xe5903008 @ ldr r3, [r0, #8]\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe12fff33 @ blx r3\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000b @ beq #0x13e600\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe5804004 @ str r4, [r0, #4]\n"
        ".inst 0xe5c01008 @ strb r1, [r0, #8]\n"
        ".inst 0xed9f0a08 @ vldr s0, [pc, #0x20]\n"
        ".inst 0xe5c01009 @ strb r1, [r0, #9]\n"
        ".inst 0xed800a03 @ vstr s0, [r0, #0xc]\n"
        ".inst 0xe59f1018 @ ldr r1, [pc, #0x18]\n"
        ".inst 0xed800a04 @ vstr s0, [r0, #0x10]\n"
        ".inst 0xed800a05 @ vstr s0, [r0, #0x14]\n"
        ".inst 0xed800a06 @ vstr s0, [r0, #0x18]\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe580501c @ str r5, [r0, #0x1c]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x3f000000 @ bounded tail data\n"
        ".word 0x00421194 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0013ecc4, 104)
extern "C" __attribute__((naked)) void func_0013ecc4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe3a02004 @ mov r2, #4\n"
        ".inst 0xe3a01020 @ mov r1, #0x20\n"
        ".inst 0xe5903008 @ ldr r3, [r0, #8]\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe12fff33 @ blx r3\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000b @ beq #0x13ed20\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe5804004 @ str r4, [r0, #4]\n"
        ".inst 0xe5c01008 @ strb r1, [r0, #8]\n"
        ".inst 0xed9f0a08 @ vldr s0, [pc, #0x20]\n"
        ".inst 0xe5c01009 @ strb r1, [r0, #9]\n"
        ".inst 0xed800a03 @ vstr s0, [r0, #0xc]\n"
        ".inst 0xe59f1018 @ ldr r1, [pc, #0x18]\n"
        ".inst 0xed800a04 @ vstr s0, [r0, #0x10]\n"
        ".inst 0xed800a05 @ vstr s0, [r0, #0x14]\n"
        ".inst 0xed800a06 @ vstr s0, [r0, #0x18]\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe580501c @ str r5, [r0, #0x1c]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x3f000000 @ bounded tail data\n"
        ".word 0x00421244 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0013ed2c, 104)
extern "C" __attribute__((naked)) void func_0013ed2c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe3a02004 @ mov r2, #4\n"
        ".inst 0xe3a01020 @ mov r1, #0x20\n"
        ".inst 0xe5903008 @ ldr r3, [r0, #8]\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe12fff33 @ blx r3\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000b @ beq #0x13ed88\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe5804004 @ str r4, [r0, #4]\n"
        ".inst 0xe5c01008 @ strb r1, [r0, #8]\n"
        ".inst 0xed9f0a08 @ vldr s0, [pc, #0x20]\n"
        ".inst 0xe5c01009 @ strb r1, [r0, #9]\n"
        ".inst 0xed800a03 @ vstr s0, [r0, #0xc]\n"
        ".inst 0xe59f1018 @ ldr r1, [pc, #0x18]\n"
        ".inst 0xed800a04 @ vstr s0, [r0, #0x10]\n"
        ".inst 0xed800a05 @ vstr s0, [r0, #0x14]\n"
        ".inst 0xed800a06 @ vstr s0, [r0, #0x18]\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe580501c @ str r5, [r0, #0x1c]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x3f000000 @ bounded tail data\n"
        ".word 0x00421304 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0014f54c, 104)
extern "C" __attribute__((naked)) void func_0014f54c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe59d701c @ ldr r7, [sp, #0x1c]\n"
        ".inst 0xee1d4f70 @ mrc p15, #0, r4, c13, c0, #3\n"
        ".inst 0xe59f5050 @ ldr r5, [pc, #0x50]\n"
        ".inst 0xe3a0c000 @ mov ip, #0\n"
        ".inst 0xe5a45080 @ str r5, [r4, #0x80]!\n"
        ".inst 0xe2846004 @ add r6, r4, #4\n"
        ".inst 0xe8860006 @ stm r6, {r1, r2}\n"
        ".inst 0xe1dd11b8 @ ldrh r1, [sp, #0x18]\n"
        ".inst 0xe1c410bc @ strh r1, [r4, #0xc]\n"
        ".inst 0xee1d2f70 @ mrc p15, #0, r2, c13, c0, #3\n"
        ".inst 0xe2825d06 @ add r5, r2, #0x180\n"
        ".inst 0xe18c1701 @ orr r1, ip, r1, lsl #14\n"
        ".inst 0xe8950140 @ ldm r5, {r6, r8}\n"
        ".inst 0xe3811002 @ orr r1, r1, #2\n"
        ".inst 0xe885000a @ stm r5, {r1, r3}\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xef000032 @ svc #0x32\n"
        ".inst 0xe8850140 @ stm r5, {r6, r8}\n"
        ".inst 0xe2101102 @ ands r1, r0, #0x80000000\n"
        ".inst 0x4a000002 @ bmi #0x14f5ac\n"
        ".inst 0xe1d400b8 @ ldrh r0, [r4, #8]\n"
        ".inst 0xe1c700b0 @ strh r0, [r7]\n"
        ".inst 0xe5940004 @ ldr r0, [r4, #4]\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".word 0x001000c0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001533a0, 104)
extern "C" __attribute__((naked)) void func_001533a0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe1a06002 @ mov r6, r2\n"
        ".inst 0xe1a07003 @ mov r7, r3\n"
        ".inst 0xeb05a07e @ bl #0x2bb5b4\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000f @ beq #0x153400\n"
        ".inst 0xe59f003c @ ldr r0, [pc, #0x3c]\n"
        ".inst 0xe3560000 @ cmp r6, #0\n"
        ".inst 0xe19000b4 @ ldrh r0, [r0, r4]\n"
        ".inst 0xe2000001 @ and r0, r0, #1\n"
        ".inst 0xe0800080 @ add r0, r0, r0, lsl #1\n"
        ".inst 0xe0840280 @ add r0, r4, r0, lsl #5\n"
        ".inst 0xe0800105 @ add r0, r0, r5, lsl #2\n"
        ".inst 0xe2800a01 @ add r0, r0, #0x1000\n"
        ".inst 0xe59000b0 @ ldr r0, [r0, #0xb0]\n"
        ".inst 0xe2801004 @ add r1, r0, #4\n"
        ".inst 0xe5c06038 @ strb r6, [r0, #0x38]\n"
        ".inst 0x05c17035 @ strbeq r7, [r1, #0x35]\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe3811802 @ orr r1, r1, #0x20000\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".word 0x0000131a @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001573d4, 104)
extern "C" __attribute__((naked)) void func_001573d4() {
    asm volatile(
        ".arm\n"
        ".inst 0xed9f1a16 @ vldr s2, [pc, #0x58]\n"
        ".inst 0xeddf0a16 @ vldr s1, [pc, #0x58]\n"
        ".inst 0xeeb40ac1 @ vcmpe.f32 s0, s2\n"
        ".inst 0xeef1fa10 @ vmrs apsr_nzcv, fpscr\n"
        ".inst 0xceb00a41 @ vmovgt.f32 s0, s2\n"
        ".inst 0xca000002 @ bgt #0x1573f8\n"
        ".inst 0xeeb40ae0 @ vcmpe.f32 s0, s1\n"
        ".inst 0xeef1fa10 @ vmrs apsr_nzcv, fpscr\n"
        ".inst 0x3eb00a60 @ vmovlo.f32 s0, s1\n"
        ".inst 0xe5d03022 @ ldrb r3, [r0, #0x22]\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe1530001 @ cmp r3, r1\n"
        ".inst 0x15c01022 @ strbne r1, [r0, #0x22]\n"
        ".inst 0xedd00a0f @ vldr s1, [r0, #0x3c]\n"
        ".inst 0x13a02001 @ movne r2, #1\n"
        ".inst 0xeef40a40 @ vcmp.f32 s1, s0\n"
        ".inst 0xeef1fa10 @ vmrs apsr_nzcv, fpscr\n"
        ".inst 0x1d800a0f @ vstrne s0, [r0, #0x3c]\n"
        ".inst 0x03520000 @ cmpeq r2, #0\n"
        ".inst 0x0a000002 @ beq #0x157430\n"
        ".inst 0xe1d012b0 @ ldrh r1, [r0, #0x20]\n"
        ".inst 0xe3811020 @ orr r1, r1, #0x20\n"
        ".inst 0xe1c012b0 @ strh r1, [r0, #0x20]\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x3f800000 @ bounded tail data\n"
        ".word 0x00000000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001fc1a4, 104)
extern "C" __attribute__((naked)) void script_vm_func_001fc1a4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0058 @ ldr r0, [pc, #0x58]\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe5910000 @ ldr r0, [r1]\n"
        ".inst 0xe3500001 @ cmp r0, #1\n"
        ".inst 0x1a000011 @ bne #0x1fc200\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe3a0c002 @ mov ip, #2\n"
        ".inst 0xe5812004 @ str r2, [r1, #4]\n"
        ".inst 0xe581c000 @ str ip, [r1]\n"
        ".inst 0xe3a03001 @ mov r3, #1\n"
        ".inst 0xe5c1200c @ strb r2, [r1, #0xc]\n"
        ".inst 0xe2810010 @ add r0, r1, #0x10\n"
        ".inst 0xe5c13010 @ strb r3, [r1, #0x10]\n"
        ".inst 0xe59f1028 @ ldr r1, [pc, #0x28]\n"
        ".inst 0xe5911000 @ ldr r1, [r1]\n"
        ".inst 0xe281c01c @ add ip, r1, #0x1c\n"
        ".inst 0xec9c0a03 @ vldmia ip, {s0, s1, s2}\n"
        ".inst 0xe280c004 @ add ip, r0, #4\n"
        ".inst 0xec8c0a03 @ vstmia ip, {s0, s1, s2}\n"
        ".inst 0xe280c010 @ add ip, r0, #0x10\n"
        ".inst 0xe591104c @ ldr r1, [r1, #0x4c]\n"
        ".inst 0xe88c0006 @ stm ip, {r1, r2}\n"
        ".inst 0xe5c03018 @ strb r3, [r0, #0x18]\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x0044cda0 @ bounded tail data\n"
        ".word 0x00447e88 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0012a6ec, 108)
extern "C" __attribute__((naked)) void func_0012a6ec() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe59f405c @ ldr r4, [pc, #0x5c]\n"
        ".inst 0xe24dd008 @ sub sp, sp, #8\n"
        ".inst 0xe5d40000 @ ldrb r0, [r4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000011 @ beq #0x12a74c\n"
        ".inst 0xe1a0000d @ mov r0, sp\n"
        ".inst 0xeb00445c @ bl #0x13b880\n"
        ".inst 0xe2101102 @ ands r1, r0, #0x80000000\n"
        ".inst 0x4a00000d @ bmi #0x12a74c\n"
        ".inst 0xe28d0004 @ add r0, sp, #4\n"
        ".inst 0xeb00443a @ bl #0x13b808\n"
        ".inst 0xe2101102 @ ands r1, r0, #0x80000000\n"
        ".inst 0x4a000009 @ bmi #0x12a74c\n"
        ".inst 0xe5dd0000 @ ldrb r0, [sp]\n"
        ".inst 0xe5dd1004 @ ldrb r1, [sp, #4]\n"
        ".inst 0xe1800001 @ orr r0, r0, r1\n"
        ".inst 0xe5c40001 @ strb r0, [r4, #1]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xeb004441 @ bl #0x13b844\n"
        ".inst 0xe2001102 @ and r1, r0, #0x80000000\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0xa3a00000 @ movge r0, #0\n"
        ".inst 0xab00445b @ blge #0x13b8bc\n"
        ".inst 0xe28dd008 @ add sp, sp, #8\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x004656c8 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001390c0, 108)
extern "C" __attribute__((naked)) void engine_func_001390c0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5900014 @ ldr r0, [r0, #0x14]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000013 @ beq #0x139124\n"
        ".inst 0xe5941008 @ ldr r1, [r4, #8]\n"
        ".inst 0xe3a05000 @ mov r5, #0\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x0a00000a @ beq #0x139110\n"
        ".inst 0xe5d42018 @ ldrb r2, [r4, #0x18]\n"
        ".inst 0xe3520000 @ cmp r2, #0\n"
        ".inst 0x05845008 @ streq r5, [r4, #8]\n"
        ".inst 0x0584500c @ streq r5, [r4, #0xc]\n"
        ".inst 0x0a000005 @ beq #0x139110\n"
        ".inst 0xef000020 @ svc #0x20\n"
        ".inst 0xe1b01fa0 @ lsrs r1, r0, #0x1f\n"
        ".inst 0x1b0630d8 @ blne #0x2c5468\n"
        ".inst 0xe59f001c @ ldr r0, [pc, #0x1c]\n"
        ".inst 0xe1a01004 @ mov r1, r4\n"
        ".inst 0xeb0072b1 @ bl #0x155bd8\n"
        ".inst 0xe5b40014 @ ldr r0, [r4, #0x14]!\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x139124\n"
        ".inst 0xef000023 @ svc #0x23\n"
        ".inst 0xe5845000 @ str r5, [r4]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x004eac5c @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001407e8, 108)
extern "C" __attribute__((naked)) void func_001407e8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4038 @ push {r3, r4, r5, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe3a05000 @ mov r5, #0\n"
        ".inst 0xe1a0100d @ mov r1, sp\n"
        ".inst 0xe28400b4 @ add r0, r4, #0xb4\n"
        ".inst 0xeb003457 @ bl #0x14d960\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0x0a000010 @ beq #0x140850\n"
        ".inst 0xe59d0000 @ ldr r0, [sp]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe5901008 @ ldr r1, [r0, #8]\n"
        ".inst 0xe5841178 @ str r1, [r4, #0x178]\n"
        ".inst 0x0afffff4 @ beq #0x1407f4\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x11a00001 @ movne r0, r1\n"
        ".inst 0x1afffffb @ bne #0x140820\n"
        ".inst 0xe590000c @ ldr r0, [r0, #0xc]\n"
        ".inst 0xe5840188 @ str r0, [r4, #0x188]\n"
        ".inst 0xe5c4518c @ strb r5, [r4, #0x18c]\n"
        ".inst 0xe5941184 @ ldr r1, [r4, #0x184]\n"
        ".inst 0xe1510000 @ cmp r1, r0\n"
        ".inst 0x05845188 @ streq r5, [r4, #0x188]\n"
        ".inst 0x05845184 @ streq r5, [r4, #0x184]\n"
        ".inst 0xeaffffe8 @ b #0x1407f4\n"
        ".inst 0xe8bd8038 @ pop {r3, r4, r5, pc}\n"
    );
}

// DECOMP_FUNC(0x00140d40, 108)
extern "C" __attribute__((naked)) void func_00140d40() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a05002 @ mov r5, r2\n"
        ".inst 0xe1a02001 @ mov r2, r1\n"
        ".inst 0xed2d8b02 @ vpush {d8}\n"
        ".inst 0xe24dd040 @ sub sp, sp, #0x40\n"
        ".inst 0xe1a06003 @ mov r6, r3\n"
        ".inst 0xed9d8a16 @ vldr s16, [sp, #0x58]\n"
        ".inst 0xe3a0101a @ mov r1, #0x1a\n"
        ".inst 0xeb0598cb @ bl #0x2a7094\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x15900004 @ ldrne r0, [r0, #4]\n"
        ".inst 0xe1a03006 @ mov r3, r6\n"
        ".inst 0xe1a02005 @ mov r2, r5\n"
        ".inst 0xe3a01002 @ mov r1, #2\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe5904000 @ ldr r4, [r0]\n"
        ".inst 0xed8d8a00 @ vstr s16, [sp]\n"
        ".inst 0xe28d0004 @ add r0, sp, #4\n"
        ".inst 0xeb0598b4 @ bl #0x2a7060\n"
        ".inst 0xe5940004 @ ldr r0, [r4, #4]\n"
        ".inst 0xe1a02004 @ mov r2, r4\n"
        ".inst 0xe28d1004 @ add r1, sp, #4\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xeb059ff1 @ bl #0x2a8d68\n"
        ".inst 0xe28dd040 @ add sp, sp, #0x40\n"
        ".inst 0xecbd8b02 @ vpop {d8}\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x00147074, 108)
extern "C" __attribute__((naked)) void func_00147074() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe1a04001 @ mov r4, r1\n"
        ".inst 0xe1a06002 @ mov r6, r2\n"
        ".inst 0xeb05d14a @ bl #0x2bb5b4\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000011 @ beq #0x1470d8\n"
        ".inst 0xe59f0044 @ ldr r0, [pc, #0x44]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0xe19000b5 @ ldrh r0, [r0, r5]\n"
        ".inst 0xe0850100 @ add r0, r5, r0, lsl #2\n"
        ".inst 0xe2800a01 @ add r0, r0, #0x1000\n"
        ".inst 0xe59000a0 @ ldr r0, [r0, #0xa0]\n"
        ".inst 0xe2801004 @ add r1, r0, #4\n"
        ".inst 0xe0811084 @ add r1, r1, r4, lsl #1\n"
        ".inst 0xe1c162b0 @ strh r6, [r1, #0x20]\n"
        ".inst 0x05901000 @ ldreq r1, [r0]\n"
        ".inst 0x03811040 @ orreq r1, r1, #0x40\n"
        ".inst 0x0a000003 @ beq #0x1470d0\n"
        ".inst 0xe3540001 @ cmp r4, #1\n"
        ".inst 0x05901000 @ ldreq r1, [r0]\n"
        ".inst 0x03811080 @ orreq r1, r1, #0x80\n"
        ".inst 0x1a000000 @ bne #0x1470d4\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0000131e @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00147b4c, 108)
extern "C" __attribute__((naked)) void func_00147b4c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d43f0 @ push {r4, r5, r6, r7, r8, sb, lr}\n"
        ".inst 0xe24dd024 @ sub sp, sp, #0x24\n"
        ".inst 0xe28d4040 @ add r4, sp, #0x40\n"
        ".inst 0xe1811802 @ orr r1, r1, r2, lsl #16\n"
        ".inst 0xe89400e0 @ ldm r4, {r5, r6, r7}\n"
        ".inst 0xe59f404c @ ldr r4, [pc, #0x4c]\n"
        ".inst 0xe1852806 @ orr r2, r5, r6, lsl #16\n"
        ".inst 0xe5949004 @ ldr sb, [r4, #4]\n"
        ".inst 0xe599c000 @ ldr ip, [sb]\n"
        ".inst 0xe1c981d8 @ ldrd r8, sb, [sb, #0x18]\n"
        ".inst 0xe58dc000 @ str ip, [sp]\n"
        ".inst 0xe3a0c003 @ mov ip, #3\n"
        ".inst 0xe1cd81f8 @ strd r8, sb, [sp, #0x18]\n"
        ".inst 0xe5cdc000 @ strb ip, [sp]\n"
        ".inst 0xe5d4c000 @ ldrb ip, [r4]\n"
        ".inst 0xe28d4004 @ add r4, sp, #4\n"
        ".inst 0xe5cdc003 @ strb ip, [sp, #3]\n"
        ".inst 0xe8840009 @ stm r4, {r0, r3}\n"
        ".inst 0xe28d400c @ add r4, sp, #0xc\n"
        ".inst 0xe8840086 @ stm r4, {r1, r2, r7}\n"
        ".inst 0xeb05964b @ bl #0x2ad4d0\n"
        ".inst 0xe1a0100d @ mov r1, sp\n"
        ".inst 0xe2800058 @ add r0, r0, #0x58\n"
        ".inst 0xeb057441 @ bl #0x2a4cb4\n"
        ".inst 0xe28dd024 @ add sp, sp, #0x24\n"
        ".inst 0xe8bd83f0 @ pop {r4, r5, r6, r7, r8, sb, pc}\n"
        ".word 0x00472a88 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x00151404, 108)
extern "C" __attribute__((naked)) void func_00151404() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xed2d8b04 @ vpush {d8, d9}\n"
        ".inst 0xeeb09a40 @ vmov.f32 s18, s0\n"
        ".inst 0xed9f0a14 @ vldr s0, [pc, #0x50]\n"
        ".inst 0xee708ac9 @ vsub.f32 s17, s1, s18\n"
        ".inst 0xeef48a40 @ vcmp.f32 s17, s0\n"
        ".inst 0xeef1fa10 @ vmrs apsr_nzcv, fpscr\n"
        ".inst 0x0eb00a49 @ vmoveq.f32 s0, s18\n"
        ".inst 0x0a00000d @ beq #0x151460\n"
        ".inst 0xee318a49 @ vsub.f32 s16, s2, s18\n"
        ".inst 0xeeb40ac8 @ vcmpe.f32 s0, s16\n"
        ".inst 0xeef1fa10 @ vmrs apsr_nzcv, fpscr\n"
        ".inst 0xda000005 @ ble #0x151450\n"
        ".inst 0xeef10a48 @ vneg.f32 s1, s16\n"
        ".inst 0xee800aa8 @ vdiv.f32 s0, s1, s17\n"
        ".inst 0xeb0547cd @ bl #0x2a337c\n"
        ".inst 0xeddf0a08 @ vldr s1, [pc, #0x20]\n"
        ".inst 0xee300a20 @ vadd.f32 s0, s0, s1\n"
        ".inst 0xee008a28 @ vmla.f32 s16, s0, s17\n"
        ".inst 0xeef00a68 @ vmov.f32 s1, s17\n"
        ".inst 0xeeb00a48 @ vmov.f32 s0, s16\n"
        ".inst 0xebfff06a @ bl #0x14d608\n"
        ".inst 0xee300a09 @ vadd.f32 s0, s0, s18\n"
        ".inst 0xecbd8b04 @ vpop {d8, d9}\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x00000000 @ bounded tail data\n"
        ".word 0x3f800000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0015a420, 108)
extern "C" __attribute__((naked)) void func_0015a420() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5c0100d @ strb r1, [r0, #0xd]\n"
        ".inst 0x0a000013 @ beq #0x15a484\n"
        ".inst 0xe3510001 @ cmp r1, #1\n"
        ".inst 0x0a000006 @ beq #0x15a458\n"
        ".inst 0xe3510002 @ cmp r1, #2\n"
        ".inst 0x1a00000f @ bne #0x15a484\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe8bd4010 @ pop {r4, lr}\n"
        ".inst 0xe20010ff @ and r1, r0, #0xff\n"
        ".inst 0xe59f0030 @ ldr r0, [pc, #0x30]\n"
        ".inst 0xea000bd1 @ b #0x15d3a0\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xe20010ff @ and r1, r0, #0xff\n"
        ".inst 0xe59f0020 @ ldr r0, [pc, #0x20]\n"
        ".inst 0xeb000bcd @ bl #0x15d3a0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5c4000c @ strb r0, [r4, #0xc]\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xe8bd4010 @ pop {r4, lr}\n"
        ".inst 0xe20010ff @ and r1, r0, #0xff\n"
        ".inst 0xe59f0004 @ ldr r0, [pc, #4]\n"
        ".inst 0xea000bdd @ b #0x15d3fc\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x004e6f64 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001a9db8, 108)
extern "C" __attribute__((naked)) void engine_func_001a9db8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe3a04000 @ mov r4, #0\n"
        ".inst 0xe59f5058 @ ldr r5, [pc, #0x58]\n"
        ".inst 0xe5950004 @ ldr r0, [r5, #4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a00000c @ beq #0x1a9e04\n"
        ".inst 0xe590000c @ ldr r0, [r0, #0xc]\n"
        ".inst 0xeb0421d1 @ bl #0x2b2520\n"
        ".inst 0xe5950004 @ ldr r0, [r5, #4]\n"
        ".inst 0xe5900018 @ ldr r0, [r0, #0x18]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000002 @ beq #0x1a9df4\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe5911004 @ ldr r1, [r1, #4]\n"
        ".inst 0xe12fff31 @ blx r1\n"
        ".inst 0xe5950004 @ ldr r0, [r5, #4]\n"
        ".inst 0xeb046958 @ bl #0x2c4360\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5850004 @ str r0, [r5, #4]\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeb06b72e @ bl #0x357ac8\n"
        ".inst 0xe2000102 @ and r0, r0, #0x80000000\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xa3a04001 @ movge r4, #1\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x00464fa8 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001aba28, 108)
extern "C" __attribute__((naked)) void script_vm_func_001aba28() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe3a00030 @ mov r0, #0x30\n"
        ".inst 0xe59f7054 @ ldr r7, [pc, #0x54]\n"
        ".inst 0xe5976000 @ ldr r6, [r7]\n"
        ".inst 0xeb040c3a @ bl #0x2aeb2c\n"
        ".inst 0xe3a00037 @ mov r0, #0x37\n"
        ".inst 0xeb03e3cc @ bl #0x2a497c\n"
        ".inst 0xe2865c03 @ add r5, r6, #0x300\n"
        ".inst 0xe3a04000 @ mov r4, #0\n"
        ".inst 0xe1d505f8 @ ldrsh r0, [r5, #0x58]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xda000005 @ ble #0x1aba74\n"
        ".inst 0xe320f000 @ nop\n"
        ".inst 0xeb043568 @ bl #0x2b9008\n"
        ".inst 0xe1d505f8 @ ldrsh r0, [r5, #0x58]\n"
        ".inst 0xe2844001 @ add r4, r4, #1\n"
        ".inst 0xe1500004 @ cmp r0, r4\n"
        ".inst 0xcafffff9 @ bgt #0x1aba5c\n"
        ".inst 0xe3560000 @ cmp r6, #0\n"
        ".inst 0x0a000003 @ beq #0x1aba8c\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xeb046236 @ bl #0x2c4360\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe5870000 @ str r0, [r7]\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".word 0x0043dd08 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001e8390, 108)
extern "C" __attribute__((naked)) void func_001e8390() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe59f5054 @ ldr r5, [pc, #0x54]\n"
        ".inst 0xe5d50022 @ ldrb r0, [r5, #0x22]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0xe59f004c @ ldr r0, [pc, #0x4c]\n"
        ".inst 0xe5904000 @ ldr r4, [r0]\n"
        ".inst 0x1a00000e @ bne #0x1e83e8\n"
        ".inst 0xeb004c5b @ bl #0x1fb520\n"
        ".inst 0xe5950000 @ ldr r0, [r5]\n"
        ".inst 0xe3500064 @ cmp r0, #0x64\n"
        ".inst 0xbb00461f @ bllt #0x1f9c3c\n"
        ".inst 0xe59f0034 @ ldr r0, [pc, #0x34]\n"
        ".inst 0xe7d00004 @ ldrb r0, [r0, r4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000006 @ beq #0x1e83e8\n"
        ".inst 0xe2844b33 @ add r4, r4, #0xcc00\n"
        ".inst 0xe28440dc @ add r4, r4, #0xdc\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xeb044b3e @ bl #0x2fb0d8\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xe2800001 @ add r0, r0, #1\n"
        ".inst 0xe5840000 @ str r0, [r4]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0049f91c @ bounded tail data\n"
        ".word 0x00447a78 @ bounded tail data\n"
        ".word 0x0000ccd8 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001ecba4, 108)
extern "C" __attribute__((naked)) void engine_func_001ecba4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe24dd008 @ sub sp, sp, #8\n"
        ".inst 0xeb00ce29 @ bl #0x220458\n"
        ".inst 0xeb005122 @ bl #0x201040\n"
        ".inst 0xe59f0050 @ ldr r0, [pc, #0x50]\n"
        ".inst 0xe3a04006 @ mov r4, #6\n"
        ".inst 0xe5900004 @ ldr r0, [r0, #4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x13a01014 @ movne r1, #0x14\n"
        ".inst 0x15c01a11 @ strbne r1, [r0, #0xa11]\n"
        ".inst 0xeb026726 @ bl #0x28686c\n"
        ".inst 0xe1a06000 @ mov r6, r0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xeb02a8e0 @ bl #0x296f60\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xeb027296 @ bl #0x289640\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe1a02000 @ mov r2, r0\n"
        ".inst 0xe58d1000 @ str r1, [sp]\n"
        ".inst 0xe58d1004 @ str r1, [sp, #4]\n"
        ".inst 0xe1a03004 @ mov r3, r4\n"
        ".inst 0xe1a01005 @ mov r1, r5\n"
        ".inst 0xe1a00006 @ mov r0, r6\n"
        ".inst 0xeb026748 @ bl #0x286928\n"
        ".inst 0xe28dd008 @ add sp, sp, #8\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0043e188 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0011b860, 112)
extern "C" __attribute__((naked)) void func_0011b860() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe24dd010 @ sub sp, sp, #0x10\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe3a03000 @ mov r3, #0\n"
        ".inst 0xe1a02001 @ mov r2, r1\n"
        ".inst 0xe1a01003 @ mov r1, r3\n"
        ".inst 0xe1a0000d @ mov r0, sp\n"
        ".inst 0xeb0669ba @ bl #0x2b5f6c\n"
        ".inst 0xe1a0100d @ mov r1, sp\n"
        ".inst 0xe28d000c @ add r0, sp, #0xc\n"
        ".inst 0xeb002e64 @ bl #0x127220\n"
        ".inst 0xe1b01fa0 @ lsrs r1, r0, #0x1f\n"
        ".inst 0x1a00000c @ bne #0x11b8c8\n"
        ".inst 0xe3a03000 @ mov r3, #0\n"
        ".inst 0xe59d100c @ ldr r1, [sp, #0xc]\n"
        ".inst 0xe1a02003 @ mov r2, r3\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb066959 @ bl #0x2b5e10\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1b00fa0 @ lsrs r0, r0, #0x1f\n"
        ".inst 0x0a000004 @ beq #0x11b8c8\n"
        ".inst 0xe59d000c @ ldr r0, [sp, #0xc]\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe5911030 @ ldr r1, [r1, #0x30]\n"
        ".inst 0xe12fff31 @ blx r1\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe28dd010 @ add sp, sp, #0x10\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x0011d6b8, 112)
extern "C" __attribute__((naked)) void func_0011d6b8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41ff @ push {r0, r1, r2, r3, r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe1a06002 @ mov r6, r2\n"
        ".inst 0xe59d8028 @ ldr r8, [sp, #0x28]\n"
        ".inst 0xe1a07003 @ mov r7, r3\n"
        ".inst 0xee1d4f70 @ mrc p15, #0, r4, c13, c0, #3\n"
        ".inst 0xe59f0048 @ ldr r0, [pc, #0x48]\n"
        ".inst 0xe5a40080 @ str r0, [r4, #0x80]!\n"
        ".inst 0xe5dd0000 @ ldrb r0, [sp]\n"
        ".inst 0xe5c40004 @ strb r0, [r4, #4]\n"
        ".inst 0xe59f003c @ ldr r0, [pc, #0x3c]\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xef000032 @ svc #0x32\n"
        ".inst 0xe2101102 @ ands r1, r0, #0x80000000\n"
        ".inst 0x4a000008 @ bmi #0x11d718\n"
        ".inst 0xe5d40008 @ ldrb r0, [r4, #8]\n"
        ".inst 0xe5c50000 @ strb r0, [r5]\n"
        ".inst 0xe594000c @ ldr r0, [r4, #0xc]\n"
        ".inst 0xe5860000 @ str r0, [r6]\n"
        ".inst 0xe5940010 @ ldr r0, [r4, #0x10]\n"
        ".inst 0xe5870000 @ str r0, [r7]\n"
        ".inst 0xe5940014 @ ldr r0, [r4, #0x14]\n"
        ".inst 0xe5880000 @ str r0, [r8]\n"
        ".inst 0xe5940004 @ ldr r0, [r4, #4]\n"
        ".inst 0xe28dd010 @ add sp, sp, #0x10\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".word 0x00050040 @ bounded tail data\n"
        ".word 0x004656b0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001311d8, 112)
extern "C" __attribute__((naked)) void func_001311d8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe5900134 @ ldr r0, [r0, #0x134]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000015 @ beq #0x131244\n"
        ".inst 0xeb060f14 @ bl #0x2b4e44\n"
        ".inst 0xe5940134 @ ldr r0, [r4, #0x134]\n"
        ".inst 0xeb060ef8 @ bl #0x2b4ddc\n"
        ".inst 0xe594312c @ ldr r3, [r4, #0x12c]\n"
        ".inst 0xe3a05000 @ mov r5, #0\n"
        ".inst 0xe5845134 @ str r5, [r4, #0x134]\n"
        ".inst 0xe5c450c5 @ strb r5, [r4, #0xc5]\n"
        ".inst 0xe3530000 @ cmp r3, #0\n"
        ".inst 0xe5c450c6 @ strb r5, [r4, #0xc6]\n"
        ".inst 0x0a000003 @ beq #0x131224\n"
        ".inst 0xe5942130 @ ldr r2, [r4, #0x130]\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xe12fff33 @ blx r3\n"
        ".inst 0xe5d400c7 @ ldrb r0, [r4, #0xc7]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000004 @ beq #0x131244\n"
        ".inst 0xe5c450c7 @ strb r5, [r4, #0xc7]\n"
        ".inst 0xeb06282d @ bl #0x2bb2f0\n"
        ".inst 0xe1a01004 @ mov r1, r4\n"
        ".inst 0xe8bd4070 @ pop {r4, r5, r6, lr}\n"
        ".inst 0xea05ece4 @ b #0x2ac5d8\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x0013ae14, 112)
extern "C" __attribute__((naked)) void func_0013ae14() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe1a06002 @ mov r6, r2\n"
        ".inst 0xeb05c9b1 @ bl #0x2ad4f0\n"
        ".inst 0xe1a03006 @ mov r3, r6\n"
        ".inst 0xe1a02005 @ mov r2, r5\n"
        ".inst 0xe1a01004 @ mov r1, r4\n"
        ".inst 0xe8bd4070 @ pop {r4, r5, r6, lr}\n"
        ".inst 0xe1a00000 @ mov r0, r0\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xee1d4f70 @ mrc p15, #0, r4, c13, c0, #3\n"
        ".inst 0xe59f5034 @ ldr r5, [pc, #0x34]\n"
        ".inst 0xe3a0c000 @ mov ip, #0\n"
        ".inst 0xe5a45080 @ str r5, [r4, #0x80]!\n"
        ".inst 0xe2846004 @ add r6, r4, #4\n"
        ".inst 0xe886000a @ stm r6, {r1, r3}\n"
        ".inst 0xe18c1703 @ orr r1, ip, r3, lsl #14\n"
        ".inst 0xe284600c @ add r6, r4, #0xc\n"
        ".inst 0xe3811002 @ orr r1, r1, #2\n"
        ".inst 0xe8860006 @ stm r6, {r1, r2}\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xef000032 @ svc #0x32\n"
        ".inst 0xe2001102 @ and r1, r0, #0x80000000\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0xa5940004 @ ldrge r0, [r4, #4]\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x00010082 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001477bc, 112)
extern "C" __attribute__((naked)) void func_001477bc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d43f0 @ push {r4, r5, r6, r7, r8, sb, lr}\n"
        ".inst 0xe24dd024 @ sub sp, sp, #0x24\n"
        ".inst 0xe28d4040 @ add r4, sp, #0x40\n"
        ".inst 0xe89401e0 @ ldm r4, {r5, r6, r7, r8}\n"
        ".inst 0xe59f4054 @ ldr r4, [pc, #0x54]\n"
        ".inst 0xe5949004 @ ldr sb, [r4, #4]\n"
        ".inst 0xe599c000 @ ldr ip, [sb]\n"
        ".inst 0xe599901c @ ldr sb, [sb, #0x1c]\n"
        ".inst 0xe58dc000 @ str ip, [sp]\n"
        ".inst 0xe3a0c002 @ mov ip, #2\n"
        ".inst 0xe58d901c @ str sb, [sp, #0x1c]\n"
        ".inst 0xe5cdc000 @ strb ip, [sp]\n"
        ".inst 0xe5d4c000 @ ldrb ip, [r4]\n"
        ".inst 0xe28d4004 @ add r4, sp, #4\n"
        ".inst 0xe58d6018 @ str r6, [sp, #0x18]\n"
        ".inst 0xe5cdc003 @ strb ip, [sp, #3]\n"
        ".inst 0xe8840005 @ stm r4, {r0, r2}\n"
        ".inst 0xe28d400c @ add r4, sp, #0xc\n"
        ".inst 0xe88400a2 @ stm r4, {r1, r5, r7}\n"
        ".inst 0xe1cd31bc @ strh r3, [sp, #0x1c]\n"
        ".inst 0xe1cd81be @ strh r8, [sp, #0x1e]\n"
        ".inst 0xeb05972e @ bl #0x2ad4d0\n"
        ".inst 0xe1a0100d @ mov r1, sp\n"
        ".inst 0xe2800058 @ add r0, r0, #0x58\n"
        ".inst 0xeb057524 @ bl #0x2a4cb4\n"
        ".inst 0xe28dd024 @ add sp, sp, #0x24\n"
        ".inst 0xe8bd83f0 @ pop {r4, r5, r6, r7, r8, sb, pc}\n"
        ".word 0x00472a88 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0014be88, 112)
extern "C" __attribute__((naked)) void func_0014be88() {
    asm volatile(
        ".arm\n"
        ".inst 0xe2801004 @ add r1, r0, #4\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe5801004 @ str r1, [r0, #4]\n"
        ".inst 0xe5802000 @ str r2, [r0]\n"
        ".inst 0xe5801008 @ str r1, [r0, #8]\n"
        ".inst 0xe2803010 @ add r3, r0, #0x10\n"
        ".inst 0xe1c020fc @ strd r2, r3, [r0, #0xc]\n"
        ".inst 0xe2801018 @ add r1, r0, #0x18\n"
        ".inst 0xe5803014 @ str r3, [r0, #0x14]\n"
        ".inst 0xe280301c @ add r3, r0, #0x1c\n"
        ".inst 0xe1c120f0 @ strd r2, r3, [r1]\n"
        ".inst 0xe280c024 @ add ip, r0, #0x24\n"
        ".inst 0xe5803020 @ str r3, [r0, #0x20]\n"
        ".inst 0xe3a01001 @ mov r1, #1\n"
        ".inst 0xe3e03102 @ mvn r3, #0x80000000\n"
        ".inst 0xeddf0a0a @ vldr s1, [pc, #0x28]\n"
        ".inst 0xe88c000a @ stm ip, {r1, r3}\n"
        ".inst 0xed9f0a07 @ vldr s0, [pc, #0x1c]\n"
        ".inst 0xedc00a0b @ vstr s1, [r0, #0x2c]\n"
        ".inst 0xed800a0c @ vstr s0, [r0, #0x30]\n"
        ".inst 0xe5802034 @ str r2, [r0, #0x34]\n"
        ".inst 0xed800a0e @ vstr s0, [r0, #0x38]\n"
        ".inst 0xed800a0f @ vstr s0, [r0, #0x3c]\n"
        ".inst 0xed800a10 @ vstr s0, [r0, #0x40]\n"
        ".inst 0xed800a11 @ vstr s0, [r0, #0x44]\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x00000000 @ bounded tail data\n"
        ".word 0x3f800000 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001539a4, 112)
extern "C" __attribute__((naked)) void func_001539a4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d47f0 @ push {r4, r5, r6, r7, r8, sb, sl, lr}\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe1a06002 @ mov r6, r2\n"
        ".inst 0xe1a07003 @ mov r7, r3\n"
        ".inst 0xe1cd82d0 @ ldrd r8, sb, [sp, #0x20]\n"
        ".inst 0xee1d4f70 @ mrc p15, #0, r4, c13, c0, #3\n"
        ".inst 0xe59f1048 @ ldr r1, [pc, #0x48]\n"
        ".inst 0xe5a41080 @ str r1, [r4, #0x80]!\n"
        ".inst 0xe5840004 @ str r0, [r4, #4]\n"
        ".inst 0xe59f0040 @ ldr r0, [pc, #0x40]\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xef000032 @ svc #0x32\n"
        ".inst 0xe2101102 @ ands r1, r0, #0x80000000\n"
        ".inst 0x4a00000a @ bmi #0x153a08\n"
        ".inst 0xe1c400d8 @ ldrd r0, r1, [r4, #8]\n"
        ".inst 0xe1c500f0 @ strd r0, r1, [r5]\n"
        ".inst 0xe5d40010 @ ldrb r0, [r4, #0x10]\n"
        ".inst 0xe5c60000 @ strb r0, [r6]\n"
        ".inst 0xe5d40014 @ ldrb r0, [r4, #0x14]\n"
        ".inst 0xe5c70000 @ strb r0, [r7]\n"
        ".inst 0xe5d40018 @ ldrb r0, [r4, #0x18]\n"
        ".inst 0xe5c80000 @ strb r0, [r8]\n"
        ".inst 0xe594001c @ ldr r0, [r4, #0x1c]\n"
        ".inst 0xe5890000 @ str r0, [sb]\n"
        ".inst 0xe5940004 @ ldr r0, [r4, #4]\n"
        ".inst 0xe8bd87f0 @ pop {r4, r5, r6, r7, r8, sb, sl, pc}\n"
        ".word 0x00060040 @ bounded tail data\n"
        ".word 0x004656b0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0019db00, 112)
extern "C" __attribute__((naked)) void script_vm_func_0019db00() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe59f4060 @ ldr r4, [pc, #0x60]\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xe5901000 @ ldr r1, [r0]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x0a000013 @ beq #0x19db68\n"
        ".inst 0xe3510001 @ cmp r1, #1\n"
        ".inst 0x13510002 @ cmpne r1, #2\n"
        ".inst 0x13510003 @ cmpne r1, #3\n"
        ".inst 0x1a00000f @ bne #0x19db68\n"
        ".inst 0xe5901004 @ ldr r1, [r0, #4]\n"
        ".inst 0xe2811001 @ add r1, r1, #1\n"
        ".inst 0xe3510008 @ cmp r1, #8\n"
        ".inst 0xe5801004 @ str r1, [r0, #4]\n"
        ".inst 0x1a000003 @ bne #0x19db4c\n"
        ".inst 0xe5900014 @ ldr r0, [r0, #0x14]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000007 @ beq #0x19db68\n"
        ".inst 0xeb01be6b @ bl #0x20d4fc\n"
        ".inst 0xe5940000 @ ldr r0, [r4]\n"
        ".inst 0xe5901004 @ ldr r1, [r0, #4]\n"
        ".inst 0xe351003c @ cmp r1, #0x3c\n"
        ".inst 0xda000002 @ ble #0x19db68\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe5801000 @ str r1, [r0]\n"
        ".inst 0xe5801004 @ str r1, [r0, #4]\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x00447a98 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001a07cc, 112)
extern "C" __attribute__((naked)) void func_001a07cc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe59000bc @ ldr r0, [r0, #0xbc]\n"
        ".inst 0xe5945018 @ ldr r5, [r4, #0x18]\n"
        ".inst 0xe3a01002 @ mov r1, #2\n"
        ".inst 0xe0811105 @ add r1, r1, r5, lsl #2\n"
        ".inst 0xe19000b1 @ ldrh r0, [r0, r1]\n"
        ".inst 0xe59f1044 @ ldr r1, [pc, #0x44]\n"
        ".inst 0xe5814020 @ str r4, [r1, #0x20]\n"
        ".inst 0xe59f1040 @ ldr r1, [pc, #0x40]\n"
        ".inst 0xe0816180 @ add r6, r1, r0, lsl #3\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe12fff30 @ blx r0\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x03a00002 @ moveq r0, #2\n"
        ".inst 0x0a000008 @ beq #0x1a0830\n"
        ".inst 0xe5960004 @ ldr r0, [r6, #4]\n"
        ".inst 0xe594101c @ ldr r1, [r4, #0x1c]\n"
        ".inst 0xe0410000 @ sub r0, r1, r0\n"
        ".inst 0xe584001c @ str r0, [r4, #0x1c]\n"
        ".inst 0xe5940018 @ ldr r0, [r4, #0x18]\n"
        ".inst 0xe1500005 @ cmp r0, r5\n"
        ".inst 0x02800001 @ addeq r0, r0, #1\n"
        ".inst 0x05840018 @ streq r0, [r4, #0x18]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
        ".word 0x0044de98 @ bounded tail data\n"
        ".word 0x00406038 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001b427c, 112)
extern "C" __attribute__((naked)) void script_vm_func_001b427c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe3a04000 @ mov r4, #0\n"
        ".inst 0xe1a07004 @ mov r7, r4\n"
        ".inst 0xe59f6058 @ ldr r6, [pc, #0x58]\n"
        ".inst 0xe0841084 @ add r1, r4, r4, lsl #1\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe0800181 @ add r0, r0, r1, lsl #3\n"
        ".inst 0xe2805008 @ add r5, r0, #8\n"
        ".inst 0xe590001c @ ldr r0, [r0, #0x1c]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x1b42b0\n"
        ".inst 0xeb043860 @ bl #0x2c2430\n"
        ".inst 0xe5857014 @ str r7, [r5, #0x14]\n"
        ".inst 0xe5950010 @ ldr r0, [r5, #0x10]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x1b42c4\n"
        ".inst 0xeb044027 @ bl #0x2c4360\n"
        ".inst 0xe5857010 @ str r7, [r5, #0x10]\n"
        ".inst 0xe2844001 @ add r4, r4, #1\n"
        ".inst 0xe3540010 @ cmp r4, #0x10\n"
        ".inst 0xbaffffee @ blt #0x1b428c\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000001 @ beq #0x1b42e4\n"
        ".inst 0xeb04401f @ bl #0x2c4360\n"
        ".inst 0xe5867000 @ str r7, [r6]\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
        ".word 0x00447a10 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001ecb34, 112)
extern "C" __attribute__((naked)) void engine_func_001ecb34() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d40f0 @ push {r4, r5, r6, r7, lr}\n"
        ".inst 0xe24dd00c @ sub sp, sp, #0xc\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xeb0284fd @ bl #0x28df3c\n"
        ".inst 0xe59f0054 @ ldr r0, [pc, #0x54]\n"
        ".inst 0xe3a05006 @ mov r5, #6\n"
        ".inst 0xe3a04001 @ mov r4, #1\n"
        ".inst 0xe5900004 @ ldr r0, [r0, #4]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x13a01014 @ movne r1, #0x14\n"
        ".inst 0x15c01a11 @ strbne r1, [r0, #0xa11]\n"
        ".inst 0xeb026741 @ bl #0x28686c\n"
        ".inst 0xe1a07000 @ mov r7, r0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xeb02a8fb @ bl #0x296f60\n"
        ".inst 0xe1a06000 @ mov r6, r0\n"
        ".inst 0xeb0272b1 @ bl #0x289640\n"
        ".inst 0xe3a01000 @ mov r1, #0\n"
        ".inst 0xe1a02000 @ mov r2, r0\n"
        ".inst 0xe58d1004 @ str r1, [sp, #4]\n"
        ".inst 0xe1a03005 @ mov r3, r5\n"
        ".inst 0xe1a01006 @ mov r1, r6\n"
        ".inst 0xe1a00007 @ mov r0, r7\n"
        ".inst 0xe58d4000 @ str r4, [sp]\n"
        ".inst 0xeb026763 @ bl #0x286928\n"
        ".inst 0xe28dd00c @ add sp, sp, #0xc\n"
        ".inst 0xe8bd80f0 @ pop {r4, r5, r6, r7, pc}\n"
        ".word 0x0043e188 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x001f417c, 112)
extern "C" __attribute__((naked)) void func_001f417c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xeb019058 @ bl #0x2582e8\n"
        ".inst 0xe1b04000 @ movs r4, r0\n"
        ".inst 0x0a000012 @ beq #0x1f41d8\n"
        ".inst 0xeb018fc5 @ bl #0x2580a8\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xebfe6cee @ bl #0x18f554\n"
        ".inst 0xed900a00 @ vldr s0, [r0]\n"
        ".inst 0xeddf0a0f @ vldr s1, [pc, #0x3c]\n"
        ".inst 0xeeb40a60 @ vcmp.f32 s0, s1\n"
        ".inst 0xeef1fa10 @ vmrs apsr_nzcv, fpscr\n"
        ".inst 0x0d901a01 @ vldreq s2, [r0, #4]\n"
        ".inst 0x0eb41a60 @ vcmpeq.f32 s2, s1\n"
        ".inst 0x0ef1fa10 @ vmrseq apsr_nzcv, fpscr\n"
        ".inst 0x0a000007 @ beq #0x1f41d8\n"
        ".inst 0xe59f1028 @ ldr r1, [pc, #0x28]\n"
        ".inst 0xeddf0a08 @ vldr s1, [pc, #0x20]\n"
        ".inst 0xee200a20 @ vmul.f32 s0, s0, s1\n"
        ".inst 0xe5911000 @ ldr r1, [r1]\n"
        ".inst 0xed810a18 @ vstr s0, [r1, #0x60]\n"
        ".inst 0xed900a01 @ vldr s0, [r0, #4]\n"
        ".inst 0xee200a20 @ vmul.f32 s0, s0, s1\n"
        ".inst 0xed810a19 @ vstr s0, [r1, #0x64]\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
        ".word 0x00000000 @ bounded tail data\n"
        ".word 0x41f00000 @ bounded tail data\n"
        ".word 0x0043ded0 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0014d390, 116)
extern "C" __attribute__((naked)) void engine_func_0014d390() {
    asm volatile(
        ".arm\n"
        ".inst 0xe5900004 @ ldr r0, [r0, #4]\n"
        ".inst 0xe1a00000 @ mov r0, r0\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04002 @ mov r4, r2\n"
        ".inst 0xe590003c @ ldr r0, [r0, #0x3c]\n"
        ".inst 0xeb05666b @ bl #0x2a6d58\n"
        ".inst 0xe1b05000 @ movs r5, r0\n"
        ".inst 0x0a000013 @ beq #0x14d400\n"
        ".inst 0xeb05665c @ bl #0x2a6d28\n"
        ".inst 0xe3500003 @ cmp r0, #3\n"
        ".inst 0x13a00000 @ movne r0, #0\n"
        ".inst 0x1a00000f @ bne #0x14d400\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb001369 @ bl #0x152170\n"
        ".inst 0xe1a05000 @ mov r5, r0\n"
        ".inst 0xe5900000 @ ldr r0, [r0]\n"
        ".inst 0xe5840000 @ str r0, [r4]\n"
        ".inst 0xe5950004 @ ldr r0, [r5, #4]\n"
        ".inst 0xe5840004 @ str r0, [r4, #4]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb0012ee @ bl #0x151fa0\n"
        ".inst 0xe5c40008 @ strb r0, [r4, #8]\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb0012f5 @ bl #0x151fc8\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x13a00001 @ movne r0, #1\n"
        ".inst 0xe5c40009 @ strb r0, [r4, #9]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x0014fc74, 116)
extern "C" __attribute__((naked)) void func_0014fc74() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010 @ push {r4, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xeb05761b @ bl #0x2ad4f0\n"
        ".inst 0xe1a01004 @ mov r1, r4\n"
        ".inst 0xeb000f2d @ bl #0x153940\n"
        ".inst 0xe5941008 @ ldr r1, [r4, #8]\n"
        ".inst 0xe3e00000 @ mvn r0, #0\n"
        ".inst 0xe3110070 @ tst r1, #0x70\n"
        ".inst 0x05840008 @ streq r0, [r4, #8]\n"
        ".inst 0x0a000004 @ beq #0x14fcb0\n"
        ".inst 0xe3110020 @ tst r1, #0x20\n"
        ".inst 0x05942000 @ ldreq r2, [r4]\n"
        ".inst 0xe2011007 @ and r1, r1, #7\n"
        ".inst 0x05842004 @ streq r2, [r4, #4]\n"
        ".inst 0xe5841008 @ str r1, [r4, #8]\n"
        ".inst 0xe5941018 @ ldr r1, [r4, #0x18]\n"
        ".inst 0xe5942000 @ ldr r2, [r4]\n"
        ".inst 0xe2011007 @ and r1, r1, #7\n"
        ".inst 0xe3520000 @ cmp r2, #0\n"
        ".inst 0xe5841018 @ str r1, [r4, #0x18]\n"
        ".inst 0x05840008 @ streq r0, [r4, #8]\n"
        ".inst 0xe5941004 @ ldr r1, [r4, #4]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x05840008 @ streq r0, [r4, #8]\n"
        ".inst 0xe5941010 @ ldr r1, [r4, #0x10]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x05840018 @ streq r0, [r4, #0x18]\n"
        ".inst 0xe5841014 @ str r1, [r4, #0x14]\n"
        ".inst 0xe8bd8010 @ pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00152224, 116)
extern "C" __attribute__((naked)) void func_00152224() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070 @ push {r4, r5, r6, lr}\n"
        ".inst 0xe1a04002 @ mov r4, r2\n"
        ".inst 0xe590003c @ ldr r0, [r0, #0x3c]\n"
        ".inst 0xeb000d44 @ bl #0x155748\n"
        ".inst 0xe1b05000 @ movs r5, r0\n"
        ".inst 0x0a000015 @ beq #0x152294\n"
        ".inst 0xeb000d71 @ bl #0x155808\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000005 @ beq #0x152260\n"
        ".inst 0xe3500001 @ cmp r0, #1\n"
        ".inst 0x0a00000c @ beq #0x152284\n"
        ".inst 0xe3500002 @ cmp r0, #2\n"
        ".inst 0x03a00000 @ moveq r0, #0\n"
        ".inst 0x0a00000d @ beq #0x152294\n"
        ".inst 0xea00000b @ b #0x152290\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb000d70 @ bl #0x15582c\n"
        ".inst 0xe5901008 @ ldr r1, [r0, #8]\n"
        ".inst 0xe5841000 @ str r1, [r4]\n"
        ".inst 0xe5900004 @ ldr r0, [r0, #4]\n"
        ".inst 0xe3700001 @ cmn r0, #1\n"
        ".inst 0x12800008 @ addne r0, r0, #8\n"
        ".inst 0xe5840004 @ str r0, [r4, #4]\n"
        ".inst 0xea000002 @ b #0x152290\n"
        ".inst 0xe1a00005 @ mov r0, r5\n"
        ".inst 0xeb000d53 @ bl #0x1557dc\n"
        ".inst 0xe5840008 @ str r0, [r4, #8]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd8070 @ pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x00153750, 116)
extern "C" __attribute__((naked)) void func_00153750() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d47f0 @ push {r4, r5, r6, r7, r8, sb, sl, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe28d0020 @ add r0, sp, #0x20\n"
        ".inst 0xe1a0a001 @ mov sl, r1\n"
        ".inst 0xe8900380 @ ldm r0, {r7, r8, sb}\n"
        ".inst 0xe1a05002 @ mov r5, r2\n"
        ".inst 0xe1a06003 @ mov r6, r3\n"
        ".inst 0xeb059f90 @ bl #0x2bb5b4\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000010 @ beq #0x1537bc\n"
        ".inst 0xe59f0040 @ ldr r0, [pc, #0x40]\n"
        ".inst 0xe19000b4 @ ldrh r0, [r0, r4]\n"
        ".inst 0xe2000001 @ and r0, r0, #1\n"
        ".inst 0xe0800080 @ add r0, r0, r0, lsl #1\n"
        ".inst 0xe0840280 @ add r0, r4, r0, lsl #5\n"
        ".inst 0xe080010a @ add r0, r0, sl, lsl #2\n"
        ".inst 0xe2800a01 @ add r0, r0, #0x1000\n"
        ".inst 0xe59010b0 @ ldr r1, [r0, #0xb0]\n"
        ".inst 0xe1c194b0 @ strh sb, [r1, #0x40]\n"
        ".inst 0xe1c184b2 @ strh r8, [r1, #0x42]\n"
        ".inst 0xe1c174b4 @ strh r7, [r1, #0x44]\n"
        ".inst 0xe1c164b6 @ strh r6, [r1, #0x46]\n"
        ".inst 0xe1c154b8 @ strh r5, [r1, #0x48]\n"
        ".inst 0xe5910000 @ ldr r0, [r1]\n"
        ".inst 0xe3800401 @ orr r0, r0, #0x1000000\n"
        ".inst 0xe5810000 @ str r0, [r1]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd87f0 @ pop {r4, r5, r6, r7, r8, sb, sl, pc}\n"
        ".word 0x0000131a @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0015647c, 116)
extern "C" __attribute__((naked)) void engine_func_0015647c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0 @ push {r4, r5, r6, r7, r8, lr}\n"
        ".inst 0xe1a04000 @ mov r4, r0\n"
        ".inst 0xe1a05001 @ mov r5, r1\n"
        ".inst 0xe1a07002 @ mov r7, r2\n"
        ".inst 0xeb059448 @ bl #0x2bb5b4\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000014 @ beq #0x1564ec\n"
        ".inst 0xe2840c13 @ add r0, r4, #0x1300\n"
        ".inst 0xe3a02020 @ mov r2, #0x20\n"
        ".inst 0xe1d011ba @ ldrh r1, [r0, #0x1a]\n"
        ".inst 0xe1d001be @ ldrh r0, [r0, #0x1e]\n"
        ".inst 0xe2011001 @ and r1, r1, #1\n"
        ".inst 0xe0811081 @ add r1, r1, r1, lsl #1\n"
        ".inst 0xe0800080 @ add r0, r0, r0, lsl #1\n"
        ".inst 0xe0841281 @ add r1, r4, r1, lsl #5\n"
        ".inst 0xe0811105 @ add r1, r1, r5, lsl #2\n"
        ".inst 0xe0840280 @ add r0, r4, r0, lsl #5\n"
        ".inst 0xe2811a01 @ add r1, r1, #0x1000\n"
        ".inst 0xe0800105 @ add r0, r0, r5, lsl #2\n"
        ".inst 0xe2800a01 @ add r0, r0, #0x1000\n"
        ".inst 0xe59160b0 @ ldr r6, [r1, #0xb0]\n"
        ".inst 0xe5900230 @ ldr r0, [r0, #0x230]\n"
        ".inst 0xe1a01007 @ mov r1, r7\n"
        ".inst 0xeb05bec5 @ bl #0x2c5ff4\n"
        ".inst 0xe5960000 @ ldr r0, [r6]\n"
        ".inst 0xe3800004 @ orr r0, r0, #4\n"
        ".inst 0xe5860000 @ str r0, [r6]\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe8bd81f0 @ pop {r4, r5, r6, r7, r8, pc}\n"
    );
}

// DECOMP_FUNC(0x0015dcc8, 116)
extern "C" __attribute__((naked)) void func_0015dcc8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3a02000 @ mov r2, #0\n"
        ".inst 0xe1a01002 @ mov r1, r2\n"
        ".inst 0xe2803002 @ add r3, r0, #2\n"
        ".inst 0xe52d4004 @ str r4, [sp, #-4]!\n"
        ".inst 0xe6afc071 @ sxtb ip, r1\n"
        ".inst 0xe08cc000 @ add ip, ip, r0\n"
        ".inst 0xe5dc4004 @ ldrb r4, [ip, #4]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x11dcc0d8 @ ldrsbne ip, [ip, #8]\n"
        ".inst 0xe59f4044 @ ldr r4, [pc, #0x44]\n"
        ".inst 0x03a0c000 @ moveq ip, #0\n"
        ".inst 0xe00c049c @ mul ip, ip, r4\n"
        ".inst 0xe082220c @ add r2, r2, ip, lsl #4\n"
        ".inst 0xe6afc071 @ sxtb ip, r1\n"
        ".inst 0xe08cc003 @ add ip, ip, r3\n"
        ".inst 0xe2811001 @ add r1, r1, #1\n"
        ".inst 0xe5dc4004 @ ldrb r4, [ip, #4]\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x11dcc0d8 @ ldrsbne ip, [ip, #8]\n"
        ".inst 0xe59f401c @ ldr r4, [pc, #0x1c]\n"
        ".inst 0x03a0c000 @ moveq ip, #0\n"
        ".inst 0xe3510002 @ cmp r1, #2\n"
        ".inst 0xe00c049c @ mul ip, ip, r4\n"
        ".inst 0xe082230c @ add r2, r2, ip, lsl #6\n"
        ".inst 0xbaffffea @ blt #0x15dcd8\n"
        ".inst 0xe49d4004 @ pop {r4}\n"
        ".inst 0xe1a00002 @ mov r0, r2\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x00000271 @ bounded tail data\n"
    );
}

// DECOMP_FUNC(0x0015df9c, 116)
extern "C" __attribute__((naked)) void engine_func_0015df9c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d40f0 @ push {r4, r5, r6, r7, lr}\n"
        ".inst 0xe1a06000 @ mov r6, r0\n"
        ".inst 0xe2804044 @ add r4, r0, #0x44\n"
        ".inst 0xe24dd014 @ sub sp, sp, #0x14\n"
        ".inst 0xe1a07001 @ mov r7, r1\n"
        ".inst 0xe1a05002 @ mov r5, r2\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb0596ba @ bl #0x2c3aa8\n"
        ".inst 0xe28d3004 @ add r3, sp, #4\n"
        ".inst 0xe2850d0a @ add r0, r5, #0x280\n"
        ".inst 0xe2851c05 @ add r1, r5, #0x500\n"
        ".inst 0xe2852d1e @ add r2, r5, #0x780\n"
        ".inst 0xe58d5000 @ str r5, [sp]\n"
        ".inst 0xe8830007 @ stm r3, {r0, r1, r2}\n"
        ".inst 0xe0861187 @ add r1, r6, r7, lsl #3\n"
        ".inst 0xe5910034 @ ldr r0, [r1, #0x34]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x0a000002 @ beq #0x15dff0\n"
        ".inst 0xe1a0100d @ mov r1, sp\n"
        ".inst 0xeb000214 @ bl #0x15e840\n"
        ".inst 0xea000003 @ b #0x15e000\n"
        ".inst 0xe5910038 @ ldr r0, [r1, #0x38]\n"
        ".inst 0xe3500000 @ cmp r0, #0\n"
        ".inst 0x11a0100d @ movne r1, sp\n"
        ".inst 0x1b00024b @ blne #0x15e930\n"
        ".inst 0xe1a00004 @ mov r0, r4\n"
        ".inst 0xeb059686 @ bl #0x2c3a24\n"
        ".inst 0xe28dd014 @ add sp, sp, #0x14\n"
        ".inst 0xe8bd80f0 @ pop {r4, r5, r6, r7, pc}\n"
    );
}

// DECOMP_FUNC(0x001a7c38, 116)
extern "C" __attribute__((naked)) void func_001a7c38() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59fc068 @ ldr ip, [pc, #0x68]\n"
        ".inst 0xe52d4004 @ str r4, [sp, #-4]!\n"
        ".inst 0xe3520000 @ cmp r2, #0\n"
        ".inst 0xe3a00000 @ mov r0, #0\n"
        ".inst 0xe59cc000 @ ldr ip, [ip]\n"
        ".inst 0x0a00000e @ beq #0x1a7c8c\n"
        ".inst 0xe1a02102 @ lsl r2, r2, #2\n"
        ".inst 0xe5dc4042 @ ldrb r4, [ip, #0x42]\n"
        ".inst 0xe2422004 @ sub r2, r2, #4\n"
        ".inst 0xe0822001 @ add r2, r2, r1\n"
        ".inst 0xe3540000 @ cmp r4, #0\n"
        ".inst 0x00831083 @ addeq r1, r3, r3, lsl #1\n"
        ".inst 0x01a01101 @ lsleq r1, r1, #2\n"
        ".inst 0x13a01000 @ movne r1, #0\n"
        ".inst 0xe0811002 @ add r1, r1, r2\n"
        ".inst 0xe08c1181 @ add r1, ip, r1, lsl #3\n"
        ".inst 0xe2811c07 @ add r1, r1, #0x700\n"
        ".inst 0xe1d113bc @ ldrh r1, [r1, #0x3c]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x0a000005 @ beq #0x1a7ca0\n"
        ".inst 0xea000003 @ b #0x1a7c9c\n"
        ".inst 0xe081100c @ add r1, r1, ip\n"
        ".inst 0xe5d11678 @ ldrb r1, [r1, #0x678]\n"
        ".inst 0xe3510000 @ cmp r1, #0\n"
        ".inst 0x0a000000 @ beq #0x1a7ca0\n"
        ".inst 0xe3a00001 @ mov r0, #1\n"
        ".inst 0xe49d4004 @ pop {r4}\n"
        ".inst 0xe12fff1e @ bx lr\n"
        ".word 0x0043dcf0 @ bounded tail data\n"
    );
}

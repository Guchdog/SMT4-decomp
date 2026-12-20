#include "types.h"

extern "C" u32 camp_func_0028fde4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028fde4
extern "C" u32 camp_func_0029e8e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029e8e8
extern "C" u32 engine_func_0021f43c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0021f43c
extern "C" u32 engine_func_00234a3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00234a3c
extern "C" u32 engine_func_0023963c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023963c
extern "C" u32 engine_func_00246874(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00246874
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 func_001215dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001215dc
extern "C" u32 func_0023a774(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023a774
extern "C" u32 func_00292300(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00292300
extern "C" u32 func_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bbd40
extern "C" u32 func_002c85f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c85f0
extern "C" u32 script_vm_func_002b6700(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6700
extern "C" u32 shop_func_002ae650(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae650
extern "C" u32 ui_func_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bffbc
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0b94
extern "C" u32 ui_func_00380b4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00380b4c


extern "C" void camp_func_002c0144();
extern "C" u32 engine_func_002b96f0(u32 group, u32 subindex);
extern "C" void engine_func_002bc9d8();
extern "C" void engine_func_0035ffd8();
extern "C" void func_002aca14();
extern "C" void func_00356ed0();
extern "C" void func_003e698c();
extern "C" void func_003e69c0();
extern "C" void script_vm_func_002cc110();
extern "C" void shop_func_002337a0();

// DECOMP_FUNC(0x0037a548, 20)
extern "C" u32 func_0037a548(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_001215dc(a0, a1, a2, a3);
    return a0;
}
// DECOMP_FUNC(0x003bbec0, 20)
extern "C" u32 camp_func_003bbec0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_0021f43c(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}
// DECOMP_FUNC(0x003c3044, 20)
extern "C" __attribute__((naked)) void camp_func_003c3044() {
    asm volatile(
        "push {r3, lr}\n"
        "mov ip, #0\n"
        "str ip, [sp]\n"
        "bl camp_func_002c0144\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x003c3058, 20)
extern "C" __attribute__((naked)) void camp_func_003c3058() {
    asm volatile(
        "push {r3, lr}\n"
        "mov ip, #3\n"
        "str ip, [sp]\n"
        "bl camp_func_002c0144\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x003dce60, 20)
extern "C" u32 script_vm_func_003dce60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00246874(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x003dd1f4, 20)
extern "C" u32 engine_func_003dd1f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00246874(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x003e0790, 20)
extern "C" u32 engine_func_003e0790(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_0023963c(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x003e7024, 20)
extern "C" __attribute__((naked)) void func_003e7024() {
    asm volatile(
        "push {r4, lr}\n"
        "ldr r0, [r0, #8]\n"
        "bl func_003e698c\n"
        "ldr r0, [r0]\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x003e706c, 20)
extern "C" __attribute__((naked)) void func_003e706c() {
    asm volatile(
        "push {r4, lr}\n"
        "ldr r0, [r0, #8]\n"
        "bl func_003e69c0\n"
        "ldr r0, [r0]\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x0022737c, 24)
extern "C" __attribute__((naked)) void ui_func_0022737c() {
    asm volatile(
        "push {r4, r5, r6, lr}\n"
        "mov r4, r1\n"
        "mov r5, r2\n"
        "bl ui_func_002c0ac8\n"
        "strd r4, r5, [r0, #0x58]\n"
        "pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x00227394, 24)
extern "C" __attribute__((naked)) void ui_func_00227394() {
    asm volatile(
        "push {r4, r5, r6, lr}\n"
        "mov r4, r1\n"
        "mov r5, r2\n"
        "bl ui_func_002c0ac8\n"
        "strd r4, r5, [r0, #0x7c]\n"
        "pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x0022ba54, 24)
extern "C" __attribute__((naked)) void engine_func_0022ba54() {
    asm volatile(
        "push {r4, lr}\n"
        "mov r4, r0\n"
        "bl shop_func_002337a0\n"
        "add r0, r4, r0, lsl #2\n"
        "ldr r0, [r0, #0x530]\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x0022f34c, 24)
extern "C" u32 func_0022f34c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = shop_func_002ae650(a0, a1, a2, a3);
    u32 t1 = (t0 == 0xau) ? (0x1u) : (t0);
    u32 t2 = (t0 != 0xau) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00240e04, 24)
extern "C" u32 script_vm_func_00240e04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = (t1 + 0x200u);
    return t2;
}
// DECOMP_FUNC(0x00241d70, 24)
extern "C" u32 script_vm_func_00241d70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x201u)));
    return t2;
}

// DECOMP_FUNC(0x0025c064, 24)
extern "C" __attribute__((naked)) void engine_func_0025c064() {
    asm volatile(
        "push {r0, lr}\n"
        "vpush {d0, d1}\n"
        "mov r1, sp\n"
        "bl script_vm_func_002cc110\n"
        "add sp, sp, #0x14\n"
        "pop {pc}\n"
    );
}

// DECOMP_FUNC(0x002762d0, 24)
extern "C" u32 script_vm_func_002762d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = (t0 + a0);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0xbd8u)));
    return t2;
}

// DECOMP_FUNC(0x00288918, 24)
extern "C" u32 script_vm_func_00288918(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_00240e04(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>(t0));
    u32 t2 = (t1 & 0x40u);
    u32 t3 = (t2 >> 0x6u);
    return t3;
}

// DECOMP_FUNC(0x00288930, 24)
extern "C" u32 script_vm_func_00288930(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_00240e04(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>(t0));
    u32 t2 = (t1 & 0x20u);
    u32 t3 = (t2 >> 0x5u);
    return t3;
}

// DECOMP_FUNC(0x0028ec78, 24)
extern "C" u32 battle_func_0028ec78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_0028fde4(a0, a1, a2, a3);
    u32 t1 = (static_cast<s32>(t0) > static_cast<s32>(0x0u)) ? (0x1u) : (t0);
    u32 t2 = (static_cast<s32>(t0) <= static_cast<s32>(0x0u)) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00299224, 24)
extern "C" u32 script_vm_func_00299224(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b6700(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x7u)))) : (t0);
    u32 t2 = (t0 != 0x0u) ? ((t1 & 0x1u)) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002a63f8, 24)
extern "C" u32 ui_func_002a63f8(u32 group, u32 subindex) {
    const u32 record = engine_func_002b96f0(group, subindex);
    return (*reinterpret_cast<const u32*>(record + 0x10u) & 4u) != 0 ? 1u : 0u;
}

// DECOMP_FUNC(0x002b7488, 24)
extern "C" __attribute__((naked)) void engine_func_002b7488() {
    asm volatile(
        "push {r3, lr}\n"
        "mov r1, sp\n"
        "mov r0, #0x208\n"
        "bl engine_func_002bc9d8\n"
        "ldr r0, [sp]\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x002b756c, 24)
extern "C" u32 engine_func_002b756c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t3 = (t2 + t1);
    return t3;
}

// DECOMP_FUNC(0x002c0c5c, 24)
extern "C" u32 ui_func_002c0c5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0b94(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x1ec00u);
    u32 t2 = (t1 + 0x51u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>(t2));
    return t3;
}

// DECOMP_FUNC(0x002cd844, 24)
extern "C" u32 func_002cd844(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_00292300(0x0u, 0x1u, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002df798, 24)
extern "C" u32 engine_func_002df798(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = (t0 + a0);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0xc18u)));
    return t2;
}

// DECOMP_FUNC(0x002e4238, 24)
extern "C" u32 camp_func_002e4238(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_0029e8e8(0x0u, 0x0u, a2, a3);
    return 0x1u;
}
// DECOMP_FUNC(0x00310d00, 24)
extern "C" u32 func_00310d00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002c85f0(a0, a1, a2, a3);
    u32 t1 = (t0 == 0x5u) ? (0x0u) : (t0);
    u32 t2 = (t0 != 0x5u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00316e2c, 24)
extern "C" u32 engine_func_00316e2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x1cu)));
    u32 t2 = (t1 != 0x1u) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x0032483c, 24)
extern "C" u32 ui_func_0032483c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002bffbc(0x0u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x00328658, 24)
extern "C" u32 ui_func_00328658(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002bffbc(0x0u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x00328670, 24)
extern "C" u32 ui_func_00328670(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002bffbc(0x0u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x00343d28, 24)
extern "C" u32 engine_func_00343d28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x10u)));
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00348a94, 24)
extern "C" u32 func_00348a94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00380b4c(a0, a1, a2, a3);
    *reinterpret_cast<u32*>((t0 + 0x20u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t0 + 0x24u)) = static_cast<u32>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x00351028, 24)
extern "C" u32 func_00351028(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x158u);
    u32 t1 = func_0023a774(t0, a1, a2, a3);
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x003537e8, 24)
extern "C" __attribute__((naked)) void func_003537e8() {
    asm volatile(
        "add r0, r0, #0x14\n"
        "push {r4, lr}\n"
        "bl engine_func_0035ffd8\n"
        "lsrs r1, r0, #0x1f\n"
        "moveq r0, #0\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00354d50, 24)
extern "C" __attribute__((naked)) void func_00354d50() {
    asm volatile(
        "push {r3, lr}\n"
        "add r0, r0, #8\n"
        "ldr r1, [sp, #8]\n"
        "str r1, [sp]\n"
        "bl func_002aca14\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x00354d68, 24)
extern "C" __attribute__((naked)) void func_00354d68() {
    asm volatile(
        "push {r3, lr}\n"
        "add r0, r0, #8\n"
        "ldr ip, [sp, #8]\n"
        "str ip, [sp]\n"
        "bl func_00356ed0\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x00383884, 24)
extern "C" __attribute__((naked)) void script_vm_func_00383884() {
    asm volatile(
        "push {r4, lr}\n"
        "ldr r0, [r0, #0xd0c]\n"
        "uxth r0, r0\n"
        "bl script_vm_func_002b6700\n"
        "ldrh r0, [r0]\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x0038b600, 24)
extern "C" u32 func_0038b600(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x88u);
    u32 t1 = engine_func_00234a3c(t0, a1, a2, a3);
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

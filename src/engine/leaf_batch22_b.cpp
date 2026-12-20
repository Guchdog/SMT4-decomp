#include "types.h"

// Literal words after each unconditional return stay at their original PC-relative offsets.
// DECOMP_FUNC(0x00259544, 24)
extern "C" __attribute__((naked)) void script_vm_func_00259544() {
    asm volatile(
        "ldr r2, [pc, #0xc]\n"
        "mov r3, #1\n"
        "strb r3, [r2]\n"
        "strd r0, r1, [r2, #4]\n"
        "bx lr\n"
        ".word 0x004937a0\n"
    );
}
// DECOMP_FUNC(0x00269f1c, 24)
extern "C" u32 camp_func_00269f1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43daa8u));
    if (t0 != 0x0u) { *reinterpret_cast<u32*>((t0 + 0xd34u)) = static_cast<u32>(a0); }
    return a0;
}

// DECOMP_FUNC(0x0026ca0c, 24)
extern "C" u32 script_vm_func_0026ca0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e0f8u));
    *reinterpret_cast<u32*>((t0 + 0x14u)) = static_cast<u32>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x0026dd50, 24)
extern "C" u32 script_vm_func_0026dd50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1e00u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0x61u)));
    return t2;
}

// DECOMP_FUNC(0x00273a98, 24)
extern "C" u32 script_vm_func_00273a98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    *reinterpret_cast<u32*>((t0 + 0x30u)) = static_cast<u32>(0x2u);
    return t0;
}

// DECOMP_FUNC(0x00282e54, 24)
extern "C" u32 battle_func_00282e54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x9800u);
    u32 t2 = (t1 + 0x74u);
    return t2;
}

// DECOMP_FUNC(0x00282f24, 24)
extern "C" u32 script_vm_func_00282f24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43daa8u));
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002891c8, 24)
extern "C" u32 ui_func_002891c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1f800u);
    u32 t2 = (t1 + 0xe8u);
    return t2;
}

// DECOMP_FUNC(0x0028d838, 24)
extern "C" __attribute__((naked)) void camp_func_0028d838() {
    asm volatile(
        "ldr r0, [pc, #0xc]\n"
        "ldr r0, [r0, #4]\n"
        "add r0, r0, #0x400\n"
        "ldrsb r0, [r0, #0xcb]\n"
        "bx lr\n"
        ".word 0x0043da28\n"
    );
}

// DECOMP_FUNC(0x0028df3c, 24)
extern "C" uint32_t ui_func_0028df3c(uint32_t value) {
    if (value + 1u < 3u) {
        *reinterpret_cast<volatile uint32_t*>(0x0043e0bcu) = value;
    }
    return value;
}

// DECOMP_FUNC(0x00291000, 24)
extern "C" u32 script_vm_func_00291000(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43da28u + 0x4u)));
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0x4c9u)) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x00295780, 24)
extern "C" u32 script_vm_func_00295780(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434210u));
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0x2f4u)) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x00299084, 24)
extern "C" u32 script_vm_func_00299084(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 >= 0x15eu) ? (0x1u) : (a0);
    u32 t1 = (a0 < 0x15eu) ? (0x0u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x0029a400, 24)
extern "C" u32 engine_func_0029a400(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1000u);
    *reinterpret_cast<u8*>((t1 + 0x2eeu)) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x0029c6ac, 24)
extern "C" u32 camp_func_0029c6ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1000u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x2e4u)));
    return t2;
}

// DECOMP_FUNC(0x0029e248, 24)
extern "C" u32 camp_func_0029e248(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1e00u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0x60u)));
    return t2;
}

// DECOMP_FUNC(0x002a0f50, 24)
extern "C" u32 script_vm_func_002a0f50(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43da28u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x4cau)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002a0fac, 24)
extern "C" u32 camp_func_002a0fac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1ec00u);
    u32 t2 = (t1 + 0x18u);
    return t2;
}

// DECOMP_FUNC(0x002adf14, 24)
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0xb800u);
    u32 t2 = (t1 + 0x1a4u);
    return t2;
}

// DECOMP_FUNC(0x002af630, 24)
extern "C" u32 func_002af630(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4652a0u));
    u32 t1 = (a0 + t0);
    *reinterpret_cast<u32*>(0x4652a0u) = static_cast<u32>(t1);
    return t1;
}

// DECOMP_FUNC(0x002b6e60, 24)
extern "C" u32 battle_func_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x9000u);
    u32 t2 = (t1 + 0x198u);
    return t2;
}

// DECOMP_FUNC(0x002b8ccc, 24)
extern "C" u32 camp_func_002b8ccc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43da28u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x4c9u)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002b90a8, 24)
extern "C" __attribute__((naked)) void camp_func_002b90a8() {
    asm volatile(
        "ldr r0, [pc, #0xc]\n"
        "ldr r0, [r0, #4]\n"
        "add r0, r0, #0x600\n"
        "ldrsh r0, [r0, #0x4e]\n"
        "bx lr\n"
        ".word 0x0043dcb0\n"
    );
}

// DECOMP_FUNC(0x002bbd40, 24)
extern "C" u32 func_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1e800u);
    u32 t2 = (t1 + 0x1acu);
    return t2;
}

// DECOMP_FUNC(0x002bf2b4, 24)
extern "C" u32 battle_func_002bf2b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e328u));
    *reinterpret_cast<u32*>(0x44e328u) = static_cast<u32>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x002c0110, 24)
extern "C" u32 engine_func_002c0110(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x4u)));
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0xa11u)) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x002c2b1c, 24)
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x8000u);
    u32 t2 = (t1 + 0x28c0u);
    return t2;
}

// DECOMP_FUNC(0x002c2bd0, 24)
extern "C" u32 script_vm_func_002c2bd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x2u));
    u32 t1 = (0x4d9758u + (t0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x10u)));
    return t2;
}

// DECOMP_FUNC(0x002cc1f4, 24)
extern "C" u32 camp_func_002cc1f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43da28u + 0x4u)));
    u32 t1 = (t0 + (a0 << 0x6u));
    u32 t2 = (t1 + 0x4d0u);
    return t2;
}

// DECOMP_FUNC(0x002ccb60, 24)
extern "C" u32 camp_func_002ccb60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43daf8u));
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002cf68c, 24)
extern "C" u32 camp_func_002cf68c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = (t0 + 0x500u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0xf4u)));
    return t2;
}

// DECOMP_FUNC(0x002cf6a4, 24)
extern "C" u32 camp_func_002cf6a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = (t0 + 0x500u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0xf3u)));
    return t2;
}

// DECOMP_FUNC(0x002cf6bc, 24)
extern "C" u32 camp_func_002cf6bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = (t0 + 0x500u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0xc7u)));
    return t2;
}

// DECOMP_FUNC(0x002d1c1c, 24)
extern "C" u32 script_vm_func_002d1c1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447060u));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s8*>((t0 + 0xbu)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002d652c, 24)
extern "C" u32 ui_func_002d652c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dfc0u));
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0x5f2u)) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x002d8dd8, 24)
extern "C" u32 camp_func_002d8dd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x66cu)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002d963c, 24)
extern "C" u32 camp_func_002d963c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1200u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s16*>((t1 + 0xfcu)));
    return t2;
}

// DECOMP_FUNC(0x002d9654, 24)
extern "C" u32 camp_func_002d9654(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002efee8, 24)
extern "C" u32 camp_func_002efee8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = (t0 + 0x900u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x80u)));
    return t2;
}

// DECOMP_FUNC(0x002eff00, 24)
extern "C" u32 camp_func_002eff00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = (t0 + 0x500u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0xf5u)));
    return t2;
}

// DECOMP_FUNC(0x002eff18, 24)
extern "C" u32 ui_func_002eff18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44dc50u));
    *reinterpret_cast<u8*>((t0 + 0x8u)) = static_cast<u8>(0x1u);
    return 0x1u;
}

// DECOMP_FUNC(0x00254840, 28)
extern "C" u32 camp_func_00254840(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x24800u);
    u32 t2 = (t1 + 0x388u);
    *reinterpret_cast<u16*>((t2 + 0x24u)) = static_cast<u16>(a0);
    return a0;
}

// DECOMP_FUNC(0x00259490, 28)
extern "C" u32 func_00259490(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x8u)));
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (a1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0x30u)) = static_cast<u8>(t1); }
    return t0;
}

// DECOMP_FUNC(0x00259a38, 28)
extern "C" u32 camp_func_00259a38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x24800u);
    u32 t2 = (t1 + 0x3a4u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    return t3;
}

// DECOMP_FUNC(0x00259a54, 28)
extern "C" u32 camp_func_00259a54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x24800u);
    u32 t2 = (t1 + 0x3a8u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    return t3;
}

// DECOMP_FUNC(0x0025a0b4, 28)
extern "C" u32 script_vm_func_0025a0b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43dcb0u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x600u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s16*>((t1 + 0x50u)))) : (t1);
    return t2;
}

// DECOMP_FUNC(0x0025c508, 28)
extern "C" u32 func_0025c508(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x5400u);
    u32 t2 = (t1 + 0xdcu);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(a1);
    return t2;
}

// DECOMP_FUNC(0x002631a4, 28)
extern "C" u32 camp_func_002631a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x24800u);
    u32 t2 = (t1 + 0x388u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const s16*>((t2 + 0x24u)));
    return t3;
}

// DECOMP_FUNC(0x00276ba4, 28)
extern "C" u32 script_vm_func_00276ba4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    *reinterpret_cast<u32*>((t0 + 0x30u)) = static_cast<u32>(0x1u);
    *reinterpret_cast<u32*>((t0 + 0x38u)) = static_cast<u32>(0x1u);
    return t0;
}

// DECOMP_FUNC(0x0027d6e4, 28)
extern "C" __attribute__((naked)) void script_vm_func_0027d6e4() {
    asm volatile(
        "ldr r3, [pc, #0x10]\n"
        "ldr r3, [r3]\n"
        "add ip, r3, #0xc\n"
        "stm ip, {r0, r1, r2}\n"
        "vstr s0, [r3, #0x18]\n"
        "bx lr\n"
        ".word 0x0044cdf0\n"
    );
}

// DECOMP_FUNC(0x0027dbfc, 28)
extern "C" u32 script_vm_func_0027dbfc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1ec00u);
    u32 t2 = (t1 + 0xd8u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>(t2));
    return t3;
}

// DECOMP_FUNC(0x0027dd78, 28)
extern "C" __attribute__((naked)) void ui_func_0027dd78() {
    asm volatile(
        "ldr r1, [pc, #0x10]\n"
        "cmp r0, #0\n"
        "ldr r0, [r1, #4]\n"
        "ldreq r0, [r0, #0x80]\n"
        "ldrne r0, [r0, #0x84]\n"
        "bx lr\n"
        ".word 0x0044ea58\n"
    );
}

// DECOMP_FUNC(0x0027dd94, 28)
extern "C" u32 script_vm_func_0027dd94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1ec00u);
    u32 t2 = (t1 + 0xd8u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x00289fc0, 28)
extern "C" u32 unite_func_00289fc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const s8*>(0x43da28u));
    u32 t1 = (static_cast<s32>(t0) > static_cast<s32>(0x0u)) ? (0x1u) : (t0);
    u32 t2 = (static_cast<s32>(t0) <= static_cast<s32>(0x0u)) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x0028df54, 28)
extern "C" uint32_t battle_func_0028df54(uint32_t value) {
    auto* const state = *reinterpret_cast<uint8_t* volatile*>(0x0044deb8);
    auto* const bytes = reinterpret_cast<volatile uint8_t*>(state);
    bytes[0x3b] = 0;
    *reinterpret_cast<volatile uint32_t*>(bytes + 0xa8) = value;
    return value;
}

// DECOMP_FUNC(0x00290a4c, 28)
extern "C" u32 camp_func_00290a4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1f000u);
    u32 t2 = (t1 + 0x4e0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    return t3;
}

// DECOMP_FUNC(0x00292e94, 28)
extern "C" u32 script_vm_func_00292e94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x1f400u);
    u32 t2 = (t1 + 0xdcu);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    return t3;
}

// DECOMP_FUNC(0x002958a0, 28)
extern "C" u32 script_vm_func_002958a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434210u));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x200u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const s8*>((t1 + 0xf4u)))) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00295f90, 28)
extern "C" u32 script_vm_func_00295f90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x9000u);
    u32 t2 = (t1 + 0x870u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    return t3;
}

// DECOMP_FUNC(0x00297688, 28)
extern "C" u32 camp_func_00297688(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x24000u);
    u32 t2 = (t1 + 0xbb0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u8*>(t2));
    return t3;
}

// DECOMP_FUNC(0x0029a020, 28)
extern "C" u32 engine_func_0029a020(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1c00u);
    u32 t2 = (t1 + 0x2a4u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x0029c74c, 28)
extern "C" u32 camp_func_0029c74c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1c00u);
    u32 t2 = (t1 + 0x2b8u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x0029c768, 28)
extern "C" u32 script_vm_func_0029c768(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1e00u);
    u32 t2 = (t1 + 0x62u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x0029e2b0, 28)
extern "C" u32 camp_func_0029e2b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1000u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x2e8u)));
    u32 t3 = static_cast<u32>(static_cast<s8>(t2));
    return t3;
}

// DECOMP_FUNC(0x0029eb14, 28)
extern "C" u32 ui_func_0029eb14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1e00u);
    u32 t2 = (t1 + 0x61u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0);
    return a0;
}

// DECOMP_FUNC(0x002a7540, 28)
extern "C" __attribute__((naked)) void ui_func_002a7540() {
    asm volatile(
        "ldr r1, [pc, #0x10]\n"
        "ldr r2, [r1, #8]\n"
        "strb r0, [r2, #0xa26]\n"
        "ldr r1, [r1, #4]\n"
        "strb r0, [r1, #0xa26]\n"
        "bx lr\n"
        ".word 0x0043e188\n"
    );
}

// DECOMP_FUNC(0x002b49d8, 28)
extern "C" u32 script_vm_func_002b49d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 < 0x43u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x2b49f0u))) : (a1);
    u32 t1 = (a0 < 0x43u) ? ((t0 + (a0 << 0x4u))) : (a0);
    u32 t2 = (a0 < 0x43u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x4u)))) : (t1);
    u32 t3 = (a0 >= 0x43u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002b6e44, 28)
extern "C" u32 script_vm_func_002b6e44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e128u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002bb608, 28)
extern "C" u32 func_002bb608(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e380u + 0x18u)));
    u32 t1 = ((t0 & 0x7u) == 0u) ? (0x1u) : (t0);
    u32 t2 = ((t0 & 0x7u) != 0u) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002c0128, 28)
extern "C" u32 script_vm_func_002c0128(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e188u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? (0x14u) : (a1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>((t0 + 0xa11u)) = static_cast<u8>(t1); }
    return t0;
}

// DECOMP_FUNC(0x002c1f28, 28)
extern "C" int32_t engine_func_002c1f28() {
    auto globals = reinterpret_cast<const uint8_t*>(0x0043e0b8);
    auto enabled = *reinterpret_cast<const int32_t*>(globals + 4);
    if (enabled < 0) {
        return *reinterpret_cast<const int8_t*>(globals);
    }
    return 0;
}

// DECOMP_FUNC(0x002c31bc, 28)
extern "C" u32 engine_func_002c31bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>(0x465170u));
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((0x465170u + 0x8u)))) : (0x465170u);
    u32 t2 = (t0 == 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0xcu)))) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002cd6a0, 28)
extern "C" u32 func_002cd6a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e0f8u));
    *reinterpret_cast<u32*>((t0 + 0x14u)) = static_cast<u32>(0x4u);
    *reinterpret_cast<u16*>((t0 + 0x18u)) = static_cast<u16>(a0);
    return a0;
}

// DECOMP_FUNC(0x002cdb50, 28)
extern "C" __attribute__((naked)) void func_002cdb50() {
    asm volatile(
        "ldr r0, [pc, #0x10]\n"
        "ldr r0, [r0, #8]\n"
        "ldrb r0, [r0, #0x7e]\n"
        "cmp r0, #0\n"
        "movne r0, #1\n"
        "bx lr\n"
        ".word 0x0043e188\n"
    );
}

// DECOMP_FUNC(0x002cdcc4, 28)
extern "C" u32 camp_func_002cdcc4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1000u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x158u)))) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002cf4c4, 28)
extern "C" __attribute__((naked)) void ui_func_002cf4c4() {
    asm volatile(
        "ldr r2, [pc, #0x10]\n"
        "ldr r2, [r2, #4]\n"
        "add r2, r2, #0x400\n"
        "add r2, r2, #0x3ec\n"
        "stm r2, {r0, r1}\n"
        "bx lr\n"
        ".word 0x0043dd20\n"
    );
}

// DECOMP_FUNC(0x002d73f4, 28)
extern "C" u32 camp_func_002d73f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43daf8u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x40u)));
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002d8df0, 28)
extern "C" u32 camp_func_002d8df0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1000u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x154u)))) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002de940, 28)
extern "C" __attribute__((naked)) void func_002de940() {
    asm volatile(
        "vstr s0, [r0, #0x20]\n"
        "vstr s0, [r0, #0x24]\n"
        "vldr s1, [pc, #8]\n"
        "add r0, r0, #0x28\n"
        "vstmia r0, {s0, s1}\n"
        "bx lr\n"
        ".word 0x00000000\n"
    );
}

// DECOMP_FUNC(0x002df468, 28)
extern "C" __attribute__((naked)) void func_002df468() {
    asm volatile(
        "vstr s0, [r0, #0x20]\n"
        "vstr s0, [r0, #0x24]\n"
        "vldr s1, [pc, #8]\n"
        "add r0, r0, #0x28\n"
        "vstmia r0, {s0, s1}\n"
        "bx lr\n"
        ".word 0x3f800000\n"
    );
}

// DECOMP_FUNC(0x002e05bc, 28)
extern "C" __attribute__((naked)) void func_002e05bc() {
    asm volatile(
        "ldr r0, [pc, #0x10]\n"
        "mov r1, #1\n"
        "ldr r0, [r0, #0x20]\n"
        "strb r1, [r0, #0x3b]\n"
        "vstr s0, [r0, #0xa8]\n"
        "bx lr\n"
        ".word 0x0044de98\n"
    );
}

// DECOMP_FUNC(0x002e80f8, 28)
extern "C" __attribute__((naked)) void func_002e80f8() {
    asm volatile(
        "vstr s0, [r0, #0x20]\n"
        "vstr s0, [r0, #0x24]\n"
        "vldr s1, [pc, #8]\n"
        "add r0, r0, #0x28\n"
        "vstmia r0, {s0, s1}\n"
        "bx lr\n"
        ".word 0x3f800000\n"
    );
}

// DECOMP_FUNC(0x002594ac, 32)
extern "C" u32 ui_func_002594ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((0x43e2a8u + 0x2u)) = static_cast<u8>(0x0u);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x18u)));
    u32 t1 = (a0 | t0);
    *reinterpret_cast<u32*>((0x43e2a8u + 0x18u)) = static_cast<u32>(t1);
    return t1;
}

// DECOMP_FUNC(0x00259a18, 32)
extern "C" u32 camp_func_00259a18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = (t0 + 0x88u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x24b26u)));
    return t2;
}

// DECOMP_FUNC(0x0026b7cc, 32)
extern "C" __attribute__((naked)) void ui_func_0026b7cc() {
    asm volatile(
        "ldr r0, [pc, #0x14]\n"
        "ldr r0, [r0, #4]\n"
        "ldr r0, [r0, #0x10]\n"
        "cmp r0, #3\n"
        "movne r0, #1\n"
        "moveq r0, #0\n"
        "bx lr\n"
        ".word 0x0043da28\n"
    );
}

// DECOMP_FUNC(0x00273a78, 32)
extern "C" u32 script_vm_func_00273a78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x34u)));
    u32 t2 = (t1 != 0xffu) ? (0x1u) : (t1);
    u32 t3 = (t1 == 0xffu) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002892a0, 32)
extern "C" __attribute__((naked)) void func_002892a0() {
    asm volatile(
        "ldr r0, [pc, #0x14]\n"
        "ldr r0, [r0, #4]\n"
        "cmp r0, #0\n"
        "ldrne r0, [r0, #0x1c]\n"
        "cmpne r0, #0\n"
        "moveq r0, #0\n"
        "bx lr\n"
        ".word 0x0044db88\n"
    );
}

// DECOMP_FUNC(0x002897dc, 32)
extern "C" __attribute__((naked)) void script_vm_func_002897dc() {
    asm volatile(
        "ldr r3, [pc, #0x14]\n"
        "mvn ip, #0\n"
        "stm r3, {r0, r1, ip}\n"
        "add ip, r3, #0x10\n"
        "vstmia ip, {s0, s1, s2, s3, s4}\n"
        "str r2, [r3, #0xc]\n"
        "bx lr\n"
        ".word 0x0049fd14\n"
    );
}

// DECOMP_FUNC(0x0029c68c, 32)
extern "C" __attribute__((naked)) void camp_func_0029c68c() {
    asm volatile(
        "ldr r0, [pc, #0x14]\n"
        "ldr r0, [r0, #8]\n"
        "ldrb r0, [r0, #0x7c]\n"
        "cmp r0, #0\n"
        "moveq r0, #1\n"
        "movne r0, #0\n"
        "bx lr\n"
        ".word 0x0043e188\n"
    );
}

// DECOMP_FUNC(0x002a0f68, 32)
extern "C" u32 camp_func_002a0f68(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x1c00u)) : (t0);
    u32 t2 = (t0 != 0x0u) ? ((t1 + 0x264u)) : (t1);
    if (t0 != 0x0u) { *reinterpret_cast<u8*>(t2) = static_cast<u8>(a0); }
    return a0;
}

// DECOMP_FUNC(0x002a5058, 32)
extern "C" __attribute__((naked)) void ui_func_002a5058() {
    asm volatile(
        "ldr r0, [pc, #0x14]\n"
        "ldr r0, [r0, #4]\n"
        "add r1, r0, #0x88\n"
        "add r2, r0, #0x590\n"
        "add r0, r0, #0x80\n"
        "stm r0, {r1, r2}\n"
        "bx lr\n"
        ".word 0x0044ea58\n"
    );
}

// DECOMP_FUNC(0x002bb420, 32)
extern "C" u32 func_002bb420(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e380u + 0x18u)));
    u32 t1 = (t0 & 0x7u);
    u32 t2 = (t1 == 0x2u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x2u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002c43d4, 32)
extern "C" u32 func_002c43d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4650a0u + 0x8u)));
    u32 t1 = (a0 != 0x0u) ? ((t0 | 0x1u)) : (t0);
    u32 t2 = (a0 == 0x0u) ? ((t1 & ~(0x1u))) : (t1);
    *reinterpret_cast<u32*>((0x4650a0u + 0x8u)) = static_cast<u32>(t2);
    return t2;
}

// DECOMP_FUNC(0x002c8b0c, 32)
extern "C" u32 func_002c8b0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447e58u));
    u32 t1 = (t0 + 0xe00u);
    *reinterpret_cast<u16*>((t1 + 0x3eu)) = static_cast<u16>(0x0u);
    *reinterpret_cast<u16*>((t1 + 0x40u)) = static_cast<u16>(0x0u);
    return t1;
}

// DECOMP_FUNC(0x002dfab4, 32)
extern "C" u32 script_vm_func_002dfab4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447600u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = (t1 == 0x2u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x2u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002e313c, 32)
extern "C" u32 script_vm_func_002e313c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd50u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = (t1 == 0xdu) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0xdu) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002ed564, 32)
extern "C" __attribute__((naked)) void camp_func_002ed564() {
    asm volatile(
        "ldr r0, [pc, #0x14]\n"
        "ldr r0, [r0, #8]\n"
        "ldr r0, [r0, #4]\n"
        "cmp r0, #7\n"
        "moveq r0, #1\n"
        "movne r0, #0\n"
        "bx lr\n"
        ".word 0x0043dc20\n"
    );
}

// DECOMP_FUNC(0x002f3570, 32)
extern "C" u32 func_002f3570(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447060u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xc8u)));
    u32 t2 = (static_cast<s32>(t1) < static_cast<s32>(0x3f000000u)) ? (0x0u) : (t1);
    u32 t3 = (static_cast<s32>(t1) >= static_cast<s32>(0x3f000000u)) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002f3aac, 32)
extern "C" u32 func_002f3aac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a48u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x4u)));
    u32 t2 = (t1 != 0x0u) ? (0x0u) : (t1);
    u32 t3 = (t1 == 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002f463c, 32)
extern "C" __attribute__((naked)) void func_002f463c() {
    asm volatile(
        "vmov s0, r1\n"
        "ldr r2, [pc, #0x10]\n"
        "ldr r1, [r2]\n"
        "vcvt.f32.s32 s0, s0\n"
        "str r0, [r1, #0x54]\n"
        "vstr s0, [r1, #0x58]\n"
        "bx lr\n"
        ".word 0x00447e88\n"
    );
}

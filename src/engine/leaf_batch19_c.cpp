#include "types.h"

extern "C" u32 AsdCamera_func_00310124(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00310124
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 camp_func_002ae4c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae4c4
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b47cc
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 engine_func_002f6ac0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002f6ac0
extern "C" u32 func_00245318(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00245318
extern "C" u32 func_00379660(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00379660
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002c0a6c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0a6c


extern "C" u32 battle_func_0024eed4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024eed4
extern "C" u32 battle_func_002ae3f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ae3f0
extern "C" u32 battle_func_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e60
extern "C" u32 battle_func_002bf41c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf41c
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 camp_func_0022a0c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022a0c4
extern "C" u32 func_0028412c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028412c
extern "C" u32 script_vm_func_002954cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002954cc
extern "C" u32 script_vm_func_0029923c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029923c
extern "C" u32 script_vm_func_002b6e78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e78
extern "C" u32 script_vm_func_0033b2e0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0033b2e0
extern "C" u32 ui_func_00249da4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249da4
extern "C" u32 ui_func_0026f0d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026f0d8
extern "C" u32 ui_func_002b902c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b902c
extern "C" u32 ui_func_002bffbc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bffbc
extern "C" u32 ui_func_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0b94


// Call targets are declared by ledger name so the ARM CALL relocations remain
// explicit and can be checked against their known code addresses.
extern "C" void AsdModel_func_002a9acc();
extern "C" void AsdProcess_func_00118488();
extern "C" void battle_func_0013aef0();
extern "C" void battle_func_002ad4f0();
extern "C" void camp_func_00253fa0();
extern "C" void camp_func_002b4854();
extern "C" void engine_func_002a728c();
extern "C" void engine_func_002aad14();
extern "C" void engine_func_002c3628();
extern "C" void engine_func_002c3a44();
extern "C" void engine_func_003492d8();
extern "C" void engine_func_003513dc();
extern "C" void engine_func_00377dac();
extern "C" void func_0015a044();
extern "C" void func_0015a050();
extern "C" void func_0015eef8();
extern "C" void func_00225dac();
extern "C" void func_00235ddc();
extern "C" void func_0023d448();
extern "C" void func_002546ec();
extern "C" void func_002a337c();
extern "C" void func_002a6d94();
extern "C" void func_002a7094();
extern "C" void func_002ad714();
extern "C" void func_002b5a1c();
extern "C" void func_00322cc4();
extern "C" void func_003aff38();
extern "C" void func_003e69a8();
extern "C" void func_003f8b6c();
extern "C" void script_vm_func_002b66ec();
extern "C" void script_vm_func_00324db0();
extern "C" void ui_func_00138f44();
extern "C" void ui_func_00282d98();
extern "C" void ui_func_002c0ac8();
extern "C" u64 ui_func_002c615c(u32 numerator, u32 denominator);
extern "C" void ui_func_002d81d0();

// DECOMP_FUNC(0x00276550, 48)
extern "C" u32 script_vm_func_00276550(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_0026f0d8(0x2u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (0x0u);
    u32 t2 = ui_func_002bffbc(0x1u, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t1);
    return t3;
}

// DECOMP_FUNC(0x0027f10c, 48)
extern "C" u32 script_vm_func_0027f10c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_0026f0d8(0x1u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (0x0u);
    u32 t2 = ui_func_002bffbc(0x0u, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t1);
    return t3;
}

// DECOMP_FUNC(0x0028ec44, 48)
extern "C" __attribute__((naked)) void battle_func_0028ec44() {
    asm volatile(
        "sub r1, r0, #1\n"
        "cmp r1, #0x3b\n"
        "push {r4, lr}\n"
        "bhi .L_19c_0028ec44_0028ec6c\n"
        "bl camp_func_002b4854\n"
        "ldrb r0, [r0, #0x6d]\n"
        "cmp r0, #2\n"
        "cmpne r0, #3\n"
        "moveq r0, #1\n"
        "beq .L_19c_0028ec44_0028ec70\n"
        ".L_19c_0028ec44_0028ec6c:\n"
        "mov r0, #0\n"
        ".L_19c_0028ec44_0028ec70:\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x002915b4, 48)
extern "C" __attribute__((naked)) void func_002915b4() {
    asm volatile(
        "str lr, [sp, #-4]!\n"
        "sub sp, sp, #0x1c\n"
        "add ip, sp, #0x20\n"
        "add lr, sp, #0xc\n"
        "vldmia ip, {s0, s1, s2, s3, s4, s5}\n"
        "mov ip, #0\n"
        "vstmia sp, {s0, s1}\n"
        "vstmia lr, {s2, s3, s4, s5}\n"
        "str ip, [sp, #8]\n"
        "bl ui_func_002d81d0\n"
        "add sp, sp, #0x1c\n"
        "pop {pc}\n"
    );
}

// DECOMP_FUNC(0x002b6e10, 48)
extern "C" __attribute__((naked)) void battle_func_002b6e10() {
    asm volatile(
        "push {r4, lr}\n"
        "bl battle_func_002b6e60\n"
        "ldrh r1, [r0, #0x46]\n"
        "cmp r1, #0\n"
        "beq .L_19c_002b6e10_002b6e38\n"
        "add r0, r0, #0x600\n"
        "ldrh r0, [r0, #4]\n"
        "cmp r0, #0\n"
        "movne r0, #1\n"
        "bne .L_19c_002b6e10_002b6e3c\n"
        ".L_19c_002b6e10_002b6e38:\n"
        "mov r0, #0\n"
        ".L_19c_002b6e10_002b6e3c:\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x002c5978, 48)
extern "C" __attribute__((naked)) void engine_func_002c5978() {
    asm volatile(
        "str lr, [sp, #-4]!\n"
        "sub sp, sp, #0x14\n"
        "add ip, sp, #0x18\n"
        "add lr, sp, #4\n"
        "vldmia ip, {s0, s1, s2}\n"
        "mov ip, #0\n"
        "vstmia lr, {s0, s1, s2}\n"
        "str ip, [sp, #0x10]\n"
        "str ip, [sp]\n"
        "bl AsdProcess_func_00118488\n"
        "add sp, sp, #0x14\n"
        "pop {pc}\n"
    );
}

// DECOMP_FUNC(0x002d87b0, 48)
extern "C" u32 battle_func_002d87b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = battle_func_002bf41c(t0, 0u, 0u, 0u);
    if (t1 != 0x0u) {
        u32 t2 = battle_func_002c45b8(t0, 0x0u, 0u, 0u);
    }
    return 0x1u;
}

// DECOMP_FUNC(0x002dcd38, 48)
extern "C" u32 engine_func_002dcd38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a0));
    u32 t1 = engine_func_002b47cc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>(a1));
    u32 t3 = engine_func_002b47cc(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x98u)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u16*>((t3 + 0x98u)));
    u32 t6 = (t4 - t5);
    return t6;
}

// DECOMP_FUNC(0x002e231c, 48)
extern "C" u32 engine_func_002e231c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = ui_func_00249da4(t0, t1, 0x0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e291c, 48)
extern "C" u32 engine_func_002e291c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t3 = script_vm_func_0029923c(t1, t2, 0u, 0u);
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e4968, 48)
extern "C" u32 func_002e4968(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a0));
    u32 t1 = camp_func_002ae4c4(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>(a1));
    u32 t3 = camp_func_002ae4c4(t2, 0u, 0u, 0u);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x54u)));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u8*>((t3 + 0x54u)));
    u32 t6 = (t4 - t5);
    return t6;
}

// DECOMP_FUNC(0x002ee9c8, 48)
extern "C" u32 battle_func_002ee9c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = battle_func_002bf41c(t0, 0u, 0u, 0u);
    if (t1 != 0x0u) {
        u32 t2 = battle_func_002c45b8(t0, 0x0u, 0u, 0u);
    }
    return 0x1u;
}

// DECOMP_FUNC(0x002fe184, 48)
extern "C" u32 battle_func_002fe184(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = battle_func_002bf41c(t0, 0u, 0u, 0u);
    if (t1 != 0x0u) {
        u32 t2 = battle_func_002c45b8(t0, 0x0u, 0u, 0u);
    }
    return 0x1u;
}

// DECOMP_FUNC(0x0030bb60, 48)
extern "C" u32 engine_func_0030bb60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t3 = script_vm_func_002954cc(t1, t2, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0031c204, 48)
extern "C" u32 func_0031c204(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_0024eed4(0x0u, 0x1u, a2, a3);
    u32 t1 = battle_func_0024eed4(0x0u, 0x2u, 0u, 0u);
    u32 t2 = battle_func_0024eed4(0x0u, 0x3u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0034dff8, 48)
extern "C" u32 ui_func_0034dff8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x10u)));
    *reinterpret_cast<u32*>((t0 + 0x24u)) = static_cast<u32>(0x0u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x10u)));
    u32 t2 = ui_func_002c0a6c(t1, a1, a2, a3);
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(0x0u);
    return t2;
}

// DECOMP_FUNC(0x00377bf0, 48)
extern "C" __attribute__((naked)) void func_00377bf0() {
    asm volatile(
        "push {r4, lr}\n"
        "sub sp, sp, #0x10\n"
        "mov r4, #0\n"
        "ldr ip, [sp, #0x18]\n"
        "add lr, sp, #4\n"
        "str r4, [sp]\n"
        "stm lr, {r3, ip}\n"
        "mov r3, r4\n"
        "bl engine_func_00377dac\n"
        "add sp, sp, #0x10\n"
        "and r0, r0, #0xff\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00380500, 48)
extern "C" u32 func_00380500(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_00379660(a0, a1, a2, a3);
    *reinterpret_cast<u32*>((a0 + 0x190u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x45cu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x45du)) = static_cast<u8>(0x1u);
    *reinterpret_cast<u8*>((a0 + 0x45eu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x450u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x454u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x003c2c7c, 48)
extern "C" u32 ui_func_003c2c7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002b902c(0x5u, a1, a2, a3);
    if (a0 != 0x0u) {
        u32 t1 = ui_func_002b902c(0xeu, 0u, 0u, 0u);
        u32 t2 = (t0 | t1);
    }
    return t0;
}

// DECOMP_FUNC(0x003c2cac, 48)
extern "C" u32 ui_func_003c2cac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002bffbc(0x5u, a1, a2, a3);
    if (a0 != 0x0u) {
        u32 t1 = ui_func_002bffbc(0xeu, 0u, 0u, 0u);
        u32 t2 = (t0 | t1);
    }
    return t0;
}

// DECOMP_FUNC(0x003c2cdc, 48)
extern "C" u32 ui_func_003c2cdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002b902c(0x6u, a1, a2, a3);
    if (a0 != 0x0u) {
        u32 t1 = ui_func_002b902c(0xfu, 0u, 0u, 0u);
        u32 t2 = (t0 | t1);
    }
    return t0;
}

// DECOMP_FUNC(0x003c2d0c, 48)
extern "C" u32 ui_func_003c2d0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002b902c(0x4u, a1, a2, a3);
    if (a0 != 0x0u) {
        u32 t1 = ui_func_002b902c(0xdu, 0u, 0u, 0u);
        u32 t2 = (t0 | t1);
    }
    return t0;
}

// DECOMP_FUNC(0x003c2d3c, 48)
extern "C" u32 ui_func_003c2d3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002b902c(0x3u, a1, a2, a3);
    if (a0 != 0x0u) {
        u32 t1 = ui_func_002b902c(0xcu, 0u, 0u, 0u);
        u32 t2 = (t0 | t1);
    }
    return t0;
}

// DECOMP_FUNC(0x003c2d6c, 48)
extern "C" u32 ui_func_003c2d6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002bffbc(0x6u, a1, a2, a3);
    if (a0 != 0x0u) {
        u32 t1 = ui_func_002bffbc(0xfu, 0u, 0u, 0u);
        u32 t2 = (t0 | t1);
    }
    return t0;
}

// DECOMP_FUNC(0x003c8a78, 48)
extern "C" u32 script_vm_func_003c8a78(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b6e78(a0, a1, a2, a3);
    if (t0 == 0x2u) {
        u32 t1 = battle_func_002b6e60(t0, 0u, 0u, 0u);
        u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x46u)));
        u32 t3 = camp_func_0022a0c4(t2, 0u, 0u, 0u);
        u32 t4 = static_cast<u32>(*reinterpret_cast<const u16*>((t3 + 0x4u)));
        u32 t5 = (t4 >> 0x1u);
    }
    return 0x0u;
}

// DECOMP_FUNC(0x003d701c, 48)
extern "C" __attribute__((naked)) void func_003d701c() {
    asm volatile(
        "vcvt.s32.f32 s2, s2\n"
        "push {r4, lr}\n"
        "mov r4, r0\n"
        "mov r2, #0\n"
        "vmov r0, s2\n"
        "sxth r1, r0\n"
        "add r0, r4, #0x44\n"
        "bl func_002546ec\n"
        "ldr r1, [r4, #0x634]\n"
        "orr r1, r1, #0x400000\n"
        "str r1, [r4, #0x634]\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x003db168, 48)
extern "C" u32 func_003db168(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<u16>(a1));
    u32 t1 = (a3 != 0x0u) ? (0x1u) : (a2);
    u32 t2 = (a3 == 0x0u) ? (0x0u) : (t1);
    u32 t3 = engine_func_002f6ac0(a2, t0, t2, a3);
    u32 t4 = (a0 + 0x1c00u);
    u32 t5 = (t4 + 0xfcu);
    *reinterpret_cast<u32*>(t5) = static_cast<u32>(t3);
    return t3;
}

// DECOMP_FUNC(0x003e70f8, 48)
extern "C" __attribute__((naked)) void func_003e70f8() {
    asm volatile(
        "push {r4, lr}\n"
        "ldr r0, [r0, #4]\n"
        "mov r4, r1\n"
        "bl func_003e69a8\n"
        "vldmia r0, {s0, s1, s2, s3, s4, s5, s6, s7}\n"
        "add r0, r0, #0x20\n"
        "vstmia r4, {s0, s1, s2, s3, s4, s5, s6, s7}\n"
        "add r4, r4, #0x20\n"
        "vldmia r0, {s0, s1, s2, s3, s4, s5}\n"
        "mov r0, #1\n"
        "vstmia r4, {s0, s1, s2, s3, s4, s5}\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x003f7240, 48)
extern "C" __attribute__((naked)) void engine_func_003f7240() {
    asm volatile(
        "push {r4, lr}\n"
        "ldr ip, [r0, #4]\n"
        "ldrb r3, [r0, #8]\n"
        "ldrb r4, [r0, #9]\n"
        "ldrsb r0, [r0, #0xa]\n"
        "sub sp, sp, #8\n"
        "str r0, [sp, #4]\n"
        "mov r0, ip\n"
        "str r4, [sp]\n"
        "bl engine_func_002c3a44\n"
        "add sp, sp, #8\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x003f9150, 48)
extern "C" __attribute__((naked)) void func_003f9150() {
    asm volatile(
        "push {r4, lr}\n"
        "mov r4, r0\n"
        "bl func_003f8b6c\n"
        "ldrb r1, [r0, #1]\n"
        "ldrb r0, [r0, #2]\n"
        "vldr s2, [r4, #8]\n"
        "add r0, r1, r0, lsl #8\n"
        "vmov s0, r0\n"
        "vcvt.f32.u32 s1, s0\n"
        "vldr s0, [r4, #0xc]\n"
        "vmla.f32 s0, s1, s2\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00129c24, 52)
extern "C" __attribute__((naked)) void battle_func_00129c24() {
    asm volatile(
        "mov r0, r0\n"
        "push {r3, r4, r5, r6, r7, lr}\n"
        "mov r5, r0\n"
        "mov r6, r1\n"
        "mov r7, r2\n"
        "mov r4, r3\n"
        "bl battle_func_002ad4f0\n"
        "mov r3, r7\n"
        "mov r2, r6\n"
        "mov r1, r5\n"
        "str r4, [sp]\n"
        "bl battle_func_0013aef0\n"
        "pop {r3, r4, r5, r6, r7, pc}\n"
    );
}

// DECOMP_FUNC(0x0012a5f8, 52)
extern "C" __attribute__((naked)) void func_0012a5f8() {
    asm volatile(
        "str lr, [sp, #-4]!\n"
        "sub sp, sp, #0x14\n"
        "mov r3, #0\n"
        "str r0, [sp, #8]\n"
        "strb r1, [sp, #0xc]\n"
        "add r1, sp, #8\n"
        "mov r0, #5\n"
        "mov r2, #8\n"
        "str r3, [sp]\n"
        "str r3, [sp, #4]\n"
        "bl func_002b5a1c\n"
        "add sp, sp, #0x14\n"
        "pop {pc}\n"
    );
}

// DECOMP_FUNC(0x00139f20, 52)
extern "C" __attribute__((naked)) void func_00139f20() {
    asm volatile(
        "push {r4, lr}\n"
        "ldrsh ip, [r1, #0xa]\n"
        "ldrsb r3, [r1, #8]\n"
        "ldrsb r4, [r1, #9]\n"
        "ldrsb r2, [r1, #7]\n"
        "sub sp, sp, #0x10\n"
        "stm sp, {r2, r3, r4, ip}\n"
        "ldrsb r3, [r1, #5]\n"
        "ldrsb r2, [r1, #4]\n"
        "ldr r1, [r1]\n"
        "bl func_002ad714\n"
        "add sp, sp, #0x10\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00139fd8, 52)
extern "C" __attribute__((naked)) void func_00139fd8() {
    asm volatile(
        "push {r4, r5, r6, lr}\n"
        "mov r5, r0\n"
        "mov r4, #0\n"
        ".L_19c_00139fd8_00139fe4:\n"
        "add r0, r5, r4, lsl #2\n"
        "add r0, r0, #0x1400\n"
        "add r0, r0, #0x1dc\n"
        "ldr r0, [r0]\n"
        "ldr r0, [r0, #0x68]\n"
        "bl func_0015a044\n"
        "add r4, r4, #1\n"
        "cmp r4, #0x18\n"
        "blt .L_19c_00139fd8_00139fe4\n"
        "pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x0015209c, 52)
extern "C" __attribute__((naked)) void func_0015209c() {
    asm volatile(
        "push {r3, lr}\n"
        "mov r2, #1\n"
        "mov r1, sp\n"
        "add r0, r0, #0xc\n"
        "bl func_002a6d94\n"
        "cmp r0, #0\n"
        "beq .L_19c_0015209c_001520c8\n"
        "ldr r0, [sp]\n"
        "lsl r0, r0, #0x10\n"
        "lsrs r0, r0, #0x18\n"
        "beq .L_19c_0015209c_001520cc\n"
        ".L_19c_0015209c_001520c8:\n"
        "mov r0, #1\n"
        ".L_19c_0015209c_001520cc:\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x0015dd3c, 52)
extern "C" __attribute__((naked)) void func_0015dd3c() {
    asm volatile(
        "push {r4, r5, r6, lr}\n"
        "mov r5, r0\n"
        "mov r4, #0\n"
        ".L_19c_0015dd3c_0015dd48:\n"
        "add r0, r5, r4, lsl #2\n"
        "add r0, r0, #0x1400\n"
        "add r0, r0, #0x1dc\n"
        "ldr r0, [r0]\n"
        "ldr r0, [r0, #0x68]\n"
        "bl func_0015a050\n"
        "add r4, r4, #1\n"
        "cmp r4, #0x18\n"
        "blt .L_19c_0015dd3c_0015dd48\n"
        "pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x0015dee8, 52)
extern "C" __attribute__((naked)) void func_0015dee8() {
    asm volatile(
        "push {r4, r5, r6, lr}\n"
        "mov r5, r0\n"
        "mov r4, #0\n"
        ".L_19c_0015dee8_0015def4:\n"
        "add r0, r5, r4, lsl #2\n"
        "add r0, r0, #0x1400\n"
        "add r0, r0, #0x1dc\n"
        "ldr r0, [r0]\n"
        "ldr r0, [r0, #0x68]\n"
        "bl func_0015eef8\n"
        "add r4, r4, #1\n"
        "cmp r4, #0x18\n"
        "blt .L_19c_0015dee8_0015def4\n"
        "pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x0023a518, 52)
extern "C" __attribute__((naked)) void func_0023a518() {
    asm volatile(
        "push {r4, lr}\n"
        "ldr r0, [r0, #4]\n"
        "bl func_00225dac\n"
        "cmp r0, #0\n"
        "ldrne r0, [r0, #0x10]\n"
        "cmpne r0, #0\n"
        "moveq r0, #0xe\n"
        "beq .L_19c_0023a518_0023a548\n"
        "bl func_003aff38\n"
        "cmp r0, #0\n"
        "moveq r0, #0x14\n"
        "movne r0, #0\n"
        ".L_19c_0023a518_0023a548:\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x002487e4, 52)
extern "C" __attribute__((naked)) void engine_func_002487e4() {
    asm volatile(
        "mov r3, r0\n"
        "mov r0, r1\n"
        "push {r4, lr}\n"
        "bl engine_func_002a728c\n"
        "cmn r0, #1\n"
        "moveq r0, #0\n"
        "beq .L_19c_002487e4_00248814\n"
        "mov r1, r0\n"
        "mov r0, r3\n"
        "bl func_002a7094\n"
        "cmp r0, #0\n"
        "ldrsbne r0, [r0, #0xd]\n"
        ".L_19c_002487e4_00248814:\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00258074, 52)
extern "C" __attribute__((naked)) void script_vm_func_00258074() {
    asm volatile(
        "push {r4, lr}\n"
        "sub sp, sp, #0x28\n"
        "mov r4, r0\n"
        "bl script_vm_func_002b66ec\n"
        "mov r1, r0\n"
        "mov r0, sp\n"
        "bl camp_func_00253fa0\n"
        "mov r0, sp\n"
        "add r0, r0, r4, lsl #1\n"
        "ldrh r0, [r0]\n"
        "add sp, sp, #0x28\n"
        "lsr r0, r0, #0xa\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x002a6410, 52)
extern "C" __attribute__((naked)) void engine_func_002a6410() {
    asm volatile(
        "mov r3, r0\n"
        "mov r0, r1\n"
        "push {r4, lr}\n"
        "bl engine_func_002a728c\n"
        "cmn r0, #1\n"
        "mov r1, r0\n"
        "beq .L_19c_002a6410_002a6440\n"
        "mov r0, r3\n"
        "bl func_002a7094\n"
        "cmp r0, #0\n"
        "movne r1, #0\n"
        "strbne r1, [r0, #0xd]\n"
        ".L_19c_002a6410_002a6440:\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x002c3188, 52)
extern "C" __attribute__((naked)) void engine_func_002c3188() {
    asm volatile(
        "str lr, [sp, #-4]!\n"
        "sub sp, sp, #0x14\n"
        "add ip, sp, #4\n"
        "mov r3, #0\n"
        "stm ip, {r1, r2, r3}\n"
        "mov r2, r3\n"
        "str r3, [sp, #0x10]\n"
        "ldr r1, [r0]\n"
        "str r1, [sp]\n"
        "mov r1, r3\n"
        "bl engine_func_002aad14\n"
        "add sp, sp, #0x14\n"
        "pop {pc}\n"
    );
}

// DECOMP_FUNC(0x002c541c, 52)
extern "C" __attribute__((naked)) void engine_func_002c541c() {
    asm volatile(
        "push {r4, r5, r6, lr}\n"
        "mov r4, r0\n"
        "mov r5, r1\n"
        "add r0, r0, #4\n"
        "bl ui_func_00138f44\n"
        "cmp r5, #0\n"
        "mvnne r1, #1\n"
        "mvneq r1, #0\n"
        ".L_19c_002c541c_002c543c:\n"
        "ldrex r0, [r4]\n"
        "strex r2, r1, [r4]\n"
        "cmp r2, #0\n"
        "bne .L_19c_002c541c_002c543c\n"
        "pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x002e2040, 52)
extern "C" __attribute__((naked)) void engine_func_002e2040() {
    asm volatile(
        "push {r4, lr}\n"
        "bl func_00322cc4\n"
        "cmn r0, #1\n"
        "mov r4, r0\n"
        "beq .L_19c_002e2040_002e2070\n"
        "bl battle_func_002bf41c\n"
        "cmp r0, #0\n"
        "beq .L_19c_002e2040_002e2070\n"
        "mov r0, r4\n"
        "bl ui_func_002c0ac8\n"
        "mov r1, #0\n"
        "strb r1, [r0, #0x94]\n"
        ".L_19c_002e2040_002e2070:\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x002e3b7c, 52)
extern "C" u32 engine_func_002e3b7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = (t1 + 0x1f00u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const s16*>((t2 + 0xc6u)));
    u32 t4 = (static_cast<s32>(t3) <= static_cast<s32>(t0)) ? (0x1u) : (t3);
    u32 t5 = (static_cast<s32>(t3) > static_cast<s32>(t0)) ? (0x0u) : (t4);
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e42ac, 52)
extern "C" __attribute__((naked)) void engine_func_002e42ac() {
    asm volatile(
        "mov r0, #0\n"
        "push {r4, lr}\n"
        "bl engine_func_00296f60\n"
        "mov r4, r0\n"
        "bl ui_func_00293c98\n"
        "add r0, r0, #0x4800\n"
        "add r0, r0, #0x1bc\n"
        "mov r1, #1\n"
        "ldr r2, [r0]\n"
        "orr r1, r2, r1, lsl r4\n"
        "str r1, [r0]\n"
        "mov r0, #1\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x003002dc, 52)
extern "C" u32 engine_func_003002dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = ui_func_00293c98(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(static_cast<u16>(t0));
    u32 t4 = script_vm_func_0033b2e0(t2, t3, t1, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00312538, 52)
extern "C" u32 engine_func_00312538(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = (t1 + 0x1f00u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const s16*>((t2 + 0xcau)));
    u32 t4 = (static_cast<s32>(t3) <= static_cast<s32>(t0)) ? (0x1u) : (t3);
    u32 t5 = (static_cast<s32>(t3) > static_cast<s32>(t0)) ? (0x0u) : (t4);
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0031c34c, 52)
extern "C" u32 engine_func_0031c34c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t3 = (t0 + (t2 << 0x1u));
    u32 t4 = (t3 + 0xd00u);
    *reinterpret_cast<u16*>((t4 + 0x5cu)) = static_cast<u16>(t1);
    return 0x1u;
}

// DECOMP_FUNC(0x00322d3c, 52)
extern "C" __attribute__((naked)) void engine_func_00322d3c() {
    asm volatile(
        "mov r0, #0\n"
        "push {r4, lr}\n"
        "bl engine_func_00296f60\n"
        "uxth r4, r0\n"
        "mov r0, #1\n"
        "bl engine_func_00296f60\n"
        "cmp r0, #1\n"
        "moveq r1, #1\n"
        "movne r1, #0\n"
        "mov r0, r4\n"
        "bl engine_func_003492d8\n"
        "mov r0, #1\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00325410, 52)
extern "C" u32 engine_func_00325410(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = func_00245318(t1, 0x4u, 0u, 0u);
    u32 t3 = Tbb_GetPayloadData(t2, 0u, 0u, 0u);
    u32 t4 = (t3 + (t0 << 0x2u));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u16*>((t4 + 0x2u)));
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00325444, 52)
extern "C" u32 engine_func_00325444(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = ui_func_00293c98(t0, 0u, 0u, 0u);
    u32 t2 = func_00245318(t1, 0x4u, 0u, 0u);
    u32 t3 = Tbb_GetPayloadData(t2, 0u, 0u, 0u);
    u32 t4 = (t3 + (t0 << 0x2u));
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u16*>(t4));
    u32 t6 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00328c0c, 52)
extern "C" __attribute__((naked)) void engine_func_00328c0c() {
    asm volatile(
        "push {r3, lr}\n"
        "ldr r3, [r0, #4]\n"
        "mov r2, r1\n"
        "ldr r1, [r3, #8]\n"
        "str r1, [r3, #0x18]\n"
        "ldr r1, [r0, #4]\n"
        "mov r3, #0\n"
        "ldr r1, [r1, #8]\n"
        "str r1, [sp]\n"
        "mov r1, r0\n"
        "mov r0, sp\n"
        "bl AsdModel_func_002a9acc\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x003340dc, 52)
extern "C" u32 battle_func_003340dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_002ae3f0(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x22u)));
    u32 t2 = func_0028412c(t0, a1, 0x4u, 0u);
    u32 t3 = (t1 - t2);
    u32 t4 = (static_cast<s32>(t3) <= static_cast<s32>(0x0u)) ? (0x1u) : (t3);
    return t4;
}

// DECOMP_FUNC(0x0034227c, 52)
extern "C" __attribute__((naked)) void func_0034227c() {
    asm volatile(
        "push {r4, lr}\n"
        "mov r4, r0\n"
        "bl func_0023d448\n"
        "add r0, r0, #0x1000\n"
        "add r0, r0, #0x2f0\n"
        "ldrb r1, [r0, r4, lsr #3]\n"
        "and r3, r4, #7\n"
        "mov r2, #1\n"
        "lsl r0, r2, r3\n"
        "and r0, r0, #0xff\n"
        "ands r0, r0, r1\n"
        "movne r0, #1\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00342338, 52)
extern "C" __attribute__((naked)) void func_00342338() {
    asm volatile(
        "push {r4, lr}\n"
        "mov r4, r0\n"
        "bl func_0023d448\n"
        "add r0, r0, #0x2000\n"
        "add r0, r0, #0x2f0\n"
        "ldrb r1, [r0, r4, lsr #3]\n"
        "and r3, r4, #7\n"
        "mov r2, #1\n"
        "lsl r0, r2, r3\n"
        "and r0, r0, #0xff\n"
        "ands r0, r0, r1\n"
        "movne r0, #1\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x003492a4, 52)
extern "C" u32 ui_func_003492a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0b94(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x1f400u);
    u32 t2 = (t0 + 0x1f800u);
    u32 t3 = (t1 + 0x58u);
    u32 t4 = (t2 + 0x5cu);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(t3));
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>(t4));
    u32 t7 = (t5 - t6);
    u32 t8 = (t7 >= 0x384u) ? (0x1u) : (t7);
    u32 t9 = (t7 < 0x384u) ? (0x0u) : (t8);
    return t9;
}

// DECOMP_FUNC(0x0034fda4, 52)
extern "C" __attribute__((naked)) void engine_func_0034fda4() {
    asm volatile(
        "push {r4, lr}\n"
        "mov r4, r0\n"
        ".L_19c_0034fda4_0034fdac:\n"
        "add r0, r4, #0x20\n"
        "bl engine_func_002c3628\n"
        "ldrb r0, [r4, #0x10]\n"
        "cmp r0, #1\n"
        "beq .L_19c_0034fda4_0034fdd4\n"
        "mov r0, r4\n"
        "bl engine_func_003513dc\n"
        "nop \n"
        "nop \n"
        "b .L_19c_0034fda4_0034fdac\n"
        ".L_19c_0034fda4_0034fdd4:\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x0037da34, 52)
extern "C" __attribute__((naked)) void func_0037da34() {
    asm volatile(
        "push {r4, r5, r6, lr}\n"
        "mov r5, r0\n"
        "ldr r4, [r0, #0xc4]\n"
        "cmp r4, #0\n"
        "beq .L_19c_0037da34_0037da5c\n"
        ".L_19c_0037da34_0037da48:\n"
        "mov r0, r4\n"
        "bl func_00235ddc\n"
        "ldr r4, [r4, #0x138]\n"
        "cmp r4, #0\n"
        "bne .L_19c_0037da34_0037da48\n"
        ".L_19c_0037da34_0037da5c:\n"
        "mov r0, #0\n"
        "str r0, [r5, #0xc4]\n"
        "pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x0038126c, 52)
extern "C" __attribute__((naked)) void func_0038126c() {
    asm volatile(
        "push {r4, lr}\n"
        "vpush {d8}\n"
        "vmov.f32 s17, s0\n"
        "vsub.f32 s16, s2, s1\n"
        "vsub.f32 s3, s17, s1\n"
        "vdiv.f32 s0, s3, s16\n"
        "bl func_002a337c\n"
        "vcvt.s32.f32 s1, s0\n"
        "vmov.f32 s0, s17\n"
        "vcvt.f32.s32 s1, s1\n"
        "vmls.f32 s0, s1, s16\n"
        "vpop {d8}\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x003812f0, 52)
extern "C" __attribute__((naked)) void func_003812f0() {
    asm volatile(
        "push {r4, lr}\n"
        "vpush {d8}\n"
        "vmov.f32 s17, s0\n"
        "vsub.f32 s16, s2, s1\n"
        "vsub.f32 s3, s17, s1\n"
        "vdiv.f32 s0, s3, s16\n"
        "bl func_002a337c\n"
        "vcvt.s32.f32 s1, s0\n"
        "vmov.f32 s0, s17\n"
        "vcvt.f32.s32 s1, s1\n"
        "vmls.f32 s0, s1, s16\n"
        "vpop {d8}\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00381f88, 52)
extern "C" __attribute__((naked)) void ui_func_00381f88() {
    asm volatile(
        "push {r4, lr}\n"
        "mov r4, r0\n"
        "bl ui_func_00282d98\n"
        "cmp r0, #0\n"
        "bne .L_19c_00381f88_00381fb8\n"
        "ldrb r1, [r4, #0x11]\n"
        "mov r0, #0\n"
        "cmp r1, #1\n"
        "movne r1, #4\n"
        "moveq r1, #5\n"
        "str r1, [r4, #4]!\n"
        "str r0, [r4, #4]\n"
        ".L_19c_00381f88_00381fb8:\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x003a1a88, 52)
extern "C" __attribute__((naked)) void ui_func_003a1a88() {
    asm volatile(
        "push {r4, lr}\n"
        "mov r4, r0\n"
        "bl ui_func_00282d98\n"
        "cmp r0, #0\n"
        "bne .L_19c_003a1a88_003a1ab8\n"
        "ldr r0, [r4]\n"
        "mov r1, #0\n"
        "orr r0, r0, #0x100\n"
        "orr r0, r0, #2\n"
        "str r0, [r4]\n"
        "mov r0, #2\n"
        "strd r0, r1, [r4, #4]\n"
        ".L_19c_003a1a88_003a1ab8:\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x003ad8cc, 52)
extern "C" __attribute__((naked)) void ui_func_003ad8cc() {
    asm volatile(
        "push {r4, lr}\n"
        "mov r4, r0\n"
        "mov r0, #0x64\n"
        "mul r0, r4, r0\n"
        "bl ui_func_002c615c\n"
        "ands r0, r0, #0xff\n"
        "beq .L_19c_003ad8cc_003ad8f4\n"
        "cmp r0, #0x64\n"
        "movhi r0, #0x64\n"
        "pop {r4, pc}\n"
        ".L_19c_003ad8cc_003ad8f4:\n"
        "cmp r4, #0\n"
        "movgt r0, #1\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x003d6d74, 52)
extern "C" u32 engine_func_003d6d74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x400u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x734u)));
    u32 t2 = (t0 + 0x334u);
    if (t1 == 0x0u) return t1;
    u32 t3 = AsdCamera_func_00310124(t1, a1, a2, a3);
    *reinterpret_cast<u32*>((a0 + 0x730u)) = static_cast<u32>(t3);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    *reinterpret_cast<u32*>((t3 + 0x14u)) = static_cast<u32>(t4);
    return 0x1u;
}

// DECOMP_FUNC(0x003dc334, 52)
extern "C" __attribute__((naked)) void func_003dc334() {
    asm volatile(
        "push {r4, lr}\n"
        "cmp r3, #0\n"
        "ldr ip, [sp, #8]\n"
        "mov r4, r0\n"
        "mov r0, r2\n"
        "movne r2, #1\n"
        "moveq r2, #0\n"
        "mov r3, ip\n"
        "bl script_vm_func_00324db0\n"
        "add r4, r4, #0x1c00\n"
        "add r4, r4, #0xfc\n"
        "str r0, [r4]\n"
        "pop {r4, pc}\n"
    );
}

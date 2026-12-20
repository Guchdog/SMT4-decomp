#include "types.h"

extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 script_vm_func_0027eb98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027eb98


extern "C" u32 AsdSequence_func_002c59b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c59b8
extern "C" u32 EffectProcess_func_002217d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002217d8
extern "C" u32 Shake_func_00249f34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00249f34
extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_0024df00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024df00
extern "C" u32 battle_func_002b6e60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6e60
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 btlActionReflect_func_00226b2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00226b2c
extern "C" u32 camp_func_00132894(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00132894
extern "C" u32 camp_func_0029b18c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029b18c
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c4460(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4460
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 eventCommand_func_0025955c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025955c
extern "C" u32 func_001316a4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001316a4
extern "C" u32 func_00246e5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00246e5c
extern "C" u32 func_002af630(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002af630
extern "C" u32 script_vm_func_0024c828(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c828
extern "C" u32 script_vm_func_00276c24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00276c24
extern "C" u32 script_vm_func_002a7aa0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7aa0
extern "C" u32 script_vm_func_003c09d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003c09d4
extern "C" u32 ui_func_00250368(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00250368
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002a5058(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a5058
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8


// Batch 26 B: complete ARM instruction coverage, explicit returns, and bounded literal tails.

// DECOMP_FUNC(0x002bb09c, 24)
extern "C" void engine_func_002bb09c(u32 base) {
    *reinterpret_cast<u32*>(base) = static_cast<u32>(0xe7e3ffffu);
    *reinterpret_cast<u32*>(base + 0x4u) = static_cast<u32>(0x0u);
}

// DECOMP_FUNC(0x002f80c8, 28)
extern "C" u32 ui_func_002f80c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = func_00246e5c(t0, 0x100003au, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002c584c, 32)
extern "C" u32 func_002c584c(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (static_cast<s32>(a0) >= static_cast<s32>(0x200u)) return a0;
    u32 t0 = (a1 != 0x0u) ? (0x1u) : (a1);
    *reinterpret_cast<u8*>((0x4e3d0cu + a0)) = static_cast<u8>(t0);
    return a0;
}

// DECOMP_FUNC(0x0024bd00, 36)
extern "C" u32 func_0024bd00(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 == 0x0u) return a0;
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = (t0 == 0x4e494246u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)))) : (a0);
    u32 t2 = (t0 != 0x4e494246u) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00263140, 36)
extern "C" __attribute__((naked)) void camp_func_00263140() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0018\n"
        ".inst 0xe5900000\n"
        ".inst 0xe3500000\n"
        ".inst 0x15d00042\n"
        ".inst 0x13500000\n"
        ".inst 0x13a00001\n"
        ".inst 0x0affffff\n"
        ".inst 0xe12fff1e\n"
        ".word 0x0043dcf0\n"
    );
}

// DECOMP_FUNC(0x00282f00, 36)
extern "C" __attribute__((naked)) void ui_func_00282f00() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0018\n"
        ".inst 0xe5900000\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000002\n"
        ".inst 0xe2800b01\n"
        ".inst 0xe2800f42\n"
        ".inst 0xec800a03\n"
        ".inst 0xe12fff1e\n"
        ".word 0x0044e178\n"
    );
}

// DECOMP_FUNC(0x0028796c, 36)
extern "C" u32 engine_func_0028796c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 == 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x287988u))) : (a0);
    if (a0 == 0x0u) return t0;
    u32 t1 = (t0 == 0x1u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x28798cu))) : (t0);
    u32 t2 = (t0 != 0x1u) ? (0x0u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x002d81ac, 36)
extern "C" __attribute__((naked)) void engine_func_002d81ac() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0018\n"
        ".inst 0xe5900000\n"
        ".inst 0xe3500000\n"
        ".inst 0x15d0006c\n"
        ".inst 0x13500000\n"
        ".inst 0x13a00001\n"
        ".inst 0x0affffff\n"
        ".inst 0xe12fff1e\n"
        ".word 0x00433a58\n"
    );
}

// DECOMP_FUNC(0x0021edec, 40)
extern "C" u32 engine_func_0021edec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447600u));
    if (t0 == 0x0u) return t0;
    u32 t1 = engine_func_002c4360(t0, a1, a2, a3);
    *reinterpret_cast<u32*>(0x447600u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0023ebc8, 40)
extern "C" u32 script_vm_func_0023ebc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 >= 0x43u) ? (0x0u) : (a0);
    if (a0 >= 0x43u) return t0;
    u32 t1 = (0x49382cu + (t0 << 0x4u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x4u)));
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00246874, 40)
extern "C" u32 engine_func_00246874(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x47e200u + 0x304u)));
    u32 t1 = (t0 == 0x4u) ? (0x1u) : (t0);
    if (t0 == 0x4u) return t1;
    u32 t2 = (t1 != 0x5u) ? (0x0u) : (t1);
    u32 t3 = (t1 == 0x5u) ? ((~(0x0u))) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002546c4, 40)
extern "C" __attribute__((naked)) void script_vm_func_002546c4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000004\n"
        ".inst 0xe5901000\n"
        ".inst 0xe59f2010\n"
        ".inst 0xe1510002\n"
        ".inst 0x05900008\n"
        ".inst 0x0a000000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe12fff1e\n"
        ".word 0x52434254\n"
    );
}

// DECOMP_FUNC(0x0026a004, 40)
extern "C" u32 camp_func_0026a004(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd68u));
    if (t0 == 0x0u) return a0;
    *reinterpret_cast<u8*>((t0 + 0x420u)) = static_cast<u8>(a0);
    *reinterpret_cast<u32*>((t0 + 0x400u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t0 + 0x3fcu)) = static_cast<u32>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x0028c880, 40)
extern "C" __attribute__((naked)) void engine_func_0028c880() {
    asm volatile(
        ".arm\n"
        ".inst 0xeddf1a07\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe590002c\n"
        ".inst 0xee211a21\n"
        ".inst 0xee600aa1\n"
        ".inst 0xee200a21\n"
        ".inst 0xe280004c\n"
        ".inst 0xebfefe4a\n"
        ".inst 0xe8bd8010\n"
        ".word 0x3c8efa35\n"
    );
}

// DECOMP_FUNC(0x0028df70, 40)
extern "C" __attribute__((minsize)) uint32_t camp_func_0028df70(uint32_t index) {
    if (index >= 6u) return 0;
    const uint32_t manager = *reinterpret_cast<volatile uint32_t*>(0x0043da2cu);
    auto* const row_words = reinterpret_cast<volatile uint32_t*>(manager + 0x400u);
    auto* const selected_row = row_words + index;
    register uint32_t result __asm__("r0");
    __asm__ volatile("ldrh %0, [%1, #0x96]"
                     : "=r"(result) : "r"(selected_row) : "memory");
    return result;
}

// DECOMP_FUNC(0x00291154, 40)
extern "C" __attribute__((naked)) void script_vm_func_00291154() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f001c\n"
        ".inst 0xe5900008\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000002\n"
        ".inst 0xe5d00008\n"
        ".inst 0xe3500001\n"
        ".inst 0x0a000000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe12fff1e\n"
        ".word 0x0043e188\n"
    );
}

// DECOMP_FUNC(0x00293d04, 40)
extern "C" u32 ui_func_00293d04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x1cu)));
    u32 t2 = (t1 == 0x3u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x3u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x0029e2cc, 40)
extern "C" u32 camp_func_0029e2cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    if (t0 == 0x0u) return t0;
    u32 t1 = (t0 + 0x1000u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x2e4u)));
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x0029f0cc, 40)
extern "C" __attribute__((naked)) void camp_func_0029f0cc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f001c\n"
        ".inst 0xe5900004\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000002\n"
        ".inst 0xe5d00008\n"
        ".inst 0xe3500001\n"
        ".inst 0x0a000000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe12fff1e\n"
        ".word 0x0043e188\n"
    );
}

// DECOMP_FUNC(0x002ae474, 40)
extern "C" __attribute__((naked)) void func_002ae474() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f101c\n"
        ".inst 0xe3500000\n"
        ".inst 0x13500001\n"
        ".inst 0x059100b8\n"
        ".inst 0x0a000002\n"
        ".inst 0xe3500002\n"
        ".inst 0x05910130\n"
        ".inst 0x13a00000\n"
        ".inst 0xe12fff1e\n"
        ".word 0x004e39e0\n"
    );
}

// DECOMP_FUNC(0x002ae49c, 40)
extern "C" __attribute__((naked)) void func_002ae49c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f101c\n"
        ".inst 0xe3500000\n"
        ".inst 0x13500001\n"
        ".inst 0x059100bc\n"
        ".inst 0x0a000002\n"
        ".inst 0xe3500002\n"
        ".inst 0x05910134\n"
        ".inst 0x13a00000\n"
        ".inst 0xe12fff1e\n"
        ".word 0x004e39e0\n"
    );
}

// DECOMP_FUNC(0x002b7354, 40)
extern "C" u32 func_002b7354(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4729e0u + 0x4u)));
    u32 t1 = (t0 << 0x2u);
    u32 t2 = func_002af630(t1, a1, a2, a3);
    *reinterpret_cast<u32*>(0x4729e0u) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((0x4729e0u + 0x4u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002b737c, 40)
extern "C" __attribute__((naked)) void func_002b737c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4008\n"
        ".inst 0xe1a0100d\n"
        ".inst 0xe3a00f82\n"
        ".inst 0xeb001592\n"
        ".inst 0xe59f000c\n"
        ".inst 0xe59d1000\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe8800006\n"
        ".inst 0xe8bd8008\n"
        ".word 0x004729e0\n"
    );
}

// DECOMP_FUNC(0x002b89d4, 40)
extern "C" u32 script_vm_func_002b89d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43da90u));
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x18u)));
    u32 t2 = (t1 == 0x36u) ? (0x0u) : (t1);
    u32 t3 = (t1 != 0x36u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002baaa4, 40)
extern "C" u32 func_002baaa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_00132894(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t2 = (t1 + 0x88u);
    u32 t3 = (t2 + (t0 << 0x2u));
    u32 t4 = (t3 + 0x1ec00u);
    u32 t5 = (t4 + 0x54u);
    return t5;
}

// DECOMP_FUNC(0x002c00e8, 40)
extern "C" __attribute__((naked)) void func_002c00e8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f101c\n"
        ".inst 0xe3500000\n"
        ".inst 0x13500001\n"
        ".inst 0x01d100d0\n"
        ".inst 0x0a000002\n"
        ".inst 0xe3500002\n"
        ".inst 0x01d100d1\n"
        ".inst 0x13a00000\n"
        ".inst 0xe12fff1e\n"
        ".word 0x004e3be0\n"
    );
}

// DECOMP_FUNC(0x002c1784, 40)
extern "C" __attribute__((naked)) void engine_func_002c1784() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f101c\n"
        ".inst 0xe3500000\n"
        ".inst 0x13500001\n"
        ".inst 0x0591001c\n"
        ".inst 0x0a000002\n"
        ".inst 0xe3500002\n"
        ".inst 0x05910074\n"
        ".inst 0x13a00000\n"
        ".inst 0xe12fff1e\n"
        ".word 0x004e39e0\n"
    );
}

// DECOMP_FUNC(0x002c17ac, 40)
extern "C" __attribute__((naked)) void engine_func_002c17ac() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f101c\n"
        ".inst 0xe3500000\n"
        ".inst 0x13500001\n"
        ".inst 0x05910018\n"
        ".inst 0x0a000002\n"
        ".inst 0xe3500002\n"
        ".inst 0x05910070\n"
        ".inst 0x13a00000\n"
        ".inst 0xe12fff1e\n"
        ".word 0x004e39e0\n"
    );
}

// DECOMP_FUNC(0x002cd934, 40)
extern "C" u32 engine_func_002cd934(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dee8u));
    if (t0 == 0x0u) return 0x0u;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    u32 t2 = (t1 == 0x2u) ? (0x1u) : (0x0u);
    return t2;
}

// DECOMP_FUNC(0x002cdc9c, 40)
extern "C" u32 func_002cdc9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44d1b0u));
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = (t1 == 0x2u) ? (0x0u) : (t1);
    u32 t3 = (t1 != 0x2u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002d8568, 40)
extern "C" u32 engine_func_002d8568(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43ded0u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t2 = engine_func_002c4460(t1, a0, a2, a3);
    *reinterpret_cast<u32*>((t0 + 0x30u)) = static_cast<u32>(a0);
    return t2;
}

// DECOMP_FUNC(0x002d874c, 40)
extern "C" u32 battle_func_002d874c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = EffectProcess_func_002217d8(0x1u, a1, a2, a3);
    *reinterpret_cast<u32*>((0x43e088u + 0x4u)) = static_cast<u32>(t0);
    u32 t1 = Shake_func_00249f34(t0, 0x43e088u, 0u, 0u);
    u32 t2 = battle_func_0024df00(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dbe8c, 40)
extern "C" u32 script_vm_func_002dbe8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0027eb98(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x28u)));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const s16*>((t2 + 0xe8u)));
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f5ea0, 40)
extern "C" u32 func_002f5ea0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x48u)));
    if (t0 == 0x0u) return t0;
    u32 t1 = ui_func_00250368(t0, a1, a2, a3);
    *reinterpret_cast<u32*>((0x44ea80u + 0x48u)) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002fea08, 40)
extern "C" u32 engine_func_002fea08(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((0x49f91cu + 0x50u)) = static_cast<u32>(0x1u);
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    *reinterpret_cast<u32*>((0x49f91cu + 0x74u)) = static_cast<u32>(t0);
    return 0x1u;
}

// DECOMP_FUNC(0x0020cea8, 44)
extern "C" __attribute__((naked)) void script_vm_func_0020cea8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0020\n"
        ".inst 0xe5900000\n"
        ".inst 0xe5901004\n"
        ".inst 0xe3510000\n"
        ".inst 0x0a000003\n"
        ".inst 0xe2800004\n"
        ".inst 0xe3a01009\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe8800006\n"
        ".inst 0xe12fff1e\n"
        ".word 0x00447600\n"
    );
}

// DECOMP_FUNC(0x00213af8, 44)
extern "C" __attribute__((naked)) void camp_func_00213af8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0020\n"
        ".inst 0xe5900000\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000003\n"
        ".inst 0xe590001c\n"
        ".inst 0xe3500015\n"
        ".inst 0x03a00000\n"
        ".inst 0x0a000000\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe12fff1e\n"
        ".word 0x0043dcf0\n"
    );
}

// DECOMP_FUNC(0x0021f410, 44)
extern "C" u32 engine_func_0021f410(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = AsdSequence_func_002c59b8(0xdu, 0x432ce4u, 0x4u, a3);
    u32 t1 = (~(0x0u));
    *reinterpret_cast<u32*>((0x432ce0u + 0x4u)) = static_cast<u32>(t1);
    return t1;
}

// DECOMP_FUNC(0x002228c0, 44)
extern "C" u32 engine_func_002228c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_002c583c(0x0u, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x44cfb8u) = static_cast<u32>(t0);
    return 0x1u;
}

// DECOMP_FUNC(0x00222a38, 44)
extern "C" __attribute__((naked)) void camp_func_00222a38() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0020\n"
        ".inst 0xe5900000\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000003\n"
        ".inst 0xe590001c\n"
        ".inst 0xe350000f\n"
        ".inst 0x03a00000\n"
        ".inst 0x0a000000\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe12fff1e\n"
        ".word 0x0043dcf0\n"
    );
}

// DECOMP_FUNC(0x00224d48, 44)
extern "C" u32 engine_func_00224d48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0xdu, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0023c71c, 44)
extern "C" u32 battle_func_0023c71c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x2eu);
    return t2;
}

// DECOMP_FUNC(0x00248418, 44)
extern "C" u32 camp_func_00248418(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x23u, 0x0u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x3e4u)));
    u32 t4 = (t1 + t3);
    return t4;
}

// DECOMP_FUNC(0x0024abd0, 44)
extern "C" u32 func_0024abd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    if (t0 == 0x0u) return t0;
    u32 t1 = (~(0x0u));
    *reinterpret_cast<u16*>((t0 + 0x3cu)) = static_cast<u16>(0x0u);
    *reinterpret_cast<u16*>((t0 + 0x40u)) = static_cast<u16>(t1);
    *reinterpret_cast<u16*>((t0 + 0x3eu)) = static_cast<u16>(0x0u);
    return t0;
}

// DECOMP_FUNC(0x0024c538, 44)
extern "C" u32 script_vm_func_0024c538(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x23u, 0x1u, a2, a3);
    u32 t1 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x3ecu)));
    u32 t4 = (t1 + t3);
    return t4;
}

// DECOMP_FUNC(0x002546ec, 44)
extern "C" __attribute__((naked)) void func_002546ec() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000006\n"
        ".inst 0xec800a02\n"
        ".inst 0xe2622000\n"
        ".inst 0xed9f1a04\n"
        ".inst 0xe1c011b0\n"
        ".inst 0xe1c021b2\n"
        ".inst 0xed801a02\n"
        ".inst 0xed801a03\n"
        ".inst 0xe12fff1e\n"
        ".word 0x00000000\n"
    );
}

// DECOMP_FUNC(0x00256ad8, 44)
extern "C" u32 battle_func_00256ad8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x19u);
    return t2;
}

// DECOMP_FUNC(0x002c8604, 44)
extern "C" __attribute__((naked)) void func_002c8604() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f1020\n"
        ".inst 0xe5911000\n"
        ".inst 0xe59120cc\n"
        ".inst 0xe1520000\n"
        ".inst 0x0a000003\n"
        ".inst 0xe28130cc\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe8830005\n"
        ".inst 0xe58120d4\n"
        ".inst 0xe12fff1e\n"
        ".word 0x00447060\n"
    );
}

// DECOMP_FUNC(0x002cfb54, 44)
extern "C" u32 engine_func_002cfb54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x7u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dbeb4, 44)
extern "C" u32 engine_func_002dbeb4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x7u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dbf28, 44)
extern "C" u32 engine_func_002dbf28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x1bu, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002dbf54, 44)
extern "C" u32 engine_func_002dbf54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x14u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e1558, 44)
extern "C" __attribute__((naked)) void func_002e1558() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f1020\n"
        ".inst 0xe5912000\n"
        ".inst 0xe3e01000\n"
        ".inst 0xe3520000\n"
        ".inst 0x0a000002\n"
        ".inst 0xe3500004\n"
        ".inst 0x30820100\n"
        ".inst 0x35901630\n"
        ".inst 0xe1a00001\n"
        ".inst 0xe12fff1e\n"
        ".word 0x0043dfc0\n"
    );
}

// DECOMP_FUNC(0x002e3a90, 44)
extern "C" u32 script_vm_func_002e3a90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t1 = script_vm_func_0027eb98(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x28u)));
    u32 t3 = (t2 + 0x100u);
    *reinterpret_cast<u16*>((t3 + 0x4cu)) = static_cast<u16>(0x6u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e3fb0, 44)
extern "C" u32 engine_func_002e3fb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x13u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e3fdc, 44)
extern "C" u32 engine_func_002e3fdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0xeu, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e426c, 44)
extern "C" u32 script_vm_func_002e426c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x439b58u));
    u32 t2 = script_vm_func_003c09d4(t1, t0, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002f1058, 44)
extern "C" u32 engine_func_002f1058(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x11u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f1084, 44)
extern "C" u32 engine_func_002f1084(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x12u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f10b0, 44)
extern "C" u32 engine_func_002f10b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x8u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f25a4, 44)
extern "C" __attribute__((naked)) void ui_func_002f25a4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0020\n"
        ".inst 0xe5900000\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000004\n"
        ".inst 0xe59012f8\n"
        ".inst 0xe3510000\n"
        ".inst 0xa5900308\n"
        ".inst 0xb3a00000\n"
        ".inst 0xa6ff0070\n"
        ".inst 0xe12fff1e\n"
        ".word 0x00434210\n"
    );
}

// DECOMP_FUNC(0x002f64f8, 44)
extern "C" u32 camp_func_002f64f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dcf0u));
    if (t0 == 0x0u) return t0;
    u32 t1 = (t0 + 0x600u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const s16*>((t1 + 0xbcu)));
    u32 t3 = (static_cast<s32>(t2) <= static_cast<s32>(0x0u)) ? (0x0u) : (t2);
    u32 t4 = (static_cast<s32>(t2) > static_cast<s32>(0x0u)) ? (0x1u) : (t3);
    return t4;
}

// DECOMP_FUNC(0x002f760c, 44)
extern "C" u32 engine_func_002f760c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x8u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002f7638, 44)
extern "C" u32 engine_func_002f7638(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x18u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002ffe70, 44)
extern "C" u32 engine_func_002ffe70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43427cu));
    u32 t2 = script_vm_func_0024c828(t1, 0x17u, t0, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002034ac, 48)
extern "C" __attribute__((naked)) void camp_func_002034ac() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0024\n"
        ".inst 0xe5900000\n"
        ".inst 0xe5900004\n"
        ".inst 0xe3500011\n"
        ".inst 0x13500012\n"
        ".inst 0x0a000002\n"
        ".inst 0xe3500013\n"
        ".inst 0x13a00001\n"
        ".inst 0x1a000000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe12fff1e\n"
        ".word 0x0043dd50\n"
    );
}

// DECOMP_FUNC(0x0020d660, 48)
extern "C" u32 engine_func_0020d660(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xc10u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    u32 t4 = script_vm_func_002a7aa0(t3, a1, a2, a3);
    *reinterpret_cast<u32*>((t2 + 0x1cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00223cac, 48)
extern "C" u32 camp_func_00223cac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dd68u));
    if (t0 == 0x0u) return 0x43dd68u;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t2 = camp_func_0029b18c(t1, a1, a2, a3);
    u32 t3 = (t0 + 0x9400u);
    u32 t4 = (t3 + 0x64u);
    *reinterpret_cast<u32*>(t4) = static_cast<u32>(t2);
    return t2;
}

// DECOMP_FUNC(0x00241b44, 48)
extern "C" u32 camp_func_00241b44(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_002b6e60(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x46u)));
    if (t1 == 0x0u) return t1;
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e110u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x8u)));
    u32 t4 = (t3 != 0x0u) ? (0x1u) : (t3);
    return t4;
}

// DECOMP_FUNC(0x00245bb8, 48)
extern "C" u32 func_00245bb8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4e39e0u + 0x16cu)));
    u32 t1 = (t0 == 0x4e39e0u) ? (0x0u) : (0x4e39e0u);
    if (t0 == 0x4e39e0u) return t1;
    u32 t2 = (t0 == 0x4e3a0cu) ? (0x1u) : (0x4e3a0cu);
    u32 t3 = (t0 != 0x4e3a0cu) ? (0x2u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00248238, 48)
extern "C" u32 engine_func_00248238(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xc30u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    u32 t4 = script_vm_func_002a7aa0(t3, a1, a2, a3);
    *reinterpret_cast<u32*>((t2 + 0x1cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x0024aea4, 48)
extern "C" u32 engine_func_0024aea4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xc50u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    u32 t4 = script_vm_func_002a7aa0(t3, a1, a2, a3);
    *reinterpret_cast<u32*>((t2 + 0x1cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00263164, 48)
extern "C" __attribute__((naked)) void func_00263164() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0024\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe5900000\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000003\n"
        ".inst 0xe2800020\n"
        ".inst 0xe1d008da\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000000\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe8bd8010\n"
        ".word 0x00434210\n"
    );
}

// DECOMP_FUNC(0x00276b74, 48)
extern "C" u32 script_vm_func_00276b74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xcc00u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0xb8u)));
    if (t2 == 0x0u) return t1;
    *reinterpret_cast<u16*>((t1 + 0xb8u)) = static_cast<u16>(0x3u);
    *reinterpret_cast<u16*>((t1 + 0xbau)) = static_cast<u16>(0x0u);
    return t1;
}

// DECOMP_FUNC(0x0028753c, 48)
extern "C" __attribute__((naked)) void engine_func_0028753c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0024\n"
        ".inst 0xe5d002f8\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000004\n"
        ".inst 0xe59f0014\n"
        ".inst 0xe59002fc\n"
        ".inst 0xe35000c8\n"
        ".inst 0xa3a00001\n"
        ".inst 0xaa000000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe12fff1e\n"
        ".word 0x0049f91c\n"
    );
}

// DECOMP_FUNC(0x00299034, 48)
extern "C" __attribute__((naked)) void script_vm_func_00299034() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3500000\n"
        ".inst 0x13500001\n"
        ".inst 0x1a000005\n"
        ".inst 0xe59f1018\n"
        ".inst 0xe5911004\n"
        ".inst 0xe2811088\n"
        ".inst 0xe0810180\n"
        ".inst 0xe2801b92\n"
        ".inst 0xe2811fcb\n"
        ".inst 0xe1a00001\n"
        ".inst 0xe12fff1e\n"
        ".word 0x0043e2a8\n"
    );
}

// DECOMP_FUNC(0x002a7bd4, 48)
extern "C" u32 ui_func_002a7bd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e140u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t2 = battle_func_002c45b8(t1, 0x0u, a2, a3);
    u32 t3 = engine_func_002c4360(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x43e140u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002a7dd8, 48)
extern "C" __attribute__((naked)) void engine_func_002a7dd8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f1024\n"
        ".inst 0xe1d021b4\n"
        ".inst 0xe1520001\n"
        ".inst 0x02800014\n"
        ".inst 0x0a000003\n"
        ".inst 0xe1d022b0\n"
        ".inst 0xe1520001\n"
        ".inst 0x02800020\n"
        ".inst 0x13a00000\n"
        ".inst 0xe5900004\n"
        ".inst 0xe12fff1e\n"
        ".word 0x00006801\n"
    );
}

// DECOMP_FUNC(0x002aa908, 48)
extern "C" __attribute__((naked)) void func_002aa908() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3500020\n"
        ".inst 0x2a000006\n"
        ".inst 0xe59f101c\n"
        ".inst 0xe5911000\n"
        ".inst 0xe0810100\n"
        ".inst 0xe5900828\n"
        ".inst 0xe3500000\n"
        ".inst 0x15900000\n"
        ".inst 0x1a000000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe12fff1e\n"
        ".word 0x004655e8\n"
    );
}

// DECOMP_FUNC(0x002bcff0, 48)
extern "C" u32 engine_func_002bcff0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433158u));
    u32 t1 = func_001316a4(t0, a0, a2, a3);
    u32 t2 = (t1 == 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x2bd01cu))) : (t1);
    u32 t3 = (t1 == 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t2 + (a0 << 0x2u))))) : (t2);
    return t3;
}

// DECOMP_FUNC(0x002c2a2c, 48)
extern "C" __attribute__((naked)) void battle_func_002c2a2c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3500b01\n"
        ".inst 0xe59f1020\n"
        ".inst 0x12402b01\n"
        ".inst 0x12522001\n"
        ".inst 0x02400b01\n"
        ".inst 0x0a000002\n"
        ".inst 0xe352000f\n"
        ".inst 0x03a00002\n"
        ".inst 0x1a000000\n"
        ".inst 0xe5810124\n"
        ".inst 0xe12fff1e\n"
        ".word 0x004c6290\n"
    );
}

// DECOMP_FUNC(0x002ceca8, 48)
extern "C" u32 battle_func_002ceca8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e158u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    u32 t2 = battle_func_002c45b8(t1, 0x0u, a2, a3);
    u32 t3 = engine_func_002c4360(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x43e158u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002d3dac, 48)
extern "C" u32 engine_func_002d3dac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xbf0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    u32 t4 = script_vm_func_002a7aa0(t3, a1, a2, a3);
    *reinterpret_cast<u32*>((t2 + 0x1cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002d8da8, 48)
extern "C" __attribute__((naked)) void script_vm_func_002d8da8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0024\n"
        ".inst 0xe5900008\n"
        ".inst 0xe5d0107d\n"
        ".inst 0xe3510000\n"
        ".inst 0x0a000003\n"
        ".inst 0xe5d0007c\n"
        ".inst 0xe3500002\n"
        ".inst 0x03a00001\n"
        ".inst 0x0a000000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe12fff1e\n"
        ".word 0x0043e188\n"
    );
}

// DECOMP_FUNC(0x002eff30, 48)
extern "C" u32 ui_func_002eff30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a5058(a0, a1, a2, a3);
    u32 t1 = ui_func_002c0ac8(a0, 0u, 0u, 0u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43df98u));
    u32 t3 = engine_func_002c4360(t2, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(0x43df98u) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x00203b64, 52)
extern "C" __attribute__((naked)) void engine_func_00203b64() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe3a04000\n"
        ".inst 0xe24dd008\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe1a0c004\n"
        ".inst 0xe59f0014\n"
        ".inst 0xe3a02004\n"
        ".inst 0xe1a03004\n"
        ".inst 0xe88d1010\n"
        ".inst 0xeb02ffad\n"
        ".inst 0xe28dd008\n"
        ".inst 0xe8bd8010\n"
        ".word 0x004c3828\n"
    );
}

// DECOMP_FUNC(0x00216880, 52)
extern "C" __attribute__((naked)) void camp_func_00216880() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0028\n"
        ".inst 0xe5900000\n"
        ".inst 0xe5901400\n"
        ".inst 0xe3510002\n"
        ".inst 0x1a000004\n"
        ".inst 0xe2800b25\n"
        ".inst 0xe5d00050\n"
        ".inst 0xe3500000\n"
        ".inst 0x03a00001\n"
        ".inst 0x0a000000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe12fff1e\n"
        ".word 0x0043dd68\n"
    );
}

// DECOMP_FUNC(0x002278e4, 52)
extern "C" u32 battle_func_002278e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x434290u));
    u32 t2 = btlActionReflect_func_00226b2c(t1, t0, 0x0u, a1);
    *reinterpret_cast<u8*>((t2 + 0x4u)) = static_cast<u8>(0x5u);
    *reinterpret_cast<u32*>((t2 + 0x28u)) = static_cast<u32>(a2);
    return t2;
}

// DECOMP_FUNC(0x002458d4, 52)
extern "C" u32 script_vm_func_002458d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 > 0x500u) ? (0x0u) : (a0);
    if (a0 > 0x500u) return t0;
    u32 t1 = (t0 + (t0 << 0x2u));
    u32 t2 = (t1 + (t0 << 0x3u));
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t4 = (t3 + (t2 << 0x2u));
    u32 t5 = (t4 + 0xc000u);
    u32 t6 = (t5 + 0x1f8u);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u16*>((t6 + 0x2cu)));
    return t7;
}

// DECOMP_FUNC(0x00295e74, 52)
extern "C" __attribute__((naked)) void script_vm_func_00295e74() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0028\n"
        ".inst 0xe5900000\n"
        ".inst 0xe5900008\n"
        ".inst 0xe3500003\n"
        ".inst 0x13500004\n"
        ".inst 0x0a000003\n"
        ".inst 0xe3500001\n"
        ".inst 0x13500002\n"
        ".inst 0x13a00000\n"
        ".inst 0x1a000000\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe12fff1e\n"
        ".word 0x0043e128\n"
    );
}

// DECOMP_FUNC(0x002b89a0, 52)
extern "C" int32_t camp_func_002b89a0() {
    auto manager_slot = reinterpret_cast<const uint8_t* const*>(0x0044dc20);
    auto manager = *manager_slot;
    if (manager == nullptr) {
        return 1;
    }
    auto mode = *reinterpret_cast<const uint32_t*>(manager + 0x352c);
    return mode == 0x14 ? 1 : 0;
}

// DECOMP_FUNC(0x002c87d0, 52)
extern "C" __attribute__((naked)) void func_002c87d0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0028\n"
        ".inst 0xe3a02010\n"
        ".inst 0xe5901000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe2811024\n"
        ".inst 0xe5d13000\n"
        ".inst 0xe281103c\n"
        ".inst 0xe3530000\n"
        ".inst 0x12800001\n"
        ".inst 0xe2522001\n"
        ".inst 0x1afffff9\n"
        ".inst 0xe12fff1e\n"
        ".word 0x00447a60\n"
    );
}

// DECOMP_FUNC(0x002cd720, 52)
extern "C" __attribute__((naked)) void engine_func_002cd720() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe92d4010\n"
        ".inst 0xebff260c\n"
        ".inst 0xe59f101c\n"
        ".inst 0xe5912004\n"
        ".inst 0xe5820a38\n"
        ".inst 0xe5912008\n"
        ".inst 0xe5820a38\n"
        ".inst 0xe591100c\n"
        ".inst 0xe5810a38\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe8bd8010\n"
        ".word 0x0043e188\n"
    );
}

// DECOMP_FUNC(0x002d886c, 52)
extern "C" u32 engine_func_002d886c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = (t0 == 0x0u) ? (0xffu) : (t0);
    u32 t2 = (t0 != 0x0u) ? ((~(0x0u))) : (t1);
    u32 t3 = 0x3f800000u; f32 f0; __builtin_memcpy(&f0, &t3, 4);
    u32 t4 = eventCommand_func_0025955c(t2, 0x0u, 0x1u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002e143c, 52)
extern "C" u32 engine_func_002e143c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (0x4e1f68u + 0x400u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4e1f68u + 0x478u)));
    u32 t2 = (t0 + 0x78u);
    if (t1 == 0x0u) return t1;
    u32 t3 = engine_func_002c4360(t1, a1, a2, a3);
    *reinterpret_cast<u32*>(t2) = static_cast<u32>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x002e1b00, 52)
extern "C" __attribute__((naked)) void engine_func_002e1b00() {
    asm volatile(
        ".arm\n"
        ".inst 0xe59f0028\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe5904008\n"
        ".inst 0xe3a00000\n"
        ".inst 0xebfed512\n"
        ".inst 0xe1c409b8\n"
        ".inst 0xe3a0200a\n"
        ".inst 0xe3a01003\n"
        ".inst 0xe5842084\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe5c41088\n"
        ".inst 0xe8bd8010\n"
        ".word 0x0043e188\n"
    );
}

// DECOMP_FUNC(0x002ebbdc, 52)
extern "C" u32 script_vm_func_002ebbdc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (~(0x0u));
    if (a0 >= 0x10u) return t0;
    if (0x4e26ecu == 0x0u) return t0;
    u32 t1 = (0x4e26ecu + (a0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x87cu)));
    u32 t3 = (t2 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x9cu)))) : (t0);
    return t3;
}

// DECOMP_FUNC(0x002f503c, 52)
extern "C" __attribute__((naked)) void engine_func_002f503c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe5900008\n"
        ".inst 0xeddf1a07\n"
        ".inst 0xe28000b8\n"
        ".inst 0xec800a04\n"
        ".inst 0xe5940008\n"
        ".inst 0xe28000b8\n"
        ".inst 0xebff36e1\n"
        ".inst 0xe5941008\n"
        ".inst 0xe58100c8\n"
        ".inst 0xe8bd8010\n"
        ".word 0x3f800000\n"
    );
}

// DECOMP_FUNC(0x002f6120, 52)
extern "C" u32 engine_func_002f6120(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = (~(0x0u));
    u32 t2 = script_vm_func_00276c24(0xc9u, t0, t1, 0u);
    *reinterpret_cast<u8*>((0x49f91cu + 0x2f8u)) = static_cast<u8>(0x0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002fc0ec, 52)
extern "C" u32 battle_func_002bf41c(void* task);

extern "C" __attribute__((used, noinline)) u32 ui_func_002fc0ec() {
    auto* const work = *reinterpret_cast<void* volatile*>(0x0044E2D0u);
    if (work == nullptr) {
        return 1;
    }

    const u32 registered = battle_func_002bf41c(*reinterpret_cast<void**>(work));
    return registered == 0 ? 1u : 0u;
}

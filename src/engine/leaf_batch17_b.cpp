#include "types.h"

extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 camp_func_002544e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002544e4
extern "C" u32 camp_func_002b492c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b492c
extern "C" u32 camp_func_0033d164(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0033d164
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002bdbcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdbcc
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 func_0011d1c0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011d1c0
extern "C" u32 func_00128bfc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00128bfc
extern "C" u32 func_001483f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001483f4
extern "C" u32 func_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bbd40
extern "C" u32 func_00307964(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00307964
extern "C" u32 func_0036a54c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036a54c
extern "C" u32 func_0037b9d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037b9d4
extern "C" u32 script_vm_func_0029117c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029117c
extern "C" u32 script_vm_func_002912f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002912f4
extern "C" u32 script_vm_func_0029c650(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029c650
extern "C" u32 script_vm_func_002b6700(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6700
extern "C" u32 ui_func_00126920(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00126920
extern "C" u32 ui_func_00254ff0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00254ff0
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002c0b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0b94


extern "C" void func_001476d8();
extern "C" void func_00155c48();
extern "C" void camp_func_002c0144();
extern "C" void func_0023a24c();
extern "C" void AsdListBox_func_00263408();
extern "C" void camp_func_002b9364();
extern "C" void engine_func_00357c48();
extern "C" void func_0035a784();
extern "C" void func_0035ab1c();

// DECOMP_FUNC(0x003e5fa4, 16)
extern "C" u32 func_003e5fa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0036a54c(a1, a1, a2, a3);
    return t0;
}

// DECOMP_FUNC(0x00110044, 20)
extern "C" u32 func_00110044(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0011d1c0(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x1u) ? (0x0u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x0011b374, 20)
extern "C" u32 script_vm_func_0011b374(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b6700(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0xb8u)) : (t0);
    return t1;
}

// DECOMP_FUNC(0x0011c5cc, 20)
extern "C" u32 func_0011c5cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_00128bfc(a0, a1, a2, a3);
    return a0;
}

// DECOMP_FUNC(0x00126094, 20)
extern "C" u32 ui_func_00126094(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    *reinterpret_cast<u8*>((t0 + 0x8cu)) = static_cast<u8>(a1);
    return t0;
}

// DECOMP_FUNC(0x00126330, 20)
extern "C" u32 ui_func_00126330(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    *reinterpret_cast<u8*>((t0 + 0x94u)) = static_cast<u8>(a1);
    return t0;
}

// DECOMP_FUNC(0x0013c0f0, 20)
extern "C" u32 func_0013c0f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_001483f4(a0, a1, a2, a3);
    return a0;
}

// DECOMP_FUNC(0x00142928, 20)
extern "C" __attribute__((naked)) void battle_func_00142928() {
    asm volatile(
        "push {r3, lr}\n"
        "mov ip, #1\n"
        "str ip, [sp]\n"
        "bl func_001476d8\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x00153990, 20)
extern "C" __attribute__((naked)) void func_00153990() {
    asm volatile(
        "push {r3, lr}\n"
        "mov ip, #3\n"
        "str ip, [sp]\n"
        "bl func_00155c48\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x001c34cc, 20)
extern "C" u32 script_vm_func_001c34cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_0029c650(0xfu, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0022a4d8, 20)
extern "C" u32 battle_func_0022a4d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00254ff0(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x20cu)) : (t0);
    return t1;
}

// DECOMP_FUNC(0x0022a5f8, 20)
extern "C" u32 battle_func_0022a5f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00254ff0(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? ((t0 + 0x208u)) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002315b4, 20)
extern "C" __attribute__((naked)) void func_002315b4() {
    asm volatile(
        "push {r3, lr}\n"
        "mov ip, #1\n"
        "str ip, [sp]\n"
        "bl camp_func_002c0144\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x0023a390, 20)
extern "C" __attribute__((naked)) void func_0023a390() {
    asm volatile(
        "push {r4, lr}\n"
        "bl func_0023a24c\n"
        "lsrs r1, r0, #0x1f\n"
        "moveq r0, #0\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x0024bd4c, 20)
extern "C" u32 script_vm_func_0024bd4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0b94(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x1f800u);
    u32 t2 = (t1 + 0x72u);
    return t2;
}

// DECOMP_FUNC(0x0025c7c4, 20)
extern "C" __attribute__((naked)) void battle_func_0025c7c4() {
    asm volatile(
        "push {r3, lr}\n"
        "mov ip, #0\n"
        "str ip, [sp]\n"
        "bl AsdListBox_func_00263408\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x00263720, 20)
extern "C" u32 engine_func_00263720(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002912f4(a0, a1, a2, a3);
    return a0;
}

// DECOMP_FUNC(0x0026e8fc, 20)
extern "C" u32 engine_func_0026e8fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    *reinterpret_cast<u8*>((t0 + 0x31u)) = static_cast<u8>(a1);
    return t0;
}

// DECOMP_FUNC(0x0026fca0, 20)
extern "C" u32 script_vm_func_0026fca0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    *reinterpret_cast<u32*>((t0 + 0x18u)) = static_cast<u32>(a0);
    return t0;
}

// DECOMP_FUNC(0x0027d81c, 20)
extern "C" u32 script_vm_func_0027d81c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    *reinterpret_cast<u8*>((t0 + 0x3u)) = static_cast<u8>(a0);
    return t0;
}

// DECOMP_FUNC(0x0027db24, 20)
extern "C" u32 script_vm_func_0027db24(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    *reinterpret_cast<u16*>((t0 + 0x20u)) = static_cast<u16>(a0);
    return t0;
}

// DECOMP_FUNC(0x00287afc, 20)
extern "C" u32 script_vm_func_00287afc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b6700(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x6u)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002897fc, 20)
extern "C" u32 script_vm_func_002897fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0b94(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x24800u);
    u32 t2 = (t1 + 0x384u);
    return t2;
}

// DECOMP_FUNC(0x00290694, 20)
extern "C" u32 script_vm_func_00290694(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x800u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((t1 + 0x40u)));
    return t2;
}

// DECOMP_FUNC(0x00290a38, 20)
extern "C" u32 camp_func_00290a38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002544e4(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + (a0 << 0x2u))));
    return t1;
}

// DECOMP_FUNC(0x002ae650, 20)
extern "C" u32 shop_func_002ae650(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002b492c(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x8u)))) : (t0);
    return t1;
}

// DECOMP_FUNC(0x002b74a0, 20)
extern "C" u32 ui_func_002b74a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    *reinterpret_cast<u8*>((t0 + 0x31u)) = static_cast<u8>(a1);
    return t0;
}

// DECOMP_FUNC(0x002d8590, 20)
extern "C" u32 ui_func_002d8590(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    *reinterpret_cast<u8*>((t0 + 0x16u)) = static_cast<u8>(a1);
    return t0;
}

// DECOMP_FUNC(0x002ef21c, 20)
extern "C" u32 script_vm_func_002ef21c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_0029117c(0x1eu, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002fdfa4, 20)
extern "C" u32 script_vm_func_002fdfa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    *reinterpret_cast<u32*>((t0 + 0x38u)) = static_cast<u32>(a1);
    return t0;
}

// DECOMP_FUNC(0x00317f20, 20)
extern "C" u32 battle_func_00317f20(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_0028df54(0x0u, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0031c198, 20)
extern "C" u32 func_0031c198(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00126920(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x0031ec9c, 20)
extern "C" u32 func_0031ec9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_00307964(a0, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x0033c2f4, 20)
extern "C" __attribute__((naked)) void script_vm_func_0033c2f4() {
    asm volatile(
        "push {r4, lr}\n"
        "ldrh r0, [r0, #0x46]\n"
        "bl camp_func_002b9364\n"
        "ldrh r0, [r0, #0x2a]\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x0033d618, 20)
extern "C" u32 battle_func_0033d618(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_0033d164(a0, a1, a2, a3);
    return a0;
}

// DECOMP_FUNC(0x00343d80, 20)
extern "C" u32 engine_func_00343d80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    *reinterpret_cast<u8*>((t0 + 0x10u)) = static_cast<u8>(0x1u);
    return t0;
}

// DECOMP_FUNC(0x00357c34, 20)
extern "C" __attribute__((naked)) void func_00357c34() {
    asm volatile(
        "push {r3, lr}\n"
        "mov ip, #1\n"
        "str ip, [sp]\n"
        "bl engine_func_00357c48\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x0035a614, 20)
extern "C" __attribute__((naked)) void func_0035a614() {
    asm volatile(
        "push {r3, lr}\n"
        "mov ip, #0\n"
        "str ip, [sp]\n"
        "bl func_0035a784\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x0035a628, 20)
extern "C" __attribute__((naked)) void engine_func_0035a628() {
    asm volatile(
        "push {r3, lr}\n"
        "mov ip, #0\n"
        "str ip, [sp]\n"
        "bl func_0035ab1c\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x00376b84, 20)
extern "C" u32 func_00376b84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002bdbcc(a0, a1, a2, a3);
    return a0;
}

// DECOMP_FUNC(0x00377624, 20)
extern "C" u32 func_00377624(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0xcu);
    u32 t1 = func_0037b9d4(t0, a1, a2, a3);
    u32 t2 = (t1 - 0xcu);
    return t2;
}

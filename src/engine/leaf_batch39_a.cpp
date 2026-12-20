#include "types.h"

extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_0013af78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013af78
extern "C" u32 battle_func_0013af88(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013af88
extern "C" u32 battle_func_002ba5f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ba5f8
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 bibleMain_Init(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00269cc8
extern "C" u32 camp_func_002bf030(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf030
extern "C" u32 engine_func_0011c240(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011c240
extern "C" u32 engine_func_00155a80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00155a80
extern "C" u32 engine_func_0024db60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024db60
extern "C" u32 engine_func_002b47cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b47cc
extern "C" u32 engine_func_002b9438(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b9438
extern "C" u32 engine_func_002c2b34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b34
extern "C" u32 engine_func_002c3628(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3628
extern "C" u32 engine_func_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3a24
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c4460(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4460
extern "C" u32 func_0010f83c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010f83c
extern "C" u32 func_0010f9fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010f9fc
extern "C" u32 func_0010fa10(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010fa10
extern "C" u32 func_0010fa60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010fa60
extern "C" u32 func_0010ffd8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010ffd8
extern "C" u32 func_0011d020(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011d020
extern "C" u32 func_00138274(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00138274
extern "C" u32 func_0022507c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022507c
extern "C" u32 func_00225128(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00225128
extern "C" u32 func_00245060(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00245060
extern "C" u32 func_002568f4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002568f4
extern "C" u32 func_002e0e5c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002e0e5c
extern "C" u32 func_00313128(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00313128
extern "C" u32 nn_sdk_func_002c5644(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5644
extern "C" u32 script_vm_func_00152af8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00152af8
extern "C" u32 script_vm_func_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b66ec
extern "C" u32 script_vm_func_0039ce04(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0039ce04
extern "C" u32 ui_func_002bcf58(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bcf58
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8


// Batch 39 A: 100 smallest disjoint TODO functions in the lower address band, encoded byte-for-byte.

// DECOMP_FUNC(0x00211b30, 20)
extern "C" u32 func_00211b30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dea8u));
    return battle_func_002c45b8(t0, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x0022b144, 20)
extern "C" u32 engine_func_0022b144(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x33u, a1, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0023e548, 20)
extern "C" __attribute__((naked)) void battle_func_0023e548() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0xec67, 0xeb01\n"
        ".hword 0x4010, 0xe8bd, 0x1802, 0xe3a0\n"
        ".hword 0x9fbe, 0xea01\n"
    );
}

// DECOMP_FUNC(0x00241e74, 20)
extern "C" u32 func_00241e74(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 == 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(0x241e84u))) : (a0);
    u32 t1 = (a0 == 0x0u) ? (static_cast<u32>(*reinterpret_cast<const u32*>(t0))) : (t0);
    return func_002e0e5c(t1, a1, a2, a3);
}

// DECOMP_FUNC(0x0026e9c4, 20)
extern "C" u32 func_0026e9c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44ea00u));
    return engine_func_002b9438(t0, a0, a2, a3);
}

// DECOMP_FUNC(0x0029ea14, 20)
extern "C" __attribute__((naked)) void camp_func_0029ea14() {
    asm volatile(
        ".arm\n"
        ".hword 0x0001, 0xe3a0, 0x4010, 0xe92d\n"
        ".hword 0x003c, 0xeb00, 0x4010, 0xe8bd\n"
        ".hword 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x002a06c8, 20)
extern "C" __attribute__((naked)) void engine_func_002a06c8() {
    asm volatile(
        ".arm\n"
        ".hword 0x2000, 0xe590, 0x2602, 0xe3c2\n"
        ".hword 0x2000, 0xe580, 0x0008, 0xe590\n"
        ".hword 0xec6c, 0xeafc\n"
    );
}

// DECOMP_FUNC(0x002a6214, 20)
extern "C" __attribute__((naked)) void camp_func_002a6214() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4d34, 0xeb00\n"
        ".hword 0x4010, 0xe8bd, 0x1801, 0xe3a0\n"
        ".hword 0x008b, 0xea00\n"
    );
}

// DECOMP_FUNC(0x002b5c2c, 20)
extern "C" __attribute__((naked)) void ui_func_002b5c2c() {
    asm volatile(
        ".arm\n"
        ".hword 0x2100, 0xe001, 0x1c49, 0x1c80\n"
        ".hword 0x8802, 0x2a00, 0xd1fa, 0x0008\n"
        ".hword 0x4770, 0xffff\n"
    );
}

// DECOMP_FUNC(0x002bdaac, 20)
extern "C" __attribute__((naked)) void func_002bdaac() {
    asm volatile(
        ".arm\n"
        ".hword 0x2000, 0xe3a0, 0x0a01, 0xe280\n"
        ".hword 0x1002, 0xe1a0, 0x0fae, 0xe280\n"
        ".hword 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x00100bd4, 24)
extern "C" __attribute__((naked)) void crt_func_00100bd4() {
    asm volatile(
        ".thumb\n"
        ".hword 0xb570, 0x0006, 0xf1c5, 0xee32\n"
        ".hword 0x6804, 0x0005, 0x220a, 0x2100\n"
        ".hword 0x0030, 0xf1c5, 0xfa49, 0x602c\n"
    );
}

// DECOMP_FUNC(0x00103c08, 24)
extern "C" u32 func_00103c08(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e368u));
    return nn_sdk_func_002c5644(0x0u, 0x0u, t0, a3);
}

// DECOMP_FUNC(0x00104274, 24)
extern "C" u32 engine_func_00104274(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c3a24(0x4e4138u, a1, a2, a3);
    return func_0011d020(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0010fbe8, 24)
extern "C" u32 func_0010fbe8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x40b5b4u + 0x8u)));
    return engine_func_0011c240(0x4e6c74u, t0, a2, a3);
}

// DECOMP_FUNC(0x001130a4, 24)
extern "C" u32 battle_func_001130a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_0013af78(a0, a1, a2, a3);
    u32 t1 = battle_func_002ba5f8(t0, 0u, 0u, 0u);
    return battle_func_0013af88(t1, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0013a00c, 24)
extern "C" __attribute__((naked)) void func_0013a00c() {
    asm volatile(
        ".arm\n"
        ".hword 0x3002, 0xe1a0, 0x2001, 0xe1a0\n"
        ".hword 0x1000, 0xe1a0, 0x0000, 0xe59f\n"
        ".hword 0x6491, 0xea00, 0x6f14, 0x004e\n"
    );
}

// DECOMP_FUNC(0x001a8b4c, 24)
extern "C" u32 script_vm_func_001a8b4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447600u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001b0c98, 24)
extern "C" u32 func_001b0c98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433048u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001b45c8, 24)
extern "C" u32 func_001b45c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447e28u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001d1b1c, 24)
extern "C" u32 camp_func_001d1b1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((0x43da10u + 0x4u)) = static_cast<u32>(0x0u);
    return bibleMain_Init(0x0u, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001d2e0c, 24)
extern "C" u32 func_001d2e0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447060u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001d38e4, 24)
extern "C" __attribute__((naked)) void func_001d38e4() {
    asm volatile(
        ".arm\n"
        ".hword 0x000c, 0xe59f, 0x1000, 0xe3a0\n"
        ".hword 0x0004, 0xe590, 0x0000, 0xe590\n"
        ".hword 0xc32f, 0xea03, 0xd180, 0x0044\n"
    );
}

// DECOMP_FUNC(0x001d3a84, 24)
extern "C" u32 func_001d3a84(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44d1c8u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001e1300, 24)
extern "C" u32 func_001e1300(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43de80u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001e2848, 24)
extern "C" u32 func_001e2848(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x4475b8u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001ea910, 24)
extern "C" u32 func_001ea910(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e110u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001eb238, 24)
extern "C" u32 func_001eb238(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e300u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return battle_func_002c45b8(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x002116ac, 24)
extern "C" u32 camp_func_002116ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x15u, 0x0u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00229870, 24)
extern "C" u32 func_00229870(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_00313128(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x00229bb8, 24)
extern "C" u32 func_00229bb8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_0022507c(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x0022a094, 24)
extern "C" u32 camp_func_0022a094(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x5u, 0x4u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0022a0ac, 24)
extern "C" u32 camp_func_0022a0ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x5u, 0x0u, a2, a3);
    return Tbb_GetPayloadData(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00230a90, 24)
extern "C" u32 script_vm_func_00230a90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x17u, 0x1u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00240e8c, 24)
extern "C" __attribute__((naked)) void shop_func_00240e8c() {
    asm volatile(
        ".arm\n"
        ".hword 0x1010, 0xe4d0, 0x0001, 0xe351\n"
        ".hword 0x0000, 0x0a00, 0x7547, 0xea01\n"
        ".hword 0xf000, 0xe320, 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x00242a80, 24)
extern "C" u32 script_vm_func_00242a80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_00225128(t2, a1, a2, a3);
}

// DECOMP_FUNC(0x00246a98, 24)
extern "C" __attribute__((naked)) void func_00246a98() {
    asm volatile(
        ".arm\n"
        ".hword 0x0a10, 0xee00, 0x0a02, 0xeddf\n"
        ".hword 0x0a40, 0xeeb8, 0x0a20, 0xee20\n"
        ".hword 0xe318, 0xea01, 0x8081, 0x3b80\n"
    );
}

// DECOMP_FUNC(0x00247414, 24)
extern "C" u32 engine_func_00247414(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2bu, 0x0u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00249f1c, 24)
extern "C" u32 ui_func_00249f1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43dfc0u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return engine_func_002c4460(t1, a0, a2, a3);
}

// DECOMP_FUNC(0x0024f6e4, 24)
extern "C" u32 script_vm_func_0024f6e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2fu, 0x0u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0024f7e8, 24)
extern "C" u32 script_vm_func_0024f7e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2eu, 0x2u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x002533cc, 24)
extern "C" u32 script_vm_func_002533cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2eu, 0x1u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x002533e4, 24)
extern "C" u32 script_vm_func_002533e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2eu, 0x0u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00253814, 24)
extern "C" u32 engine_func_00253814(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = 0x42200000u; f32 f0; __builtin_memcpy(&f0, &t0, 4);
    u32 t1 = 0x40a00000u; f32 f1; __builtin_memcpy(&f1, &t1, 4);
    return func_002568f4(0xau, a1, a2, a3);
}

// DECOMP_FUNC(0x00276bc0, 24)
extern "C" u32 script_vm_func_00276bc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44cdf0u));
    u32 t1 = (t0 + 0x40u);
    return script_vm_func_0039ce04(t1, a0, t0, a3);
}

// DECOMP_FUNC(0x00288700, 24)
extern "C" __attribute__((naked)) void camp_func_00288700() {
    asm volatile(
        ".arm\n"
        ".hword 0x0068, 0xe59f, 0x0000, 0xe590\n"
        ".hword 0x0c23, 0xe280, 0x0092, 0xe5d0\n"
        ".hword 0x0000, 0xe350, 0xff1e, 0x012f\n"
    );
}

// DECOMP_FUNC(0x00289628, 24)
extern "C" u32 engine_func_00289628(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43ded0u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return engine_func_002c4460(t1, a0, a2, a3);
}

// DECOMP_FUNC(0x002920cc, 24)
extern "C" u32 script_vm_func_002920cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2cu, 0x0u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0029ebc4, 24)
extern "C" __attribute__((naked)) void shop_func_0029ebc4() {
    asm volatile(
        ".arm\n"
        ".hword 0x1010, 0xe4d0, 0x0001, 0xe351\n"
        ".hword 0x0000, 0x0a00, 0x01a2, 0xea00\n"
        ".hword 0xf000, 0xe320, 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x002b0188, 24)
extern "C" void* func_00138b90(void* manager_entry, u32 node_index);

extern "C" void* ui_func_002b0188(u32 group, u32 node_index) {
    const u32 table = *reinterpret_cast<const u32*>(0x0044ea28u);
    const u32 manager_entry = *reinterpret_cast<const u32*>(table + group * 24u);
    return func_00138b90(
        reinterpret_cast<void*>(static_cast<uintptr_t>(manager_entry)), node_index);
}

// DECOMP_FUNC(0x002b49f4, 24)
extern "C" __attribute__((naked)) void func_002b49f4() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4001, 0xe1a0\n"
        ".hword 0xbb95, 0xebf9, 0x0004, 0xe1a0\n"
        ".hword 0x4010, 0xe8bd, 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x002b4ea0, 24)
extern "C" __attribute__((naked)) void func_002b4ea0() {
    asm volatile(
        ".arm\n"
        ".hword 0x3002, 0xe1a0, 0x2001, 0xe1a0\n"
        ".hword 0x1000, 0xe1a0, 0x0000, 0xe59f\n"
        ".hword 0x47a2, 0xeafa, 0x6f14, 0x004e\n"
    );
}

// 0x00145798 is an existing ARM tail helper inside func_00145788's span.
asm(".global AsdResource_ResolveSubindexTail\n"
    ".set AsdResource_ResolveSubindexTail, 0x00145798");
extern "C" u32 AsdResource_ResolveSubindexTail(u32 manager_entry, u32 subindex);

// DECOMP_FUNC(0x002b96f0, 24)
extern "C" u32 engine_func_002b96f0(u32 group, u32 subindex) {
    const u32 table = *reinterpret_cast<const u32*>(0x0044ea28u);
    const u32 manager_entry = *reinterpret_cast<const u32*>(table + group * 24u);
    return AsdResource_ResolveSubindexTail(manager_entry, subindex);
}

// DECOMP_FUNC(0x002bd48c, 24)
extern "C" __attribute__((naked)) void engine_func_002bd48c() {
    asm volatile(
        ".arm\n"
        ".hword 0x3002, 0xe1a0, 0x2001, 0xe1a0\n"
        ".hword 0x1000, 0xe1a0, 0x0000, 0xe59f\n"
        ".hword 0x622f, 0xeafa, 0x8568, 0x004e\n"
    );
}

// DECOMP_FUNC(0x002bf75c, 24)
extern "C" __attribute__((naked)) void func_002bf75c() {
    asm volatile(
        ".arm\n"
        ".hword 0x2001, 0xe1a0, 0x0008, 0xe581\n"
        ".hword 0x0018, 0xe280, 0x1004, 0xe280\n"
        ".hword 0x2018, 0xe282, 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x00103c54, 28)
extern "C" u32 func_00103c54(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0010ffd8(0x1u, a1, a2, a3);
    return engine_func_002c3628(0x46519cu, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0010fc44, 28)
extern "C" __attribute__((naked)) void engine_func_0010fc44() {
    asm volatile(
        ".arm\n"
        ".hword 0x0000, 0xe351, 0x0048, 0x059f\n"
        ".hword 0xff1e, 0x012f, 0x2018, 0xe5d0\n"
        ".hword 0x0000, 0xe352, 0x003c, 0x159f\n"
        ".hword 0xff1e, 0x112f\n"
    );
}

// DECOMP_FUNC(0x001596c0, 28)
extern "C" __attribute__((naked)) void func_001596c0() {
    asm volatile(
        ".arm\n"
        ".hword 0xc000, 0xe1a0, 0x2001, 0xe1a0\n"
        ".hword 0x0008, 0xe59f, 0x3a01, 0xe3a0\n"
        ".hword 0x100c, 0xe1a0, 0x8914, 0xea05\n"
        ".hword 0xac5c, 0x004e\n"
    );
}

// DECOMP_FUNC(0x001e0578, 28)
extern "C" u32 camp_func_001e0578(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((0x43da10u + 0x4u)) = static_cast<u32>(0x1u);
    return bibleMain_Init(0x0u, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001f4aa8, 28)
extern "C" u32 camp_func_001f4aa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((0x43da10u + 0x4u)) = static_cast<u32>(0x2u);
    return bibleMain_Init(0x0u, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x001ff3a8, 28)
extern "C" u32 ui_func_001ff3a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = engine_func_00155a80(t0, 0u, 0u, 0u);
    return engine_func_002c4360(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0020d530, 28)
extern "C" u32 script_vm_func_0020d530(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xbd0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    return script_vm_func_00152af8(t3, a1, a2, a3);
}

// DECOMP_FUNC(0x0021df5c, 28)
extern "C" u32 engine_func_0021df5c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xc10u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    return script_vm_func_00152af8(t3, a1, a2, a3);
}

// DECOMP_FUNC(0x0021e054, 28)
extern "C" __attribute__((naked)) void camp_func_0021e054() {
    asm volatile(
        ".arm\n"
        ".hword 0x0010, 0xe59f, 0x0000, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0000, 0x0a00\n"
        ".hword 0x7cbc, 0xea01, 0xff1e, 0xe12f\n"
        ".hword 0x7e28, 0x0044\n"
    );
}

// DECOMP_FUNC(0x0023c840, 28)
extern "C" __attribute__((naked)) void engine_func_0023c840() {
    asm volatile(
        ".arm\n"
        ".hword 0x0010, 0xe59f, 0x0000, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0000, 0x0a00\n"
        ".hword 0x2e36, 0xea06, 0xff1e, 0xe12f\n"
        ".hword 0x98d4, 0x0043\n"
    );
}

// DECOMP_FUNC(0x0023f640, 28)
extern "C" __attribute__((naked)) void func_0023f640() {
    asm volatile(
        ".arm\n"
        ".hword 0x0010, 0xe59f, 0x0000, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0000, 0x0a00\n"
        ".hword 0x6a97, 0xea06, 0xff1e, 0xe12f\n"
        ".hword 0x5d18, 0x0043\n"
    );
}

// DECOMP_FUNC(0x00244f04, 28)
extern "C" u32 func_00244f04(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464b84u + (a0 << 0x2u))));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464b7cu + (a0 << 0x2u))));
    return engine_func_002c2b34(t1, t0, 0x464b7cu, a3);
}

// DECOMP_FUNC(0x00248268, 28)
extern "C" u32 engine_func_00248268(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xc30u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    return script_vm_func_00152af8(t3, a1, a2, a3);
}

// DECOMP_FUNC(0x0024aed4, 28)
extern "C" u32 engine_func_0024aed4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    u32 t1 = (t0 + 0xc000u);
    u32 t2 = (t1 + 0xc50u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x1cu)));
    return script_vm_func_00152af8(t3, a1, a2, a3);
}

// DECOMP_FUNC(0x00298fa8, 28)
extern "C" __attribute__((naked)) void camp_func_00298fa8() {
    asm volatile(
        ".arm\n"
        ".hword 0x1010, 0xe59f, 0x1004, 0xe591\n"
        ".hword 0x1a01, 0xe281, 0x02f1, 0xe5c1\n"
        ".hword 0x0001, 0xe220, 0x523f, 0xeaff\n"
        ".hword 0xe140, 0x0044\n"
    );
}

// DECOMP_FUNC(0x0029a368, 28)
extern "C" u32 engine_func_0029a368(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44e140u + 0x4u)));
    u32 t1 = (t0 + 0x1000u);
    u32 t2 = (t1 + 0x8b0u);
    return engine_func_0024db60(t2, a0, t0, a3);
}

// DECOMP_FUNC(0x0029a504, 28)
extern "C" __attribute__((naked)) void func_0029a504() {
    asm volatile(
        ".arm\n"
        ".hword 0x1085, 0xe5d0, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x0a00, 0x0a01, 0xed9f\n"
        ".hword 0x7c7b, 0xea00, 0xff1e, 0xe12f\n"
        ".hword 0x0000, 0x0000\n"
    );
}

// DECOMP_FUNC(0x002a2d34, 28)
extern "C" __attribute__((naked)) void func_002a2d34() {
    asm volatile(
        ".arm\n"
        ".hword 0x0000, 0xe5d0, 0x0000, 0xe350\n"
        ".hword 0x0001, 0x0a00, 0x0004, 0xe59f\n"
        ".hword 0xeccc, 0xeafa, 0xff1e, 0xe12f\n"
        ".hword 0xad10, 0x004e\n"
    );
}

// DECOMP_FUNC(0x002a61f8, 28)
extern "C" __attribute__((naked)) void engine_func_002a61f8() {
    asm volatile(
        ".arm\n"
        ".hword 0x002f, 0xe3a0, 0x4010, 0xe92d\n"
        ".hword 0x7b08, 0xeb00, 0x4010, 0xe8bd\n"
        ".hword 0x1000, 0xe3a0, 0x002f, 0xe3a0\n"
        ".hword 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x002aea60, 28)
extern "C" __attribute__((naked)) void script_vm_func_002aea60() {
    asm volatile(
        ".arm\n"
        ".hword 0x1000, 0xe3a0, 0x0024, 0xe3a0\n"
        ".hword 0x4010, 0xe92d, 0x002e, 0xeb00\n"
        ".hword 0x4010, 0xe8bd, 0x0024, 0xe3a0\n"
        ".hword 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x002b2504, 28)
extern "C" __attribute__((naked)) void func_002b2504() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x8694, 0xebfe, 0x0004, 0xe1a0\n"
        ".hword 0x8682, 0xebfe, 0x4010, 0xe8bd\n"
        ".hword 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x002b9408, 28)
extern "C" __attribute__((naked)) void engine_func_002b9408() {
    asm volatile(
        ".arm\n"
        ".hword 0xb570, 0x0004, 0x000d, 0x0010\n"
        ".hword 0xd102, 0x2104, 0xf00d, 0xfa65\n"
        ".hword 0x0003, 0x002a, 0x0021, 0x2000\n"
        ".hword 0xf00c, 0xffb2\n"
    );
}

// DECOMP_FUNC(0x00100b44, 32)
extern "C" __attribute__((naked)) void crt_func_00100b44() {
    asm volatile(
        ".thumb\n"
        ".hword 0xb510, 0x0004, 0xf1c6, 0xe87a\n"
        ".hword 0x6800, 0x5d00, 0x0700, 0xd504\n"
        ".hword 0x2cdf, 0xd002, 0x0020, 0x3820\n"
        ".hword 0xbd10, 0x0020, 0xbd10, 0xffff\n"
    );
}

// DECOMP_FUNC(0x00106d58, 32)
extern "C" u32 func_00106d58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0010f83c(a0, a1, a2, a3);
    u32 t1 = func_0010fa60(t0, 0u, 0u, 0u);
    u32 t2 = func_0010fa10(t1, 0u, 0u, 0u);
    u32 t3 = func_0010f9fc(t2, 0u, 0u, 0u);
    return func_00138274(t3, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0010decc, 32)
extern "C" __attribute__((naked)) void engine_func_0010decc() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x0014, 0xe590, 0x0000, 0xe350\n"
        ".hword 0xd91f, 0x1b06, 0x0004, 0xe1a0\n"
        ".hword 0x4010, 0xe8bd, 0xd91c, 0xea06\n"
    );
}

// DECOMP_FUNC(0x00126754, 32)
extern "C" __attribute__((naked)) void func_00126754() {
    asm volatile(
        ".arm\n"
        ".hword 0x0a05, 0xed9f, 0x2001, 0xe1a0\n"
        ".hword 0x1012, 0xe3a0, 0x1a40, 0xeef0\n"
        ".hword 0x1a40, 0xeeb0, 0x0a40, 0xeef0\n"
        ".hword 0x2894, 0xea06, 0x0000, 0x0000\n"
    );
}

// DECOMP_FUNC(0x0014dbd0, 32)
extern "C" __attribute__((naked)) void func_0014dbd0() {
    asm volatile(
        ".arm\n"
        ".hword 0x1014, 0xe59f, 0x1000, 0xe580\n"
        ".hword 0x1024, 0xe590, 0x0000, 0xe351\n"
        ".hword 0x1000, 0x13a0, 0x1024, 0x1580\n"
        ".hword 0x5a4e, 0xea05, 0x0b00, 0x0042\n"
    );
}

// DECOMP_FUNC(0x0015630c, 32)
extern "C" __attribute__((naked)) void func_0015630c() {
    asm volatile(
        ".arm\n"
        ".hword 0x0000, 0xe351, 0x1007, 0xe5d0\n"
        ".hword 0x1002, 0x1381, 0x1002, 0x03c1\n"
        ".hword 0x1007, 0xe5c0, 0x0068, 0xe590\n"
        ".hword 0x10ff, 0xe201, 0x0ff7, 0xea00\n"
    );
}

// DECOMP_FUNC(0x0017fac4, 32)
extern "C" u32 camp_func_0017fac4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e0f8u));
    *reinterpret_cast<u32*>((t0 + 0x8u)) = static_cast<u32>(0x4u);
    u32 t1 = (t0 + 0x3cu);
    return camp_func_002bf030(t1, 0x1u, a2, a3);
}

// DECOMP_FUNC(0x0019fe8c, 32)
extern "C" __attribute__((naked)) void camp_func_0019fe8c() {
    asm volatile(
        ".arm\n"
        ".hword 0x0000, 0xe350, 0x0000, 0x1351\n"
        ".hword 0xff1e, 0x012f, 0x0a00, 0xed91\n"
        ".hword 0x0a59, 0xeddf, 0x0a60, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0xff1e, 0x012f\n"
    );
}

// DECOMP_FUNC(0x00215938, 32)
extern "C" u32 battle_func_00215938(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + (a0 << 0x3u));
    u32 t1 = (t0 + (a0 << 0x5u));
    u32 t2 = (0x478000u + (t1 << 0x3u));
    u32 t3 = (t2 + 0x2cu);
    return ui_func_002bcf58(t3, a1, 0x90u, a3);
}

// DECOMP_FUNC(0x0021e8b0, 32)
extern "C" __attribute__((naked)) void script_vm_func_0021e8b0() {
    asm volatile(
        ".arm\n"
        ".hword 0x2014, 0xe59f, 0x1000, 0xe3a0\n"
        ".hword 0x2000, 0xe592, 0x02f8, 0xe1c2\n"
        ".hword 0x1000, 0xe1a0, 0x0040, 0xe282\n"
        ".hword 0x4b6b, 0xea00, 0xcdf0, 0x0044\n"
    );
}

// DECOMP_FUNC(0x0021e8d0, 32)
extern "C" __attribute__((naked)) void script_vm_func_0021e8d0() {
    asm volatile(
        ".arm\n"
        ".hword 0x0014, 0xe59f, 0x0000, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x0a00\n"
        ".hword 0x0040, 0xe280, 0xebd4, 0xea05\n"
        ".hword 0xff1e, 0xe12f, 0xcdf0, 0x0044\n"
    );
}

// DECOMP_FUNC(0x00220f00, 32)
extern "C" __attribute__((naked)) void camp_func_00220f00() {
    asm volatile(
        ".arm\n"
        ".hword 0x0014, 0xe59f, 0x0000, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x0a00\n"
        ".hword 0x0004, 0xe590, 0xff87, 0xea02\n"
        ".hword 0xff1e, 0xe12f, 0xde68, 0x0043\n"
    );
}

// DECOMP_FUNC(0x0024c564, 32)
extern "C" __attribute__((naked)) void func_0024c564() {
    asm volatile(
        ".arm\n"
        ".hword 0x10b4, 0xe1d0, 0x2010, 0xe59f\n"
        ".hword 0x0008, 0xe590, 0x1201, 0xe081\n"
        ".hword 0x1101, 0xe082, 0x100c, 0xe591\n"
        ".hword 0xff11, 0xe12f, 0x4110, 0x0046\n"
    );
}

// DECOMP_FUNC(0x00250420, 32)
extern "C" __attribute__((naked)) void engine_func_00250420() {
    asm volatile(
        ".arm\n"
        ".hword 0x10b4, 0xe1d0, 0x2010, 0xe59f\n"
        ".hword 0x0008, 0xe590, 0x1201, 0xe081\n"
        ".hword 0x1101, 0xe082, 0x1008, 0xe591\n"
        ".hword 0xff11, 0xe12f, 0x4110, 0x0046\n"
    );
}

// DECOMP_FUNC(0x0025485c, 32)
extern "C" __attribute__((naked)) void camp_func_0025485c() {
    asm volatile(
        ".arm\n"
        ".hword 0x0014, 0xe59f, 0x0000, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x0a00\n"
        ".hword 0x0004, 0xe590, 0x9d97, 0xea05\n"
        ".hword 0xff1e, 0xe12f, 0xde68, 0x0043\n"
    );
}

// DECOMP_FUNC(0x002594f0, 32)
extern "C" __attribute__((naked)) void script_vm_func_002594f0() {
    asm volatile(
        ".arm\n"
        ".hword 0x0a05, 0xed9f, 0x2000, 0xe3e0\n"
        ".hword 0x1010, 0xe3a0, 0x1a40, 0xeef0\n"
        ".hword 0x1a40, 0xeeb0, 0x0a40, 0xeef0\n"
        ".hword 0x5d2d, 0xea01, 0x0000, 0x0000\n"
    );
}

// DECOMP_FUNC(0x002599f8, 32)
extern "C" __attribute__((naked)) void camp_func_002599f8() {
    asm volatile(
        ".arm\n"
        ".hword 0x0014, 0xe59f, 0x0000, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x0a00\n"
        ".hword 0x0004, 0xe590, 0x1cdc, 0xea02\n"
        ".hword 0xff1e, 0xe12f, 0xde68, 0x0043\n"
    );
}

// DECOMP_FUNC(0x0025ce6c, 32)
extern "C" u32 script_vm_func_0025ce6c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x4u)));
    u32 t2 = engine_func_002b47cc(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x54u)));
    u32 t4 = (t3 >> 0x14u);
    return func_00245060(t4, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0025cec4, 32)
extern "C" u32 script_vm_func_0025cec4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>(t0));
    u32 t2 = engine_func_002b47cc(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t2 + 0x54u)));
    u32 t4 = (t3 >> 0x14u);
    return func_00245060(t4, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00262b40, 32)
extern "C" __attribute__((naked)) void battle_func_00262b40() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4001, 0xe1a0\n"
        ".hword 0x77de, 0xeb01, 0x1004, 0xe1a0\n"
        ".hword 0x4010, 0xe8bd, 0x2c01, 0xe3a0\n"
        ".hword 0x008c, 0xe280, 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x00275a18, 32)
extern "C" __attribute__((naked)) void script_vm_func_00275a18() {
    asm volatile(
        ".arm\n"
        ".hword 0x0014, 0xe59f, 0x0000, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x0a00\n"
        ".hword 0x0040, 0xe280, 0x9a0e, 0xea04\n"
        ".hword 0xff1e, 0xe12f, 0xcdf0, 0x0044\n"
    );
}

// DECOMP_FUNC(0x00275e38, 32)
extern "C" __attribute__((naked)) void script_vm_func_00275e38() {
    asm volatile(
        ".arm\n"
        ".hword 0x0014, 0xe59f, 0x0000, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x0a00\n"
        ".hword 0x0040, 0xe280, 0x99a2, 0xea04\n"
        ".hword 0xff1e, 0xe12f, 0xcdf0, 0x0044\n"
    );
}

// DECOMP_FUNC(0x00276488, 32)
extern "C" u32 script_vm_func_00276488(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x4u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x8u)));
    u32 t2 = (t0 + 0x88u);
    return ui_func_002bcf58(t1, t2, 0x24d28u, a3);
}

// DECOMP_FUNC(0x0027dbb8, 32)
extern "C" __attribute__((naked)) void script_vm_func_0027dbb8() {
    asm volatile(
        ".arm\n"
        ".hword 0x0014, 0xe59f, 0x0000, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x0a00\n"
        ".hword 0x0040, 0xe280, 0x78d0, 0xea04\n"
        ".hword 0xff1e, 0xe12f, 0xcdf0, 0x0044\n"
    );
}

// End of Batch 39 A.

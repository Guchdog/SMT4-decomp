#include "types.h"

extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_002ad4f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ad4f0
extern "C" u32 battle_func_002c45b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c45b8
extern "C" u32 camp_func_0029f10c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029f10c
extern "C" u32 camp_func_002bdac0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdac0
extern "C" u32 camp_func_002bf030(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf030
extern "C" u32 engine_func_001e3408(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001e3408
extern "C" u32 engine_func_00253538(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00253538
extern "C" u32 engine_func_002b777c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b777c
extern "C" u32 engine_func_002bac34(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bac34
extern "C" u32 engine_func_002bf774(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf774
extern "C" u32 engine_func_002c2cf0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2cf0
extern "C" u32 engine_func_002c31bc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c31bc
extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 engine_func_002c583c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c583c
extern "C" u32 func_0011ce24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0011ce24
extern "C" u32 func_0012395c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0012395c
extern "C" u32 func_00147c0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00147c0c
extern "C" u32 func_0020d4cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0020d4cc
extern "C" u32 func_00259454(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00259454
extern "C" u32 func_002892a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002892a0
extern "C" u32 func_002c36fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c36fc
extern "C" u32 func_002c4320(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4320
extern "C" u32 script_vm_func_0027e9e4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027e9e4
extern "C" u32 script_vm_func_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf9e8
extern "C" u32 script_vm_func_002c5e2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5e2c
extern "C" u32 ui_func_00294180(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00294180
extern "C" u32 ui_func_00297920(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00297920


// Batch 39 B: next 100 smallest disjoint TODO functions in the lower address band, encoded byte-for-byte.

// DECOMP_FUNC(0x0028ef08, 32)
extern "C" __attribute__((naked)) void func_0028ef08() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x0030, 0xe590, 0x0000, 0xe350\n"
        ".hword 0xfffa, 0x1bff, 0x0004, 0xe1a0\n"
        ".hword 0x4010, 0xe8bd, 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x002bd46c, 32)
extern "C" __attribute__((naked)) void engine_func_002bd46c() {
    asm volatile(
        ".arm\n"
        ".hword 0x0a05, 0xeddf, 0x0ae0, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0x0a40, 0xaef0\n"
        ".hword 0x0a07, 0xedc0, 0x0068, 0xe590\n"
        ".hword 0x49f0, 0xeafa, 0x0000, 0x0000\n"
    );
}

// DECOMP_FUNC(0x0013b210, 36)
extern "C" __attribute__((naked)) void func_0013b210() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x0127, 0xeb06\n"
        ".hword 0x0088, 0xeb06, 0x344b, 0xeb00\n"
        ".hword 0x100f, 0xe1a0, 0x2fa0, 0xe1b0\n"
        ".hword 0x18b1, 0x1b06, 0x4010, 0xe8bd\n"
        ".hword 0x0104, 0xea06\n"
    );
}

// DECOMP_FUNC(0x001441dc, 36)
extern "C" __attribute__((naked)) void ui_func_001441dc() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x002c, 0xe280, 0xfe44, 0xeb05\n"
        ".hword 0x106c, 0xe284, 0x0038, 0xe284\n"
        ".hword 0x4010, 0xe8bd, 0x2020, 0xe3a0\n"
        ".hword 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x002359e4, 36)
extern "C" __attribute__((naked)) void func_002359e4() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x7fc2, 0xebfc\n"
        ".hword 0xb6db, 0x806d, 0x1000, 0xe3a0\n"
        ".hword 0x0000, 0xe3a0, 0xff1e, 0xe12f\n"
        ".hword 0x0fc0, 0xe1e0, 0x1000, 0xe1a0\n"
        ".hword 0xff1e, 0xe12f\n"
    );
}

// DECOMP_FUNC(0x0024a9d4, 36)
extern "C" __attribute__((naked)) void func_0024a9d4() {
    asm volatile(
        ".arm\n"
        ".hword 0x2001, 0xe1a0, 0x1014, 0xe59f\n"
        ".hword 0x1100, 0xe791, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x0a00, 0x0000, 0xe3a0\n"
        ".hword 0x0e99, 0xea03, 0xff1e, 0xe12f\n"
        ".hword 0xa7d4, 0x004e\n"
    );
}

// DECOMP_FUNC(0x002594cc, 36)
extern "C" u32 camp_func_002594cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((0x43e2a8u + 0x1u)) = static_cast<u8>(0x0u);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x14u)));
    u32 t1 = (a0 | t0);
    *reinterpret_cast<u32*>((0x43e2a8u + 0x14u)) = static_cast<u32>(t1);
    return func_002c4320(0x0u, 0x43e2a8u, t0, a3);
}

// DECOMP_FUNC(0x002597f4, 36)
extern "C" __attribute__((naked)) void camp_func_002597f4() {
    asm volatile(
        ".arm\n"
        ".hword 0x0018, 0xe59f, 0x1000, 0xe590\n"
        ".hword 0x0000, 0xe3a0, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x0a00, 0x0004, 0xe591\n"
        ".hword 0x89a2, 0xea05, 0xff1e, 0xe12f\n"
        ".hword 0xde68, 0x0043\n"
    );
}

// DECOMP_FUNC(0x0026b7ec, 36)
extern "C" u32 ui_func_0026b7ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>(0x43e2a8u) = static_cast<u8>(0x0u);
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x43e2a8u + 0x10u)));
    u32 t1 = (a0 | t0);
    *reinterpret_cast<u32*>((0x43e2a8u + 0x10u)) = static_cast<u32>(t1);
    return func_002c36fc(0x0u, 0x43e2a8u, t0, a3);
}

// DECOMP_FUNC(0x0026c9e8, 36)
extern "C" u32 script_vm_func_0026c9e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e0f8u));
    *reinterpret_cast<u8*>((t0 + 0x12u)) = static_cast<u8>(a0);
    *reinterpret_cast<u32*>((t0 + 0x8u)) = static_cast<u32>(0x1u);
    u32 t1 = (t0 + 0x3cu);
    return camp_func_002bf030(t1, 0x0u, t0, a3);
}

// DECOMP_FUNC(0x002766cc, 36)
extern "C" __attribute__((naked)) void script_vm_func_002766cc() {
    asm volatile(
        ".arm\n"
        ".hword 0x2018, 0xe59f, 0x2000, 0xe592\n"
        ".hword 0x0000, 0xe352, 0x0002, 0x0a00\n"
        ".hword 0x1000, 0xe1a0, 0x0040, 0xe282\n"
        ".hword 0x95fd, 0xea04, 0xff1e, 0xe12f\n"
        ".hword 0xcdf0, 0x0044\n"
    );
}

// DECOMP_FUNC(0x002ac408, 36)
extern "C" __attribute__((naked)) void func_002ac408() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x0028, 0xeb00, 0x0000, 0xe594\n"
        ".hword 0x1003, 0xe3a0, 0x8ee5, 0xebfa\n"
        ".hword 0x0004, 0xe1a0, 0x4010, 0xe8bd\n"
        ".hword 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x002bb624, 36)
extern "C" __attribute__((naked)) void func_002bb624() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x0022, 0xeb00\n"
        ".hword 0xff83, 0xebff, 0xff0d, 0xebf9\n"
        ".hword 0x100f, 0xe1a0, 0x2fa0, 0xe1b0\n"
        ".hword 0x17ac, 0x1b00, 0x4010, 0xe8bd\n"
        ".hword 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x00105438, 40)
extern "C" u32 engine_func_00105438(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>((0x464af0u + 0x7cu)) = static_cast<u32>(a0);
    u32 t0 = engine_func_002c31bc(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x464af0u + 0x7cu)));
    u32 t2 = (0x464af0u + 0x7cu);
    return engine_func_002c2cf0(t2, t0, t1, 0u);
}

// DECOMP_FUNC(0x001058ec, 40)
extern "C" u32 engine_func_001058ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c4b30(0x4d92f0u, 0x200u, a2, a3);
    return engine_func_002c4b30(0x4d94f0u, 0x200u, 0u, 0u);
}

// DECOMP_FUNC(0x00129af4, 40)
extern "C" __attribute__((naked)) void func_00129af4() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x0e78, 0xeb06\n"
        ".hword 0x0000, 0xe350, 0x0010, 0x059f\n"
        ".hword 0x0002, 0x0a00, 0x0e78, 0xeb06\n"
        ".hword 0x4010, 0xe8bd, 0x784c, 0xea00\n"
        ".hword 0x8010, 0xe8bd, 0x2bf8, 0x0020\n"
    );
}

// DECOMP_FUNC(0x00136fa4, 40)
extern "C" __attribute__((naked)) void battle_func_00136fa4() {
    asm volatile(
        ".arm\n"
        ".hword 0x101c, 0xe59f, 0x2b07, 0xe3a0\n"
        ".hword 0x1000, 0xe591, 0x2000, 0xe580\n"
        ".hword 0x0770, 0xe591, 0x0a02, 0xe3c0\n"
        ".hword 0x0a11, 0xe380, 0x0770, 0xe581\n"
        ".hword 0x2ccb, 0xea00, 0x55c0, 0x0046\n"
    );
}

// DECOMP_FUNC(0x0013adac, 40)
extern "C" __attribute__((naked)) void func_0013adac() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0xc9ca, 0xeb05\n"
        ".hword 0x0000, 0xe350, 0x0010, 0x059f\n"
        ".hword 0x0002, 0x0a00, 0xc9ca, 0xeb05\n"
        ".hword 0x4010, 0xe8bd, 0x33a8, 0xea00\n"
        ".hword 0x8010, 0xe8bd, 0x2bf8, 0x0020\n"
    );
}

// DECOMP_FUNC(0x0014bd7c, 40)
extern "C" __attribute__((naked)) void engine_func_0014bd7c() {
    asm volatile(
        ".arm\n"
        ".hword 0x4070, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x4001, 0xe1a0, 0x000c, 0xe280\n"
        ".hword 0x10e4, 0xe281, 0xae79, 0xeb05\n"
        ".hword 0x1004, 0xe1a0, 0x0005, 0xe1a0\n"
        ".hword 0x4070, 0xe8bd, 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x001a9920, 40)
extern "C" __attribute__((naked)) void engine_func_001a9920() {
    asm volatile(
        ".arm\n"
        ".hword 0x0000, 0xe3a0, 0x4010, 0xe92d\n"
        ".hword 0x6fc3, 0xeb04, 0x0010, 0xe59f\n"
        ".hword 0x1000, 0xe3a0, 0x0004, 0xe590\n"
        ".hword 0x0000, 0xe590, 0x4010, 0xe8bd\n"
        ".hword 0x6b1c, 0xea04, 0xdb88, 0x0044\n"
    );
}

// DECOMP_FUNC(0x001d3c7c, 40)
extern "C" u32 engine_func_001d3c7c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c583c(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x44e050u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(t1));
    return battle_func_002c45b8(t2, 0x0u, 0u, 0u);
}

// DECOMP_FUNC(0x001e0550, 40)
extern "C" u32 engine_func_001e0550(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c583c(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43da10u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(t1));
    return battle_func_002c45b8(t2, 0x0u, 0u, 0u);
}

// DECOMP_FUNC(0x001eb788, 40)
extern "C" __attribute__((naked)) void func_001eb788() {
    asm volatile(
        ".arm\n"
        ".hword 0x0000, 0xe350, 0x0000, 0x1351\n"
        ".hword 0xff1e, 0x012f, 0x0000, 0xe352\n"
        ".hword 0xff1e, 0x012f, 0x0a00, 0xed92\n"
        ".hword 0x0af5, 0xeddf, 0x0a60, 0xeeb4\n"
        ".hword 0xfa10, 0xeef1, 0xff1e, 0x012f\n"
    );
}

// DECOMP_FUNC(0x001fb224, 40)
extern "C" u32 script_vm_func_001fb224(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447e88u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x194u)));
    u32 t2 = ui_func_00297920(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447e88u));
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x194u)));
    return ui_func_00294180(t4, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0020730c, 40)
extern "C" __attribute__((naked)) void ui_func_0020730c() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x00b4, 0xe590, 0x0000, 0xe350\n"
        ".hword 0xe5d2, 0x1b02, 0x0018, 0xe594\n"
        ".hword 0xac74, 0xeb02, 0x0004, 0xe1a0\n"
        ".hword 0x4010, 0xe8bd, 0xf40a, 0xea02\n"
    );
}

// DECOMP_FUNC(0x0020e984, 40)
extern "C" __attribute__((naked)) void camp_func_0020e984() {
    asm volatile(
        ".arm\n"
        ".hword 0x001c, 0xe59f, 0x0004, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0008, 0x1590\n"
        ".hword 0x0000, 0x1350, 0x0001, 0x03a0\n"
        ".hword 0x0000, 0x0a00, 0xa8b3, 0xea06\n"
        ".hword 0xff1e, 0xe12f, 0xcfd0, 0x0044\n"
    );
}

// DECOMP_FUNC(0x0020ec0c, 40)
extern "C" __attribute__((naked)) void ui_func_0020ec0c() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0xc7ac, 0xeb02\n"
        ".hword 0x0014, 0xe59f, 0x0000, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0001, 0x0a00\n"
        ".hword 0x4010, 0xe8bd, 0x9b31, 0xea04\n"
        ".hword 0x8010, 0xe8bd, 0x4260, 0x0043\n"
    );
}

// DECOMP_FUNC(0x002197ac, 40)
extern "C" __attribute__((naked)) void func_002197ac() {
    asm volatile(
        ".arm\n"
        ".hword 0x0a02, 0xed80, 0x004c, 0xe590\n"
        ".hword 0x0000, 0xe1a0, 0x10b0, 0xe1d0\n"
        ".hword 0x200c, 0xe59f, 0x1101, 0xe081\n"
        ".hword 0x1101, 0xe082, 0x1004, 0xe591\n"
        ".hword 0xff11, 0xe12f, 0x3590, 0x0047\n"
    );
}

// DECOMP_FUNC(0x00239c50, 40)
extern "C" __attribute__((naked)) void nn_sdk_func_00239c50() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x0004, 0xe590, 0x0000, 0xe350\n"
        ".hword 0x000c, 0x059f, 0x100f, 0x01a0\n"
        ".hword 0x0828, 0x0b02, 0x0004, 0xe594\n"
        ".hword 0x8010, 0xe8bd, 0x46da, 0xe0a0\n"
    );
}

// DECOMP_FUNC(0x00239f84, 40)
extern "C" __attribute__((naked)) void nn_sdk_func_00239f84() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x0004, 0xe590, 0x0000, 0xe350\n"
        ".hword 0x000c, 0x059f, 0x100f, 0x01a0\n"
        ".hword 0x075b, 0x0b02, 0x0004, 0xe594\n"
        ".hword 0x8010, 0xe8bd, 0x46da, 0xe0a0\n"
    );
}

// DECOMP_FUNC(0x002766f0, 40)
extern "C" __attribute__((naked)) void script_vm_func_002766f0() {
    asm volatile(
        ".arm\n"
        ".hword 0xc001, 0xe1a0, 0x1002, 0xe1a0\n"
        ".hword 0x2014, 0xe59f, 0x3000, 0xe592\n"
        ".hword 0x200c, 0xe283, 0x1014, 0xe583\n"
        ".hword 0x1001, 0xe882, 0x0040, 0xe283\n"
        ".hword 0x9820, 0xea04, 0xcdf0, 0x0044\n"
    );
}

// DECOMP_FUNC(0x0027d334, 40)
extern "C" u32 script_vm_func_0027d334(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a0));
    u32 t1 = static_cast<u32>(static_cast<s16>(a1));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447e58u));
    u32 t3 = (t2 + 0xe00u);
    *reinterpret_cast<u16*>((t3 + 0x42u)) = static_cast<u16>(t0);
    *reinterpret_cast<u16*>((t3 + 0x44u)) = static_cast<u16>(t1);
    return engine_func_001e3408(t0, t1, 0x0u, a3);
}

// DECOMP_FUNC(0x002a06a0, 40)
extern "C" __attribute__((naked)) void engine_func_002a06a0() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x0001, 0xe1a0, 0x1002, 0xe1a0\n"
        ".hword 0x2007, 0xe3a0, 0xede5, 0xebfe\n"
        ".hword 0x0028, 0xe584, 0x4010, 0xe8bd\n"
        ".hword 0x1001, 0xe3a0, 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x0010ffac, 44)
extern "C" u32 func_0010ffac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0012395c(0x4d45ecu, a0, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4d45ecu + 0x8u)));
    return func_0011ce24(t1, a0, 0u, 0u);
}

// DECOMP_FUNC(0x001466bc, 44)
extern "C" __attribute__((naked)) void func_001466bc() {
    asm volatile(
        ".arm\n"
        ".hword 0x0000, 0xe1a0, 0x0058, 0xe59f\n"
        ".hword 0x1004, 0xe590, 0x0000, 0xe351\n"
        ".hword 0x1001, 0xc241, 0x1004, 0xc580\n"
        ".hword 0x0000, 0xe351, 0xff1e, 0x112f\n"
        ".hword 0x1000, 0xe5d0, 0x0000, 0xe351\n"
        ".hword 0xff1e, 0x012f\n"
    );
}

// DECOMP_FUNC(0x0015a3f4, 44)
extern "C" __attribute__((naked)) void func_0015a3f4() {
    asm volatile(
        ".arm\n"
        ".hword 0x4070, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x0001, 0xe351, 0x1004, 0xe5c0\n"
        ".hword 0x0068, 0x0595, 0x4001, 0xe1a0\n"
        ".hword 0xffc3, 0x0bff, 0x0068, 0xe595\n"
        ".hword 0x1004, 0xe1a0, 0x4070, 0xe8bd\n"
        ".hword 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x0015c6bc, 44)
extern "C" u32 func_0015c6bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x4u);
    u32 t1 = (a1 + 0x58u);
    u32 t2 = engine_func_002b777c(t0, t1, a2, a3);
    u32 t3 = (a0 + 0x10u);
    u32 t4 = (a0 + 0x14u);
    u32 t5 = (a1 + 0x58u);
    return engine_func_002bf774(t3, t4, t5, 0u);
}

// DECOMP_FUNC(0x00207bd4, 44)
extern "C" __attribute__((naked)) void func_00207bd4() {
    asm volatile(
        ".arm\n"
        ".hword 0x1034, 0xe590, 0x0000, 0xe351\n"
        ".hword 0x0005, 0xda00, 0x1038, 0xe590\n"
        ".hword 0x2010, 0xe59f, 0x1081, 0xe081\n"
        ".hword 0x1181, 0xe082, 0x1010, 0xe591\n"
        ".hword 0xff11, 0xe12f, 0xff1e, 0xe12f\n"
        ".hword 0x2718, 0x0047\n"
    );
}

// DECOMP_FUNC(0x00207d58, 44)
extern "C" __attribute__((naked)) void func_00207d58() {
    asm volatile(
        ".arm\n"
        ".hword 0x1034, 0xe590, 0x0000, 0xe351\n"
        ".hword 0x0005, 0xda00, 0x1038, 0xe590\n"
        ".hword 0x2010, 0xe59f, 0x1181, 0xe061\n"
        ".hword 0x1101, 0xe082, 0x1014, 0xe591\n"
        ".hword 0xff11, 0xe12f, 0xff1e, 0xe12f\n"
        ".hword 0x2840, 0x0047\n"
    );
}

// DECOMP_FUNC(0x00219780, 44)
extern "C" __attribute__((naked)) void func_00219780() {
    asm volatile(
        ".arm\n"
        ".hword 0x20b0, 0xe1d0, 0x101c, 0xe59f\n"
        ".hword 0x2102, 0xe082, 0x1102, 0xe081\n"
        ".hword 0x1010, 0xe591, 0x0000, 0xe351\n"
        ".hword 0x0000, 0x03a0, 0x0000, 0x0a00\n"
        ".hword 0xff11, 0xe12f, 0xff1e, 0xe12f\n"
        ".hword 0x3590, 0x0047\n"
    );
}

// DECOMP_FUNC(0x0021a3e0, 44)
extern "C" __attribute__((naked)) void engine_func_0021a3e0() {
    asm volatile(
        ".arm\n"
        ".hword 0x20b4, 0xe1d0, 0x301c, 0xe59f\n"
        ".hword 0x2202, 0xe082, 0x2102, 0xe083\n"
        ".hword 0x202c, 0xe592, 0x0000, 0xe352\n"
        ".hword 0x0001, 0x0a00, 0x0008, 0xe590\n"
        ".hword 0xff12, 0xe12f, 0xff1e, 0xe12f\n"
        ".hword 0x4110, 0x0046\n"
    );
}

// DECOMP_FUNC(0x0021a580, 44)
extern "C" __attribute__((naked)) void func_0021a580() {
    asm volatile(
        ".arm\n"
        ".hword 0x1034, 0xe590, 0x0000, 0xe351\n"
        ".hword 0x0005, 0xda00, 0x1038, 0xe590\n"
        ".hword 0x2010, 0xe59f, 0x1181, 0xe061\n"
        ".hword 0x1101, 0xe082, 0x1014, 0xe591\n"
        ".hword 0xff11, 0xe12f, 0xff1e, 0xe12f\n"
        ".hword 0x2608, 0x0047\n"
    );
}

// DECOMP_FUNC(0x002250e8, 44)
extern "C" __attribute__((naked)) void script_vm_func_002250e8() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0xef96, 0xeb01, 0x4e9f, 0xeb02\n"
        ".hword 0x0010, 0xe59f, 0x2001, 0xe3a0\n"
        ".hword 0x1004, 0xe790, 0x0004, 0xe1a0\n"
        ".hword 0x4010, 0xe8bd, 0xccb2, 0xea01\n"
        ".hword 0x304c, 0x0000\n"
    );
}

// DECOMP_FUNC(0x00239b84, 44)
extern "C" __attribute__((naked)) void func_00239b84() {
    asm volatile(
        ".arm\n"
        ".hword 0x1000, 0xe1b0, 0x0006, 0x0a00\n"
        ".hword 0x0018, 0xe59f, 0x0004, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0002, 0x0a00\n"
        ".hword 0x2000, 0xe590, 0x2004, 0xe592\n"
        ".hword 0xff12, 0xe12f, 0xff1e, 0xe12f\n"
        ".hword 0x2a38, 0x0047\n"
    );
}

// DECOMP_FUNC(0x002473ac, 44)
extern "C" __attribute__((naked)) void ui_func_002473ac() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x0038, 0xe590, 0x0000, 0xe350\n"
        ".hword 0xe5aa, 0x1b01, 0x0040, 0xe594\n"
        ".hword 0x0000, 0xe350, 0x3ff0, 0x1b00\n"
        ".hword 0x0004, 0xe1a0, 0x4010, 0xe8bd\n"
        ".hword 0xf3e1, 0xea01\n"
    );
}

// DECOMP_FUNC(0x0024c584, 44)
extern "C" __attribute__((naked)) void engine_func_0024c584() {
    asm volatile(
        ".arm\n"
        ".hword 0x20b4, 0xe1d0, 0x301c, 0xe59f\n"
        ".hword 0x2202, 0xe082, 0x2102, 0xe083\n"
        ".hword 0x2020, 0xe592, 0x0000, 0xe352\n"
        ".hword 0x0001, 0x0a00, 0x0008, 0xe590\n"
        ".hword 0xff12, 0xe12f, 0xff1e, 0xe12f\n"
        ".hword 0x4110, 0x0046\n"
    );
}

// DECOMP_FUNC(0x0024c5b0, 44)
extern "C" __attribute__((naked)) void engine_func_0024c5b0() {
    asm volatile(
        ".arm\n"
        ".hword 0x10b4, 0xe1d0, 0x201c, 0xe59f\n"
        ".hword 0x1201, 0xe081, 0x1101, 0xe082\n"
        ".hword 0x1028, 0xe591, 0x0000, 0xe351\n"
        ".hword 0x0001, 0x0a00, 0x0008, 0xe590\n"
        ".hword 0xff11, 0xe12f, 0xff1e, 0xe12f\n"
        ".hword 0x4110, 0x0046\n"
    );
}

// DECOMP_FUNC(0x00270770, 44)
extern "C" __attribute__((naked)) void script_vm_func_00270770() {
    asm volatile(
        ".arm\n"
        ".hword 0x3020, 0xe59f, 0x3000, 0xe593\n"
        ".hword 0x0000, 0xe353, 0x0004, 0x0a00\n"
        ".hword 0x2001, 0xe1a0, 0x1070, 0xe6af\n"
        ".hword 0x0a12, 0xe283, 0x0fcd, 0xe280\n"
        ".hword 0x4922, 0xea05, 0xff1e, 0xe12f\n"
        ".hword 0xcdf0, 0x0044\n"
    );
}

// DECOMP_FUNC(0x002764a8, 44)
extern "C" u32 script_vm_func_002764a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a98u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    if (t1 != 0x0u) {
        *reinterpret_cast<u32*>(t0) = static_cast<u32>(0x0u);
        *reinterpret_cast<u32*>((t0 + 0x4u)) = static_cast<u32>(0x0u);
    }
    return func_0020d4cc(t0, t1, a2, a3);
}

// DECOMP_FUNC(0x00295e48, 44)
extern "C" u32 script_vm_func_00295e48(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e128u));
    *reinterpret_cast<u32*>((t0 + 0x8u)) = static_cast<u32>(0x5u);
    *reinterpret_cast<u32*>((t0 + 0x10u)) = static_cast<u32>(0x1eu);
    u32 t1 = (t0 + 0x44u);
    return camp_func_002bdac0(t1, 0x1u, 0x0u, a3);
}

// DECOMP_FUNC(0x002a7b50, 44)
extern "C" __attribute__((naked)) void script_vm_func_002a7b50() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x0000, 0xe590, 0x0000, 0xe350\n"
        ".hword 0x0002, 0x0a00, 0x71fd, 0xeb00\n"
        ".hword 0x0000, 0xe3a0, 0x0000, 0xe584\n"
        ".hword 0x0004, 0xe1a0, 0x4010, 0xe8bd\n"
        ".hword 0x71f8, 0xea00\n"
    );
}

// DECOMP_FUNC(0x002a80b4, 44)
extern "C" __attribute__((naked)) void func_002a80b4() {
    asm volatile(
        ".arm\n"
        ".hword 0x0024, 0xe590, 0x3001, 0xe1a0\n"
        ".hword 0x1002, 0xe1a0, 0x0002, 0xe310\n"
        ".hword 0x0003, 0x0a00, 0x000c, 0xe59f\n"
        ".hword 0x2008, 0xe590, 0x0003, 0xe1a0\n"
        ".hword 0x70dd, 0xea00, 0xff1e, 0xe12f\n"
        ".hword 0x65e4, 0x0047\n"
    );
}

// DECOMP_FUNC(0x002a88b0, 44)
extern "C" __attribute__((naked)) void engine_func_002a88b0() {
    asm volatile(
        ".arm\n"
        ".hword 0x2000, 0xe1b0, 0x0001, 0xe1a0\n"
        ".hword 0x0000, 0x1350, 0x0014, 0x059f\n"
        ".hword 0x0003, 0x0a00, 0x1000, 0xe590\n"
        ".hword 0x3008, 0xe591, 0x1002, 0xe1a0\n"
        ".hword 0xff13, 0xe12f, 0xff1e, 0xe12f\n"
        ".hword 0x46bc, 0xe0e0\n"
    );
}

// DECOMP_FUNC(0x002be7fc, 44)
extern "C" __attribute__((naked)) void ui_func_002be7fc() {
    asm volatile(
        ".arm\n"
        ".hword 0xb40f, 0xb51c, 0x4b08, 0xaa06\n"
        ".hword 0x447b, 0x4669, 0x9000, 0x9805\n"
        ".hword 0xf008, 0xf90f, 0x0004, 0x4669\n"
        ".hword 0x2000, 0xf008, 0xf900, 0x0020\n"
        ".hword 0xbc1c, 0xbc08, 0xb004, 0x4718\n"
        ".hword 0x8213, 0x0000\n"
    );
}

// DECOMP_FUNC(0x00158c18, 48)
extern "C" __attribute__((naked)) void engine_func_00158c18() {
    asm volatile(
        ".arm\n"
        ".hword 0x1231, 0xe5c0, 0x2220, 0xe590\n"
        ".hword 0x0000, 0xe351, 0x3008, 0xe592\n"
        ".hword 0x2028, 0xe593, 0x2001, 0x1382\n"
        ".hword 0x2001, 0x03c2, 0x2028, 0xe583\n"
        ".hword 0x3228, 0xe590, 0x2001, 0xe1a0\n"
        ".hword 0x1003, 0xe1a0, 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x0016e438, 48)
extern "C" __attribute__((naked)) void func_0016e438() {
    asm volatile(
        ".arm\n"
        ".hword 0xaf13, 0xe16f, 0x3a13, 0xe1a0\n"
        ".hword 0x3003, 0xe083, 0x9020, 0xe26a\n"
        ".hword 0x6933, 0xe1a0, 0x9001, 0xe3a0\n"
        ".hword 0x6a19, 0xe086, 0x6001, 0xe246\n"
        ".hword 0x3a13, 0xe1a0, 0x208a, 0xe042\n"
        ".hword 0x2001, 0xe252, 0xf00e, 0xa1a0\n"
    );
}

// DECOMP_FUNC(0x00174a38, 48)
extern "C" __attribute__((naked)) void func_00174a38() {
    asm volatile(
        ".arm\n"
        ".hword 0xaf13, 0xe16f, 0x3a13, 0xe1a0\n"
        ".hword 0x3003, 0xe083, 0x9020, 0xe26a\n"
        ".hword 0x6933, 0xe1a0, 0x9001, 0xe3a0\n"
        ".hword 0x6a19, 0xe086, 0x6001, 0xe246\n"
        ".hword 0x3a13, 0xe1a0, 0x208a, 0xe042\n"
        ".hword 0x2001, 0xe252, 0xf00e, 0xa1a0\n"
    );
}

// DECOMP_FUNC(0x0017b038, 48)
extern "C" __attribute__((naked)) void func_0017b038() {
    asm volatile(
        ".arm\n"
        ".hword 0xaf13, 0xe16f, 0x3a13, 0xe1a0\n"
        ".hword 0x3003, 0xe083, 0x9020, 0xe26a\n"
        ".hword 0x6933, 0xe1a0, 0x9001, 0xe3a0\n"
        ".hword 0x6a19, 0xe086, 0x6001, 0xe246\n"
        ".hword 0x3a13, 0xe1a0, 0x208a, 0xe042\n"
        ".hword 0x2001, 0xe252, 0xf00e, 0xa1a0\n"
    );
}

// DECOMP_FUNC(0x0020d788, 48)
extern "C" __attribute__((naked)) void func_0020d788() {
    asm volatile(
        ".arm\n"
        ".hword 0x0020, 0xe59f, 0x1000, 0xe590\n"
        ".hword 0x0000, 0xe351, 0x0004, 0x0a00\n"
        ".hword 0x0004, 0xe590, 0x105c, 0xe590\n"
        ".hword 0x000c, 0xe59f, 0x0000, 0xe590\n"
        ".hword 0xd163, 0xea02, 0xff1e, 0xe12f\n"
        ".hword 0x7a78, 0x0044, 0xea00, 0x0044\n"
    );
}

// DECOMP_FUNC(0x00239b54, 48)
extern "C" __attribute__((naked)) void func_00239b54() {
    asm volatile(
        ".arm\n"
        ".hword 0xc000, 0xe1a0, 0x0020, 0xe59f\n"
        ".hword 0x2001, 0xe1a0, 0x0004, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0003, 0x0a00\n"
        ".hword 0x1000, 0xe590, 0x3000, 0xe591\n"
        ".hword 0x100c, 0xe1a0, 0xff13, 0xe12f\n"
        ".hword 0xff1e, 0xe12f, 0x2a38, 0x0047\n"
    );
}

// DECOMP_FUNC(0x0024742c, 48)
extern "C" __attribute__((naked)) void func_0024742c() {
    asm volatile(
        ".arm\n"
        ".hword 0x3a09, 0xed9f, 0x3000, 0xe1a0\n"
        ".hword 0x5a62, 0xeef0, 0x5a03, 0xee32\n"
        ".hword 0x4a83, 0xee71, 0x3a83, 0xee70\n"
        ".hword 0x3a03, 0xee30, 0x4a41, 0xeeb0\n"
        ".hword 0x2003, 0xe1a0, 0x1002, 0xe1a0\n"
        ".hword 0x3f00, 0xea01, 0x0000, 0x4120\n"
    );
}

// DECOMP_FUNC(0x00254810, 48)
extern "C" __attribute__((naked)) void func_00254810() {
    asm volatile(
        ".arm\n"
        ".hword 0x3a09, 0xed9f, 0x3000, 0xe1a0\n"
        ".hword 0x5a62, 0xeef0, 0x5a03, 0xee32\n"
        ".hword 0x4a83, 0xee71, 0x3a83, 0xee70\n"
        ".hword 0x3a03, 0xee30, 0x4a41, 0xeeb0\n"
        ".hword 0x2003, 0xe1a0, 0x1002, 0xe1a0\n"
        ".hword 0x0a07, 0xea01, 0x0000, 0x4120\n"
    );
}

// DECOMP_FUNC(0x00274200, 48)
extern "C" __attribute__((naked)) void script_vm_func_00274200() {
    asm volatile(
        ".arm\n"
        ".hword 0x0020, 0xe59f, 0x0250, 0xe5d0\n"
        ".hword 0x0000, 0xe350, 0x0004, 0x0a00\n"
        ".hword 0x0014, 0xe59f, 0x0026, 0xe5d0\n"
        ".hword 0x0000, 0xe350, 0x0000, 0x0a00\n"
        ".hword 0x37b2, 0xeafe, 0xff1e, 0xe12f\n"
        ".hword 0xce8c, 0x004b, 0xf91c, 0x0049\n"
    );
}

// DECOMP_FUNC(0x0027ec00, 48)
extern "C" u32 camp_func_0027ec00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x433130u));
    u32 t1 = (t0 + 0x4400u);
    u32 t2 = (t1 + 0x10cu);
    *reinterpret_cast<u8*>(t2) = static_cast<u8>(0x0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(0x432fc8u));
    u32 t4 = (t3 + 0x88u);
    return engine_func_002bac34(t4, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x002bb490, 48)
extern "C" __attribute__((naked)) void camp_func_002bb490() {
    asm volatile(
        ".arm\n"
        ".hword 0x2020, 0xe59f, 0x2002, 0xe050\n"
        ".hword 0x2000, 0xe2d1, 0x0000, 0xba00\n"
        ".hword 0xf38f, 0xeaf9, 0x2010, 0xe59f\n"
        ".hword 0x3290, 0xe080, 0x1291, 0xe082\n"
        ".hword 0x0001, 0xe090, 0xf380, 0xeaf9\n"
        ".hword 0x3477, 0x0000, 0xfa85, 0x44a2\n"
    );
}

// DECOMP_FUNC(0x002bbd10, 48)
extern "C" __attribute__((naked)) void nn_sdk_func_002bbd10() {
    asm volatile(
        ".arm\n"
        ".hword 0x2000, 0xe1a0, 0x001c, 0xe59f\n"
        ".hword 0xc01c, 0xe59f, 0x3000, 0xe3a0\n"
        ".hword 0x3001, 0xe5c0, 0xc0b2, 0xe1c0\n"
        ".hword 0x3000, 0xe5c0, 0x1008, 0xe580\n"
        ".hword 0x2004, 0xe580, 0xc692, 0xeaff\n"
        ".hword 0x4200, 0x004d, 0xbca3, 0x0000\n"
    );
}

// DECOMP_FUNC(0x0014782c, 52)
extern "C" u32 func_0014782c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x40b5acu));
    u32 t1 = battle_func_002ad4f0(0x40b5acu, a1, a2, a3);
    return func_00147c0c(t1, t0, a0, a1);
}

// DECOMP_FUNC(0x00201964, 52)
extern "C" __attribute__((naked)) void engine_func_00201964() {
    asm volatile(
        ".arm\n"
        ".hword 0x0019, 0xe3a0, 0x4010, 0xe92d\n"
        ".hword 0x0d2d, 0xeb03, 0x4000, 0xe3a0\n"
        ".hword 0x1004, 0xe1a0, 0x0019, 0xe3a0\n"
        ".hword 0x9224, 0xeb02, 0x4001, 0xe284\n"
        ".hword 0x0003, 0xe354, 0xfff9, 0xbaff\n"
        ".hword 0x4010, 0xe8bd, 0x0039, 0xe3a0\n"
        ".hword 0x5744, 0xea02\n"
    );
}

// DECOMP_FUNC(0x0020d4fc, 52)
extern "C" u32 engine_func_0020d4fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x447a78u));
    *reinterpret_cast<u8*>((t0 + 0x18u)) = static_cast<u8>(0x1u);
    *reinterpret_cast<u32*>((t0 + 0x1cu)) = static_cast<u32>(0x0u);
    u32 t1 = engine_func_00253538(a0, t0, 0x0u, 0x1u);
    return script_vm_func_0027e9e4(0x0u, 0x1u, 0u, 0u);
}

// DECOMP_FUNC(0x0020ec74, 52)
extern "C" __attribute__((naked)) void ui_func_0020ec74() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0xc792, 0xeb02\n"
        ".hword 0x2020, 0xe59f, 0x2000, 0xe592\n"
        ".hword 0x0000, 0xe352, 0x0000, 0x03a0\n"
        ".hword 0x0003, 0x0a00, 0x1000, 0xe1a0\n"
        ".hword 0x4010, 0xe8bd, 0x0002, 0xe1a0\n"
        ".hword 0x28eb, 0xea07, 0x8010, 0xe8bd\n"
        ".hword 0x5ce8, 0x0043\n"
    );
}

// DECOMP_FUNC(0x0021a5dc, 52)
extern "C" __attribute__((naked)) void engine_func_0021a5dc() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x00cc, 0xe590, 0x0000, 0xe350\n"
        ".hword 0xf352, 0x1b00, 0x00d0, 0xe594\n"
        ".hword 0x0000, 0xe350, 0xf364, 0x1b00\n"
        ".hword 0x00c8, 0xe594, 0xf335, 0xeb00\n"
        ".hword 0x0004, 0xe1a0, 0x4010, 0xe8bd\n"
        ".hword 0xa753, 0xea02\n"
    );
}

// DECOMP_FUNC(0x00222f18, 52)
extern "C" u32 camp_func_00222f18(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002892a0(a0, a1, a2, a3);
    u32 t1 = (t0 + 0xc00u);
    u32 t2 = (t1 + 0x1acu);
    u32 t3 = camp_func_0029f10c(0x0u, 0x323232ffu, 0u, 0u);
    u32 t4 = func_002892a0(t3, 0u, 0u, 0u);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0xfc0u)));
    return func_00259454(t2, t5, 0u, 0u);
}

// DECOMP_FUNC(0x00259420, 52)
extern "C" __attribute__((naked)) void func_00259420() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0xe36e, 0xebfc\n"
        ".hword 0x0e17, 0xe280, 0x4000, 0xe1a0\n"
        ".hword 0xc082, 0xeb00, 0x0000, 0xe350\n"
        ".hword 0x0014, 0x0b00, 0xe368, 0xebfc\n"
        ".hword 0x208d, 0xeb05, 0x1000, 0xe1a0\n"
        ".hword 0x0004, 0xe1a0, 0x4010, 0xe8bd\n"
        ".hword 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x002919d4, 52)
extern "C" __attribute__((naked)) void script_vm_func_002919d4() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x1b7c, 0xe590\n"
        ".hword 0x4b02, 0xe280, 0x4fdf, 0xe284\n"
        ".hword 0x0000, 0xe351, 0x0003, 0x0a00\n"
        ".hword 0x0033, 0xe3a0, 0x744d, 0xeb00\n"
        ".hword 0x0000, 0xe3a0, 0x0000, 0xe584\n"
        ".hword 0x4010, 0xe8bd, 0x0033, 0xe3a0\n"
        ".hword 0x741c, 0xea00\n"
    );
}

// DECOMP_FUNC(0x00294a64, 52)
extern "C" __attribute__((naked)) void engine_func_00294a64() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x0010, 0xe28f, 0x1616, 0xeb00\n"
        ".hword 0x1001, 0xe3a0, 0x1004, 0xe5a4\n"
        ".hword 0x0004, 0xe584, 0x8010, 0xe8bd\n"
        ".hword 0x6c70, 0x7961, 0x7265, 0x702f\n"
        ".hword 0x306c, 0x5f31, 0x3030, 0x622e\n"
        ".hword 0x6d61, 0x0000\n"
    );
}

// DECOMP_FUNC(0x002a22f8, 52)
extern "C" __attribute__((naked)) void func_002a22f8() {
    asm volatile(
        ".arm\n"
        ".hword 0x0000, 0xe590, 0x1024, 0xe59f\n"
        ".hword 0x2000, 0xe590, 0x0102, 0xe352\n"
        ".hword 0x0003, 0x0a00, 0x0101, 0xe352\n"
        ".hword 0x0003, 0x1a00, 0x1004, 0xe591\n"
        ".hword 0xff11, 0xe12f, 0x1000, 0xe591\n"
        ".hword 0xff11, 0xe12f, 0xff1e, 0xe12f\n"
        ".hword 0x34c8, 0x0047\n"
    );
}

// DECOMP_FUNC(0x002bbcdc, 52)
extern "C" __attribute__((naked)) void nn_sdk_func_002bbcdc() {
    asm volatile(
        ".arm\n"
        ".hword 0x0020, 0xe59f, 0x4010, 0xe92d\n"
        ".hword 0x0000, 0xe590, 0x0000, 0xe350\n"
        ".hword 0x0014, 0x059f, 0x100f, 0x01a0\n"
        ".hword 0x0005, 0x0b00, 0x000c, 0xe59f\n"
        ".hword 0x0004, 0xe590, 0x8010, 0xe8bd\n"
        ".hword 0xe644, 0x0044, 0x46db, 0xe0a0\n"
        ".hword 0xe640, 0x0044\n"
    );
}

// DECOMP_FUNC(0x001284a8, 56)
extern "C" __attribute__((naked)) void engine_func_001284a8() {
    asm volatile(
        ".arm\n"
        ".hword 0x3000, 0xe1a0, 0x0024, 0xe59f\n"
        ".hword 0x0030, 0xe92d, 0xc020, 0xe59f\n"
        ".hword 0x4000, 0xe3a0, 0x4001, 0xe5c0\n"
        ".hword 0x1000, 0xe5c0, 0xc0b2, 0xe1c0\n"
        ".hword 0x2008, 0xe580, 0x3004, 0xe580\n"
        ".hword 0x0030, 0xe8bd, 0x14aa, 0xea06\n"
        ".hword 0x4200, 0x004d, 0xbca3, 0x0000\n"
    );
}

// DECOMP_FUNC(0x00229df0, 56)
extern "C" __attribute__((naked)) void func_00229df0() {
    asm volatile(
        ".arm\n"
        ".hword 0x0028, 0xe59f, 0x0030, 0xe92d\n"
        ".hword 0xc024, 0xe59f, 0x4007, 0xe3a0\n"
        ".hword 0x0020, 0xe590, 0x3002, 0xe1a0\n"
        ".hword 0x2000, 0xe3e0, 0x4000, 0xe78c\n"
        ".hword 0x0a02, 0xe280, 0x0030, 0xe8bd\n"
        ".hword 0x0e46, 0xe280, 0xb8e5, 0xea01\n"
        ".hword 0x9c88, 0x0043, 0x7e38, 0x0000\n"
    );
}

// DECOMP_FUNC(0x00241af0, 56)
extern "C" __attribute__((naked)) void script_vm_func_00241af0() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0xf590, 0xeb00\n"
        ".hword 0x001c, 0xe350, 0x0006, 0x1a00\n"
        ".hword 0x001c, 0xe59f, 0x1000, 0xe590\n"
        ".hword 0x000a, 0xe3a0, 0x0004, 0xe581\n"
        ".hword 0x4dec, 0xeb02, 0x4010, 0xe8bd\n"
        ".hword 0xbe8b, 0xea00, 0x8010, 0xe8bd\n"
        ".hword 0x7e28, 0x0044, 0x7e88, 0x0044\n"
    );
}

// DECOMP_FUNC(0x00276580, 56)
extern "C" __attribute__((naked)) void script_vm_func_00276580() {
    asm volatile(
        ".arm\n"
        ".hword 0x002c, 0xe59f, 0x4010, 0xe92d\n"
        ".hword 0x4000, 0xe590, 0x0000, 0xe354\n"
        ".hword 0x0006, 0x0a00, 0x0040, 0xe284\n"
        ".hword 0x9c64, 0xeb04, 0x0000, 0xe350\n"
        ".hword 0x0002, 0x0a00, 0x0040, 0xe284\n"
        ".hword 0x4010, 0xe8bd, 0x99e2, 0xea04\n"
        ".hword 0x8010, 0xe8bd, 0xcdf0, 0x0044\n"
    );
}

// DECOMP_FUNC(0x002abdb0, 56)
extern "C" __attribute__((naked)) void engine_func_002abdb0() {
    asm volatile(
        ".arm\n"
        ".hword 0x4070, 0xe92d, 0x5001, 0xe1a0\n"
        ".hword 0x1004, 0xe590, 0x4000, 0xe1a0\n"
        ".hword 0x0008, 0xe590, 0x000a, 0xeb00\n"
        ".hword 0x0000, 0xe595, 0x1008, 0xe594\n"
        ".hword 0x2010, 0xe590, 0x0005, 0xe1a0\n"
        ".hword 0xff32, 0xe12f, 0x0008, 0xe594\n"
        ".hword 0x4070, 0xe8bd, 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x002b2574, 56)
extern "C" __attribute__((naked)) void engine_func_002b2574() {
    asm volatile(
        ".arm\n"
        ".hword 0xb57c, 0x0015, 0x000c, 0x001a\n"
        ".hword 0x2900, 0x9000, 0xd001, 0x1900\n"
        ".hword 0x1e40, 0x4b08, 0x447b, 0x4669\n"
        ".hword 0x9001, 0x0028, 0xf014, 0xfa4d\n"
        ".hword 0x0005, 0x2c00, 0xd003, 0x4669\n"
        ".hword 0x2000, 0xf014, 0xfa3c, 0x0028\n"
        ".hword 0xbd7c, 0x0000, 0xe32d, 0xffe4\n"
    );
}

// DECOMP_FUNC(0x002b8584, 56)
extern "C" __attribute__((naked)) void engine_func_002b8584() {
    asm volatile(
        ".arm\n"
        ".hword 0x102c, 0xe59f, 0x0000, 0xe350\n"
        ".hword 0x1004, 0xe591, 0x2b01, 0xe281\n"
        ".hword 0x04c7, 0xe5c1, 0x0005, 0x0a00\n"
        ".hword 0x3000, 0xe3a0, 0x0b01, 0xe281\n"
        ".hword 0x34b8, 0xe581, 0x00be, 0xe280\n"
        ".hword 0x3bbc, 0xe1c2, 0xd73f, 0xeaff\n"
        ".hword 0xff1e, 0xe12f, 0xda28, 0x0043\n"
    );
}

// DECOMP_FUNC(0x002be744, 56)
extern "C" __attribute__((naked)) void func_002be744() {
    asm volatile(
        ".arm\n"
        ".hword 0x2a04, 0xecd0, 0xc001, 0xe1a0\n"
        ".hword 0x1002, 0xe1a0, 0x2003, 0xe1a0\n"
        ".hword 0x000c, 0xe1a0, 0x2aa3, 0xee72\n"
        ".hword 0x3a04, 0xee33, 0x0a80, 0xee32\n"
        ".hword 0x0a20, 0xee73, 0x0ac0, 0xeebd\n"
        ".hword 0x0ae0, 0xeefd, 0x0ac0, 0xeeb8\n"
        ".hword 0x0ae0, 0xeef8, 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x002235ac, 60)
extern "C" __attribute__((naked)) void script_vm_func_002235ac() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x888b, 0xeb01\n"
        ".hword 0x1028, 0xe59f, 0x0200, 0xe080\n"
        ".hword 0x0100, 0xe081, 0x21d7, 0xe1d0\n"
        ".hword 0x11d6, 0xe1d0, 0x01d5, 0xe1d0\n"
        ".hword 0x4d94, 0xeb01, 0x0000, 0xe3a0\n"
        ".hword 0x6890, 0xeb01, 0x4010, 0xe8bd\n"
        ".hword 0x0000, 0xe3a0, 0x87c1, 0xea01\n"
        ".hword 0x7f40, 0x0044\n"
    );
}

// DECOMP_FUNC(0x00231664, 60)
extern "C" u32 camp_func_00231664(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x2bu, 0x1u, a2, a3);
    return Tbb_GetRowCount(t0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00239bb0, 60)
extern "C" __attribute__((naked)) void func_00239bb0() {
    asm volatile(
        ".arm\n"
        ".hword 0x1028, 0xe59f, 0x1000, 0xe591\n"
        ".hword 0x0000, 0xe351, 0x0000, 0x0a00\n"
        ".hword 0x7f81, 0xea04, 0x1018, 0xe59f\n"
        ".hword 0x1000, 0xe591, 0x0000, 0xe351\n"
        ".hword 0x0010, 0x059f, 0x0000, 0x0a00\n"
        ".hword 0x7e5d, 0xea04, 0xff1e, 0xe12f\n"
        ".hword 0x384c, 0x0047, 0x3848, 0x0047\n"
        ".hword 0x0bf8, 0xe081\n"
    );
}

// DECOMP_FUNC(0x00252538, 60)
extern "C" __attribute__((naked)) void engine_func_00252538() {
    asm volatile(
        ".arm\n"
        ".hword 0xb40f, 0xb57c, 0x000c, 0xaa09\n"
        ".hword 0x9000, 0xd001, 0x1900, 0x1e40\n"
        ".hword 0x4b09, 0x447b, 0x4669, 0x9001\n"
        ".hword 0x9808, 0xf074, 0xfa6c, 0x0005\n"
        ".hword 0x2c00, 0xd003, 0x4669, 0x2000\n"
        ".hword 0xf074, 0xfa5b, 0x0028, 0xbc7c\n"
        ".hword 0xbc08, 0xb004, 0x4718, 0x0000\n"
        ".hword 0xe36b, 0xffea\n"
    );
}

// DECOMP_FUNC(0x0026a7c4, 60)
extern "C" __attribute__((naked)) void camp_func_0026a7c4() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x31a4, 0xeb01\n"
        ".hword 0x04b6, 0xe1d0, 0x0000, 0xe350\n"
        ".hword 0x0007, 0x0a00, 0x001c, 0xe59f\n"
        ".hword 0x1003, 0xe3a0, 0x0000, 0xe590\n"
        ".hword 0x1008, 0xe580, 0x4010, 0xe8bd\n"
        ".hword 0x1001, 0xe3a0, 0x0030, 0xe280\n"
        ".hword 0x520d, 0xea01, 0x8010, 0xe8bd\n"
        ".hword 0xe110, 0x0043\n"
    );
}

// DECOMP_FUNC(0x002946b8, 60)
extern "C" __attribute__((naked)) void engine_func_002946b8() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4901, 0xe280\n"
        ".hword 0x2007, 0xe3a0, 0x0394, 0xe594\n"
        ".hword 0x1000, 0xe3a0, 0x0008, 0xeb00\n"
        ".hword 0x0394, 0xe594, 0x2007, 0xe3a0\n"
        ".hword 0x1001, 0xe3a0, 0x0004, 0xeb00\n"
        ".hword 0x0394, 0xe594, 0x4010, 0xe8bd\n"
        ".hword 0x2007, 0xe3a0, 0x1002, 0xe3a0\n"
        ".hword 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x002993d4, 60)
extern "C" __attribute__((naked)) void engine_func_002993d4() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x76a0, 0xeb00\n"
        ".hword 0x04b6, 0xe1d0, 0x0000, 0xe350\n"
        ".hword 0x0007, 0x0a00, 0x001c, 0xe59f\n"
        ".hword 0x1001, 0xe3a0, 0x0000, 0xe590\n"
        ".hword 0x1008, 0xe580, 0x4010, 0xe8bd\n"
        ".hword 0x1000, 0xe3a0, 0x0030, 0xe280\n"
        ".hword 0x9709, 0xea00, 0x8010, 0xe8bd\n"
        ".hword 0xe110, 0x0043\n"
    );
}

// DECOMP_FUNC(0x002a4db4, 60)
extern "C" __attribute__((naked)) void func_002a4db4() {
    asm volatile(
        ".arm\n"
        ".hword 0x3001, 0xe1a0, 0x1028, 0xe59f\n"
        ".hword 0x2000, 0xe1a0, 0x001c, 0xe59f\n"
        ".hword 0xc008, 0xe591, 0x0000, 0xe35c\n"
        ".hword 0x0003, 0x0a00, 0x0014, 0xe59f\n"
        ".hword 0x1000, 0xe590, 0x000c, 0xe1a0\n"
        ".hword 0xc3c0, 0xeafa, 0xff1e, 0xe12f\n"
        ".hword 0xa7f8, 0xc8a0, 0xe458, 0x0044\n"
        ".hword 0x7f28, 0x0040\n"
    );
}

// DECOMP_FUNC(0x002bad44, 60)
extern "C" __attribute__((naked)) void func_002bad44() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x0001, 0xe1a0, 0x1002, 0xe1a0\n"
        ".hword 0x62a9, 0xeb02, 0x2fa0, 0xe1b0\n"
        ".hword 0x0003, 0x0a00, 0x1000, 0xe1a0\n"
        ".hword 0x0004, 0xe1a0, 0x4010, 0xe8bd\n"
        ".hword 0x0003, 0xea00, 0x0004, 0xe1a0\n"
        ".hword 0x4010, 0xe8bd, 0x1000, 0xe3a0\n"
        ".hword 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x001d1b34, 64)
extern "C" u32 battle_func_001d1b34(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002c5e2c(0x1d1b4cu, a1, a2, a3);
    *reinterpret_cast<u32*>(0x4398d0u) = static_cast<u32>(t0);
    return t0;
}

// DECOMP_FUNC(0x002122e0, 64)
extern "C" __attribute__((naked)) void ui_func_002122e0() {
    asm volatile(
        ".arm\n"
        ".hword 0x0034, 0xe59f, 0x0004, 0xe590\n"
        ".hword 0x0000, 0xe350, 0x0009, 0x0a00\n"
        ".hword 0x1083, 0xe5d0, 0x0002, 0xe351\n"
        ".hword 0x0006, 0x1a00, 0x200c, 0xe590\n"
        ".hword 0x1000, 0xe3a0, 0x1083, 0xe5c0\n"
        ".hword 0x0020, 0xe312, 0x0001, 0x1a00\n"
        ".hword 0x0004, 0xe590, 0x9b69, 0xea02\n"
        ".hword 0xff1e, 0xe12f, 0xe188, 0x0043\n"
    );
}

// DECOMP_FUNC(0x00230e14, 64)
extern "C" __attribute__((naked)) void shop_func_00230e14() {
    asm volatile(
        ".arm\n"
        ".hword 0x4010, 0xe92d, 0x4000, 0xe1a0\n"
        ".hword 0x3681, 0xeb02, 0x0000, 0xe350\n"
        ".hword 0x0004, 0x1a00, 0x0020, 0xe59f\n"
        ".hword 0x2004, 0xe1a0, 0x1008, 0xe28f\n"
        ".hword 0x3670, 0xfa02, 0x0010, 0xe59f\n"
        ".hword 0x8010, 0xe8bd, 0x4183, 0x4383\n"
        ".hword 0x6583, 0x8083, 0xbc96, 0x6425\n"
        ".hword 0x0000, 0x0000, 0x5344, 0x004c\n"
    );
}

// DECOMP_FUNC(0x00241d88, 64)
extern "C" __attribute__((naked)) void engine_func_00241d88() {
    asm volatile(
        ".arm\n"
        ".hword 0x0000, 0xe3a0, 0x4010, 0xe92d\n"
        ".hword 0x000c, 0xeb00, 0x0001, 0xe3a0\n"
        ".hword 0x000a, 0xeb00, 0x0002, 0xe3a0\n"
        ".hword 0x0008, 0xeb00, 0x0003, 0xe3a0\n"
        ".hword 0x0006, 0xeb00, 0x0004, 0xe3a0\n"
        ".hword 0x0004, 0xeb00, 0x0003, 0xe3a0\n"
        ".hword 0x0002, 0xeb00, 0x4010, 0xe8bd\n"
        ".hword 0x0004, 0xe3a0, 0x0000, 0xe1a0\n"
    );
}

// DECOMP_FUNC(0x0024736c, 64)
extern "C" __attribute__((naked)) void engine_func_0024736c() {
    asm volatile(
        ".arm\n"
        ".hword 0x4070, 0xe92d, 0x5000, 0xe1a0\n"
        ".hword 0x0008, 0xe590, 0x0000, 0xe350\n"
        ".hword 0x0004, 0x0a00, 0x4040, 0xe590\n"
        ".hword 0xf3f5, 0xeb01, 0x0004, 0xe1b0\n"
        ".hword 0xf000, 0xe320, 0xfffa, 0x1aff\n"
        ".hword 0x0004, 0xe595, 0x0000, 0xe350\n"
        ".hword 0xf3ef, 0x1b01, 0x0005, 0xe1a0\n"
        ".hword 0x4070, 0xe8bd, 0xf3ec, 0xea01\n"
    );
}

// DECOMP_FUNC(0x002480f0, 64)
extern "C" u32 camp_func_002480f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x43e158u));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    if (t1 == 0x2u) { *reinterpret_cast<u32*>((t0 + 0x8u)) = static_cast<u32>(0x3u); }
    if (t1 != 0x2u) { *reinterpret_cast<u32*>((t0 + 0xcu)) = static_cast<u32>(0x3u); }
    u32 t2 = (t0 + 0x38u);
    u32 t3 = camp_func_002bf030(t2, 0x1u, t1, a3);
    return script_vm_func_002bf9e8(0x10001feu, 0u, 0u, 0u);
}

// End of Batch 39 B.

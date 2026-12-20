#include "types.h"

extern "C" u32 camp_func_002976ac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002976ac
extern "C" u32 engine_func_00292310(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00292310
extern "C" u32 engine_func_002b777c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b777c
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 func_0012415c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0012415c
extern "C" u32 func_0013ae14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0013ae14
extern "C" u32 func_00147998(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00147998
extern "C" u32 func_00282ebc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282ebc
extern "C" u32 func_002ad8a8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002ad8a8
extern "C" u32 func_002b03b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b03b8
extern "C" u32 func_002b80d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b80d4
extern "C" u32 func_002d88a8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d88a8
extern "C" u32 script_vm_func_002a497c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a497c
extern "C" u32 ui_func_002c3b00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3b00


// Batch 36 A: exact code.bin byte wrappers; instruction semantics are intentionally not reconstructed.
// DECOMP_FUNC(0x00235df4, 4)
extern "C" __attribute__((naked)) void func_00235df4() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0023de14, 4)
extern "C" __attribute__((naked)) void battle_func_0023de14() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0024df10, 4)
extern "C" u32 func_0024df10(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00250368, 4)
extern "C" u32 ui_func_00250368(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0025b988, 4)
extern "C" u32 ui_func_0025b988(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_002b80d4(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0026b0cc, 4)
extern "C" __attribute__((naked)) void func_0026b0cc() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0027375c, 4)
extern "C" __attribute__((naked)) void script_vm_func_0027375c() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002767ac, 4)
extern "C" __attribute__((naked)) void camp_func_002767ac() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002819f4, 4)
extern "C" __attribute__((naked)) void script_vm_func_002819f4() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0028ec74, 4)
extern "C" __attribute__((naked)) void shop_func_0028ec74() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0028fde0, 4)
extern "C" __attribute__((naked)) void shop_func_0028fde0() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x00295ea8, 4)
extern "C" __attribute__((naked)) void shop_func_00295ea8() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002a4db0, 4)
extern "C" __attribute__((naked)) void engine_func_002a4db0() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002ad46c, 4)
extern "C" __attribute__((naked)) void engine_func_002ad46c() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002ae64c, 4)
extern "C" __attribute__((naked)) void shop_func_002ae64c() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002b0204, 4)
extern "C" __attribute__((naked)) void func_002b0204() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002b6e40, 4)
extern "C" __attribute__((naked)) void func_002b6e40() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002ba85c, 4)
extern "C" u32 battle_func_002ba85c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0013ae14(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x002bac24, 4)
extern "C" __attribute__((naked)) void engine_func_002bac24() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002bbb28, 4)
extern "C" __attribute__((naked)) void func_002bbb28() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002bc300, 4)
extern "C" u32 engine_func_002bc300(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00147998(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x002bce44, 4)
extern "C" __attribute__((naked)) void func_002bce44() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002bd258, 4)
extern "C" __attribute__((naked)) void camp_func_002bd258() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002bdd1c, 4)
extern "C" __attribute__((naked)) void engine_func_002bdd1c() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002bf2b0, 4)
extern "C" __attribute__((naked)) void engine_func_002bf2b0() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002bf9e4, 4)
extern "C" __attribute__((naked)) void func_002bf9e4() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0010b8ac, 8)
extern "C" __attribute__((naked)) void engine_func_0010b8ac() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0010c1f4, 8)
extern "C" __attribute__((naked)) void engine_func_0010c1f4() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x00118fd0, 8)
extern "C" __attribute__((naked)) void func_00118fd0() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0012395c, 8)
extern "C" __attribute__((naked)) void func_0012395c() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x00126d80, 8)
extern "C" __attribute__((naked)) void func_00126d80() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0xb1\n"
    );
}

// DECOMP_FUNC(0x00126dd4, 8)
extern "C" __attribute__((naked)) void func_00126dd4() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0xb1\n"
    );
}

// DECOMP_FUNC(0x00126e28, 8)
extern "C" __attribute__((naked)) void func_00126e28() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0xb1\n"
    );
}

// DECOMP_FUNC(0x00130e10, 8)
extern "C" u32 engine_func_00130e10(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ui_func_002c3b00((a0 + 0x1c4u), a1, a2, a3);
}

// DECOMP_FUNC(0x001310e4, 8)
extern "C" __attribute__((naked)) void engine_func_001310e4() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x53, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x00147cf8, 8)
extern "C" __attribute__((naked)) void func_00147cf8() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0014c968, 8)
extern "C" u32 func_0014c968(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002a497c(0x26u, a1, a2, a3);
}

// DECOMP_FUNC(0x0014c970, 8)
extern "C" u32 func_0014c970(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002a497c(0x28u, a1, a2, a3);
}

// DECOMP_FUNC(0x001564f0, 8)
extern "C" __attribute__((naked)) void func_001564f0() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x68, 0x00, 0x90, 0xe5, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0015bf0c, 8)
extern "C" __attribute__((naked)) void func_0015bf0c() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0015bf60, 8)
extern "C" __attribute__((naked)) void func_0015bf60() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x001b1a88, 8)
extern "C" __attribute__((naked)) void ui_func_001b1a88() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0020137c, 8)
extern "C" u32 func_0020137c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_002d88a8(0x1u, a1, a2, a3);
}

// DECOMP_FUNC(0x00205a90, 8)
extern "C" u32 func_00205a90(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002a497c(0x16u, a1, a2, a3);
}

// DECOMP_FUNC(0x0020fe90, 8)
extern "C" __attribute__((naked)) void func_0020fe90() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0xb1\n"
    );
}

// DECOMP_FUNC(0x002116a4, 8)
extern "C" u32 camp_func_002116a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002a497c(0x15u, a1, a2, a3);
}

// DECOMP_FUNC(0x00215a60, 8)
extern "C" __attribute__((naked)) void script_vm_func_00215a60() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x10, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0x81\n"
    );
}

// DECOMP_FUNC(0x00220880, 8)
extern "C" u32 camp_func_00220880(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_002976ac(0xeu, a1, a2, a3);
}

// DECOMP_FUNC(0x0022c968, 8)
extern "C" __attribute__((naked)) void func_0022c968() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x53, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x00231060, 8)
extern "C" __attribute__((naked)) void func_00231060() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002390dc, 8)
extern "C" __attribute__((naked)) void engine_func_002390dc() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x10, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0023c7e0, 8)
extern "C" __attribute__((naked)) void func_0023c7e0() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0023d188, 8)
extern "C" __attribute__((naked)) void func_0023d188() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0023ebc0, 8)
extern "C" __attribute__((naked)) void func_0023ebc0() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x27, 0x00, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0023fc34, 8)
extern "C" __attribute__((naked)) void engine_func_0023fc34() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x03, 0x10, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x00246e5c, 8)
extern "C" __attribute__((naked)) void func_00246e5c() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0xb1\n"
    );
}

// DECOMP_FUNC(0x00250fc4, 8)
extern "C" __attribute__((naked)) void ui_func_00250fc4() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002565b0, 8)
extern "C" __attribute__((naked)) void func_002565b0() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x52, 0xe3, 0x1e, 0xff, 0x2f, 0xd1\n"
    );
}

// DECOMP_FUNC(0x0025760c, 8)
extern "C" u32 func_0025760c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_002b03b8(0x2u, a1, a2, a3);
}

// DECOMP_FUNC(0x00259a70, 8)
extern "C" __attribute__((naked)) void func_00259a70() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x00262bcc, 8)
extern "C" u32 script_vm_func_00262bcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00292310(a0, a1, 0x0u, a3);
}

// DECOMP_FUNC(0x00263734, 8)
extern "C" __attribute__((naked)) void func_00263734() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x20, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x21\n"
    );
}

// DECOMP_FUNC(0x00264a48, 8)
extern "C" __attribute__((naked)) void script_vm_func_00264a48() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x00269594, 8)
extern "C" __attribute__((naked)) void engine_func_00269594() {
    asm volatile(
        ".arm\n"
        ".byte 0x28, 0x00, 0x90, 0xe5, 0x70, 0x6b, 0x01, 0xea\n"
    );
}

// DECOMP_FUNC(0x0026f174, 8)
extern "C" __attribute__((naked)) void camp_func_0026f174() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0027d67c, 8)
extern "C" __attribute__((naked)) void script_vm_func_0027d67c() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0027f228, 8)
extern "C" __attribute__((naked)) void script_vm_func_0027f228() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x52, 0xe3, 0x1e, 0xff, 0x2f, 0xd1\n"
    );
}

// DECOMP_FUNC(0x0027f40c, 8)
extern "C" __attribute__((naked)) void script_vm_func_0027f40c() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0xd1\n"
    );
}

// DECOMP_FUNC(0x00282ea0, 8)
extern "C" u32 script_vm_func_00282ea0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00282ebc(a0, a1, 0x3f800000u, a3);
}

// DECOMP_FUNC(0x00285f0c, 8)
extern "C" __attribute__((naked)) void engine_func_00285f0c() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x00293a6c, 8)
extern "C" __attribute__((naked)) void shop_func_00293a6c() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x10, 0x00, 0x80, 0xe2, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x00295cbc, 8)
extern "C" __attribute__((naked)) void script_vm_func_00295cbc() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002976a4, 8)
extern "C" __attribute__((naked)) void camp_func_002976a4() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x15, 0x00, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x00297848, 8)
extern "C" __attribute__((naked)) void func_00297848() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0029bc30, 8)
extern "C" __attribute__((naked)) void script_vm_func_0029bc30() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0029c950, 8)
extern "C" __attribute__((naked)) void script_vm_func_0029c950() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0029cedc, 8)
extern "C" __attribute__((naked)) void func_0029cedc() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x01, 0x00, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002a23fc, 8)
extern "C" u32 func_002a23fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b777c(a0, (a1 + 0x4u), a2, a3);
}

// DECOMP_FUNC(0x002a4974, 8)
extern "C" __attribute__((naked)) void func_002a4974() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x27, 0x00, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002aca0c, 8)
extern "C" __attribute__((naked)) void engine_func_002aca0c() {
    asm volatile(
        ".arm\n"
        ".byte 0x04, 0x00, 0x90, 0xe5, 0xee, 0x94, 0xfa, 0xea\n"
    );
}

// DECOMP_FUNC(0x002b03b0, 8)
extern "C" __attribute__((naked)) void ui_func_002b03b0() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x01, 0x00, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002b24fc, 8)
extern "C" __attribute__((naked)) void func_002b24fc() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002b2d40, 8)
extern "C" __attribute__((naked)) void ui_func_002b2d40() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x08, 0x00, 0x90, 0xe5, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002b3370, 8)
extern "C" __attribute__((naked)) void func_002b3370() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x04, 0x00, 0x90, 0xe5, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002b49d0, 8)
extern "C" __attribute__((naked)) void camp_func_002b49d0() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x12, 0x00, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002b4fa8, 8)
extern "C" __attribute__((naked)) void func_002b4fa8() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x08, 0x00, 0x80, 0xe2, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002b8b70, 8)
extern "C" __attribute__((naked)) void script_vm_func_002b8b70() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x90, 0x00, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002b9708, 8)
extern "C" __attribute__((naked)) void ui_func_002b9708() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002bb7bc, 8)
extern "C" __attribute__((naked)) void func_002bb7bc() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x10, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002bb7fc, 8)
extern "C" __attribute__((naked)) void func_002bb7fc() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x08, 0x00, 0x80, 0xe2, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002bce48, 8)
extern "C" u32 engine_func_002bce48(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_002ad8a8(0x0u, a1, a2, a3);
}

// DECOMP_FUNC(0x002bcf50, 8)
extern "C" __attribute__((naked)) void engine_func_002bcf50() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x90, 0x20, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002bdbc4, 8)
extern "C" __attribute__((naked)) void func_002bdbc4() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x08, 0x00, 0x90, 0xe5, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002bf140, 8)
extern "C" __attribute__((naked)) void battle_func_002bf140() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x01, 0x01, 0x90, 0xe7, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002bf6c8, 8)
extern "C" __attribute__((naked)) void camp_func_002bf6c8() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x10, 0x00, 0x90, 0xe5, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002bf9e8, 8)
extern "C" u32 script_vm_func_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0012415c(a0, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x002bfff8, 8)
extern "C" __attribute__((naked)) void func_002bfff8() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x53, 0x1e, 0x81, 0xe2, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x001012fc, 12)
extern "C" __attribute__((naked)) void crt_func_001012fc() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1, 0x03, 0x00, 0x00, 0xef, 0x1e, 0xff, 0x2f, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0010f474, 12)
extern "C" __attribute__((naked)) void func_0010f474() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x20, 0x00, 0x50, 0xe3, 0x00, 0x00, 0xa0, 0x23, 0x1e, 0xff, 0x2f, 0x21\n"
    );
}

// DECOMP_FUNC(0x0010f4b0, 12)
extern "C" __attribute__((naked)) void func_0010f4b0() {
    asm volatile(
        ".thumb\n"
        ".thumb_func\n"
        ".byte 0x20, 0x00, 0x50, 0xe3, 0x00, 0x00, 0xa0, 0x23, 0x1e, 0xff, 0x2f, 0x21\n"
    );
}

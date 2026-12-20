#include "types.h"

extern "C" u32 camp_func_002976ac(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002976ac
extern "C" u32 camp_func_0029cee4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029cee4
extern "C" u32 engine_func_002b2520(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2520
extern "C" u32 engine_func_002bb804(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bb804
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_002c5e3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5e3c
extern "C" u32 func_00124158(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00124158
extern "C" u32 func_0022cd3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022cd3c
extern "C" u32 func_0023a354(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023a354
extern "C" u32 func_0029cedc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0029cedc
extern "C" u32 func_002c01b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c01b8
extern "C" u32 func_003524a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003524a0
extern "C" u32 func_0036a2a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036a2a0
extern "C" u32 func_003ab5fc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003ab5fc
extern "C" u32 func_003e4774(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e4774
extern "C" u32 func_003e888c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e888c
extern "C" u32 func_003e896c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e896c
extern "C" u32 script_vm_func_0023ebc8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023ebc8
extern "C" u32 script_vm_func_002a497c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a497c
extern "C" u32 script_vm_func_002b49d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b49d8
extern "C" u32 script_vm_func_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf9e8
extern "C" u32 ui_func_002a7540(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a7540


// Batch 36 C: exact raw byte encodings in ARM mode; semantics are not reconstructed.

// Tail veneer at 0x00147830: reloads the global word at 0x0040B5AC, asks
// 0x002AD4F0 for the process/thread request base (returns 0x00471A84), then
// tail-branches to 0x00147C0C with (request_base, *0x0040B5AC, address, size).
// 0x00147C0C stores the pair in the CP15 TLS block and issues SVC 0x32; the
// kernel service behind that SVC is not recovered here.
extern "C" s32 func_00147830(void* address, u32 size);

// DECOMP_FUNC(0x002c25f0, 4)
extern "C" s32 engine_func_002c25f0(void* address, u32 size) {
    return func_00147830(address, size);
}

// DECOMP_FUNC(0x002c3b44, 4)
extern "C" __attribute__((naked)) void camp_func_002c3b44() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002d137c, 4)
extern "C" u32 func_002d137c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x002e4234, 4)
extern "C" u32 func_002e4234(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0029cedc(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x002f8170, 4)
extern "C" u32 func_002f8170(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00302454, 4)
extern "C" u32 func_00302454(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00340a04, 4)
extern "C" u32 func_00340a04(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003428a0, 4)
extern "C" u32 func_003428a0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003434cc, 4)
extern "C" u32 func_003434cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00348ae0, 4)
extern "C" u32 func_00348ae0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0034a4e0, 4)
extern "C" u32 func_0034a4e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0034dda0, 4)
extern "C" u32 func_0034dda0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003522e8, 4)
extern "C" u32 func_003522e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_003524a0(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00354d4c, 4)
extern "C" u32 script_vm_func_00354d4c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0023a354(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003570a0, 4)
extern "C" __attribute__((naked)) void func_003570a0() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x00363a8c, 4)
extern "C" __attribute__((naked)) void func_00363a8c() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0036ce40, 4)
extern "C" u32 func_0036ce40(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0036a2a0(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0036d8b4, 4)
extern "C" u32 func_0036d8b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0036a2a0(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0037f76c, 4)
extern "C" __attribute__((naked)) void func_0037f76c() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x0038aee0, 4)
extern "C" u32 func_0038aee0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0038bfa4, 4)
extern "C" u32 func_0038bfa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0038c0f8, 4)
extern "C" u32 func_0038c0f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0038c438, 4)
extern "C" u32 func_0038c438(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0038d598, 4)
extern "C" u32 func_0038d598(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00394938, 4)
extern "C" u32 func_00394938(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002bf9e8(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00394968, 4)
extern "C" u32 func_00394968(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00124158(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00395824, 4)
extern "C" u32 func_00395824(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00395a48, 4)
extern "C" u32 func_00395a48(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x00396084, 4)
extern "C" u32 func_00396084(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002b2520(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003a8528, 4)
extern "C" u32 func_003a8528(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0022cd3c(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003a852c, 4)
extern "C" u32 func_003a852c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0022cd3c(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003a8530, 4)
extern "C" u32 func_003a8530(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0022cd3c(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003abfa4, 4)
extern "C" u32 func_003abfa4(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_003ab5fc(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x002c01b0, 8)
extern "C" __attribute__((naked)) void func_002c01b0() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x20, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002c32f0, 8)
extern "C" u32 engine_func_002c32f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c5e3c(a0, a1, a2, 0x4u);
}

// DECOMP_FUNC(0x002c423c, 8)
extern "C" __attribute__((naked)) void func_002c423c() {
    asm volatile(
        ".arm\n"
        ".byte 0x04, 0x00, 0x80, 0xe2, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002c45b8, 8)
extern "C" __attribute__((naked)) void battle_func_002c45b8() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002c5188, 8)
extern "C" __attribute__((naked)) void ui_func_002c5188() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002c5834, 8)
extern "C" __attribute__((naked)) void engine_func_002c5834() {
    asm volatile(
        ".arm\n"
        ".byte 0x01, 0x00, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002cf06c, 8)
extern "C" u32 func_002cf06c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002b49d8(0x13u, a1, a2, a3);
}

// DECOMP_FUNC(0x002d65ac, 8)
extern "C" u32 func_002d65ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002a497c(0xeu, a1, a2, a3);
}

// DECOMP_FUNC(0x002e2f3c, 8)
extern "C" __attribute__((naked)) void func_002e2f3c() {
    asm volatile(
        ".arm\n"
        ".byte 0x10, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0x81\n"
    );
}

// DECOMP_FUNC(0x002f1430, 8)
extern "C" u32 func_002f1430(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_0029cee4(0x1u, a1, a2, a3);
}

// DECOMP_FUNC(0x002f3468, 8)
extern "C" __attribute__((naked)) void func_002f3468() {
    asm volatile(
        ".arm\n"
        ".byte 0x30, 0x00, 0x90, 0xe5, 0xef, 0x62, 0x00, 0xea\n"
    );
}

// DECOMP_FUNC(0x002fb0d8, 8)
extern "C" __attribute__((naked)) void func_002fb0d8() {
    asm volatile(
        ".arm\n"
        ".byte 0xf0, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0xb1\n"
    );
}

// DECOMP_FUNC(0x002fdef8, 8)
extern "C" __attribute__((naked)) void battle_func_002fdef8() {
    asm volatile(
        ".arm\n"
        ".byte 0x10, 0x00, 0x52, 0xe3, 0x1e, 0xff, 0x2f, 0xc1\n"
    );
}

// DECOMP_FUNC(0x0030266c, 8)
extern "C" __attribute__((naked)) void func_0030266c() {
    asm volatile(
        ".arm\n"
        ".byte 0x9c, 0x00, 0x90, 0xe5, 0x6e, 0x26, 0x00, 0xea\n"
    );
}

// DECOMP_FUNC(0x00305ad0, 8)
extern "C" __attribute__((naked)) void func_00305ad0() {
    asm volatile(
        ".arm\n"
        ".byte 0x30, 0x00, 0x90, 0xe5, 0xc3, 0x4c, 0x00, 0xea\n"
    );
}

// DECOMP_FUNC(0x00309e5c, 8)
extern "C" __attribute__((naked)) void func_00309e5c() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x00313aa4, 8)
extern "C" __attribute__((naked)) void func_00313aa4() {
    asm volatile(
        ".arm\n"
        ".byte 0x9c, 0x00, 0x90, 0xe5, 0xce, 0x14, 0x00, 0xea\n"
    );
}

// DECOMP_FUNC(0x0031bac0, 8)
extern "C" __attribute__((naked)) void func_0031bac0() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0031bc30, 8)
extern "C" __attribute__((naked)) void battle_func_0031bc30() {
    asm volatile(
        ".arm\n"
        ".byte 0x40, 0x00, 0x52, 0xe3, 0x1e, 0xff, 0x2f, 0xc1\n"
    );
}

// DECOMP_FUNC(0x00338e08, 8)
extern "C" __attribute__((naked)) void camp_func_00338e08() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0xb1\n"
    );
}

// DECOMP_FUNC(0x0033b6e0, 8)
extern "C" __attribute__((naked)) void script_vm_func_0033b6e0() {
    asm volatile(
        ".arm\n"
        ".byte 0x0b, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0xa1\n"
    );
}

// DECOMP_FUNC(0x003418f4, 8)
extern "C" __attribute__((naked)) void engine_func_003418f4() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0xb1\n"
    );
}

// DECOMP_FUNC(0x00343ce4, 8)
extern "C" __attribute__((naked)) void engine_func_00343ce4() {
    asm volatile(
        ".arm\n"
        ".byte 0x20, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x21\n"
    );
}

// DECOMP_FUNC(0x00343d40, 8)
extern "C" __attribute__((naked)) void engine_func_00343d40() {
    asm volatile(
        ".arm\n"
        ".byte 0x20, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x21\n"
    );
}

// DECOMP_FUNC(0x00343d94, 8)
extern "C" __attribute__((naked)) void func_00343d94() {
    asm volatile(
        ".arm\n"
        ".byte 0x20, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0x21\n"
    );
}

// DECOMP_FUNC(0x00346d30, 8)
extern "C" u32 func_00346d30(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a1, a1, a2, a3);
}

// DECOMP_FUNC(0x00348a14, 8)
extern "C" u32 func_00348a14(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a1, a1, a2, a3);
}

// DECOMP_FUNC(0x0034b3d4, 8)
extern "C" u32 func_0034b3d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002c4360(a1, a1, a2, a3);
}

// DECOMP_FUNC(0x0034ed9c, 8)
extern "C" __attribute__((naked)) void func_0034ed9c() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0xb1\n"
    );
}

// DECOMP_FUNC(0x0034ee20, 8)
extern "C" __attribute__((naked)) void func_0034ee20() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x1e, 0xff, 0x2f, 0xb1\n"
    );
}

// DECOMP_FUNC(0x0034fb9c, 8)
extern "C" __attribute__((naked)) void func_0034fb9c() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x52, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0034fbd8, 8)
extern "C" __attribute__((naked)) void func_0034fbd8() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x52, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x00354f48, 8)
extern "C" u32 func_00354f48(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_002bb804((a0 + 0x4u), a1, a2, a3);
}

// DECOMP_FUNC(0x003715dc, 8)
extern "C" __attribute__((naked)) void func_003715dc() {
    asm volatile(
        ".arm\n"
        ".byte 0x03, 0x00, 0x52, 0xe1, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x00379bcc, 8)
extern "C" __attribute__((naked)) void func_00379bcc() {
    asm volatile(
        ".arm\n"
        ".byte 0x0c, 0x00, 0x90, 0xe5, 0xfd, 0x0f, 0xfd, 0xea\n"
    );
}

// DECOMP_FUNC(0x00385cbc, 8)
extern "C" u32 script_vm_func_00385cbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_002976ac(0x27u, a1, a2, a3);
}

// DECOMP_FUNC(0x00385cfc, 8)
extern "C" u32 script_vm_func_00385cfc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_002976ac(0x26u, a1, a2, a3);
}

// DECOMP_FUNC(0x00385d04, 8)
extern "C" u32 script_vm_func_00385d04(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_002976ac(0x28u, a1, a2, a3);
}

// DECOMP_FUNC(0x00385d0c, 8)
extern "C" u32 func_00385d0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_0023ebc8(0x26u, a1, a2, a3);
}

// DECOMP_FUNC(0x00385d2c, 8)
extern "C" u32 func_00385d2c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_0023ebc8(0x28u, a1, a2, a3);
}

// DECOMP_FUNC(0x003883c0, 8)
extern "C" __attribute__((naked)) void func_003883c0() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x53, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x003951ec, 8)
extern "C" u32 shop_func_003951ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002b49d8(0xfu, a1, a2, a3);
}

// DECOMP_FUNC(0x003986c0, 8)
extern "C" __attribute__((naked)) void ui_func_003986c0() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x10, 0xa0, 0xe3, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x00398cbc, 8)
extern "C" __attribute__((naked)) void func_00398cbc() {
    asm volatile(
        ".arm\n"
        ".byte 0x01, 0x00, 0x71, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x003a0bb0, 8)
extern "C" u32 engine_func_003a0bb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return ui_func_002a7540(0x0u, a1, a2, a3);
}

// DECOMP_FUNC(0x003bbcc8, 8)
extern "C" u32 script_vm_func_003bbcc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_0023ebc8(0x33u, a1, a2, a3);
}

// DECOMP_FUNC(0x003bbd14, 8)
extern "C" u32 script_vm_func_003bbd14(u32 a0, u32 a1, u32 a2, u32 a3) {
    return camp_func_002976ac(0x33u, a1, a2, a3);
}

// DECOMP_FUNC(0x003bbd1c, 8)
extern "C" u32 func_003bbd1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return script_vm_func_002a497c(0x33u, a1, a2, a3);
}

// DECOMP_FUNC(0x003c1d40, 8)
extern "C" __attribute__((naked)) void script_vm_func_003c1d40() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0xd1\n"
    );
}

// DECOMP_FUNC(0x003c2538, 8)
extern "C" __attribute__((naked)) void script_vm_func_003c2538() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0xd1\n"
    );
}

// DECOMP_FUNC(0x003c3034, 8)
extern "C" u32 func_003c3034(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_002c01b8(a0, a1, 0x1u, a3);
}

// DECOMP_FUNC(0x003c303c, 8)
extern "C" u32 func_003c303c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_002c01b8(a0, a1, 0x3u, a3);
}

// DECOMP_FUNC(0x003c3210, 8)
extern "C" __attribute__((naked)) void func_003c3210() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0xb1\n"
    );
}

// DECOMP_FUNC(0x003c3460, 8)
extern "C" __attribute__((naked)) void func_003c3460() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x003d664c, 8)
extern "C" __attribute__((naked)) void func_003d664c() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0xb1\n"
    );
}

// DECOMP_FUNC(0x003e5184, 8)
extern "C" u32 func_003e5184(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_003e4774(a0, a1, a2, 0x1u);
}

// DECOMP_FUNC(0x003e8b20, 8)
extern "C" u32 func_003e8b20(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_003e896c(a0, a1, a2, 0x3u);
}

// DECOMP_FUNC(0x003e8b28, 8)
extern "C" u32 func_003e8b28(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_003e888c(a0, a1, a2, 0x3u);
}

// DECOMP_FUNC(0x003fb4ec, 8)
extern "C" __attribute__((naked)) void func_003fb4ec() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002e8278, 12)
extern "C" __attribute__((naked)) void func_002e8278() {
    asm volatile(
        ".arm\n"
        ".byte 0x02, 0x0a, 0x80, 0xed, 0x30, 0x00, 0x90, 0xe5, 0x4c, 0xc5, 0xfc, 0xea\n"
    );
}

// DECOMP_FUNC(0x002f88f0, 12)
extern "C" __attribute__((naked)) void func_002f88f0() {
    asm volatile(
        ".arm\n"
        ".byte 0x02, 0x0a, 0x80, 0xed, 0x9c, 0x00, 0x90, 0xe5, 0xae, 0x83, 0xfc, 0xea\n"
    );
}

// DECOMP_FUNC(0x0030a818, 12)
extern "C" __attribute__((naked)) void camp_func_0030a818() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x00, 0x00, 0x51, 0x13, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x003292a0, 12)
extern "C" __attribute__((naked)) void func_003292a0() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x9f, 0xe5, 0xc1, 0x63, 0xfc, 0xea, 0x4b, 0x01, 0x00, 0x00\n"
    );
}

// DECOMP_FUNC(0x0032938c, 12)
extern "C" __attribute__((naked)) void func_0032938c() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x9f, 0xe5, 0x86, 0x63, 0xfc, 0xea, 0x0b, 0x01, 0x00, 0x00\n"
    );
}

// DECOMP_FUNC(0x0033d62c, 12)
extern "C" __attribute__((naked)) void func_0033d62c() {
    asm volatile(
        ".arm\n"
        ".byte 0x10, 0xc0, 0x90, 0xe5, 0x00, 0x00, 0x5c, 0xe3, 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x0034232c, 12)
extern "C" __attribute__((naked)) void unite_func_0034232c() {
    asm volatile(
        ".arm\n"
        ".byte 0x6e, 0x00, 0x50, 0xe3, 0x00, 0x00, 0xa0, 0x23, 0x1e, 0xff, 0x2f, 0x21\n"
    );
}

// DECOMP_FUNC(0x00351d54, 12)
extern "C" __attribute__((naked)) void func_00351d54() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x9f, 0xe5, 0x05, 0x3a, 0x00, 0xea, 0xac, 0x1b, 0x47, 0x00\n"
    );
}

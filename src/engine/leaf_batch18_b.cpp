#include "types.h"

extern "C" u32 camp_func_00290a4c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00290a4c
extern "C" u32 engine_func_002bd630(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bd630
extern "C" u32 engine_func_002bf85c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf85c
extern "C" u32 func_0014699c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0014699c
extern "C" u32 func_002b5058(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b5058
extern "C" u32 func_0037c490(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0037c490
extern "C" u32 func_003e6a80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003e6a80
extern "C" u32 func_003f6d54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003f6d54
extern "C" u32 shop_func_00297178(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00297178


extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 camp_func_002a0640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a0640
extern "C" u32 camp_func_003bf674(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003bf674
extern "C" u32 crt_func_001023e0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001023e0
extern "C" u32 engine_func_0010fc00(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010fc00
extern "C" u32 engine_func_002310d8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002310d8
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002bdbcc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bdbcc
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 func_00106d78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00106d78
extern "C" u32 func_00223a18(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00223a18
extern "C" u32 func_0025c1dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0025c1dc
extern "C" u32 nn_sdk_func_0010fed8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010fed8
extern "C" u32 script_vm_func_002458d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002458d4
extern "C" u32 script_vm_func_0024ecc0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024ecc0
extern "C" u32 script_vm_func_00255398(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00255398
extern "C" u32 script_vm_func_0027dbfc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027dbfc
extern "C" u32 script_vm_func_002899c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002899c4
extern "C" u32 script_vm_func_00295780(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00295780
extern "C" u32 script_vm_func_002b6700(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b6700
extern "C" u32 ui_func_00282b94(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00282b94
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002a63f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a63f8


// Call targets are declared by ledger name so the ARM CALL relocations remain
// explicit and can be checked against their known code addresses.
extern "C" __attribute__((pcs("aapcs"))) u32 AsdLoadFile_func_002ae6c8(
    const char* name, u32* out_status, u32 flags, void* owner, f32 scale, u32 size);
extern "C" void AsdSequence_func_002c59b8();
extern "C" void camp_func_0022e4e8();
extern "C" void camp_func_002c0144();
extern "C" void engine_func_00266d70();
extern "C" uint32_t engine_func_00286928(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
extern "C" void engine_func_002c5e3c();
extern "C" void func_0013728c();
extern "C" void func_0013aaf0();
extern "C" void func_001477bc();
extern "C" void func_00147930();
extern "C" void func_00147b4c();
extern "C" void func_0014f42c();
extern "C" void func_002a6d94();
extern "C" void func_002a7094();
extern "C" void func_002e05bc();
extern "C" void func_002e1ac8();
extern "C" void func_0035230c();
extern "C" void func_00352368();
extern "C" void func_0035242c();
extern "C" void func_00352508();
extern "C" void func_00356c48();
extern "C" void func_00356c78();
extern "C" void func_0035a288();
extern "C" void func_003f73b8();
extern "C" void nn_sdk_func_00239c50();
extern "C" void nn_sdk_func_002bbcdc();
extern "C" void script_vm_func_002b66ec();
extern "C" void ui_func_00254ff0();
extern "C" void ui_func_002c0b94();

// DECOMP_FUNC(0x00398b3c, 28)
extern "C" u32 func_00398b3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = shop_func_00297178(a0, 0x9u, a2, a3);
    *reinterpret_cast<u8*>(a0) = static_cast<u8>(0x1u);
    return 0x1u;
}

// DECOMP_FUNC(0x003bb570, 28)
extern "C" u32 ui_func_003bb570(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002a63f8(0x2au, 0x0u, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    return t1;
}

// DECOMP_FUNC(0x003bf77c, 28)
extern "C" u32 ui_func_003bf77c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = ui_func_00282b94(t0, a0, 0u, 0u);
    return 0x0u;
}

// DECOMP_FUNC(0x003e7324, 28)
extern "C" u32 func_003e7324(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x3cu)));
    u32 t2 = func_003e6a80(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    return t3;
}

// DECOMP_FUNC(0x003f74e0, 28)
extern "C" __attribute__((naked)) void func_003f74e0() {
    asm volatile(
        "push {r3, lr}\n"
        "ldr ip, [r1]\n"
        "mov r3, r2\n"
        "mov r2, sp\n"
        "str ip, [sp]\n"
        "bl func_003f73b8\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x001023c0, 32)
extern "C" u32 crt_func_001023c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = nn_sdk_func_0010fed8(a0, a1, a2, a3);
    u32 t1 = func_00106d78(0x0u, 0u, 0u, 0u);
    u32 t2 = crt_func_001023e0(0x0u, 0u, 0u, 0u);
    u32 t3 = engine_func_0010fc00(t2, 0u, 0u, 0u);
    return t3;
}

// DECOMP_FUNC(0x00111aa0, 32)
extern "C" u32 engine_func_00111aa0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    if (t0 == 0x0u) return t0;
    u32 t1 = engine_func_002bf85c(t0, a1, a2, a3);
    u32 t2 = (t1 != 0x0u) ? (0x1u) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00121890, 32)
extern "C" u32 func_00121890(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002b5058(a0, a1, a2, a3);
    u32 t1 = (a0 + 0xb4u);
    u32 t2 = func_002b5058(t1, 0u, 0u, 0u);
    *reinterpret_cast<u8*>((a0 + 0x18du)) = static_cast<u8>(0x0u);
    return 0x0u;
}

// DECOMP_FUNC(0x001376a4, 32)
extern "C" __attribute__((naked)) void func_001376a4() {
    asm volatile(
        "push {r4, r5, lr}\n"
        "sub sp, sp, #0xc\n"
        "add lr, sp, #0x18\n"
        "ldm lr, {r4, r5, ip}\n"
        "stm sp, {r4, r5, ip}\n"
        "bl func_0013aaf0\n"
        "add sp, sp, #0xc\n"
        "pop {r4, r5, pc}\n"
    );
}

// DECOMP_FUNC(0x0014293c, 32)
extern "C" __attribute__((naked)) void battle_func_0014293c() {
    asm volatile(
        "push {r4, r5, lr}\n"
        "sub sp, sp, #0xc\n"
        "add lr, sp, #0x18\n"
        "ldm lr, {r4, r5, ip}\n"
        "stm sp, {r4, r5, ip}\n"
        "bl func_00147b4c\n"
        "add sp, sp, #0xc\n"
        "pop {r4, r5, pc}\n"
    );
}

// DECOMP_FUNC(0x0014295c, 32)
extern "C" __attribute__((naked)) void battle_func_0014295c() {
    asm volatile(
        "push {r4, r5, r6, lr}\n"
        "sub sp, sp, #0x10\n"
        "add lr, sp, #0x20\n"
        "ldm lr, {r4, r5, r6, ip}\n"
        "stm sp, {r4, r5, r6, ip}\n"
        "bl func_001477bc\n"
        "add sp, sp, #0x10\n"
        "pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x0014297c, 32)
extern "C" __attribute__((naked)) void battle_func_0014297c() {
    asm volatile(
        "push {r4, r5, r6, lr}\n"
        "sub sp, sp, #0x10\n"
        "add lr, sp, #0x20\n"
        "ldm lr, {r4, r5, r6, ip}\n"
        "stm sp, {r4, r5, r6, ip}\n"
        "bl func_00147930\n"
        "add sp, sp, #0x10\n"
        "pop {r4, r5, r6, pc}\n"
    );
}

// DECOMP_FUNC(0x00145e7c, 32)
extern "C" __attribute__((naked)) void nn_sdk_func_00145e7c() {
    asm volatile(
        "push {r3, r4, r5, lr}\n"
        "mov r4, r0\n"
        "bl nn_sdk_func_002bbcdc\n"
        "str r0, [sp]\n"
        "mov r1, r4\n"
        "mov r0, sp\n"
        "bl func_0014f42c\n"
        "pop {r3, r4, r5, pc}\n"
    );
}

// DECOMP_FUNC(0x0014d210, 32)
extern "C" __attribute__((naked)) void func_0014d210() {
    asm volatile(
        "push {r3, lr}\n"
        "mov r2, #1\n"
        "mov r1, sp\n"
        "add r0, r0, #4\n"
        "bl func_002a6d94\n"
        "cmp r0, #0\n"
        "ldrne r0, [sp]\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x00152054, 32)
extern "C" __attribute__((naked)) void func_00152054() {
    asm volatile(
        "push {r3, lr}\n"
        "mov r2, #0\n"
        "mov r1, sp\n"
        "add r0, r0, #0xc\n"
        "bl func_002a6d94\n"
        "cmp r0, #0\n"
        "ldrne r0, [sp]\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x001557bc, 32)
extern "C" __attribute__((naked)) void engine_func_001557bc() {
    asm volatile(
        "push {r3, lr}\n"
        "mov r2, #1\n"
        "mov r1, sp\n"
        "add r0, r0, #8\n"
        "bl func_002a6d94\n"
        "cmp r0, #0\n"
        "ldrne r0, [sp]\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x0019203c, 32)
extern "C" __attribute__((naked)) void engine_func_0019203c() {
    asm volatile(
        "push {r3, lr}\n"
        "mov r0, #0\n"
        "strb r0, [sp]\n"
        "mov r2, #1\n"
        "mov r1, sp\n"
        "mov r0, #0x17\n"
        "bl AsdSequence_func_002c59b8\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x001c34ac, 32)
extern "C" u32 engine_func_001c34ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = camp_func_002a0640(t0, 0x0u, 0x3cu, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x001d3a9c, 32)
extern "C" __attribute__((naked)) void func_001d3a9c() {
    asm volatile(
        "mov r0, #0\n"
        "push {r4, lr}\n"
        "bl engine_func_00266d70\n"
        "vmov.f32 s1, s0\n"
        "vsqrt.f32 s0, s1\n"
        "bl func_002e05bc\n"
        "mov r0, #1\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x001f5e18, 32)
extern "C" __attribute__((naked)) void engine_func_001f5e18() {
    asm volatile(
        "push {r3, lr}\n"
        "mov r0, #0\n"
        "str r0, [sp]\n"
        "mov r2, #4\n"
        "mov r1, sp\n"
        "mov r0, #0x15\n"
        "bl AsdSequence_func_002c59b8\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x001fc4d4, 32)
extern "C" u32 engine_func_001fc4d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_002899c4(t0, 0x1u, 0x1u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0020ea60, 32)
extern "C" u32 engine_func_0020ea60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_002899c4(t0, 0x0u, 0x1u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00220c3c, 32)
extern "C" u32 func_00220c3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_0024ecc0(a0, 0x0u, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (0x0u);
    return t1;
}

// DECOMP_FUNC(0x0022a5d8, 32)
extern "C" __attribute__((naked)) void battle_func_0022a5d8() {
    asm volatile(
        "push {r4, lr}\n"
        "bl ui_func_00254ff0\n"
        "cmp r0, #0\n"
        "ldrne r0, [r0, #0x208]\n"
        "cmpne r0, #0\n"
        "movne r0, #1\n"
        "beq .L_18b_0022a5d8_0022a5f4\n"
        ".L_18b_0022a5d8_0022a5f4:\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00231b54, 32)
extern "C" __attribute__((naked)) void func_00231b54() {
    asm volatile(
        "mov r0, #0\n"
        "push {r3, lr}\n"
        "mov r3, #0xf0\n"
        "mov r2, #0x140\n"
        "mov r1, r0\n"
        "str r0, [sp]\n"
        "bl camp_func_002c0144\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x0025506c, 32)
extern "C" __attribute__((naked)) void script_vm_func_0025506c() {
    asm volatile(
        "push {r4, lr}\n"
        "sub sp, sp, #8\n"
        "mov ip, #0\n"
        "ldr r4, [sp, #0x10]\n"
        "stm sp, {r4, ip}\n"
        "bl engine_func_00286928\n"
        "add sp, sp, #8\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00269e34, 32)
extern "C" __attribute__((naked)) void script_vm_func_00269e34() {
    asm volatile(
        "mov r2, r1\n"
        "mov r1, r0\n"
        "push {r3, lr}\n"
        "mov r0, sp\n"
        "bl camp_func_0022e4e8\n"
        "ldrh r0, [sp]\n"
        "lsr r0, r0, #0xa\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x00273bdc, 32)
extern "C" __attribute__((naked)) void script_vm_func_00273bdc() {
    asm volatile(
        "push {r4, lr}\n"
        "mov r4, r0\n"
        "bl ui_func_002c0b94\n"
        "vldmia r4, {s0, s1, s2, s3, s4, s5}\n"
        "add r0, r0, #0x24800\n"
        "add r0, r0, #0x384\n"
        "vstmia r0, {s0, s1, s2, s3, s4, s5}\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x002854ec, 32)
extern "C" __attribute__((naked)) void script_vm_func_002854ec() {
    asm volatile(
        "push {r4, lr}\n"
        "mov r4, r0\n"
        "bl engine_func_002c2b1c\n"
        "cmp r4, #0\n"
        "movne r1, #1\n"
        "moveq r1, #0\n"
        "strb r1, [r0, #0x1c]\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00287adc, 32)
extern "C" u32 script_vm_func_00287adc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x202u)));
    u32 t3 = (t2 & 0x2u);
    u32 t4 = (t3 >> 0x1u);
    return t4;
}

// DECOMP_FUNC(0x00295fac, 32)
extern "C" __attribute__((naked)) void script_vm_func_00295fac() {
    asm volatile(
        "push {r4, lr}\n"
        "mov r4, r0\n"
        "bl script_vm_func_002b66ec\n"
        "ldrh r0, [r0, #0x72]\n"
        "mov r1, #1\n"
        "ands r0, r0, r1, lsl r4\n"
        "movne r0, #1\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00297704, 32)
extern "C" __attribute__((minsize)) u32 script_vm_func_00297704(
    const char* name, u32* out_status, u32 flags, u32 /* ignored_r3 */) {
    asm volatile("" : : : "r9", "r10");
    return AsdLoadFile_func_002ae6c8(name, out_status, flags, nullptr, 0.0f, 4);
}

// DECOMP_FUNC(0x00299064, 32)
extern "C" u32 script_vm_func_00299064(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x200u)));
    u32 t3 = (t2 & 0x2u);
    u32 t4 = (t3 >> 0x1u);
    return t4;
}

// DECOMP_FUNC(0x0029909c, 32)
extern "C" u32 script_vm_func_0029909c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b6700(a0, a1, a2, a3);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x7u)));
    u32 t2 = (t1 & 0x2u);
    u32 t3 = (t2 >> 0x1u);
    return t3;
}

// DECOMP_FUNC(0x002990bc, 32)
extern "C" u32 script_vm_func_002990bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + (a0 << 0x2u));
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u8*>((t1 + 0x200u)));
    u32 t3 = (t2 & 0x8u);
    u32 t4 = (t3 >> 0x3u);
    return t4;
}

// DECOMP_FUNC(0x002b3378, 32)
extern "C" u32 func_002b3378(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x18u);
    u32 t1 = func_0014699c(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x54u)));
    u32 t3 = (t2 - 0x1u);
    *reinterpret_cast<u32*>((a0 + 0x54u)) = static_cast<u32>(t3);
    return t3;
}

// DECOMP_FUNC(0x002b67c0, 32)
extern "C" __attribute__((naked)) void engine_func_002b67c0() {
    asm volatile(
        "push {r4, lr}\n"
        "sub sp, sp, #8\n"
        "mov ip, #4\n"
        "ldr r4, [sp, #0x10]\n"
        "stm sp, {r4, ip}\n"
        "bl AsdLoadFile_func_002ae6c8\n"
        "add sp, sp, #8\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x002c4afc, 32)
extern "C" __attribute__((naked)) void ui_func_002c4afc() {
    asm volatile(
        "push {r3, lr}\n"
        "mov r1, #0\n"
        "str r1, [sp]\n"
        "mov r3, #0x80\n"
        "mov r2, #1\n"
        "mov r1, sp\n"
        "bl engine_func_002c5e3c\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x002d298c, 32)
extern "C" u32 engine_func_002d298c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = (static_cast<s32>(a0) < static_cast<s32>(0x40u)) ? ((t0 + a0)) : (t0);
    if (static_cast<s32>(a0) < static_cast<s32>(0x40u)) { *reinterpret_cast<u8*>((t1 + 0xbd8u)) = static_cast<u8>(a1); }
    return t1;
}

// DECOMP_FUNC(0x002fffcc, 32)
extern "C" u32 engine_func_002fffcc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x1u) : (t0);
    u32 t2 = script_vm_func_00295780(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b448, 32)
extern "C" u32 ui_func_0030b448(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x4000u);
    u32 t2 = (t1 + 0x9c0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    u32 t4 = battle_func_0028df54(t3, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b558, 32)
extern "C" u32 script_vm_func_0030b558(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_0027dbfc(a0, a1, a2, a3);
    u32 t1 = (t0 == 0x4u) ? (0x1u) : (t0);
    u32 t2 = (t0 != 0x4u) ? (0x0u) : (t1);
    u32 t3 = battle_func_0028df54(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b624, 32)
extern "C" u32 engine_func_0030b624(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = script_vm_func_002458d4(t1, 0u, 0u, 0u);
    u32 t3 = battle_func_0028df54(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00312614, 32)
extern "C" u32 battle_func_00312614(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0025c1dc(a0, a1, a2, a3);
    u32 t1 = (t0 >= 0xe10u) ? (0x1u) : (t0);
    u32 t2 = (t0 < 0xe10u) ? (0x0u) : (t1);
    u32 t3 = battle_func_0028df54(t2, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0031872c, 32)
extern "C" u32 engine_func_0031872c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = script_vm_func_00255398(t0, 0x3u, 0u, 0u);
    u32 t2 = battle_func_0028df54(t1, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00318a14, 32)
extern "C" u32 battle_func_00318a14(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_003bf674(a0, a1, a2, a3);
    u32 t1 = func_00223a18(t0, 0u, 0u, 0u);
    u32 t2 = battle_func_0028df54(t0, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x0033424c, 32)
extern "C" __attribute__((naked)) void script_vm_func_0033424c() {
    asm volatile(
        "push {r4, lr}\n"
        "mov r4, r0\n"
        "bl script_vm_func_002b66ec\n"
        "ldrh r1, [r0, #0x72]\n"
        "mov r2, #1\n"
        "orr r1, r1, r2, lsl r4\n"
        "strh r1, [r0, #0x72]\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x0033b570, 32)
extern "C" __attribute__((naked)) void func_0033b570() {
    asm volatile(
        "push {r4, lr}\n"
        "mov r4, #0\n"
        ".L_18b_0033b570_0033b578:\n"
        "mov r0, r4\n"
        "bl func_002e1ac8\n"
        "add r4, r4, #1\n"
        "cmp r4, #0xc\n"
        "blt .L_18b_0033b570_0033b578\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x00349758, 32)
extern "C" u32 func_00349758(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x4u);
    u32 t1 = engine_func_002bdbcc(t0, a1, a2, a3);
    u32 t2 = engine_func_002bdbcc(a0, 0u, 0u, 0u);
    return a0;
}

// DECOMP_FUNC(0x00351d60, 32)
extern "C" u32 func_00351d60(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = func_003f6d54(t0, a1, a2, a3);
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x00352288, 32)
extern "C" __attribute__((naked)) void func_00352288() {
    asm volatile(
        "str lr, [sp, #-4]!\n"
        "sub sp, sp, #0xc\n"
        "add lr, sp, #0x10\n"
        "ldm lr, {r1, ip}\n"
        "stm sp, {r1, ip}\n"
        "bl func_0035230c\n"
        "add sp, sp, #0xc\n"
        "pop {pc}\n"
    );
}

// DECOMP_FUNC(0x003522a8, 32)
extern "C" __attribute__((naked)) void func_003522a8() {
    asm volatile(
        "push {r4, lr}\n"
        "sub sp, sp, #8\n"
        "add lr, sp, #0x10\n"
        "ldm lr, {r4, ip}\n"
        "stm sp, {r4, ip}\n"
        "bl func_00352368\n"
        "add sp, sp, #8\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x003522c8, 32)
extern "C" __attribute__((naked)) void func_003522c8() {
    asm volatile(
        "push {r4, r5, lr}\n"
        "sub sp, sp, #0xc\n"
        "add lr, sp, #0x18\n"
        "ldm lr, {r4, r5, ip}\n"
        "stm sp, {r4, r5, ip}\n"
        "bl func_0035242c\n"
        "add sp, sp, #0xc\n"
        "pop {r4, r5, pc}\n"
    );
}

// DECOMP_FUNC(0x003522ec, 32)
extern "C" __attribute__((naked)) void func_003522ec() {
    asm volatile(
        "push {r4, lr}\n"
        "sub sp, sp, #0x10\n"
        "add lr, sp, #0x18\n"
        "ldm lr, {r3, r4, ip}\n"
        "stm sp, {r3, r4, ip}\n"
        "bl func_00352508\n"
        "add sp, sp, #0x10\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x003563a4, 32)
extern "C" __attribute__((naked)) void func_003563a4() {
    asm volatile(
        "push {r3, r4, r5, lr}\n"
        "mov r4, r1\n"
        "bl nn_sdk_func_00239c50\n"
        "str r0, [sp]\n"
        "mov r1, r4\n"
        "mov r0, sp\n"
        "bl func_00356c78\n"
        "pop {r3, r4, r5, pc}\n"
    );
}

// DECOMP_FUNC(0x003563c4, 32)
extern "C" __attribute__((naked)) void func_003563c4() {
    asm volatile(
        "push {r3, r4, r5, lr}\n"
        "mov r4, r1\n"
        "bl nn_sdk_func_00239c50\n"
        "str r0, [sp]\n"
        "mov r1, r4\n"
        "mov r0, sp\n"
        "bl func_00356c48\n"
        "pop {r3, r4, r5, pc}\n"
    );
}

// DECOMP_FUNC(0x0035a2c4, 32)
extern "C" __attribute__((naked)) void func_0035a2c4() {
    asm volatile(
        "mov r0, r0\n"
        "push {r3, lr}\n"
        "mov r0, #0\n"
        "strb r0, [sp]\n"
        "mov r0, sp\n"
        "bl func_0035a288\n"
        "ldrb r0, [sp]\n"
        "pop {r3, pc}\n"
    );
}

// DECOMP_FUNC(0x00374240, 32)
extern "C" __attribute__((naked)) void func_00374240() {
    asm volatile(
        "str lr, [sp, #-4]!\n"
        "sub sp, sp, #0x14\n"
        "add ip, sp, #0x18\n"
        "vldmia ip, {s0, s1, s2, s3}\n"
        "vstmia sp, {s0, s1, s2, s3}\n"
        "bl func_0013728c\n"
        "add sp, sp, #0x14\n"
        "pop {pc}\n"
    );
}

// DECOMP_FUNC(0x0037e834, 32)
extern "C" u32 func_0037e834(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002bd630(a0, a1, a2, a3);
    u32 t1 = (a0 + 0x50u);
    u32 t2 = func_0037c490(t0, t1, 0u, 0u);
    *reinterpret_cast<u8*>((a0 + 0xdu)) = static_cast<u8>(0x1u);
    return 0x1u;
}

// DECOMP_FUNC(0x0037f8c0, 32)
extern "C" u32 func_0037f8c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002bd630(a0, a1, a2, a3);
    u32 t1 = (a0 + 0x50u);
    u32 t2 = func_0037c490(t0, t1, 0u, 0u);
    *reinterpret_cast<u8*>((a0 + 0xdu)) = static_cast<u8>(0x1u);
    return 0x1u;
}

// DECOMP_FUNC(0x00381cd0, 32)
extern "C" u32 engine_func_00381cd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((a0 + 0x9u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x8u)) = static_cast<u8>(0x0u);
    u32 t0 = camp_func_00290a4c(0x0u, a1, a2, a3);
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(t0);
    return t0;
}

// DECOMP_FUNC(0x0038a164, 32)
extern "C" __attribute__((naked)) void func_0038a164() {
    asm volatile(
        "mov r2, r1\n"
        "mov r1, #0xc\n"
        "push {r4, lr}\n"
        "bl func_002a7094\n"
        "cmp r0, #0\n"
        "movne r1, #0\n"
        "strbne r1, [r0, #0xd]\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x0038a344, 32)
extern "C" __attribute__((naked)) void func_0038a344() {
    asm volatile(
        "mov r2, r1\n"
        "mov r1, #0x10\n"
        "push {r4, lr}\n"
        "bl func_002a7094\n"
        "cmp r0, #0\n"
        "movne r1, #0\n"
        "strbne r1, [r0, #0xd]\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x0039ff40, 32)
extern "C" u32 func_0039ff40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002310d8(a0, a1, a2, a3);
    u32 t1 = engine_func_002310d8(a1, 0u, 0u, 0u);
    u32 t2 = (t1 - t0);
    return t2;
}

// DECOMP_FUNC(0x003a0274, 32)
extern "C" u32 func_003a0274(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002310d8(a0, a1, a2, a3);
    u32 t1 = engine_func_002310d8(a1, 0u, 0u, 0u);
    u32 t2 = (t0 - t1);
    return t2;
}

// DECOMP_FUNC(0x003a65c4, 32)
extern "C" u32 func_003a65c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002310d8(a0, a1, a2, a3);
    u32 t1 = engine_func_002310d8(a1, 0u, 0u, 0u);
    u32 t2 = (t0 - t1);
    return t2;
}

// DECOMP_FUNC(0x003a6718, 32)
extern "C" u32 func_003a6718(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002310d8(a0, a1, a2, a3);
    u32 t1 = engine_func_002310d8(a1, 0u, 0u, 0u);
    u32 t2 = (t0 - t1);
    return t2;
}

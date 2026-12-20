#include "types.h"

// DECOMP_FUNC(0x0037b370, 20)
extern "C" __attribute__((naked)) void func_0037b370() {
    asm volatile(
        "cmp r0, #0\n"
        "cmpne r0, #1\n"
        "movne r0, #3\n"
        "beq .L_func_0037b370_0037b380\n"
        ".L_func_0037b370_0037b380:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x00138f44, 24)
extern "C" __attribute__((naked)) void ui_func_00138f44() {
    asm volatile(
        "mov r1, #1\n"
        ".L_ui_func_00138f44_00138f48:\n"
        "ldrex r2, [r0]\n"
        "strex r3, r1, [r0]\n"
        "cmp r3, #0\n"
        "bne .L_ui_func_00138f44_00138f48\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x00235ddc, 24)
extern "C" u32 func_00235ddc(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 == 0x0u) return a0;
    *reinterpret_cast<u32*>((a0 + 0x12cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x130u)) = static_cast<u32>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x003bcbe0, 24)
extern "C" __attribute__((naked)) void camp_func_003bcbe0() {
    asm volatile(
        "cmp r0, #0\n"
        "ldrhne r0, [r0, #0x46]\n"
        "cmpne r0, #0\n"
        "movne r0, #1\n"
        "beq .L_camp_func_003bcbe0_003bcbf4\n"
        ".L_camp_func_003bcbe0_003bcbf4:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x003c9328, 28)
extern "C" u32 camp_func_003c9328(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>((a0 + 0x132u)) = static_cast<u8>(a1);
    if (a2 == 0x0u) return a0;
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a2));
    u32 t1 = (a0 + 0x100u);
    *reinterpret_cast<u16*>((t1 + 0x34u)) = static_cast<u16>(t0);
    return t1;
}

// DECOMP_FUNC(0x00234a1c, 32)
extern "C" u32 func_00234a1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x45u)));
    u32 t1 = (t0 == 0x0u) ? (0x0u) : (a0);
    if (t0 == 0x0u) return t1;
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x48u)));
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00235dbc, 32)
extern "C" u32 func_00235dbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const s8*>((a0 + 0x17u)));
    if (t0 == a1) return a0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x20u)));
    *reinterpret_cast<u8*>((a0 + 0x17u)) = static_cast<u8>(a1);
    u32 t2 = (t1 | 0x2u);
    *reinterpret_cast<u16*>((a0 + 0x20u)) = static_cast<u16>(t2);
    return a0;
}

// DECOMP_FUNC(0x0024c5ec, 32)
extern "C" u32 engine_func_0024c5ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x28u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x20u)));
    if (t0 != 0x0u) return t1;
    u32 t2 = (t1 != 0x0u) ? ((t1 + a0)) : (t1);
    return t2;
}

// DECOMP_FUNC(0x0024c60c, 32)
extern "C" u32 engine_func_0024c60c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x18u)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x10u)));
    if (t0 != 0x0u) return t1;
    u32 t2 = (t1 != 0x0u) ? ((t1 + a0)) : (t1);
    return t2;
}

// DECOMP_FUNC(0x00295760, 32)
extern "C" u32 script_vm_func_00295760(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 == 0x0u) return a0;
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0xeu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x10u)));
    *reinterpret_cast<u16*>((a0 + 0x2au)) = static_cast<u16>(t0);
    *reinterpret_cast<u16*>((a0 + 0x2cu)) = static_cast<u16>(t1);
    return 0x1u;
}

// DECOMP_FUNC(0x002ae16c, 32)
extern "C" __attribute__((naked)) void engine_func_002ae16c() {
    asm volatile(
        "cmp r0, #0\n"
        "ldrne r0, [r0, #8]\n"
        "cmpne r0, #0\n"
        "beq .L_engine_func_002ae16c_002ae188\n"
        "ldr r0, [r0, #4]\n"
        "cmp r0, #0\n"
        "movne r0, #1\n"
        ".L_engine_func_002ae16c_002ae188:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x002c1a28, 32)
extern "C" __attribute__((naked)) void engine_func_002c1a28() {
    asm volatile(
        "cmp r0, #0\n"
        "mov r1, #0\n"
        "beq .L_engine_func_002c1a28_002c1a40\n"
        "ldr r0, [r0, #0x90]\n"
        "and r0, r0, #2\n"
        "lsr r1, r0, #1\n"
        ".L_engine_func_002c1a28_002c1a40:\n"
        "mov r0, r1\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x0037b350, 32)
extern "C" u32 func_0037b350(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x8u)));
    if (t0 == 0x0u) return a0;
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x8u)) = static_cast<u8>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x0037c2d4, 32)
extern "C" u32 func_0037c2d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x2cu)));
    if (t0 == a1) return a0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x20u)));
    *reinterpret_cast<u8*>((a0 + 0x2cu)) = static_cast<u8>(a1);
    u32 t2 = (t1 | 0x8u);
    *reinterpret_cast<u16*>((a0 + 0x20u)) = static_cast<u16>(t2);
    return a0;
}

// DECOMP_FUNC(0x0037c2f4, 32)
extern "C" u32 func_0037c2f4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x2du)));
    if (t0 == a1) return a0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x20u)));
    *reinterpret_cast<u8*>((a0 + 0x2du)) = static_cast<u8>(a1);
    u32 t2 = (t1 | 0x8u);
    *reinterpret_cast<u16*>((a0 + 0x20u)) = static_cast<u16>(t2);
    return a0;
}

// DECOMP_FUNC(0x003823c8, 32)
extern "C" u32 func_003823c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xda8u)));
    if (t0 == 0x0u) return 0x5u;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = (t1 == 0x6u) ? (0x4u) : (0x5u);
    return t2;
}

// DECOMP_FUNC(0x003abfa8, 32)
extern "C" u32 func_003abfa8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x598u)));
    u32 t1 = (t0 == 0x0u) ? (0x0u) : (a0);
    if (t0 == 0x0u) return t1;
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x59cu)));
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x003ad7dc, 32)
extern "C" u32 func_003ad7dc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x598u)));
    u32 t1 = (t0 == 0x0u) ? (0x0u) : (a0);
    if (t0 == 0x0u) return t1;
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x59cu)));
    u32 t3 = (t2 != 0x0u) ? (0x1u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x003e73fc, 32)
extern "C" u32 func_003e73fc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x4u)));
    u32 t2 = (t1 == 0x0u) ? (0x1u) : (t1);
    u32 t3 = (t1 != 0x0u) ? (0x0u) : (t2);
    return t3;
}

// DECOMP_FUNC(0x00155808, 36)
extern "C" __attribute__((naked)) void func_00155808() {
    asm volatile(
        "ldrh r0, [r0]\n"
        "cmp r0, #0\n"
        "beq .L_func_00155808_00155824\n"
        "sub r0, r0, #0x2000\n"
        "subs r0, r0, #0x20c\n"
        "cmpne r0, #1\n"
        "beq .L_func_00155808_00155828\n"
        ".L_func_00155808_00155824:\n"
        "mov r0, #2\n"
        ".L_func_00155808_00155828:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x00157348, 36)
extern "C" __attribute__((naked)) void func_00157348() {
    asm volatile(
        "vldr s1, [r0, #0x38]\n"
        "vcmp.f32 s1, s0\n"
        "vmrs apsr_nzcv, fpscr\n"
        "beq .L_func_00157348_00157368\n"
        "ldrh r1, [r0, #0x20]\n"
        "vstr s0, [r0, #0x38]\n"
        "orr r1, r1, #0x10\n"
        "strh r1, [r0, #0x20]\n"
        ".L_func_00157348_00157368:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x001573b0, 36)
extern "C" __attribute__((naked)) void func_001573b0() {
    asm volatile(
        "vldr s1, [r0, #0x34]\n"
        "vcmp.f32 s1, s0\n"
        "vmrs apsr_nzcv, fpscr\n"
        "beq .L_func_001573b0_001573d0\n"
        "ldrh r1, [r0, #0x20]\n"
        "vstr s0, [r0, #0x34]\n"
        "orr r1, r1, #8\n"
        "strh r1, [r0, #0x20]\n"
        ".L_func_001573b0_001573d0:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x0015743c, 36)
extern "C" __attribute__((naked)) void func_0015743c() {
    asm volatile(
        "vldr s1, [r0, #0x30]\n"
        "vcmp.f32 s1, s0\n"
        "vmrs apsr_nzcv, fpscr\n"
        "beq .L_func_0015743c_0015745c\n"
        "ldrh r1, [r0, #0x20]\n"
        "vstr s0, [r0, #0x30]\n"
        "orr r1, r1, #8\n"
        "strh r1, [r0, #0x20]\n"
        ".L_func_0015743c_0015745c:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x00157528, 36)
extern "C" __attribute__((naked)) void func_00157528() {
    asm volatile(
        "vldr s1, [r0, #0x28]\n"
        "vcmp.f32 s1, s0\n"
        "vmrs apsr_nzcv, fpscr\n"
        "beq .L_func_00157528_00157548\n"
        "ldrh r1, [r0, #0x20]\n"
        "vstr s0, [r0, #0x28]\n"
        "orr r1, r1, #4\n"
        "strh r1, [r0, #0x20]\n"
        ".L_func_00157528_00157548:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x002273bc, 36)
extern "C" u32 func_002273bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 == 0x0u) return a0;
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x00246a74, 36)
extern "C" __attribute__((naked)) void engine_func_00246a74() {
    asm volatile(
        "ldr r1, [r0, #0x8c]\n"
        "mov r0, #0\n"
        "cmp r1, #0\n"
        "beq .L_engine_func_00246a74_00246a94\n"
        ".L_engine_func_00246a74_00246a84:\n"
        "ldr r1, [r1, #0xac]\n"
        "add r0, r0, #1\n"
        "cmp r1, #0\n"
        "bne .L_engine_func_00246a74_00246a84\n"
        ".L_engine_func_00246a74_00246a94:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x00299558, 36)
extern "C" u32 engine_func_00299558(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x62u)));
    if (t0 != 0x0u) return a0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x48u)));
    u32 t2 = (t1 != a1) ? (0x1u) : (t1);
    if (t1 != a1) { *reinterpret_cast<u8*>((a0 + 0x61u)) = static_cast<u8>(t2); }
    *reinterpret_cast<u32*>((a0 + 0x48u)) = static_cast<u32>(a1);
    return a0;
}

// DECOMP_FUNC(0x0029d8c0, 36)
extern "C" u32 camp_func_0029d8c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0x62u)));
    if (t0 != 0x0u) return a0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x20u)));
    u32 t2 = (t1 != a1) ? (0x1u) : (t1);
    if (t1 != a1) { *reinterpret_cast<u8*>((a0 + 0x60u)) = static_cast<u8>(t2); }
    *reinterpret_cast<u32*>((a0 + 0x20u)) = static_cast<u32>(a1);
    return a0;
}

// DECOMP_FUNC(0x002f8174, 36)
extern "C" u32 func_002f8174(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    *reinterpret_cast<u32*>((a1 + 0x8u)) = static_cast<u32>(t0);
    if (t0 == 0x0u) return t0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x14u)));
    *reinterpret_cast<u32*>(a1) = static_cast<u32>(t1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x18u)));
    *reinterpret_cast<u32*>((a1 + 0x4u)) = static_cast<u32>(t2);
    return t2;
}

// DECOMP_FUNC(0x003505bc, 36)
extern "C" __attribute__((naked)) void func_003505bc() {
    asm volatile(
        "cmp r1, #0\n"
        "moveq r0, #0\n"
        "beq .L_func_003505bc_003505dc\n"
        "ldr r0, [r1, #8]\n"
        "cmp r0, #0\n"
        "cmpne r0, #1\n"
        "moveq r0, #2\n"
        "movne r0, #1\n"
        ".L_func_003505bc_003505dc:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x003683e8, 36)
extern "C" u32 func_003683e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xa4u)));
    if (t0 == 0x8u) return a0;
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x24u)));
    *reinterpret_cast<u32*>((t1 + (t0 << 0x2u))) = static_cast<u32>(a1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xa4u)));
    u32 t3 = (t2 + 0x1u);
    *reinterpret_cast<u32*>((a0 + 0xa4u)) = static_cast<u32>(t3);
    return a0;
}

// DECOMP_FUNC(0x0037bf28, 36)
extern "C" u32 func_0037bf28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u8*>((a0 + 0xcu)));
    if (t0 == 0x0u) return a0;
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x4u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((a0 + 0x8u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0xcu)) = static_cast<u8>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x003aaafc, 36)
extern "C" __attribute__((naked)) void func_003aaafc() {
    asm volatile(
        "mov r2, r0\n"
        "ldr r0, [r1, #8]\n"
        "ldr r3, [r2, #8]\n"
        "subs r0, r0, r3\n"
        "bne .L_func_003aaafc_003aab1c\n"
        "ldrh r0, [r2]\n"
        "ldrh r1, [r1]\n"
        "sub r0, r0, r1\n"
        ".L_func_003aaafc_003aab1c:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x003aaea8, 36)
extern "C" __attribute__((naked)) void func_003aaea8() {
    asm volatile(
        "mov r2, r0\n"
        "ldr r0, [r0, #8]\n"
        "ldr r3, [r1, #8]\n"
        "subs r0, r0, r3\n"
        "bne .L_func_003aaea8_003aaec8\n"
        "ldrh r0, [r1]\n"
        "ldrh r1, [r2]\n"
        "sub r0, r0, r1\n"
        ".L_func_003aaea8_003aaec8:\n"
        "bx lr\n"
    );
}

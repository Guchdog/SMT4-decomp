#include "types.h"

// DECOMP_FUNC(0x0023c22c, 72)
extern "C" u32 func_0023c22c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = (t0 + 0x4400u);
    u32 t2 = (t1 + 0xa8u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>(t2));
    u32 t4 = ((t3 & 0x4u) != 0u) ? (0x0u) : (t3);
    if ((t3 & 0x4u) != 0u) return t4;
    u32 t5 = (a2 + (a2 << 0x2u));
    u32 t6 = (a1 + (t5 << 0x1u));
    u32 t7 = (t6 + 0x900u);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u16*>((t7 + 0xd4u)));
    u32 t9 = (t8 + a3);
    if (static_cast<s32>(t9) >= static_cast<s32>(0x0u)) { *reinterpret_cast<u16*>((t7 + 0xd4u)) = static_cast<u16>(t9); }
    if (static_cast<s32>(t9) < static_cast<s32>(0x0u)) { *reinterpret_cast<u16*>((t7 + 0xd4u)) = static_cast<u16>(0x0u); }
    u32 t10 = (static_cast<s32>(t9) < static_cast<s32>(0x0u)) ? (0x1u) : (0x0u);
    return t10;
}
// DECOMP_FUNC(0x002aa268, 72)
extern "C" __attribute__((minsize)) u32 camp_func_002aa268(
    u8* record, u32 index, u32 selector) {
    auto* const bytes = reinterpret_cast<volatile u8*>(record);
    const u32 table_address =
        *reinterpret_cast<volatile const u32*>(bytes + 0x64);
    if (table_address == 0) {
        return reinterpret_cast<u32>(record);
    }

    *reinterpret_cast<volatile u16*>(bytes + 0x68) = static_cast<u16>(index);
    *reinterpret_cast<volatile u16*>(bytes + 0x6A) = 0;
    bytes[0x88] = 0;
    bytes[0x8A] = 0;
    bytes[0x6C] = static_cast<u8>(selector);

    const u32 word_index = index * 3u + (selector == 0 ? 0u : 1u);
    const u32 selected_address = table_address + word_index * 4u;
    const u32 selected_value =
        *reinterpret_cast<volatile const u32*>(selected_address);
    *reinterpret_cast<volatile u32*>(bytes + 0x24) = selected_value;
    *reinterpret_cast<volatile u32*>(bytes + 0x28) = selected_value;
    *reinterpret_cast<volatile u32*>(bytes + 0x2C) = selected_value;
    return reinterpret_cast<u32>(record);
}

// DECOMP_FUNC(0x0034ef74, 72)
extern "C" __attribute__((naked)) void func_0034ef74() {
    asm volatile(
        "ldr r1, [r0, #0x58]\n"
        "ldr r2, [r0, #0x5c]\n"
        "subs r1, r1, r2\n"
        "beq .L_func_0034ef74_0034efb4\n"
        "ldr r1, [r0, #0x5c]\n"
        "and r1, r1, #3\n"
        "add r1, r1, r1, lsl #2\n"
        "add r1, r0, r1, lsl #2\n"
        "ldrb r1, [r1, #0x18]\n"
        "cmp r1, #0\n"
        "beq .L_func_0034ef74_0034efb4\n"
        "ldr r1, [r0, #0x5c]\n"
        "add r1, r1, #1\n"
        "str r1, [r0, #0x5c]\n"
        "mov r0, #1\n"
        "bx lr\n"
        ".L_func_0034ef74_0034efb4:\n"
        "mov r0, #0\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x001579d8, 76)
extern "C" __attribute__((naked)) void func_001579d8() {
    asm volatile(
        "ldr r2, [r0, #8]\n"
        "add r3, r0, #8\n"
        "cmp r2, r3\n"
        "bxeq lr\n"
        "str r4, [sp, #-4]!\n"
        ".L_func_001579d8_001579ec:\n"
        "ldrb r4, [r2, #-0x44]\n"
        "mov r3, r2\n"
        "ldr r2, [r2]\n"
        "cmp r4, #0\n"
        "mov ip, r2\n"
        "beq .L_func_001579d8_00157a10\n"
        "ldrh r4, [r3, #-0x38]\n"
        "orr r4, r4, r1\n"
        "strh r4, [r3, #-0x38]\n"
        ".L_func_001579d8_00157a10:\n"
        "add r3, r0, #8\n"
        "cmp ip, r3\n"
        "bne .L_func_001579d8_001579ec\n"
        "pop {r4}\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x0015d568, 76)
extern "C" __attribute__((naked)) void func_0015d568() {
    asm volatile(
        "ldrb r1, [r0, #0x56]\n"
        "cmp r1, #0\n"
        "beq .L_func_0015d568_0015d5b0\n"
        "mov r2, #0\n"
        "strb r2, [r0, #0x56]\n"
        "str r2, [r0, #4]\n"
        "str r2, [r0, #8]\n"
        "str r2, [r0, #0xc]\n"
        "str r2, [r0, #0x10]\n"
        "ldrb r1, [r0, #0x55]\n"
        "cmp r1, #0\n"
        "movne r3, #0\n"
        "beq .L_func_0015d568_0015d5b0\n"
        ".L_func_0015d568_0015d59c:\n"
        "add ip, r0, r3, lsl #2\n"
        "subs r1, r1, #1\n"
        "add r3, r3, #1\n"
        "str r2, [ip, #0x1c]\n"
        "bne .L_func_0015d568_0015d59c\n"
        ".L_func_0015d568_0015d5b0:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x001ee3ac, 76)
extern "C" __attribute__((naked)) void func_001ee3ac() {
    asm volatile(
        "ldr r0, [r0, #0x28]\n"
        "lsl r0, r0, #0x17\n"
        "lsr r0, r0, #0x1c\n"
        "cmp r0, #9\n"
        "ldrlo pc, [pc, r0, lsl #2]\n"
        "b .L_func_001ee3ac_001ee3f0\n"
        ".word 0x001ee3f0\n"
        ".word 0x001ee3e8\n"
        ".word 0x001ee3f0\n"
        ".word 0x001ee3e8\n"
        ".word 0x001ee3f0\n"
        ".word 0x001ee3e8\n"
        ".word 0x001ee3e8\n"
        ".word 0x001ee3f0\n"
        ".word 0x001ee3e8\n"
        "mov r0, #1\n"
        "bx lr\n"
        ".L_func_001ee3ac_001ee3f0:\n"
        "mov r0, #0\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x00232ab4, 76)
extern "C" __attribute__((naked)) void func_00232ab4() {
    asm volatile(
        "ldr r2, [r0]\n"
        "ldr r1, [r2]\n"
        "ldrb r3, [r2, #0xc]\n"
        "ldrb ip, [r1, #0xc]\n"
        "cmp ip, r3\n"
        "bne .L_func_00232ab4_00232afc\n"
        "ldr r3, [r1, #4]\n"
        "vldr s0, [r2, #8]\n"
        "str r3, [r2]\n"
        "ldr r2, [r0]\n"
        "str r2, [r1, #4]\n"
        "str r1, [r0]\n"
        "ldr r2, [r1, #4]\n"
        "vstr s0, [r1, #8]\n"
        "ldr r0, [r0]\n"
        "str r0, [r2, #8]\n"
        "ldr r0, [r2]\n"
        "str r2, [r0, #8]\n"
        ".L_func_00232ab4_00232afc:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x00248744, 76)
extern "C" u32 func_00248744(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a0 == 0x0u) return a0;
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x34u)));
    *reinterpret_cast<u16*>(a1) = static_cast<u16>(t0);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x36u)));
    *reinterpret_cast<u16*>((a1 + 0x2u)) = static_cast<u16>(t1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x38u)));
    *reinterpret_cast<u16*>((a1 + 0x4u)) = static_cast<u16>(t2);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x3au)));
    *reinterpret_cast<u16*>((a1 + 0x6u)) = static_cast<u16>(t3);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x3cu)));
    *reinterpret_cast<u16*>((a1 + 0x8u)) = static_cast<u16>(t4);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x3eu)));
    *reinterpret_cast<u16*>((a1 + 0xau)) = static_cast<u16>(t5);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x40u)));
    *reinterpret_cast<u16*>((a1 + 0xcu)) = static_cast<u16>(t6);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0x42u)));
    *reinterpret_cast<u16*>((a1 + 0xeu)) = static_cast<u16>(t7);
    return t7;
}

// DECOMP_FUNC(0x002acb8c, 76)
extern "C" __attribute__((naked)) void func_002acb8c() {
    asm volatile(
        "mov ip, r0\n"
        "mov r0, r2\n"
        "cmp r1, r0\n"
        "push {r4, r5}\n"
        "movne r5, #0\n"
        "beq .L_func_002acb8c_002acbd0\n"
        ".L_func_002acb8c_002acba4:\n"
        "ldm r1, {r3, r4}\n"
        "cmp r3, r0\n"
        "str r4, [r3, #4]\n"
        "str r3, [r4]\n"
        "ldr r2, [ip]\n"
        "sub r2, r2, #1\n"
        "str r2, [ip]\n"
        "str r5, [r1]\n"
        "str r5, [r1, #4]\n"
        "mov r1, r3\n"
        "bne .L_func_002acb8c_002acba4\n"
        ".L_func_002acb8c_002acbd0:\n"
        "pop {r4, r5}\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x002bb170, 76)
extern "C" __attribute__((naked)) void func_002bb170() {
    asm volatile(
        "mov r3, r0\n"
        "str r4, [sp, #-4]!\n"
        "ldr r0, [r1]\n"
        "cmp r1, r0\n"
        "movne r4, #0\n"
        "beq .L_func_002bb170_002bb1b4\n"
        ".L_func_002bb170_002bb188:\n"
        "ldm r1, {r2, ip}\n"
        "cmp r2, r0\n"
        "str ip, [r2, #4]\n"
        "str r2, [ip]\n"
        "ldr ip, [r3]\n"
        "sub ip, ip, #1\n"
        "str ip, [r3]\n"
        "str r4, [r1]\n"
        "str r4, [r1, #4]\n"
        "mov r1, r2\n"
        "bne .L_func_002bb170_002bb188\n"
        ".L_func_002bb170_002bb1b4:\n"
        "pop {r4}\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x002c32f8, 76)
extern "C" __attribute__((minsize)) u32 camp_func_002c32f8(
    u8* group, u32 table, u32 count, u32 reg_word,
    u32 stack_0, u32 stack_1, u32 stack_2,
    u32 stack_3, u32 stack_4, u32 stack_5, u32 stack_6) {
    auto* const halfwords = reinterpret_cast<u16*>(group);
    halfwords[0] = static_cast<u16>(count);
    halfwords[1] = static_cast<u16>(stack_0);
    halfwords[2] = static_cast<u16>(stack_2);
    halfwords[3] = static_cast<u16>(stack_4);
    halfwords[4] = static_cast<u16>(stack_6);

    auto* const words = reinterpret_cast<u32*>(group);
    words[3] = table;
    words[4] = reg_word;
    words[5] = stack_1;
    words[6] = stack_3;
    words[7] = stack_5;
    return reinterpret_cast<u32>(group + 0x14);
}

// DECOMP_FUNC(0x00377ba4, 76)
extern "C" __attribute__((naked)) void func_00377ba4() {
    asm volatile(
        "add r0, r0, #0x2800\n"
        "add r0, r0, #0x17c\n"
        "ldr r0, [r0]\n"
        "mov r0, r0\n"
        "ldr r1, [r0]\n"
        "cmp r1, #0\n"
        "beq .L_func_00377ba4_00377bec\n"
        "add r1, r1, #0x2800\n"
        "add r1, r1, #0x17c\n"
        "mov r2, #0\n"
        "ldr r3, [r1]\n"
        "cmp r3, r0\n"
        "bne .L_func_00377ba4_00377be8\n"
        "str r2, [r1]\n"
        "ldr r1, [r0]\n"
        "cmp r1, #0\n"
        "beq .L_func_00377ba4_00377bec\n"
        ".L_func_00377ba4_00377be8:\n"
        "str r2, [r0]\n"
        ".L_func_00377ba4_00377bec:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x00378f44, 76)
extern "C" __attribute__((naked)) void func_00378f44() {
    asm volatile(
        "ldrb r1, [r0, #0x5e]\n"
        "cmp r1, #0\n"
        "beq .L_func_00378f44_00378f8c\n"
        "mov r2, #0\n"
        "strb r2, [r0, #0x5e]\n"
        "str r2, [r0, #0xc]\n"
        "str r2, [r0, #0x10]\n"
        "str r2, [r0, #0x14]\n"
        "str r2, [r0, #0x18]\n"
        "ldrb r1, [r0, #0x5d]\n"
        "cmp r1, #0\n"
        "movne r3, #0\n"
        "beq .L_func_00378f44_00378f8c\n"
        ".L_func_00378f44_00378f78:\n"
        "add ip, r0, r3, lsl #2\n"
        "subs r1, r1, #1\n"
        "add r3, r3, #1\n"
        "str r2, [ip, #0x24]\n"
        "bne .L_func_00378f44_00378f78\n"
        ".L_func_00378f44_00378f8c:\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x0037bb14, 76)
extern "C" __attribute__((naked)) void func_0037bb14() {
    asm volatile(
        "mov ip, r0\n"
        "str r4, [sp, #-4]!\n"
        "ldr r1, [ip, #4]\n"
        "mov r3, #0x80\n"
        "mov r0, #0\n"
        ".L_func_0037bb14_0037bb28:\n"
        "add r2, ip, #4\n"
        "cmp r1, r2\n"
        "beq .L_func_0037bb14_0037bb58\n"
        "ldrb r4, [r1, #-0x54]\n"
        "ldr r2, [r1, #-0x9c]\n"
        "add r2, r2, r4\n"
        "usat r2, #7, r2\n"
        "cmp r3, r2\n"
        "subgt r0, r1, #0xec\n"
        "ldr r1, [r1]\n"
        "movgt r3, r2\n"
        "b .L_func_0037bb14_0037bb28\n"
        ".L_func_0037bb14_0037bb58:\n"
        "pop {r4}\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x003b0170, 76)
extern "C" void func_003b0170(u32* destination, const u32* source) {
    destination[0x1c / 4] = source[0x1c / 4];
    destination[0x20 / 4] = source[0x20 / 4];
    destination[0x24 / 4] = source[0x24 / 4];
    destination[0x28 / 4] = source[0x28 / 4];
    destination[0x2c / 4] = source[0x2c / 4];
    destination[0x30 / 4] = source[0x30 / 4];
    destination[0x18 / 4] = source[0x18 / 4];
    destination[1] = source[1];
    destination[2] = source[2];
}

// DECOMP_FUNC(0x00128574, 80)
extern "C" __attribute__((naked)) void func_00128574() {
    asm volatile(
        "add r0, r0, #0xc\n"
        "mov r0, r0\n"
        "ldrb r3, [r0, #0xc]\n"
        "cmp r2, #0x91\n"
        "movgt r2, #0x91\n"
        "cmp r3, #0\n"
        "beq .L_func_00128574_001285b0\n"
        "cmp r3, #1\n"
        "strhne r2, [r0, #0xa]\n"
        "bne .L_func_00128574_001285ac\n"
        "cmp r1, #0x24\n"
        "movlt r1, #0x24\n"
        "strh r1, [r0, #2]\n"
        "strh r2, [r0, #8]\n"
        ".L_func_00128574_001285ac:\n"
        "bx lr\n"
        ".L_func_00128574_001285b0:\n"
        "cmp r1, #0x28\n"
        "movlt r1, #0x28\n"
        "strh r1, [r0]\n"
        "strh r2, [r0, #6]\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x0015a3a4, 80)
extern "C" u32 func_0015a3a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a1));
    *reinterpret_cast<u32*>((a0 + 0xcu)) = static_cast<u32>(t0);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a1 + 0x4u)));
    *reinterpret_cast<u32*>((a0 + 0x10u)) = static_cast<u32>(t1);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u16*>((a1 + 0x8u)));
    *reinterpret_cast<u16*>((a0 + 0x14u)) = static_cast<u16>(t2);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x68u)));
    u32 t4 = (a0 + 0xcu);
    u32 t5 = static_cast<u32>(*reinterpret_cast<const u32*>(t4));
    *reinterpret_cast<u32*>((t3 + 0x14u)) = static_cast<u32>(t5);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>((t4 + 0x4u)));
    *reinterpret_cast<u32*>((t3 + 0x18u)) = static_cast<u32>(t6);
    u32 t7 = static_cast<u32>(*reinterpret_cast<const u16*>((t4 + 0x8u)));
    *reinterpret_cast<u16*>((t3 + 0x1cu)) = static_cast<u16>(t7);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u16*>((t3 + 0x6cu)));
    u32 t9 = (t8 | 0x10u);
    *reinterpret_cast<u16*>((t3 + 0x6cu)) = static_cast<u16>(t9);
    return t3;
}

// DECOMP_FUNC(0x00238d84, 80)
extern "C" __attribute__((naked)) void func_00238d84() {
    asm volatile(
        "str r4, [sp, #-4]!\n"
        "ldr r2, [r0]\n"
        "mov ip, #1\n"
        ".L_func_00238d84_00238d90:\n"
        "add r3, r2, #8\n"
        "ldr r2, [r2, #0xc]\n"
        "b .L_func_00238d84_00238dc4\n"
        ".L_func_00238d84_00238d9c:\n"
        "ldrb r4, [r2, #0xc]\n"
        "cmp r4, #4\n"
        "bne .L_func_00238d84_00238dc0\n"
        "ldrb r4, [r2, #0xe]\n"
        "tst r1, ip, lsl r4\n"
        "beq .L_func_00238d84_00238dc0\n"
        "ldr r2, [r2, #8]\n"
        "str r2, [r0]\n"
        "b .L_func_00238d84_00238d90\n"
        ".L_func_00238d84_00238dc0:\n"
        "ldr r2, [r2, #4]\n"
        ".L_func_00238d84_00238dc4:\n"
        "cmp r2, r3\n"
        "bne .L_func_00238d84_00238d9c\n"
        "pop {r4}\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x002a22a8, 80)
extern "C" __attribute__((naked)) void func_002a22a8() {
    asm volatile(
        "ldr r2, [r0, #0xc]\n"
        "ldr r3, [r0, #8]\n"
        "vldr s1, [r0, #4]\n"
        "cmp r2, r3\n"
        "bge .L_func_002a22a8_002a22e0\n"
        "vmov s3, r2\n"
        "vldr s2, [r0]\n"
        "vmov s4, r3\n"
        "vsub.f32 s1, s1, s2\n"
        "vcvt.f32.s32 s3, s3\n"
        "vcvt.f32.s32 s4, s4\n"
        "vmul.f32 s3, s1, s3\n"
        "vdiv.f32 s1, s3, s4\n"
        "vadd.f32 s1, s1, s2\n"
        ".L_func_002a22a8_002a22e0:\n"
        "mov r2, #0\n"
        "vstr s1, [r0]\n"
        "vstr s0, [r0, #4]\n"
        "add r0, r0, #8\n"
        "stm r0, {r1, r2}\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x002ad470, 80)
extern "C" __attribute__((naked)) void func_002ad470() {
    asm volatile(
        "str r4, [sp, #-4]!\n"
        "ldr r1, [r0]\n"
        "cmp r1, #1\n"
        "movne r2, #0\n"
        "mvnne r1, #0\n"
        "beq .L_func_002ad470_002ad4b4\n"
        ".L_func_002ad470_002ad488:\n"
        "ldrex r3, [r0]\n"
        "cmp r3, r2\n"
        "bne .L_func_002ad470_002ad4a4\n"
        "strex r4, r1, [r0]\n"
        "cmp r4, #0\n"
        "bne .L_func_002ad470_002ad488\n"
        "b .L_func_002ad470_002ad4a8\n"
        ".L_func_002ad470_002ad4a4:\n"
        "clrex\n"
        ".L_func_002ad470_002ad4a8:\n"
        "cmp r3, #0\n"
        "movne r0, #0\n"
        "bne .L_func_002ad470_002ad4b8\n"
        ".L_func_002ad470_002ad4b4:\n"
        "mov r0, #1\n"
        ".L_func_002ad470_002ad4b8:\n"
        "pop {r4}\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x003e8a18, 80)
extern "C" __attribute__((naked)) void func_003e8a18() {
    asm volatile(
        "ldr ip, [r1, #4]\n"
        "mov r2, #1\n"
        "add r0, r1, #8\n"
        "bics ip, r2, ip\n"
        "ldrsb r2, [r3, #8]\n"
        "beq .L_func_003e8a18_003e8a44\n"
        "strb r2, [r0]\n"
        "ldr r2, [r1, #4]\n"
        "orr r2, r2, #1\n"
        "str r2, [r1, #4]\n"
        "b .L_func_003e8a18_003e8a54\n"
        ".L_func_003e8a18_003e8a44:\n"
        "ldrsb r1, [r0]\n"
        "orrs r1, r1, r2\n"
        "movne r1, #1\n"
        "strb r1, [r0]\n"
        ".L_func_003e8a18_003e8a54:\n"
        "ldrb r0, [r0]\n"
        "cmp r0, #0\n"
        "moveq r0, #1\n"
        "movne r0, #0\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x00120e14, 84)
extern "C" __attribute__((naked)) void engine_func_00120e14() {
    asm volatile(
        "ldrb r2, [r0, #0x80]\n"
        "cmp r2, #0\n"
        "bne .L_engine_func_00120e14_00120e50\n"
        "vldr s0, [r1]\n"
        "vldr s1, [r0, #0x68]\n"
        "vsub.f32 s0, s0, s1\n"
        "vstr s0, [r0, #0x74]\n"
        "vldr s0, [r1, #4]\n"
        "vldr s1, [r0, #0x6c]\n"
        "vsub.f32 s0, s0, s1\n"
        "vstr s0, [r0, #0x78]\n"
        "vldr s0, [r1, #8]\n"
        "vldr s1, [r0, #0x70]\n"
        "vsub.f32 s0, s0, s1\n"
        "vstr s0, [r0, #0x7c]\n"
        ".L_engine_func_00120e14_00120e50:\n"
        "ldm r1, {r2, r3, ip}\n"
        "mov r1, #0\n"
        "str ip, [r0, #0x70]\n"
        "strd r2, r3, [r0, #0x68]\n"
        "strb r1, [r0, #0x80]\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x0023e634, 84)
extern "C" u32 script_vm_func_0023e634(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u16*>(a0));
    u32 t1 = ((t0 & 0x40u) != 0u) ? ((t0 & ~(0x40u))) : (t0);
    if ((t0 & 0x40u) != 0u) { *reinterpret_cast<u16*>(a0) = static_cast<u16>(t1); }
    u32 t2 = static_cast<u32>(static_cast<u16>(t1));
    u32 t3 = ((t2 & 0x80u) != 0u) ? ((t2 & ~(0x80u))) : (t2);
    if ((t2 & 0x80u) != 0u) { *reinterpret_cast<u16*>(a0) = static_cast<u16>(t3); }
    u32 t4 = static_cast<u32>(static_cast<u16>(t3));
    u32 t5 = ((t4 & 0x100u) != 0u) ? ((t4 & ~(0x100u))) : (t4);
    if ((t4 & 0x100u) != 0u) { *reinterpret_cast<u16*>(a0) = static_cast<u16>(t5); }
    u32 t6 = static_cast<u32>(static_cast<u16>(t5));
    u32 t7 = ((t6 & 0x10u) != 0u) ? ((t6 & ~(0x10u))) : (t6);
    if ((t6 & 0x10u) != 0u) { *reinterpret_cast<u16*>(a0) = static_cast<u16>(t7); }
    u32 t8 = static_cast<u32>(static_cast<u16>(t7));
    u32 t9 = ((t8 & 0x8u) != 0u) ? ((t8 & ~(0x8u))) : (t8);
    if ((t8 & 0x8u) != 0u) { *reinterpret_cast<u16*>(a0) = static_cast<u16>(t9); }
    return a0;
}

// DECOMP_FUNC(0x00257554, 84)
extern "C" __attribute__((naked)) void func_00257554() {
    asm volatile(
        "vpush {d8, d9}\n"
        "vldmia r1, {s0, s1, s2, s3, s4, s5, s6, s7, s8, s9, s10, s11, s12, s13, s14, s15}\n"
        "vldmia r2, {s16, s17, s18}\n"
        "vmla.f32 s3, s0, s16\n"
        "vmla.f32 s7, s4, s16\n"
        "vmla.f32 s11, s8, s16\n"
        "vmla.f32 s15, s12, s16\n"
        "vmla.f32 s3, s1, s17\n"
        "vmla.f32 s7, s5, s17\n"
        "vmla.f32 s11, s9, s17\n"
        "vmla.f32 s15, s13, s17\n"
        "vmla.f32 s3, s2, s18\n"
        "vmla.f32 s7, s6, s18\n"
        "vmla.f32 s11, s10, s18\n"
        "vmla.f32 s15, s14, s18\n"
        "vpop {d8, d9}\n"
        "vstr s3, [r0]\n"
        "vstr s7, [r0, #4]\n"
        "vstr s11, [r0, #8]\n"
        "vstr s15, [r0, #0xc]\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x002575a8, 84)
extern "C" void func_002575a8(const u32* source, u32 mask, u32* destination) {
    if (mask & 1) destination[0] = source[0x1c / 4];
    if (mask & 2) destination[0] = source[0x2c / 4];
    if (mask & 4) destination[0] = source[0x28 / 4];
    if (mask & 8) destination[0] = source[0x20 / 4];
    if (mask & 0x20) destination[0] = source[0x34 / 4];
    if (mask & 0x80) destination[0] = source[0x38 / 4];
    destination[1] = source[2];
}

// DECOMP_FUNC(0x002a1a3c, 84)
extern "C" __attribute__((naked)) void func_002a1a3c() {
    asm volatile(
        "vldmia r1!, {s0, s1, s2, s3, s4, s5, s6, s7}\n"
        "vstr s0, [r0, #0xc]\n"
        "vstr s1, [r0, #8]\n"
        "vstr s2, [r0, #4]\n"
        "vstr s3, [r0]\n"
        "vstr s4, [r0, #0x1c]\n"
        "vstr s5, [r0, #0x18]\n"
        "vstr s6, [r0, #0x14]\n"
        "vstr s7, [r0, #0x10]\n"
        "bx lr\n"
        "vldmia r1!, {s0, s1, s2, s3, s4, s5, s6, s7}\n"
        "str r2, [r0, #4]\n"
        "vstr s0, [r0, #0x10]\n"
        "vstr s1, [r0, #0xc]\n"
        "vstr s2, [r0, #8]\n"
        "vstr s3, [r0]\n"
        "vstr s4, [r0, #0x20]\n"
        "vstr s5, [r0, #0x1c]\n"
        "vstr s6, [r0, #0x18]\n"
        "vstr s7, [r0, #0x14]\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x002b63bc, 84)
extern "C" u32 engine_func_002b63bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u8*>(a0) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x1u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x2u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x3u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x4u)) = static_cast<u8>(0xfu);
    *reinterpret_cast<u8*>((a0 + 0x5u)) = static_cast<u8>(0xfu);
    *reinterpret_cast<u8*>((a0 + 0x6u)) = static_cast<u8>(0xfu);
    *reinterpret_cast<u8*>((a0 + 0x7u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x8u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x9u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0xau)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0xbu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0xcu)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0xdu)) = static_cast<u8>(0xfu);
    *reinterpret_cast<u8*>((a0 + 0xeu)) = static_cast<u8>(0xfu);
    *reinterpret_cast<u8*>((a0 + 0xfu)) = static_cast<u8>(0xfu);
    *reinterpret_cast<u8*>((a0 + 0x10u)) = static_cast<u8>(0x0u);
    *reinterpret_cast<u8*>((a0 + 0x11u)) = static_cast<u8>(0x0u);
    return a0;
}

// DECOMP_FUNC(0x002c4b30, 84)
extern "C" __attribute__((naked)) void engine_func_002c4b30() {
    asm volatile(
        "mov r2, #0\n"
        "stmdb sp!, {lr}\n"
        "mov r3, r2\n"
        "mov ip, r2\n"
        "mov lr, r2\n"
        "subs r1, r1, #0x20\n"
        ".L_engine_func_002c4b30_002c4b48:\n"
        "stmhs r0!, {r2, r3, ip, lr}\n"
        "stmhs r0!, {r2, r3, ip, lr}\n"
        "subshs r1, r1, #0x20\n"
        "bhs .L_engine_func_002c4b30_002c4b48\n"
        "lsls r1, r1, #0x1c\n"
        "stmhs r0!, {r2, r3, ip, lr}\n"
        "stmmi r0!, {r2, r3}\n"
        "ldm sp!, {lr}\n"
        "lsls r1, r1, #2\n"
        "strhs r2, [r0], #4\n"
        "bxeq lr\n"
        "strhmi r2, [r0], #2\n"
        "tst r1, #0x40000000\n"
        "strbne r2, [r0], #1\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x003e0e28, 84)
extern "C" __attribute__((naked)) void func_003e0e28() {
    asm volatile(
        "ldr r0, [r0, #8]\n"
        "ldrh r1, [r0]\n"
        "cmp r1, #0\n"
        "ldrheq r2, [r0, #-2]\n"
        "cmpeq r2, #0x2f\n"
        "beq .L_func_003e0e28_003e0e74\n"
        "cmp r1, #0x2e\n"
        "ldrheq r2, [r0, #2]\n"
        "cmpeq r2, #0\n"
        "beq .L_func_003e0e28_003e0e74\n"
        "cmp r1, #0x2e\n"
        "ldrheq r1, [r0, #2]\n"
        "cmpeq r1, #0x2e\n"
        "bne .L_func_003e0e28_003e0e6c\n"
        "ldrh r0, [r0, #4]\n"
        "cmp r0, #0\n"
        "beq .L_func_003e0e28_003e0e74\n"
        ".L_func_003e0e28_003e0e6c:\n"
        "mov r0, #0\n"
        "bx lr\n"
        ".L_func_003e0e28_003e0e74:\n"
        "mov r0, #1\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x00140854, 88)
extern "C" __attribute__((naked)) void func_00140854() {
    asm volatile(
        "mov r2, #0\n"
        "str r2, [r0, #4]\n"
        "strh r2, [r0, #8]\n"
        "str r2, [r0, #0xc]\n"
        "strh r2, [r0, #0x10]\n"
        "str r2, [r0, #0x14]\n"
        "add r1, r0, #0x18\n"
        "mvn ip, #0\n"
        "stm r1, {r2, ip}\n"
        "str r2, [r0, #0x2c]\n"
        "str r2, [r0, #0x30]\n"
        "str r2, [r0, #0xb8]\n"
        "strh r2, [r0, #0xbc]\n"
        "str r2, [r0, #0xc0]\n"
        "strh r2, [r0, #0xc4]\n"
        "str r2, [r0, #0xc8]\n"
        "add r3, r0, #0xcc\n"
        "stm r3, {r2, ip}\n"
        "str r2, [r0, #0xe0]\n"
        "str r2, [r0, #0xe4]\n"
        "strb r2, [r0, #0x18d]\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x001aa094, 88)
extern "C" __attribute__((naked)) void func_001aa094() {
    asm volatile(
        "str r4, [sp, #-4]!\n"
        "ldr r1, [r0, #0x18]\n"
        "add ip, r0, #0x20\n"
        "mov r2, #1\n"
        "add r1, r1, #1\n"
        "str r1, [r0, #0x18]\n"
        "ldr r4, [r0, #0xbc]\n"
        "ldr r3, [r0, #0x1c]\n"
        "ldr r1, [r4, r1, lsl #2]\n"
        "strb r2, [r3, ip]\n"
        "ldr r2, [r0, #0x1c]\n"
        "add r2, r0, r2, lsl #2\n"
        "str r1, [r2, #0x3c]\n"
        "ldr r1, [r0, #0x1c]\n"
        "add r1, r1, #1\n"
        "str r1, [r0, #0x1c]\n"
        "ldr r1, [r0, #0x18]\n"
        "add r1, r1, #1\n"
        "str r1, [r0, #0x18]\n"
        "pop {r4}\n"
        "mov r0, #1\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x001aa0ec, 88)
extern "C" __attribute__((naked)) void func_001aa0ec() {
    asm volatile(
        "str r4, [sp, #-4]!\n"
        "ldr r1, [r0, #0x18]\n"
        "add ip, r0, #0x20\n"
        "mov r2, #0\n"
        "add r1, r1, #1\n"
        "str r1, [r0, #0x18]\n"
        "ldr r4, [r0, #0xbc]\n"
        "ldr r3, [r0, #0x1c]\n"
        "ldr r1, [r4, r1, lsl #2]\n"
        "strb r2, [r3, ip]\n"
        "ldr r2, [r0, #0x1c]\n"
        "add r2, r0, r2, lsl #2\n"
        "str r1, [r2, #0x3c]\n"
        "ldr r1, [r0, #0x1c]\n"
        "add r1, r1, #1\n"
        "str r1, [r0, #0x1c]\n"
        "ldr r1, [r0, #0x18]\n"
        "add r1, r1, #1\n"
        "str r1, [r0, #0x18]\n"
        "pop {r4}\n"
        "mov r0, #1\n"
        "bx lr\n"
    );
}

// DECOMP_FUNC(0x001c1d2c, 88)
extern "C" __attribute__((naked)) void func_001c1d2c() {
    asm volatile(
        "add r1, r0, #0x18\n"
        "push {r4, r5}\n"
        "ldm r1, {r1, r3}\n"
        "mov r5, #2\n"
        "ldr r4, [r0, #0xbc]\n"
        "add ip, r0, #0x20\n"
        "add r1, r5, r1, lsl #2\n"
        "mov r2, #0\n"
        "ldrh r1, [r4, r1]\n"
        "strb r2, [r3, ip]\n"
        "ldr r2, [r0, #0x1c]\n"
        "add r2, r0, r2, lsl #2\n"
        "str r1, [r2, #0x3c]\n"
        "ldr r1, [r0, #0x1c]\n"
        "add r1, r1, #1\n"
        "str r1, [r0, #0x1c]\n"
        "ldr r1, [r0, #0x18]\n"
        "add r1, r1, #1\n"
        "str r1, [r0, #0x18]\n"
        "pop {r4, r5}\n"
        "mov r0, #1\n"
        "bx lr\n"
    );
}

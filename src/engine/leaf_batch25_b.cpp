// Generated marker list follows; count=100 bytes=9824
#include "types.h"

extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetPayloadData(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e9c
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 UIQuest_func_0026a02c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0026a02c
extern "C" u32 battle_func_0028df54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df54
extern "C" u32 battle_func_002931cc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002931cc
extern "C" u32 engine_func_00155a80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00155a80
extern "C" u32 engine_func_0018ae60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0018ae60
extern "C" u32 engine_func_00286928(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00286928
extern "C" u32 engine_func_00289640(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00289640
extern "C" u32 engine_func_00296f60(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296f60
extern "C" u32 func_0010f110(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0010f110
extern "C" u32 func_0028686c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028686c
extern "C" u32 func_002892a0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002892a0
extern "C" u32 func_002c36ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c36ec
extern "C" u32 func_003823c8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x003823c8
extern "C" u32 script_vm_func_001e2384(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001e2384
extern "C" u32 script_vm_func_0028df0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df0c
extern "C" u32 script_vm_func_00296bd8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00296bd8
extern "C" u32 script_vm_func_002b8b78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b8b78
extern "C" u32 script_vm_func_002bf9e8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bf9e8
extern "C" u32 script_vm_func_002fec24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002fec24
extern "C" u32 script_vm_func_002fec44(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002fec44
extern "C" u32 ui_func_0028df3c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028df3c
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8


// Batch 25 B: full ARM instruction coverage with explicit returns and no PC-relative dispatch.

// DECOMP_FUNC(0x002fe874, 72)
extern "C" u32 engine_func_002fe874(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x3u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x2u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t3 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t4 = script_vm_func_001e2384(t3, t2, t1, t0);
    return 0x1u;
}

// DECOMP_FUNC(0x00206f30, 76)
extern "C" __attribute__((naked)) void camp_func_00206f30() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xeb0223a7\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xeb0223a4\n"
        ".inst 0xe0500006\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xeb02b63c\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xeb02b639\n"
        ".inst 0xe5d4206f\n"
        ".inst 0xe5d0006f\n"
        ".inst 0xe0420000\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00211e90, 76)
extern "C" u32 engine_func_00211e90(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x2u, 0u, 0u, 0u);
    u32 t3 = (static_cast<s32>(t1) < static_cast<s32>(0x0u)) ? (0x0u) : (t1);
    u32 t4 = (static_cast<s32>(t2) < static_cast<s32>(0x0u)) ? (0x0u) : (t2);
    u32 t5 = engine_func_0018ae60(t0, t3, t4, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00220eb4, 76)
extern "C" __attribute__((naked)) void camp_func_00220eb4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4037\n"
        ".inst 0xe24ddc01\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a05002\n"
        ".inst 0xe3a01c01\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xeb028b1c\n"
        ".inst 0xe1a01004\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xeb027a63\n"
        ".inst 0xe59d0104\n"
        ".inst 0xe3a02c01\n"
        ".inst 0xe1a0100d\n"
        ".inst 0xeb022ef5\n"
        ".inst 0xe1a01005\n"
        ".inst 0xe28d0f41\n"
        ".inst 0xebfe7dc5\n"
        ".inst 0xe28ddf43\n"
        ".inst 0xe8bd8030\n"
    );
}

// DECOMP_FUNC(0x0023c794, 76)
extern "C" __attribute__((naked)) void script_vm_func_0023c794() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d40f0\n"
        ".inst 0xe1a06001\n"
        ".inst 0xe1a05002\n"
        ".inst 0xeb0108fc\n"
        ".inst 0xe3a03000\n"
        ".inst 0xe3a04085\n"
        ".inst 0xe1a01003\n"
        ".inst 0xe3e02000\n"
        ".inst 0xe080c183\n"
        ".inst 0xe2833001\n"
        ".inst 0xe59c75a8\n"
        ".inst 0xe1570006\n"
        ".inst 0x059c75ac\n"
        ".inst 0x01570005\n"
        ".inst 0x05ac25a8\n"
        ".inst 0x058c1004\n"
        ".inst 0xe2544001\n"
        ".inst 0x1afffff5\n"
        ".inst 0xe8bd80f0\n"
    );
}

// DECOMP_FUNC(0x0027390c, 76)
extern "C" __attribute__((naked)) void script_vm_func_0027390c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe590000c\n"
        ".inst 0xe3a05000\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000001\n"
        ".inst 0xeb01428d\n"
        ".inst 0xe584500c\n"
        ".inst 0xe5940010\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000001\n"
        ".inst 0xeb014288\n"
        ".inst 0xe5845010\n"
        ".inst 0xe5940014\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000001\n"
        ".inst 0xeb00cf02\n"
        ".inst 0xe5845014\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002aeb2c, 76)
extern "C" __attribute__((naked)) void script_vm_func_002aeb2c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xeb002aee\n"
        ".inst 0xe1b04000\n"
        ".inst 0x0a00000d\n"
        ".inst 0xe594000c\n"
        ".inst 0xe3a05000\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000001\n"
        ".inst 0xeb005603\n"
        ".inst 0xe584500c\n"
        ".inst 0xe5940008\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000001\n"
        ".inst 0xeb0047c1\n"
        ".inst 0xe5845008\n"
        ".inst 0xe5a45010\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe584000c\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002c5ab8, 76)
extern "C" __attribute__((naked)) void engine_func_002c5ab8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xebffcf0b\n"
        ".inst 0xe1b04000\n"
        ".inst 0xe3a05801\n"
        ".inst 0x0a00000b\n"
        ".inst 0xebffce79\n"
        ".inst 0xe5940008\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000007\n"
        ".inst 0xe5805008\n"
        ".inst 0xe5940008\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000003\n"
        ".inst 0xebffdf0f\n"
        ".inst 0xe5940010\n"
        ".inst 0xe3800004\n"
        ".inst 0xe5840010\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002c79c8, 76)
extern "C" __attribute__((naked)) void engine_func_002c79c8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a05001\n"
        ".inst 0xebfe5433\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe58010ac\n"
        ".inst 0xe5805090\n"
        ".inst 0xe5942088\n"
        ".inst 0xe3520000\n"
        ".inst 0x158200ac\n"
        ".inst 0x15942088\n"
        ".inst 0x158020b0\n"
        ".inst 0x0584008c\n"
        ".inst 0x058010b0\n"
        ".inst 0xe5942080\n"
        ".inst 0xe2821001\n"
        ".inst 0xe5a41080\n"
        ".inst 0xe5840008\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002e4684, 76)
extern "C" __attribute__((naked)) void func_002e4684() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04001\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xebfd94eb\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xebfd94e8\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d502b6\n"
        ".inst 0xebfda024\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d402b6\n"
        ".inst 0xebfda021\n"
        ".inst 0xe0560000\n"
        ".inst 0x1a000002\n"
        ".inst 0xe1d502b6\n"
        ".inst 0xe1d412b6\n"
        ".inst 0xe0400001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002e491c, 76)
extern "C" __attribute__((naked)) void camp_func_002e491c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xebfead2c\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebfead29\n"
        ".inst 0xe0500006\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xebff26dd\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff26da\n"
        ".inst 0xe5d42054\n"
        ".inst 0xe5d00054\n"
        ".inst 0xe0420000\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002e49ec, 76)
extern "C" __attribute__((naked)) void camp_func_002e49ec() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xebfeacf8\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebfeacf5\n"
        ".inst 0xe0560000\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xebff3f8d\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff3f8a\n"
        ".inst 0xe5d0006f\n"
        ".inst 0xe5d4106f\n"
        ".inst 0xe0400001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00201384, 80)
extern "C" u32 engine_func_00201384(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = engine_func_00296f60(0x1u, 0u, 0u, 0u);
    u32 t2 = func_0010f110(t1, 0u, 0u, 0u);
    u32 t3 = (t1 & 0xffu);
    u32 t4 = func_002c36ec(t3, 0u, 0u, 0u);
    u32 t5 = script_vm_func_002bf9e8(t0, 0u, 0u, 0u);
    u32 t6 = func_002c36ec(t2, 0u, 0u, 0u);
    u32 t7 = battle_func_0028df54(t5, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x00207280, 80)
extern "C" __attribute__((naked)) void camp_func_00207280() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a05001\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xeb02c834\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xeb02c831\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe5d42002\n"
        ".inst 0xe5d00002\n"
        ".inst 0xe0520000\n"
        ".inst 0x1a000006\n"
        ".inst 0xe5d10003\n"
        ".inst 0xe5d42003\n"
        ".inst 0xe0500002\n"
        ".inst 0x1a000002\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xe1d110b0\n"
        ".inst 0xe0400001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00227918, 80)
extern "C" __attribute__((naked)) void ui_func_00227918() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe24dd028\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1a04001\n"
        ".inst 0xe1a05002\n"
        ".inst 0xeb01b0d9\n"
        ".inst 0xe1a01006\n"
        ".inst 0xeb016c96\n"
        ".inst 0xe1a06000\n"
        ".inst 0xeb01b0d5\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe1a02006\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xeb007f24\n"
        ".inst 0xe1dd00b2\n"
        ".inst 0xe5840000\n"
        ".inst 0xe1dd00f4\n"
        ".inst 0xe5850000\n"
        ".inst 0xe28dd028\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00262448, 80)
extern "C" __attribute__((naked)) void script_vm_func_00262448() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe1a06001\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe1a01002\n"
        ".inst 0xe1a07003\n"
        ".inst 0xe1a00006\n"
        ".inst 0xeb01749a\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a01007\n"
        ".inst 0xe1a00006\n"
        ".inst 0xeb017496\n"
        ".inst 0xe1d0c0b8\n"
        ".inst 0xe1d420b8\n"
        ".inst 0xe1d430ba\n"
        ".inst 0xe1d000ba\n"
        ".inst 0xe042100c\n"
        ".inst 0xe1c511b8\n"
        ".inst 0xe0430000\n"
        ".inst 0xe1c501ba\n"
        ".inst 0xe8bd81f0\n"
    );
}

// DECOMP_FUNC(0x002841a0, 80)
extern "C" __attribute__((naked)) void script_vm_func_002841a0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a05001\n"
        ".inst 0xeb00c94e\n"
        ".inst 0xe5901034\n"
        ".inst 0xe3550000\n"
        ".inst 0xe5841000\n"
        ".inst 0xe5901038\n"
        ".inst 0xe5841004\n"
        ".inst 0xe590103c\n"
        ".inst 0xe5841008\n"
        ".inst 0xe5901040\n"
        ".inst 0xe584100c\n"
        ".inst 0x0a000004\n"
        ".inst 0xe1d000bc\n"
        ".inst 0xeb00c17a\n"
        ".inst 0xe3500000\n"
        ".inst 0x11d006ba\n"
        ".inst 0x11c401b0\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002ac3b8, 80)
extern "C" __attribute__((naked)) void engine_func_002ac3b8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe2800008\n"
        ".inst 0xebffdb33\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a00000c\n"
        ".inst 0xe2840008\n"
        ".inst 0xebffdb2c\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000008\n"
        ".inst 0xe5d40045\n"
        ".inst 0xe3500000\n"
        ".inst 0x15940048\n"
        ".inst 0x13500000\n"
        ".inst 0x03a00000\n"
        ".inst 0x0a000002\n"
        ".inst 0xe594004c\n"
        ".inst 0xe3500000\n"
        ".inst 0x13a00001\n"
        ".inst 0xe8bd8010\n"
    );
}

// DECOMP_FUNC(0x002b5b44, 80)
extern "C" __attribute__((naked)) void script_vm_func_002b5b44() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe1b040c1\n"
        ".inst 0xe02440a3\n"
        ".inst 0x5a000001\n"
        ".inst 0xe2700000\n"
        ".inst 0xe2e11000\n"
        ".inst 0xe1130003\n"
        ".inst 0x5a000001\n"
        ".inst 0xe2722000\n"
        ".inst 0xe2e33000\n"
        ".inst 0xebffd264\n"
        ".inst 0xe3140101\n"
        ".inst 0x0a000001\n"
        ".inst 0xe2700000\n"
        ".inst 0xe2e11000\n"
        ".inst 0xe3140102\n"
        ".inst 0x0a000001\n"
        ".inst 0xe2722000\n"
        ".inst 0xe2e33000\n"
        ".inst 0xe8bd8010\n"
    );
}

// DECOMP_FUNC(0x002e4abc, 80)
extern "C" __attribute__((naked)) void camp_func_002e4abc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a05001\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xebff5225\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff5222\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe5d00002\n"
        ".inst 0xe5d42002\n"
        ".inst 0xe0500002\n"
        ".inst 0x1a000006\n"
        ".inst 0xe5d40003\n"
        ".inst 0xe5d12003\n"
        ".inst 0xe0500002\n"
        ".inst 0x1a000002\n"
        ".inst 0xe1d100b0\n"
        ".inst 0xe1d410b0\n"
        ".inst 0xe0400001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002feb44, 80)
extern "C" __attribute__((naked)) void engine_func_002feb44() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4030\n"
        ".inst 0xe24dd00c\n"
        ".inst 0xe3a00000\n"
        ".inst 0xebfe6102\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe3a00001\n"
        ".inst 0xebfe60ff\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xebff1b33\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe58d1008\n"
        ".inst 0xe3a0200c\n"
        ".inst 0xe1a0100d\n"
        ".inst 0xe3a00010\n"
        ".inst 0xe1cd40f0\n"
        ".inst 0xebff1b8b\n"
        ".inst 0xe28dd00c\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe8bd8030\n"
    );
}

// DECOMP_FUNC(0x00206d38, 84)
extern "C" __attribute__((naked)) void engine_func_00206d38() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xeb02b69f\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xeb02b69c\n"
        ".inst 0xe5d0005b\n"
        ".inst 0xe5d6105b\n"
        ".inst 0xe0500001\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xeb02b696\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xeb02b693\n"
        ".inst 0xe1d429b8\n"
        ".inst 0xe1d009b8\n"
        ".inst 0xe0420000\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00207138, 84)
extern "C" __attribute__((naked)) void func_00207138() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe5900000\n"
        ".inst 0xe1a05001\n"
        ".inst 0xeb029db2\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe5950000\n"
        ".inst 0xeb029daf\n"
        ".inst 0xe1d002b8\n"
        ".inst 0xe1d612b8\n"
        ".inst 0xe0500001\n"
        ".inst 0x1a000007\n"
        ".inst 0xe5940000\n"
        ".inst 0xeb029da9\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe5950000\n"
        ".inst 0xeb029da6\n"
        ".inst 0xe1d002b4\n"
        ".inst 0xe1d412b4\n"
        ".inst 0xe0400001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002193e0, 84)
extern "C" __attribute__((naked)) void engine_func_002193e0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xeb026cf5\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xeb026cf2\n"
        ".inst 0xe1d61ab6\n"
        ".inst 0xe1d00ab6\n"
        ".inst 0xe0510000\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xeb026cec\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xeb026ce9\n"
        ".inst 0xe1d429b8\n"
        ".inst 0xe1d009b8\n"
        ".inst 0xe0420000\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00221114, 84)
extern "C" u32 engine_func_00221114(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[8] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = ui_func_0028df3c(0x0u, a1, a2, a3);
    u32 t1 = func_0028686c(t0, 0u, 0u, 0u);
    u32 t2 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t3 = engine_func_00289640(t2, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x0u);
    u32 t4 = engine_func_00286928(t1, t2, t3, 0x13u);
    return t4;
}

// DECOMP_FUNC(0x0024f1a4, 84)
extern "C" u32 battle_func_0024f1a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = engine_func_00155a80(t0, 0u, 0u, 0u);
    *reinterpret_cast<u32*>((t0 + 0x70u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t0 + 0x6cu)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t0 + 0x60u)) = static_cast<u32>(0x0u);
    u32 t2 = (t0 + 0xcu);
    *reinterpret_cast<u32*>((t0 + 0x64u)) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((t2 + 0x1cu)) = static_cast<u32>(0x0u);
    u32 t3 = (t0 + 0xcu);
    u32 t4 = static_cast<u32>(*reinterpret_cast<const u32*>((t3 + 0x1cu)));
    *reinterpret_cast<u32*>((t0 + 0x6cu)) = static_cast<u32>(t4);
    u32 t5 = (t0 + 0xcu);
    u32 t6 = static_cast<u32>(*reinterpret_cast<const u32*>((t5 + 0x24u)));
    *reinterpret_cast<u32*>((t0 + 0x64u)) = static_cast<u32>(t6);
    u32 t7 = (t0 + 0xcu);
    u32 t8 = static_cast<u32>(*reinterpret_cast<const u32*>((t7 + 0x20u)));
    *reinterpret_cast<u32*>((t0 + 0x60u)) = static_cast<u32>(t8);
    return t8;
}

// DECOMP_FUNC(0x0026fbd0, 84)
extern "C" __attribute__((naked)) void script_vm_func_0026fbd0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe52de004\n"
        ".inst 0xe24dd014\n"
        ".inst 0xe3e01000\n"
        ".inst 0xe1cd10b4\n"
        ".inst 0xe1cd10b8\n"
        ".inst 0xe1cd10b6\n"
        ".inst 0xe1cd10ba\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe3a01001\n"
        ".inst 0xe5cd1000\n"
        ".inst 0xe5cd200c\n"
        ".inst 0xe1cd20be\n"
        ".inst 0xe1cd21b0\n"
        ".inst 0xe1cd00b2\n"
        ".inst 0xe3a02012\n"
        ".inst 0xe1a0100d\n"
        ".inst 0xe3a00005\n"
        ".inst 0xeb015767\n"
        ".inst 0xe28dd014\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe49df004\n"
    );
}

// DECOMP_FUNC(0x00296d8c, 84)
extern "C" __attribute__((naked)) void script_vm_func_00296d8c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4030\n"
        ".inst 0xe24dd00c\n"
        ".inst 0xe59dc01c\n"
        ".inst 0xe59d4020\n"
        ".inst 0xed9d0a06\n"
        ".inst 0xe35c0000\n"
        ".inst 0x0a00000b\n"
        ".inst 0xe59c5014\n"
        ".inst 0xe08c4204\n"
        ".inst 0xe0844005\n"
        ".inst 0xe5945004\n"
        ".inst 0xe3550000\n"
        ".inst 0x0a000005\n"
        ".inst 0xe5944008\n"
        ".inst 0xe09cc004\n"
        ".inst 0x0a000002\n"
        ".inst 0xed8d0a00\n"
        ".inst 0xe58dc004\n"
        ".inst 0xebffbfa0\n"
        ".inst 0xe28dd00c\n"
        ".inst 0xe8bd8030\n"
    );
}

// DECOMP_FUNC(0x002dce58, 84)
extern "C" __attribute__((naked)) void engine_func_002dce58() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xebff5e57\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff5e54\n"
        ".inst 0xe1d616f6\n"
        ".inst 0xe1d006f6\n"
        ".inst 0xe0510000\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xebff5e4e\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff5e4b\n"
        ".inst 0xe1d009b8\n"
        ".inst 0xe1d419b8\n"
        ".inst 0xe0400001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002e46d0, 84)
extern "C" __attribute__((naked)) void engine_func_002e46d0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xebff4039\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff4036\n"
        ".inst 0xe5d6105b\n"
        ".inst 0xe5d0005b\n"
        ".inst 0xe0510000\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xebff4030\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff402d\n"
        ".inst 0xe1d009b8\n"
        ".inst 0xe1d419b8\n"
        ".inst 0xe0400001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002e4764, 84)
extern "C" __attribute__((naked)) void engine_func_002e4764() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xebff4014\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff4011\n"
        ".inst 0xe5d61059\n"
        ".inst 0xe5d00059\n"
        ".inst 0xe0510000\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xebff400b\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff4008\n"
        ".inst 0xe1d429b8\n"
        ".inst 0xe1d009b8\n"
        ".inst 0xe0420000\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002e4998, 84)
extern "C" __attribute__((naked)) void func_002e4998() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xebff26c5\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff26c2\n"
        ".inst 0xe5d61055\n"
        ".inst 0xe5d00055\n"
        ".inst 0xe0510000\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xebff26bc\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff26b9\n"
        ".inst 0xe5d42054\n"
        ".inst 0xe5d00054\n"
        ".inst 0xe0420000\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002f27a0, 84)
extern "C" __attribute__((naked)) void engine_func_002f27a0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xebff0805\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff0802\n"
        ".inst 0xe1d00ab6\n"
        ".inst 0xe1d61ab6\n"
        ".inst 0xe0500001\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xebff07fc\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff07f9\n"
        ".inst 0xe1d009b8\n"
        ".inst 0xe1d419b8\n"
        ".inst 0xe0400001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002f31bc, 84)
extern "C" __attribute__((naked)) void engine_func_002f31bc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a00001\n"
        ".inst 0xebfe65d4\n"
        ".inst 0xe1a05000\n"
        ".inst 0xebfda634\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe58010ac\n"
        ".inst 0xe5805090\n"
        ".inst 0xe5942088\n"
        ".inst 0xe3520000\n"
        ".inst 0x158200ac\n"
        ".inst 0x15942088\n"
        ".inst 0x158020b0\n"
        ".inst 0x0584008c\n"
        ".inst 0x058010b0\n"
        ".inst 0xe5942080\n"
        ".inst 0xe2821001\n"
        ".inst 0xe5a41080\n"
        ".inst 0xe5840008\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002013e8, 88)
extern "C" __attribute__((naked)) void camp_func_002013e8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a05001\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xeb027606\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xeb027603\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe5d00003\n"
        ".inst 0xe5d42003\n"
        ".inst 0xe200001f\n"
        ".inst 0xe202201f\n"
        ".inst 0xe0500002\n"
        ".inst 0x1a000006\n"
        ".inst 0xe5d40002\n"
        ".inst 0xe5d12002\n"
        ".inst 0xe0500002\n"
        ".inst 0x1a000002\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xe1d110b0\n"
        ".inst 0xe0400001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00219434, 88)
extern "C" __attribute__((naked)) void engine_func_00219434() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xeb026ce0\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xeb026cdd\n"
        ".inst 0xe5961054\n"
        ".inst 0xe5900054\n"
        ".inst 0xe1a01a21\n"
        ".inst 0xe0510a20\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xeb026cd6\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xeb026cd3\n"
        ".inst 0xe1d429b8\n"
        ".inst 0xe1d009b8\n"
        ".inst 0xe0420000\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00230ec0, 88)
extern "C" __attribute__((naked)) void func_00230ec0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4038\n"
        ".inst 0xee002a10\n"
        ".inst 0xee003a90\n"
        ".inst 0xecd01a04\n"
        ".inst 0xe1a0c001\n"
        ".inst 0xe1a0000c\n"
        ".inst 0xe59d4010\n"
        ".inst 0xeeb80ac0\n"
        ".inst 0xee711aa2\n"
        ".inst 0xee322a03\n"
        ".inst 0xeef80ae0\n"
        ".inst 0xed9d1a05\n"
        ".inst 0xe1a03004\n"
        ".inst 0xed8d1a00\n"
        ".inst 0xee310a80\n"
        ".inst 0xee721a20\n"
        ".inst 0xeefd0ac0\n"
        ".inst 0xeebd0ae1\n"
        ".inst 0xee101a90\n"
        ".inst 0xee102a10\n"
        ".inst 0xeb02358c\n"
        ".inst 0xe8bd8038\n"
    );
}

// DECOMP_FUNC(0x002356ec, 88)
extern "C" __attribute__((naked)) void script_vm_func_002356ec() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe59005ac\n"
        ".inst 0xe1a06001\n"
        ".inst 0xeb016e45\n"
        ".inst 0xe3700001\n"
        ".inst 0xe1a05000\n"
        ".inst 0x12840b01\n"
        ".inst 0x12800f6d\n"
        ".inst 0x1a000005\n"
        ".inst 0xe59405a0\n"
        ".inst 0xe1a01006\n"
        ".inst 0xeb016e3d\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe2840b01\n"
        ".inst 0xe2800f6a\n"
        ".inst 0xe58405c4\n"
        ".inst 0xe5900000\n"
        ".inst 0xe1a01005\n"
        ".inst 0xeb0186a9\n"
        ".inst 0xe1a00005\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002738b4, 88)
extern "C" __attribute__((naked)) void script_vm_func_002738b4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe590000c\n"
        ".inst 0xe3a0100f\n"
        ".inst 0xe3a05000\n"
        ".inst 0xe5841004\n"
        ".inst 0xe3500000\n"
        ".inst 0xe5845000\n"
        ".inst 0x0a000001\n"
        ".inst 0xeb0142a0\n"
        ".inst 0xe584500c\n"
        ".inst 0xe5940010\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000001\n"
        ".inst 0xeb01429b\n"
        ".inst 0xe5845010\n"
        ".inst 0xe5940014\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000001\n"
        ".inst 0xeb00cf15\n"
        ".inst 0xe5845014\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002904ec, 88)
extern "C" __attribute__((naked)) void script_vm_func_002904ec() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a05000\n"
        ".inst 0xeb009881\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe2800f4e\n"
        ".inst 0xeb00cb62\n"
        ".inst 0xe3500001\n"
        ".inst 0x8a000003\n"
        ".inst 0xe5d40138\n"
        ".inst 0xe3500030\n"
        ".inst 0x03a00000\n"
        ".inst 0x0a000008\n"
        ".inst 0xe5d40147\n"
        ".inst 0xe3500000\n"
        ".inst 0x03a00001\n"
        ".inst 0x0a000004\n"
        ".inst 0xeb007678\n"
        ".inst 0xe0800105\n"
        ".inst 0xe5d00202\n"
        ".inst 0xe2000004\n"
        ".inst 0xe1a00120\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x0029ad98, 88)
extern "C" u32 ui_func_0029ad98(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_002931cc(0x77u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x5u) : (0x4u);
    u32 t2 = battle_func_002931cc(0x78u, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? ((t1 + 0x1u)) : (t1);
    u32 t4 = battle_func_002931cc(0x79u, 0u, 0u, 0u);
    u32 t5 = (t4 != 0x0u) ? ((t3 + 0x1u)) : (t3);
    u32 t6 = battle_func_002931cc(0x7au, 0u, 0u, 0u);
    u32 t7 = (t6 != 0x0u) ? ((t5 + 0x1u)) : (t5);
    u32 t8 = (static_cast<s32>(t7) > static_cast<s32>(0x8u)) ? (0x8u) : (t7);
    return t8;
}

// DECOMP_FUNC(0x0029cb94, 88)
extern "C" u32 script_vm_func_0029cb94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_002931cc(0x7bu, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x5u) : (0x4u);
    u32 t2 = battle_func_002931cc(0x7cu, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? ((t1 + 0x1u)) : (t1);
    u32 t4 = battle_func_002931cc(0x7du, 0u, 0u, 0u);
    u32 t5 = (t4 != 0x0u) ? ((t3 + 0x1u)) : (t3);
    u32 t6 = battle_func_002931cc(0x7eu, 0u, 0u, 0u);
    u32 t7 = (t6 != 0x0u) ? ((t5 + 0x1u)) : (t5);
    u32 t8 = (static_cast<s32>(t7) > static_cast<s32>(0x8u)) ? (0x8u) : (t7);
    return t8;
}

// DECOMP_FUNC(0x002aa8b0, 88)
extern "C" __attribute__((naked)) void battle_func_002aa8b0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04001\n"
        ".inst 0xe2811004\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe8910006\n"
        ".inst 0xe5900034\n"
        ".inst 0xe0811002\n"
        ".inst 0xe0411000\n"
        ".inst 0xe2411018\n"
        ".inst 0xe1a011a1\n"
        ".inst 0xe5801008\n"
        ".inst 0xe1c400d4\n"
        ".inst 0xebfa73d1\n"
        ".inst 0xe594100c\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe3811004\n"
        ".inst 0xe584100c\n"
        ".inst 0xe5951030\n"
        ".inst 0xe5841008\n"
        ".inst 0xe5850034\n"
        ".inst 0xe5850030\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002aec80, 88)
extern "C" __attribute__((naked)) void script_vm_func_002aec80() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe24dd040\n"
        ".inst 0xe1a06002\n"
        ".inst 0xe28d2050\n"
        ".inst 0xe1a05001\n"
        ".inst 0xe8921002\n"
        ".inst 0xe3a04000\n"
        ".inst 0xe58d4010\n"
        ".inst 0xe58d4014\n"
        ".inst 0xe58d4018\n"
        ".inst 0xe28de008\n"
        ".inst 0xe88d0009\n"
        ".inst 0xe88e1002\n"
        ".inst 0xe3a02001\n"
        ".inst 0xe1cd22bc\n"
        ".inst 0xe1cd22be\n"
        ".inst 0xe1a0200d\n"
        ".inst 0xe1a01006\n"
        ".inst 0xe1a00005\n"
        ".inst 0xebfa5711\n"
        ".inst 0xe28dd040\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002bb88c, 88)
extern "C" __attribute__((naked)) void engine_func_002bb88c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4030\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe5900000\n"
        ".inst 0xe1a05001\n"
        ".inst 0xe24dd00c\n"
        ".inst 0xe3c01001\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xebffb400\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe2100102\n"
        ".inst 0x4a000004\n"
        ".inst 0xe89d0005\n"
        ".inst 0xe284400c\n"
        ".inst 0xe8840005\n"
        ".inst 0xe8850005\n"
        ".inst 0xea000002\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe584000c\n"
        ".inst 0xe5840010\n"
        ".inst 0xe28dd00c\n"
        ".inst 0xe1a00001\n"
        ".inst 0xe8bd8030\n"
    );
}

// DECOMP_FUNC(0x002dca40, 88)
extern "C" __attribute__((naked)) void camp_func_002dca40() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a05001\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xebff0870\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff086d\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe5d00003\n"
        ".inst 0xe5d42003\n"
        ".inst 0xe200001f\n"
        ".inst 0xe202201f\n"
        ".inst 0xe0500002\n"
        ".inst 0x1a000006\n"
        ".inst 0xe5d40002\n"
        ".inst 0xe5d12002\n"
        ".inst 0xe0500002\n"
        ".inst 0x1a000002\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xe1d110b0\n"
        ".inst 0xe0400001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002dcc78, 88)
extern "C" __attribute__((naked)) void camp_func_002dcc78() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a05001\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xebfdb36d\n"
        ".inst 0xe1a07000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebfdb36a\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xebfeb10a\n"
        ".inst 0xebfec1fb\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebfeb106\n"
        ".inst 0xebfec1f7\n"
        ".inst 0xe0540000\n"
        ".inst 0x1a000002\n"
        ".inst 0xe1d702b6\n"
        ".inst 0xe1d612b6\n"
        ".inst 0xe0400001\n"
        ".inst 0xe8bd81f0\n"
    );
}

// DECOMP_FUNC(0x002e14a8, 88)
extern "C" __attribute__((naked)) void engine_func_002e14a8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xebff608f\n"
        ".inst 0xe1b04000\n"
        ".inst 0xe3a05802\n"
        ".inst 0x0a00000e\n"
        ".inst 0xebff5ffd\n"
        ".inst 0xe5940008\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a00000a\n"
        ".inst 0xe5805008\n"
        ".inst 0xe5940010\n"
        ".inst 0xe3801020\n"
        ".inst 0xe5841010\n"
        ".inst 0xe5940008\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000003\n"
        ".inst 0xebff7090\n"
        ".inst 0xe5940010\n"
        ".inst 0xe3800004\n"
        ".inst 0xe5840010\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002e1500, 88)
extern "C" __attribute__((naked)) void engine_func_002e1500() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xebff6079\n"
        ".inst 0xe1b04000\n"
        ".inst 0xe3a05803\n"
        ".inst 0x0a00000e\n"
        ".inst 0xebff5fe7\n"
        ".inst 0xe5940008\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a00000a\n"
        ".inst 0xe5805008\n"
        ".inst 0xe5940010\n"
        ".inst 0xe3801040\n"
        ".inst 0xe5841010\n"
        ".inst 0xe5940008\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000003\n"
        ".inst 0xebff707a\n"
        ".inst 0xe5940010\n"
        ".inst 0xe3800004\n"
        ".inst 0xe5840010\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002f27f4, 88)
extern "C" __attribute__((naked)) void engine_func_002f27f4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xebff07f0\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff07ed\n"
        ".inst 0xe5900054\n"
        ".inst 0xe5961054\n"
        ".inst 0xe1a00a20\n"
        ".inst 0xe0500a21\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xebff07e6\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff07e3\n"
        ".inst 0xe1d009b8\n"
        ".inst 0xe1d419b8\n"
        ".inst 0xe0400001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00206f7c, 92)
extern "C" __attribute__((naked)) void func_00206f7c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xeb02b630\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xeb02b62d\n"
        ".inst 0xe5961070\n"
        ".inst 0xe5902070\n"
        ".inst 0xe20100ff\n"
        ".inst 0xe20210ff\n"
        ".inst 0xe0500001\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xeb02b625\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xeb02b622\n"
        ".inst 0xe5d4206f\n"
        ".inst 0xe5d0006f\n"
        ".inst 0xe0420000\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00210758, 92)
extern "C" __attribute__((naked)) void func_00210758() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe24dd040\n"
        ".inst 0xe1a0c001\n"
        ".inst 0xe28d1048\n"
        ".inst 0xe3800902\n"
        ".inst 0xec910a04\n"
        ".inst 0xe1a04002\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe88d0009\n"
        ".inst 0xed8d0a02\n"
        ".inst 0xedcd1a03\n"
        ".inst 0xe58d2010\n"
        ".inst 0xe28d2014\n"
        ".inst 0xe3a01001\n"
        ".inst 0xecc20a02\n"
        ".inst 0xe1a0200d\n"
        ".inst 0xe1cd12bc\n"
        ".inst 0xe1cd12be\n"
        ".inst 0xe1a01004\n"
        ".inst 0xe1a0000c\n"
        ".inst 0xebfcd05a\n"
        ".inst 0xe28dd040\n"
        ".inst 0xe8bd8010\n"
    );
}

// DECOMP_FUNC(0x0021178c, 92)
extern "C" __attribute__((naked)) void ui_func_0021178c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xeb020940\n"
        ".inst 0xe2800a02\n"
        ".inst 0xe5900234\n"
        ".inst 0xe8bd4010\n"
        ".inst 0xe1a00000\n"
        ".inst 0xe92d4030\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe24dd00c\n"
        ".inst 0xe3a00000\n"
        ".inst 0xeb0215e9\n"
        ".inst 0xe1a05000\n"
        ".inst 0xeb01df9f\n"
        ".inst 0xe3a0c000\n"
        ".inst 0xe1a02000\n"
        ".inst 0xe3a03007\n"
        ".inst 0xe1a01005\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe58dc000\n"
        ".inst 0xe58dc004\n"
        ".inst 0xeb01d451\n"
        ".inst 0xe28dd00c\n"
        ".inst 0xe8bd8030\n"
    );
}

// DECOMP_FUNC(0x00237bb8, 92)
extern "C" __attribute__((naked)) void func_00237bb8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe2806008\n"
        ".inst 0xe5900010\n"
        ".inst 0xe1a04006\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a00000e\n"
        ".inst 0xe5945004\n"
        ".inst 0xe1550004\n"
        ".inst 0x0a000007\n"
        ".inst 0xe1a01005\n"
        ".inst 0xe5955004\n"
        ".inst 0xe5940008\n"
        ".inst 0xe3a02001\n"
        ".inst 0xeb0001c5\n"
        ".inst 0xe1550004\n"
        ".inst 0xe320f000\n"
        ".inst 0x1afffff7\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe5840008\n"
        ".inst 0xe5844000\n"
        ".inst 0xe5844004\n"
        ".inst 0xe2460008\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x0023d1d4, 92)
extern "C" __attribute__((naked)) void func_0023d1d4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4030\n"
        ".inst 0xe24dd094\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe1a04001\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xeb01e49f\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xeb01e486\n"
        ".inst 0xe3a00002\n"
        ".inst 0xe1a0cc24\n"
        ".inst 0xe1a01824\n"
        ".inst 0xe5cd0018\n"
        ".inst 0xe5cdc02a\n"
        ".inst 0xe1a03424\n"
        ".inst 0xe3a0200e\n"
        ".inst 0xe5cd102b\n"
        ".inst 0xe1a01005\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xe5cd201d\n"
        ".inst 0xe5cd302c\n"
        ".inst 0xeb01e410\n"
        ".inst 0xe28dd094\n"
        ".inst 0xe8bd8030\n"
    );
}

// DECOMP_FUNC(0x00250f58, 92)
extern "C" u32 camp_func_00250f58(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = Tbb_GetGlobalSubTable(0x9u, 0x3u, a2, a3);
    u32 t1 = (a0 - a1);
    u32 t2 = (t1 + 0xau);
    u32 t3 = (static_cast<s32>(t2) < static_cast<s32>(0x0u)) ? (0x0u) : (t2);
    u32 t4 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
    if (t4 <= t3) {
        u32 t5 = Tbb_GetRowCount(t0, 0u, 0u, 0u);
        u32 t6 = (t5 - 0x1u);
    }
    u32 t7 = Tbb_GetPayloadData(t0, 0u, 0u, 0u);
    u32 t8 = (t7 + (t3 << 0x1u));
    u32 t9 = static_cast<u32>(*reinterpret_cast<const u16*>(t8));
    return t9;
}

// DECOMP_FUNC(0x002315c8, 96)
extern "C" __attribute__((naked)) void camp_func_002315c8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe1a06002\n"
        ".inst 0xe1a07003\n"
        ".inst 0xe1cd41d8\n"
        ".inst 0xeb02383c\n"
        ".inst 0xe1d010f8\n"
        ".inst 0xe5861000\n"
        ".inst 0xe1d010fa\n"
        ".inst 0xe5871000\n"
        ".inst 0xe590100c\n"
        ".inst 0xe3510000\n"
        ".inst 0x0a000004\n"
        ".inst 0xe1d110f0\n"
        ".inst 0xe5841000\n"
        ".inst 0xe590000c\n"
        ".inst 0xe1d000f2\n"
        ".inst 0xea000004\n"
        ".inst 0xe1d010b4\n"
        ".inst 0xe3c11902\n"
        ".inst 0xe5841000\n"
        ".inst 0xe1d000b6\n"
        ".inst 0xe3c00902\n"
        ".inst 0xe5850000\n"
        ".inst 0xe8bd81f0\n"
    );
}

// DECOMP_FUNC(0x00234840, 96)
extern "C" __attribute__((naked)) void camp_func_00234840() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a00001\n"
        ".inst 0xe1a01002\n"
        ".inst 0xe1a02003\n"
        ".inst 0xe59d3018\n"
        ".inst 0xe6bf2072\n"
        ".inst 0xe6bf1071\n"
        ".inst 0xe6bf0070\n"
        ".inst 0xe6bf3073\n"
        ".inst 0xe1a08003\n"
        ".inst 0xe1a05002\n"
        ".inst 0xe1a06001\n"
        ".inst 0xe1a07000\n"
        ".inst 0xeb01a69d\n"
        ".inst 0xe1d415ba\n"
        ".inst 0xe1c405b8\n"
        ".inst 0xe1c475bc\n"
        ".inst 0xe1c465be\n"
        ".inst 0xe1c456b0\n"
        ".inst 0xe2810001\n"
        ".inst 0xe1c486b2\n"
        ".inst 0xe1c405ba\n"
        ".inst 0xe8bd81f0\n"
    );
}

// DECOMP_FUNC(0x002bd2e8, 96)
extern "C" __attribute__((naked)) void engine_func_002bd2e8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe1a0c000\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1b04001\n"
        ".inst 0xe1a00002\n"
        ".inst 0x13500000\n"
        ".inst 0x03a00000\n"
        ".inst 0x13a05000\n"
        ".inst 0x0a00000e\n"
        ".inst 0xe0801085\n"
        ".inst 0xe1d110b0\n"
        ".inst 0xe3510000\n"
        ".inst 0x12855001\n"
        ".inst 0x1afffffa\n"
        ".inst 0xe3530000\n"
        ".inst 0x1a000003\n"
        ".inst 0xe5941000\n"
        ".inst 0xe1a02085\n"
        ".inst 0xe08c1081\n"
        ".inst 0xeb0000b6\n"
        ".inst 0xe5940000\n"
        ".inst 0xe0800005\n"
        ".inst 0xe5840000\n"
        ".inst 0xe1a00005\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00206dcc, 100)
extern "C" __attribute__((naked)) void engine_func_00206dcc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xeb02b67a\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xeb02b677\n"
        ".inst 0xe5961054\n"
        ".inst 0xe5902054\n"
        ".inst 0xe1a00b01\n"
        ".inst 0xe1a01b02\n"
        ".inst 0xe1a00b20\n"
        ".inst 0xe1a01b21\n"
        ".inst 0xe0500001\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xeb02b66d\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xeb02b66a\n"
        ".inst 0xe1d429b8\n"
        ".inst 0xe1d009b8\n"
        ".inst 0xe0420000\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00245414, 100)
extern "C" __attribute__((naked)) void battle_func_00245414() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe1a04000\n"
        ".inst 0xeb01c68f\n"
        ".inst 0xe2800c06\n"
        ".inst 0xe1d010b8\n"
        ".inst 0xe3110001\n"
        ".inst 0x1a000010\n"
        ".inst 0xe1d010ba\n"
        ".inst 0xe1510004\n"
        ".inst 0x0a00000d\n"
        ".inst 0xe1d020bc\n"
        ".inst 0xe1520004\n"
        ".inst 0x11d030be\n"
        ".inst 0x11530004\n"
        ".inst 0x0a000008\n"
        ".inst 0xe3510000\n"
        ".inst 0xe6ff1074\n"
        ".inst 0x01c010ba\n"
        ".inst 0x0a000004\n"
        ".inst 0xe3520000\n"
        ".inst 0x01c010bc\n"
        ".inst 0x0a000001\n"
        ".inst 0xe3530000\n"
        ".inst 0x01c010be\n"
        ".inst 0xe8bd8010\n"
    );
}

// DECOMP_FUNC(0x002b4d78, 100)
extern "C" __attribute__((naked)) void engine_func_002b4d78() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a05001\n"
        ".inst 0xe3a06000\n"
        ".inst 0xe28400b4\n"
        ".inst 0xebfa6316\n"
        ".inst 0xe5901008\n"
        ".inst 0xe1b02000\n"
        ".inst 0xe5841178\n"
        ".inst 0x0a00000a\n"
        ".inst 0xe5901000\n"
        ".inst 0xe3510000\n"
        ".inst 0x11a00001\n"
        ".inst 0x1afffffb\n"
        ".inst 0xe590000c\n"
        ".inst 0xe5840188\n"
        ".inst 0xe5c4618c\n"
        ".inst 0xe5941184\n"
        ".inst 0xe1510000\n"
        ".inst 0x05846188\n"
        ".inst 0x05846184\n"
        ".inst 0xe5920008\n"
        ".inst 0xe1500005\n"
        ".inst 0x1affffeb\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002b5d0c, 100)
extern "C" __attribute__((naked)) void engine_func_002b5d0c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe2800030\n"
        ".inst 0xe1a04000\n"
        ".inst 0xeb003761\n"
        ".inst 0xe5965024\n"
        ".inst 0xe3550000\n"
        ".inst 0x0a00000c\n"
        ".inst 0xe5950000\n"
        ".inst 0xe5860024\n"
        ".inst 0xe596002c\n"
        ".inst 0xe2800001\n"
        ".inst 0xe586002c\n"
        ".inst 0xe5961014\n"
        ".inst 0xe1a00005\n"
        ".inst 0xe3110001\n"
        ".inst 0xe5961018\n"
        ".inst 0x0a000002\n"
        ".inst 0xe0811000\n"
        ".inst 0xe3a02000\n"
        ".inst 0xebfa107c\n"
        ".inst 0xe1a00004\n"
        ".inst 0xeb00372e\n"
        ".inst 0xe1a00005\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002c3a44, 100)
extern "C" __attribute__((naked)) void engine_func_002c3a44() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe28d0018\n"
        ".inst 0xe1a05001\n"
        ".inst 0xe8900180\n"
        ".inst 0xe1a06002\n"
        ".inst 0xe1a01003\n"
        ".inst 0xe2840018\n"
        ".inst 0xebfa0c9d\n"
        ".inst 0xe1a01007\n"
        ".inst 0xe2840018\n"
        ".inst 0xebfa0c9e\n"
        ".inst 0xe1a01008\n"
        ".inst 0xe2840018\n"
        ".inst 0xebfa0ca3\n"
        ".inst 0xe1a02006\n"
        ".inst 0xe1a01005\n"
        ".inst 0xe2840018\n"
        ".inst 0xebfa0c11\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000002\n"
        ".inst 0xe5941054\n"
        ".inst 0xe2811001\n"
        ".inst 0xe5841054\n"
        ".inst 0xe8bd81f0\n"
    );
}

// DECOMP_FUNC(0x002d7ae4, 100)
extern "C" u32 engine_func_002d7ae4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u8 sp_buf[8] = {};
    u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));
    u32 t0 = func_002892a0(a0, a1, a2, a3);
    u32 t1 = func_003823c8(t0, 0u, 0u, 0u);
    u32 t2 = (t1 & 0xffu);
    u32 t3 = func_0028686c(t2, 0u, 0u, 0u);
    u32 t4 = engine_func_00296f60(0x0u, 0u, 0u, 0u);
    u32 t5 = engine_func_00289640(t4, 0u, 0u, 0u);
    *reinterpret_cast<u32*>(sp_base) = static_cast<u32>(0x0u);
    *reinterpret_cast<u32*>((sp_base + 0x4u)) = static_cast<u32>(0x0u);
    u32 t6 = engine_func_00286928(t3, t4, t5, t2);
    return t6;
}

// DECOMP_FUNC(0x002e47b8, 100)
extern "C" __attribute__((naked)) void engine_func_002e47b8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xebff3fff\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff3ffc\n"
        ".inst 0xe5900054\n"
        ".inst 0xe5961054\n"
        ".inst 0xe1a00b00\n"
        ".inst 0xe1a01b01\n"
        ".inst 0xe1a00b20\n"
        ".inst 0xe1a01b21\n"
        ".inst 0xe0500001\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xebff3ff2\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff3fef\n"
        ".inst 0xe1d009b8\n"
        ".inst 0xe1d419b8\n"
        ".inst 0xe0400001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002f49c8, 100)
extern "C" __attribute__((naked)) void engine_func_002f49c8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe92d4010\n"
        ".inst 0xebfe8962\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xebfe895f\n"
        ".inst 0xe3500000\n"
        ".inst 0x13500001\n"
        ".inst 0x1a00000d\n"
        ".inst 0xebff354d\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000004\n"
        ".inst 0xe3a00000\n"
        ".inst 0xebfe4be3\n"
        ".inst 0xe3a00001\n"
        ".inst 0xebfe4be1\n"
        ".inst 0xea000005\n"
        ".inst 0xe1a01004\n"
        ".inst 0xe3a00000\n"
        ".inst 0xebfeaf17\n"
        ".inst 0xe1a01004\n"
        ".inst 0xe3a00001\n"
        ".inst 0xebfeaf14\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe8bd8010\n"
    );
}

// DECOMP_FUNC(0x00237e94, 104)
extern "C" __attribute__((naked)) void func_00237e94() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe591000c\n"
        ".inst 0xe1a06001\n"
        ".inst 0xe2814004\n"
        ".inst 0xe3a01002\n"
        ".inst 0xeb000364\n"
        ".inst 0xe3500000\n"
        ".inst 0xe3a01000\n"
        ".inst 0x05851000\n"
        ".inst 0x0a00000d\n"
        ".inst 0xe2902008\n"
        ".inst 0x0a000003\n"
        ".inst 0xe5821008\n"
        ".inst 0xe5822000\n"
        ".inst 0xe582100c\n"
        ".inst 0xe5822004\n"
        ".inst 0xe5941000\n"
        ".inst 0xe8800012\n"
        ".inst 0xe5840000\n"
        ".inst 0xe5901000\n"
        ".inst 0xe5810004\n"
        ".inst 0xe5850000\n"
        ".inst 0xe5961014\n"
        ".inst 0xe5801010\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002dccd0, 104)
extern "C" __attribute__((naked)) void engine_func_002dccd0() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d000b0\n"
        ".inst 0xe1a05001\n"
        ".inst 0xebff5eb9\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff5eb6\n"
        ".inst 0xe5d01058\n"
        ".inst 0xe5d62058\n"
        ".inst 0xe1a00221\n"
        ".inst 0xe0500222\n"
        ".inst 0x1a00000b\n"
        ".inst 0xe201000f\n"
        ".inst 0xe202100f\n"
        ".inst 0xe0500001\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1d400b0\n"
        ".inst 0xebff5eab\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1d500b0\n"
        ".inst 0xebff5ea8\n"
        ".inst 0xe1d429b8\n"
        ".inst 0xe1d009b8\n"
        ".inst 0xe0420000\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002f1438, 104)
extern "C" __attribute__((naked)) void ui_func_002f1438() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe3a00000\n"
        ".inst 0xebfe96c6\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe3a00001\n"
        ".inst 0xebfe96c3\n"
        ".inst 0xe354006d\n"
        ".inst 0xe1a05000\n"
        ".inst 0xaa000005\n"
        ".inst 0xebfe8a0d\n"
        ".inst 0xebfe8a0c\n"
        ".inst 0xe1a01004\n"
        ".inst 0xebfe45c9\n"
        ".inst 0xe590427c\n"
        ".inst 0xea000002\n"
        ".inst 0xe244006d\n"
        ".inst 0xebfedd59\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a01005\n"
        ".inst 0xe1a00004\n"
        ".inst 0xeb032da4\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe320f000\n"
        ".inst 0xebfe90b1\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00223190, 108)
extern "C" __attribute__((naked)) void script_vm_func_00223190() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe92d4010\n"
        ".inst 0xeb01cf70\n"
        ".inst 0xe6ff4070\n"
        ".inst 0xeb019926\n"
        ".inst 0xe3500000\n"
        ".inst 0x1a000008\n"
        ".inst 0xe1a00004\n"
        ".inst 0xeb0496e8\n"
        ".inst 0xeb027b5b\n"
        ".inst 0xe3500000\n"
        ".inst 0x13a00001\n"
        ".inst 0x1a00000c\n"
        ".inst 0xeb011b98\n"
        ".inst 0xe1a00004\n"
        ".inst 0xeb03b911\n"
        ".inst 0xe320f000\n"
        ".inst 0xeb03b907\n"
        ".inst 0xe3500000\n"
        ".inst 0xe320f000\n"
        ".inst 0x0a000004\n"
        ".inst 0xeb01ce7b\n"
        ".inst 0xe3a00090\n"
        ".inst 0xe320f000\n"
        ".inst 0xeb025660\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe8bd8010\n"
    );
}

// DECOMP_FUNC(0x002231fc, 108)
extern "C" __attribute__((naked)) void script_vm_func_002231fc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe92d4010\n"
        ".inst 0xeb01cf55\n"
        ".inst 0xe6ff4070\n"
        ".inst 0xeb01990b\n"
        ".inst 0xe3500000\n"
        ".inst 0x1a000008\n"
        ".inst 0xe1a00004\n"
        ".inst 0xeb04983b\n"
        ".inst 0xeb027b40\n"
        ".inst 0xe3500000\n"
        ".inst 0x13a00001\n"
        ".inst 0x1a00000c\n"
        ".inst 0xeb011b7d\n"
        ".inst 0xe1a00004\n"
        ".inst 0xebffca66\n"
        ".inst 0xe320f000\n"
        ".inst 0xebffca56\n"
        ".inst 0xe3500000\n"
        ".inst 0xe320f000\n"
        ".inst 0x0a000004\n"
        ".inst 0xeb01ce60\n"
        ".inst 0xe3a00090\n"
        ".inst 0xe320f000\n"
        ".inst 0xeb025645\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe8bd8010\n"
    );
}

// DECOMP_FUNC(0x00230e54, 108)
extern "C" __attribute__((naked)) void func_00230e54() {
    asm volatile(
        ".arm\n"
        ".inst 0xee003a10\n"
        ".inst 0xe52de004\n"
        ".inst 0xed902a01\n"
        ".inst 0xedd02a03\n"
        ".inst 0xee002a90\n"
        ".inst 0xed901a00\n"
        ".inst 0xeeb80ac0\n"
        ".inst 0xee322a22\n"
        ".inst 0xedd01a02\n"
        ".inst 0xe24dd00c\n"
        ".inst 0xeef80ae0\n"
        ".inst 0xee311a21\n"
        ".inst 0xe59dc010\n"
        ".inst 0xe1a02001\n"
        ".inst 0xee320a00\n"
        ".inst 0xee710a20\n"
        ".inst 0xeebd0ac0\n"
        ".inst 0xeefd0ae0\n"
        ".inst 0xed8d0a00\n"
        ".inst 0xe58dc004\n"
        ".inst 0xe5900010\n"
        ".inst 0xee103a90\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe3a00002\n"
        ".inst 0xeb0239a7\n"
        ".inst 0xe28dd00c\n"
        ".inst 0xe49df004\n"
    );
}

// DECOMP_FUNC(0x00230f18, 108)
extern "C" __attribute__((naked)) void ui_func_00230f18() {
    asm volatile(
        ".arm\n"
        ".inst 0xee003a10\n"
        ".inst 0xe52de004\n"
        ".inst 0xed902a01\n"
        ".inst 0xedd02a03\n"
        ".inst 0xee002a90\n"
        ".inst 0xed901a00\n"
        ".inst 0xeeb80ac0\n"
        ".inst 0xee322a22\n"
        ".inst 0xedd01a02\n"
        ".inst 0xe24dd00c\n"
        ".inst 0xeef80ae0\n"
        ".inst 0xee311a21\n"
        ".inst 0xe59dc010\n"
        ".inst 0xe1a02001\n"
        ".inst 0xee320a00\n"
        ".inst 0xee710a20\n"
        ".inst 0xeebd0ac0\n"
        ".inst 0xeefd0ae0\n"
        ".inst 0xed8d0a00\n"
        ".inst 0xe58dc004\n"
        ".inst 0xe5900010\n"
        ".inst 0xee103a90\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe3a00002\n"
        ".inst 0xeb023938\n"
        ".inst 0xe28dd00c\n"
        ".inst 0xe49df004\n"
    );
}

// DECOMP_FUNC(0x0026c97c, 108)
extern "C" __attribute__((naked)) void script_vm_func_0026c97c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d40f8\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe1a06002\n"
        ".inst 0xe1a07001\n"
        ".inst 0xe1a00001\n"
        ".inst 0xeb011faf\n"
        ".inst 0xe1b04000\n"
        ".inst 0x03a00001\n"
        ".inst 0x0a000010\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe1a03000\n"
        ".inst 0xe58d0000\n"
        ".inst 0xe1a02006\n"
        ".inst 0xe1a01004\n"
        ".inst 0xe1a00005\n"
        ".inst 0xebff18cf\n"
        ".inst 0xe1b05000\n"
        ".inst 0x03560000\n"
        ".inst 0x1a000005\n"
        ".inst 0xe5d4006e\n"
        ".inst 0xe3100001\n"
        ".inst 0x1a000002\n"
        ".inst 0xe3a01001\n"
        ".inst 0xe1a00007\n"
        ".inst 0xebff9178\n"
        ".inst 0xe1a00005\n"
        ".inst 0xe8bd80f8\n"
    );
}

// DECOMP_FUNC(0x0026e910, 108)
extern "C" __attribute__((naked)) void ui_func_0026e910() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe1500001\n"
        ".inst 0xe1a04000\n"
        ".inst 0xb1a04001\n"
        ".inst 0xe59d7018\n"
        ".inst 0xb1a01000\n"
        ".inst 0xe3520000\n"
        ".inst 0x01a00004\n"
        ".inst 0x0a000010\n"
        ".inst 0xe0820fa2\n"
        ".inst 0xe3530000\n"
        ".inst 0xe0445001\n"
        ".inst 0xe1a060c0\n"
        ".inst 0xb2633000\n"
        ".inst 0xe1a00003\n"
        ".inst 0xe1a01002\n"
        ".inst 0xeb015e01\n"
        ".inst 0xe0410006\n"
        ".inst 0xe1a01006\n"
        ".inst 0xe0000590\n"
        ".inst 0xeb015dfd\n"
        ".inst 0xe3500000\n"
        ".inst 0xb2600000\n"
        ".inst 0xe3570000\n"
        ".inst 0x10450000\n"
        ".inst 0xe0440000\n"
        ".inst 0xe8bd81f0\n"
    );
}

// DECOMP_FUNC(0x002a150c, 108)
extern "C" __attribute__((naked)) void engine_func_002a150c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4030\n"
        ".inst 0xe1a04001\n"
        ".inst 0xe24dd00c\n"
        ".inst 0xe3a01000\n"
        ".inst 0xebffffab\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe5d40330\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a00000f\n"
        ".inst 0xe2840c03\n"
        ".inst 0xe2800031\n"
        ".inst 0xeb008ab0\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe5841331\n"
        ".inst 0xe5841335\n"
        ".inst 0xe5841339\n"
        ".inst 0xe584133d\n"
        ".inst 0xe2102102\n"
        ".inst 0xe5c41330\n"
        ".inst 0x5a000004\n"
        ".inst 0xe1a01000\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xeb006605\n"
        ".inst 0xe1c000d0\n"
        ".inst 0xe1c500f4\n"
        ".inst 0xe28dd00c\n"
        ".inst 0xe8bd8030\n"
    );
}

// DECOMP_FUNC(0x002c0144, 108)
extern "C" __attribute__((naked)) void camp_func_002c0144() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe24dd008\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a05001\n"
        ".inst 0xe1a07002\n"
        ".inst 0xe59d2020\n"
        ".inst 0xe1a08003\n"
        ".inst 0xe3a06000\n"
        ".inst 0xe28d1004\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xeb000011\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a00000a\n"
        ".inst 0xe59d0000\n"
        ".inst 0xe1540000\n"
        ".inst 0xca000007\n"
        ".inst 0xe0841007\n"
        ".inst 0xe1500001\n"
        ".inst 0xd59d0004\n"
        ".inst 0xd1550000\n"
        ".inst 0xca000002\n"
        ".inst 0xe0851008\n"
        ".inst 0xe1500001\n"
        ".inst 0xd3a06001\n"
        ".inst 0xe28dd008\n"
        ".inst 0xe1a00006\n"
        ".inst 0xe8bd81f0\n"
    );
}

// DECOMP_FUNC(0x0026ace0, 112)
extern "C" u32 camp_func_0026ace0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = battle_func_002931cc(0x12u, a1, a2, a3);
    u32 t1 = (t0 != 0x0u) ? (0x3u) : (0x2u);
    u32 t2 = battle_func_002931cc(0x13u, 0u, 0u, 0u);
    u32 t3 = (t2 != 0x0u) ? ((t1 + 0x1u)) : (t1);
    u32 t4 = battle_func_002931cc(0x14u, 0u, 0u, 0u);
    u32 t5 = (t4 != 0x0u) ? ((t3 + 0x1u)) : (t3);
    u32 t6 = battle_func_002931cc(0x15u, 0u, 0u, 0u);
    u32 t7 = (t6 != 0x0u) ? ((t5 + 0x1u)) : (t5);
    u32 t8 = battle_func_002931cc(0x16u, 0u, 0u, 0u);
    u32 t9 = (t8 != 0x0u) ? ((t7 + 0x1u)) : (t7);
    u32 t10 = battle_func_002931cc(0x17u, 0u, 0u, 0u);
    u32 t11 = (t10 != 0x0u) ? ((t9 + 0x1u)) : (t9);
    return t11;
}

// DECOMP_FUNC(0x00288310, 112)
extern "C" __attribute__((naked)) void func_00288310() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe5900528\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe3500000\n"
        ".inst 0x13500001\n"
        ".inst 0x02841b01\n"
        ".inst 0x03a05003\n"
        ".inst 0x02811f9e\n"
        ".inst 0x0a000004\n"
        ".inst 0xe3500002\n"
        ".inst 0x02841b01\n"
        ".inst 0x13a05000\n"
        ".inst 0x03a05004\n"
        ".inst 0x02811fae\n"
        ".inst 0xe5d405f4\n"
        ".inst 0xe1500005\n"
        ".inst 0x0a000008\n"
        ".inst 0xe2843e53\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe1a00004\n"
        ".inst 0xeb00ce90\n"
        ".inst 0xe2841a01\n"
        ".inst 0xe594052c\n"
        ".inst 0xe2811f63\n"
        ".inst 0xeb00ce77\n"
        ".inst 0xe5c455f4\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002c3ba8, 112)
extern "C" __attribute__((naked)) void ui_func_002c3ba8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe5900528\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe3500000\n"
        ".inst 0x13500001\n"
        ".inst 0x02841b01\n"
        ".inst 0x03a05001\n"
        ".inst 0x02811f7e\n"
        ".inst 0x0a000004\n"
        ".inst 0xe3500002\n"
        ".inst 0x02841b01\n"
        ".inst 0x13a05000\n"
        ".inst 0x03a05002\n"
        ".inst 0x02811f8e\n"
        ".inst 0xe5d405f4\n"
        ".inst 0xe1500005\n"
        ".inst 0x0a000008\n"
        ".inst 0xe2843e53\n"
        ".inst 0xe3a02000\n"
        ".inst 0xe1a00004\n"
        ".inst 0xebffe06a\n"
        ".inst 0xe2841a01\n"
        ".inst 0xe594052c\n"
        ".inst 0xe2811f63\n"
        ".inst 0xebffe051\n"
        ".inst 0xe5c455f4\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x002f3210, 112)
extern "C" __attribute__((naked)) void engine_func_002f3210() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d40f8\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a00001\n"
        ".inst 0xe3a03080\n"
        ".inst 0xe3a02001\n"
        ".inst 0xe1a0100d\n"
        ".inst 0xebff4b03\n"
        ".inst 0xe1a06000\n"
        ".inst 0xebfe65ba\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe1a00006\n"
        ".inst 0xebff4447\n"
        ".inst 0xebfda618\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe58010ac\n"
        ".inst 0xe5805090\n"
        ".inst 0xe5942088\n"
        ".inst 0xe3520000\n"
        ".inst 0x158200ac\n"
        ".inst 0x15942088\n"
        ".inst 0x158020b0\n"
        ".inst 0x0584008c\n"
        ".inst 0x058010b0\n"
        ".inst 0xe5942080\n"
        ".inst 0xe2821001\n"
        ".inst 0xe5a41080\n"
        ".inst 0xe5840008\n"
        ".inst 0xe8bd80f8\n"
    );
}

// DECOMP_FUNC(0x002cdd1c, 116)
extern "C" u32 script_vm_func_002cdd1c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00296f60(0x0u, a1, a2, a3);
    u32 t1 = static_cast<u32>(static_cast<u16>(t0));
    u32 t2 = engine_func_00289640(t0, 0u, 0u, 0u);
    if (t2 == 0x0u) {
        u32 t3 = ui_func_0028df3c(0x1u, 0u, 0u, 0u);
        u32 t4 = UIQuest_func_0026a02c(t3, 0u, 0u, 0u);
        u32 t5 = script_vm_func_002fec44(t1, 0u, 0u, 0u);
    }
    u32 t6 = script_vm_func_002fec24(t2, 0u, 0u, 0u);
    if (t6 == 0x0u) return t6;
    u32 t7 = script_vm_func_00296bd8(t6, 0u, 0u, 0u);
    u32 t8 = script_vm_func_002b8b78(0x90u, 0u, 0u, 0u);
    u32 t9 = (~(0x0u));
    u32 t10 = ui_func_0028df3c(t9, 0u, 0u, 0u);
    u32 t11 = script_vm_func_0028df0c(0x0u, 0u, 0u, 0u);
    return 0x1u;
}

// DECOMP_FUNC(0x002ec4bc, 116)
extern "C" __attribute__((naked)) void func_002ec4bc() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe5900114\n"
        ".inst 0xe3a06000\n"
        ".inst 0xe1a05006\n"
        ".inst 0xe3500002\n"
        ".inst 0x13500004\n"
        ".inst 0xe5940108\n"
        ".inst 0x03a05001\n"
        ".inst 0xe3500002\n"
        ".inst 0x1a000003\n"
        ".inst 0xe3a00e12\n"
        ".inst 0xe19000b4\n"
        ".inst 0xe3500000\n"
        ".inst 0x03a05000\n"
        ".inst 0xe1a01005\n"
        ".inst 0xe1a00004\n"
        ".inst 0xebfd89ee\n"
        ".inst 0xe3500000\n"
        ".inst 0xe320f000\n"
        ".inst 0x0a000005\n"
        ".inst 0xe3550000\n"
        ".inst 0x03a00000\n"
        ".inst 0x05c40128\n"
        ".inst 0xe5940114\n"
        ".inst 0xe3a06002\n"
        ".inst 0xe5840110\n"
        ".inst 0xe1a00006\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x0024efe8, 120)
extern "C" __attribute__((naked)) void ui_func_0024efe8() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4038\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe5903008\n"
        ".inst 0xe5930058\n"
        ".inst 0xe593c054\n"
        ".inst 0xe040000c\n"
        ".inst 0xe1b00140\n"
        ".inst 0x0a000014\n"
        ".inst 0xe5932008\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe5b25014\n"
        ".inst 0xe3550000\n"
        ".inst 0x01a02000\n"
        ".inst 0x10822005\n"
        ".inst 0xe3520000\n"
        ".inst 0x03a00000\n"
        ".inst 0x0a000003\n"
        ".inst 0xe0822201\n"
        ".inst 0xe5b25028\n"
        ".inst 0xe3550000\n"
        ".inst 0x10850002\n"
        ".inst 0xe58d0000\n"
        ".inst 0xe5930034\n"
        ".inst 0xe79c2101\n"
        ".inst 0xe7901101\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xeb0669b1\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe5c40058\n"
        ".inst 0xe8bd8038\n"
    );
}

// DECOMP_FUNC(0x0026f9f4, 124)
extern "C" __attribute__((naked)) void camp_func_0026f9f4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4030\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe590001c\n"
        ".inst 0xe24dd00c\n"
        ".inst 0xe3a05000\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000014\n"
        ".inst 0xeb009fc2\n"
        ".inst 0xe594001c\n"
        ".inst 0xeb0091d8\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a00000f\n"
        ".inst 0xe8940007\n"
        ".inst 0xe88d0007\n"
        ".inst 0xe1a0100d\n"
        ".inst 0xe594001c\n"
        ".inst 0xeb0091b8\n"
        ".inst 0xed940a06\n"
        ".inst 0xe594001c\n"
        ".inst 0xeeb01a40\n"
        ".inst 0xeef00a40\n"
        ".inst 0xeb009197\n"
        ".inst 0xe594001c\n"
        ".inst 0xe284100c\n"
        ".inst 0xeb00917e\n"
        ".inst 0xe3a00000\n"
        ".inst 0xeb00b06e\n"
        ".inst 0xe3a05001\n"
        ".inst 0xe28dd00c\n"
        ".inst 0xe1a00005\n"
        ".inst 0xe8bd8030\n"
    );
}

// DECOMP_FUNC(0x002b6d94, 124)
extern "C" __attribute__((naked)) void battle_func_002b6d94() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04001\n"
        ".inst 0xe3500005\n"
        ".inst 0xe3a01000\n"
        ".inst 0x03a01002\n"
        ".inst 0x0a00000a\n"
        ".inst 0xca000004\n"
        ".inst 0xe3500003\n"
        ".inst 0x0a000007\n"
        ".inst 0xe3500004\n"
        ".inst 0x03a01001\n"
        ".inst 0xea000004\n"
        ".inst 0xe350005c\n"
        ".inst 0x03a01004\n"
        ".inst 0x0a000001\n"
        ".inst 0xe350005d\n"
        ".inst 0x03a01003\n"
        ".inst 0xe3a0000a\n"
        ".inst 0xeb002838\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe320f000\n"
        ".inst 0xeb00282b\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe1a00006\n"
        ".inst 0xeb002814\n"
        ".inst 0xe1540000\n"
        ".inst 0x30640184\n"
        ".inst 0x30800204\n"
        ".inst 0x30850100\n"
        ".inst 0x23a00000\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x0029e990, 132)
extern "C" __attribute__((naked)) void camp_func_0029e990() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d40f8\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe3a06003\n"
        ".inst 0xe5900000\n"
        ".inst 0xe3a07000\n"
        ".inst 0xe1a04007\n"
        ".inst 0xe1560f20\n"
        ".inst 0x1a000007\n"
        ".inst 0xe1a00880\n"
        ".inst 0xe3a03000\n"
        ".inst 0xe1a008a0\n"
        ".inst 0xe1a02003\n"
        ".inst 0xe3a01001\n"
        ".inst 0xe58d7000\n"
        ".inst 0xebfff9cc\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe5950004\n"
        ".inst 0xe5951000\n"
        ".inst 0xe1a00f00\n"
        ".inst 0xe1800121\n"
        ".inst 0xe1560f20\n"
        ".inst 0x1a000008\n"
        ".inst 0xe58d7000\n"
        ".inst 0xe5950000\n"
        ".inst 0xe3a03000\n"
        ".inst 0xe1a02003\n"
        ".inst 0xe3a01001\n"
        ".inst 0xe1a00100\n"
        ".inst 0xe1a008a0\n"
        ".inst 0xebfff9bd\n"
        ".inst 0xe0844000\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe8bd80f8\n"
    );
}

// DECOMP_FUNC(0x002b5318, 132)
extern "C" __attribute__((naked)) void func_002b5318() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe1a02001\n"
        ".inst 0xe1b01000\n"
        ".inst 0xe24dd010\n"
        ".inst 0xe3a04000\n"
        ".inst 0x0a000017\n"
        ".inst 0xe591c00c\n"
        ".inst 0xe281000c\n"
        ".inst 0xe3a03000\n"
        ".inst 0xe35c0000\n"
        ".inst 0x1080000c\n"
        ".inst 0x01a00003\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000002\n"
        ".inst 0xe590c000\n"
        ".inst 0xe31c0102\n"
        ".inst 0x03a00000\n"
        ".inst 0xe3500000\n"
        ".inst 0x1a00000a\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe58d0000\n"
        ".inst 0xe28d0008\n"
        ".inst 0xe5cd3004\n"
        ".inst 0xebfa28dc\n"
        ".inst 0xe28d1008\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xebffcb0f\n"
        ".inst 0xe5dd0004\n"
        ".inst 0xe3500000\n"
        ".inst 0x03844112\n"
        ".inst 0xe28dd010\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe8bd8010\n"
    );
}

// DECOMP_FUNC(0x00231e38, 136)
extern "C" __attribute__((naked)) void func_00231e38() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe3a04000\n"
        ".inst 0xeb01360f\n"
        ".inst 0xeebd0ac0\n"
        ".inst 0xee100a10\n"
        ".inst 0xe35000b4\n"
        ".inst 0x0a000018\n"
        ".inst 0xca00000a\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000014\n"
        ".inst 0xe350002d\n"
        ".inst 0x03a04003\n"
        ".inst 0x0a000012\n"
        ".inst 0xe350005a\n"
        ".inst 0x03a04002\n"
        ".inst 0x0a00000f\n"
        ".inst 0xe3500087\n"
        ".inst 0x03a04001\n"
        ".inst 0xea00000c\n"
        ".inst 0xe35000e1\n"
        ".inst 0x03a04007\n"
        ".inst 0x0a000009\n"
        ".inst 0xe2400c01\n"
        ".inst 0xe250000e\n"
        ".inst 0x03a04006\n"
        ".inst 0x0a000005\n"
        ".inst 0xe350002d\n"
        ".inst 0x03a04005\n"
        ".inst 0x0a000002\n"
        ".inst 0xe350005a\n"
        ".inst 0x1a000000\n"
        ".inst 0xe3a04004\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe8bd8010\n"
    );
}

// DECOMP_FUNC(0x002bb804, 136)
extern "C" __attribute__((naked)) void engine_func_002bb804() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d43f0\n"
        ".inst 0xe1b05003\n"
        ".inst 0xe24dd00c\n"
        ".inst 0xe1a07000\n"
        ".inst 0xe1a09001\n"
        ".inst 0xe1a06002\n"
        ".inst 0xe3a08000\n"
        ".inst 0x0a000015\n"
        ".inst 0xe897000d\n"
        ".inst 0xe58d5004\n"
        ".inst 0xe3c01001\n"
        ".inst 0xe28d0008\n"
        ".inst 0xe58d6000\n"
        ".inst 0xebffa56c\n"
        ".inst 0xe1b01fa0\n"
        ".inst 0xe320f000\n"
        ".inst 0x1a00000e\n"
        ".inst 0xe2871004\n"
        ".inst 0xe59dc008\n"
        ".inst 0xe8910009\n"
        ".inst 0xe088800c\n"
        ".inst 0xe090000c\n"
        ".inst 0xe0a34fcc\n"
        ".inst 0xe8810011\n"
        ".inst 0xe15c0005\n"
        ".inst 0x0a000003\n"
        ".inst 0xe35c0000\n"
        ".inst 0x1086600c\n"
        ".inst 0x1045500c\n"
        ".inst 0x1affffe9\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe5898000\n"
        ".inst 0xe28dd00c\n"
        ".inst 0xe8bd83f0\n"
    );
}

// DECOMP_FUNC(0x002c5190, 136)
extern "C" __attribute__((naked)) void func_002c5190() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe3a07000\n"
        ".inst 0xe1a04001\n"
        ".inst 0xe1a06007\n"
        ".inst 0xeb000098\n"
        ".inst 0xe3500001\n"
        ".inst 0x1a00000a\n"
        ".inst 0xe5950528\n"
        ".inst 0xe3500000\n"
        ".inst 0x02847f92\n"
        ".inst 0x02846f82\n"
        ".inst 0x0a000007\n"
        ".inst 0xe3500001\n"
        ".inst 0x02847fbe\n"
        ".inst 0x02846fae\n"
        ".inst 0x0a000003\n"
        ".inst 0xe3500002\n"
        ".inst 0x1a000001\n"
        ".inst 0xe28470a8\n"
        ".inst 0xe2846068\n"
        ".inst 0xe2853e53\n"
        ".inst 0xe1a02006\n"
        ".inst 0xe1a01007\n"
        ".inst 0xe1a00005\n"
        ".inst 0xebffdaec\n"
        ".inst 0xe2851a01\n"
        ".inst 0xe595052c\n"
        ".inst 0xe2811f63\n"
        ".inst 0xebffdad3\n"
        ".inst 0xe3a00005\n"
        ".inst 0xe58546f8\n"
        ".inst 0xe5c505f4\n"
        ".inst 0xe8bd81f0\n"
    );
}

// DECOMP_FUNC(0x00225678, 140)
extern "C" __attribute__((naked)) void func_00225678() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe24dd018\n"
        ".inst 0xe1a07001\n"
        ".inst 0xe59d1030\n"
        ".inst 0xe1a06000\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe59d803c\n"
        ".inst 0xe1a05003\n"
        ".inst 0xe1cd00f0\n"
        ".inst 0xe1a04002\n"
        ".inst 0xe1a03000\n"
        ".inst 0xe28d200c\n"
        ".inst 0xe28d1008\n"
        ".inst 0xe1a00006\n"
        ".inst 0xeb00519d\n"
        ".inst 0xe2101102\n"
        ".inst 0x4a00000f\n"
        ".inst 0xe59d0008\n"
        ".inst 0xe1a02008\n"
        ".inst 0xe28d1034\n"
        ".inst 0xe5840000\n"
        ".inst 0xe2840004\n"
        ".inst 0xeb04d352\n"
        ".inst 0xe2101102\n"
        ".inst 0x4a000007\n"
        ".inst 0xe1a03004\n"
        ".inst 0xe1a02005\n"
        ".inst 0xe1a01007\n"
        ".inst 0xe1a00006\n"
        ".inst 0xeb0051be\n"
        ".inst 0xe2001102\n"
        ".inst 0xe3510000\n"
        ".inst 0xa3a00000\n"
        ".inst 0xe28dd018\n"
        ".inst 0xe8bd81f0\n"
    );
}

// DECOMP_FUNC(0x002939a4, 140)
extern "C" __attribute__((naked)) void camp_func_002939a4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4010\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe24dd008\n"
        ".inst 0xe5c41022\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe3a02001\n"
        ".inst 0xe5840004\n"
        ".inst 0xe5842000\n"
        ".inst 0xe58d0000\n"
        ".inst 0xe58d0004\n"
        ".inst 0xe28d2004\n"
        ".inst 0xe1a0100d\n"
        ".inst 0xe1a00004\n"
        ".inst 0xebfeaaec\n"
        ".inst 0xe594102c\n"
        ".inst 0xe59d0000\n"
        ".inst 0xe0400001\n"
        ".inst 0xe1a00600\n"
        ".inst 0xe1a02fc0\n"
        ".inst 0xe0800ea2\n"
        ".inst 0xe1a001c0\n"
        ".inst 0xe5840008\n"
        ".inst 0xe5942030\n"
        ".inst 0xe59d0004\n"
        ".inst 0xe0400002\n"
        ".inst 0xe1a00600\n"
        ".inst 0xe1a03fc0\n"
        ".inst 0xe0800ea3\n"
        ".inst 0xe1a001c0\n"
        ".inst 0xe584000c\n"
        ".inst 0xe1a00601\n"
        ".inst 0xe1a01602\n"
        ".inst 0xe1c401f0\n"
        ".inst 0xe28dd008\n"
        ".inst 0xe8bd8010\n"
    );
}

// DECOMP_FUNC(0x002ac42c, 140)
extern "C" __attribute__((naked)) void engine_func_002ac42c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe5900000\n"
        ".inst 0xe3a02004\n"
        ".inst 0xe3a01018\n"
        ".inst 0xebfa8f16\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000019\n"
        ".inst 0xe3a01000\n"
        ".inst 0xe5801000\n"
        ".inst 0xe5801004\n"
        ".inst 0xe5801008\n"
        ".inst 0xe580100c\n"
        ".inst 0xe5801010\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe5801014\n"
        ".inst 0xe5801000\n"
        ".inst 0xe5a01004\n"
        ".inst 0xe2800004\n"
        ".inst 0xe2843008\n"
        ".inst 0xe2802004\n"
        ".inst 0xe8830006\n"
        ".inst 0xe5802008\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe5c40014\n"
        ".inst 0xe594100c\n"
        ".inst 0xe284200c\n"
        ".inst 0xe2840008\n"
        ".inst 0xeb0001ba\n"
        ".inst 0xe2850004\n"
        ".inst 0xe2851008\n"
        ".inst 0xe1a02004\n"
        ".inst 0xeb004cb0\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x0022100c, 144)
extern "C" __attribute__((naked)) void camp_func_0022100c() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe3a00000\n"
        ".inst 0xeb01d7d1\n"
        ".inst 0xe1b04000\n"
        ".inst 0xe3a05000\n"
        ".inst 0x0a000019\n"
        ".inst 0xe6ff0074\n"
        ".inst 0xeb00b70d\n"
        ".inst 0xe3500000\n"
        ".inst 0x03e05000\n"
        ".inst 0x0a000014\n"
        ".inst 0xe6ff0074\n"
        ".inst 0xeb01ebd3\n"
        ".inst 0xe1a04000\n"
        ".inst 0xeb021e66\n"
        ".inst 0xe3a0100a\n"
        ".inst 0xeb01f77e\n"
        ".inst 0xe3500000\n"
        ".inst 0x1a00000b\n"
        ".inst 0xe1a00004\n"
        ".inst 0xeb021e60\n"
        ".inst 0xe3a01001\n"
        ".inst 0xeb01f778\n"
        ".inst 0xe3500000\n"
        ".inst 0x1a000005\n"
        ".inst 0xe1a00004\n"
        ".inst 0xeb021e5a\n"
        ".inst 0xe3a01002\n"
        ".inst 0xeb01f772\n"
        ".inst 0xe3500000\n"
        ".inst 0x0a000000\n"
        ".inst 0xe3a05001\n"
        ".inst 0xe1a00005\n"
        ".inst 0xeb01b3af\n"
        ".inst 0xe3a00001\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x00248818, 144)
extern "C" __attribute__((naked)) void engine_func_00248818() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4070\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe1a05001\n"
        ".inst 0xeb01e8bc\n"
        ".inst 0xe0651205\n"
        ".inst 0xe0802181\n"
        ".inst 0xe0823184\n"
        ".inst 0xe3a01001\n"
        ".inst 0xe5d3c03c\n"
        ".inst 0xe35c0002\n"
        ".inst 0x05c31042\n"
        ".inst 0xe2443001\n"
        ".inst 0xe0823183\n"
        ".inst 0xe5d3c03c\n"
        ".inst 0xe35c0002\n"
        ".inst 0x05c31042\n"
        ".inst 0xe2843001\n"
        ".inst 0xe0822183\n"
        ".inst 0xe5d2303c\n"
        ".inst 0xe3530002\n"
        ".inst 0x05c21042\n"
        ".inst 0xe2452001\n"
        ".inst 0xe0622202\n"
        ".inst 0xe0802182\n"
        ".inst 0xe0822184\n"
        ".inst 0xe5d2303c\n"
        ".inst 0xe3530002\n"
        ".inst 0x05c21042\n"
        ".inst 0xe2852001\n"
        ".inst 0xe0622202\n"
        ".inst 0xe0800182\n"
        ".inst 0xe0800184\n"
        ".inst 0xe5d0203c\n"
        ".inst 0xe3520002\n"
        ".inst 0x05c01042\n"
        ".inst 0xe8bd8070\n"
    );
}

// DECOMP_FUNC(0x0021a014, 148)
extern "C" __attribute__((naked)) void engine_func_0021a014() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4030\n"
        ".inst 0xe1a04001\n"
        ".inst 0xe1b01002\n"
        ".inst 0xed2d8b02\n"
        ".inst 0xeeb08a40\n"
        ".inst 0xe24dd00c\n"
        ".inst 0xe1a05000\n"
        ".inst 0x0a000001\n"
        ".inst 0xeb00d8ab\n"
        ".inst 0xea000001\n"
        ".inst 0xe320f000\n"
        ".inst 0xeb00f2fd\n"
        ".inst 0xee180a10\n"
        ".inst 0xe35005fe\n"
        ".inst 0x0a000006\n"
        ".inst 0xed8d8a02\n"
        ".inst 0xed8d8a01\n"
        ".inst 0xed8d8a00\n"
        ".inst 0xe3a02002\n"
        ".inst 0xe1a0100d\n"
        ".inst 0xe1a00005\n"
        ".inst 0xeb00d826\n"
        ".inst 0xe3540000\n"
        ".inst 0x0a000009\n"
        ".inst 0xe5940000\n"
        ".inst 0xe3a02002\n"
        ".inst 0xe1a0100d\n"
        ".inst 0xe58d0000\n"
        ".inst 0xe5940004\n"
        ".inst 0xe58d0004\n"
        ".inst 0xe5940008\n"
        ".inst 0xe58d0008\n"
        ".inst 0xe1a00005\n"
        ".inst 0xeb00d7c7\n"
        ".inst 0xe28dd00c\n"
        ".inst 0xecbd8b02\n"
        ".inst 0xe8bd8030\n"
    );
}

// DECOMP_FUNC(0x0023d2b4, 148)
extern "C" __attribute__((naked)) void func_0023d2b4() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d4030\n"
        ".inst 0xe24dd0ac\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe1a04001\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xeb046898\n"
        ".inst 0xe3a00000\n"
        ".inst 0xe5cd001c\n"
        ".inst 0xe5941030\n"
        ".inst 0xe3a02001\n"
        ".inst 0xe58d1000\n"
        ".inst 0xe5941014\n"
        ".inst 0xe1cd10b4\n"
        ".inst 0xe5941018\n"
        ".inst 0xe1cd10b6\n"
        ".inst 0xe5941034\n"
        ".inst 0xe5cd1008\n"
        ".inst 0xe5941038\n"
        ".inst 0xe5cd1009\n"
        ".inst 0xe5941038\n"
        ".inst 0xe5cd100a\n"
        ".inst 0xe5941040\n"
        ".inst 0xe3510000\n"
        ".inst 0x13a01001\n"
        ".inst 0xe5cd100b\n"
        ".inst 0xe594103c\n"
        ".inst 0xe5cd0058\n"
        ".inst 0xe5cd007c\n"
        ".inst 0xe3510000\n"
        ".inst 0x13a01003\n"
        ".inst 0xe5cd100c\n"
        ".inst 0xe5cd00a0\n"
        ".inst 0xe1a01005\n"
        ".inst 0xe1a0000d\n"
        ".inst 0xeb068c7b\n"
        ".inst 0xe28dd0ac\n"
        ".inst 0xe8bd8030\n"
    );
}

// DECOMP_FUNC(0x002f3120, 156)
extern "C" __attribute__((naked)) void engine_func_002f3120() {
    asm volatile(
        ".arm\n"
        ".inst 0xe92d41f0\n"
        ".inst 0xe1a05000\n"
        ".inst 0xe1a06001\n"
        ".inst 0xebfda65d\n"
        ".inst 0xe1a04000\n"
        ".inst 0xe3a020c0\n"
        ".inst 0xe1a01006\n"
        ".inst 0xebff2785\n"
        ".inst 0xe3a01090\n"
        ".inst 0xe1a00004\n"
        ".inst 0xebff4678\n"
        ".inst 0xe3a01001\n"
        ".inst 0xe3a00008\n"
        ".inst 0xe5841084\n"
        ".inst 0xe5c40088\n"
        ".inst 0xe3a07000\n"
        ".inst 0xe5c47089\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe5c4708a\n"
        ".inst 0xebfec3a1\n"
        ".inst 0xe5940098\n"
        ".inst 0xe3800001\n"
        ".inst 0xe5840098\n"
        ".inst 0xe5960090\n"
        ".inst 0xe5840090\n"
        ".inst 0xe59600ac\n"
        ".inst 0xe3500000\n"
        ".inst 0x158040b0\n"
        ".inst 0x159610ac\n"
        ".inst 0x158410ac\n"
        ".inst 0x058470ac\n"
        ".inst 0x05854088\n"
        ".inst 0xe58640ac\n"
        ".inst 0xe58460b0\n"
        ".inst 0xe5950080\n"
        ".inst 0xe2800001\n"
        ".inst 0xe5850080\n"
        ".inst 0xe1a00004\n"
        ".inst 0xe8bd81f0\n"
    );
}

#include "types.h"

extern "C" u32 btlTalkBustUp_func_002959c4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002959c4
extern "C" u32 camp_func_0028c13c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0028c13c
extern "C" u32 camp_func_002a8a08(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a8a08
extern "C" u32 engine_func_00117504(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00117504
extern "C" u32 engine_func_001182dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001182dc
extern "C" u32 engine_func_00118848(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00118848
extern "C" u32 engine_func_00124714(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00124714
extern "C" u32 engine_func_002b96f0(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b96f0
extern "C" u32 engine_func_002c2b1c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2b1c
extern "C" u32 engine_func_002fb1f8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002fb1f8
extern "C" u32 engine_func_0036072c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036072c
extern "C" u32 func_0022c780(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0022c780
extern "C" u32 func_002bbd40(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bbd40
extern "C" u32 func_0036a7b8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0036a7b8
extern "C" u32 script_vm_func_00252630(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00252630
extern "C" u32 script_vm_func_00256364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00256364
extern "C" u32 script_vm_func_002563d4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002563d4
extern "C" u32 script_vm_func_002b66ec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b66ec
extern "C" u32 script_vm_func_002b8b70(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b8b70
extern "C" u32 script_vm_func_002bc210(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002bc210
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8
extern "C" u32 ui_func_002d7f0c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002d7f0c
extern "C" u32 ui_func_002df484(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002df484


// Call targets are declared by ledger name so the ARM CALL relocations remain
// explicit and can be checked against their known code addresses.

// DECOMP_FUNC(0x003b00a8, 12)
extern "C" u32 func_003b00a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0022c780(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003b0164, 12)
extern "C" u32 func_003b0164(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0022c780(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003b0388, 12)
extern "C" u32 func_003b0388(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0022c780(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x003b0564, 12)
extern "C" u32 func_003b0564(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_0022c780(a0, a1, a2, a3);
}

// DECOMP_FUNC(0x0010b7d4, 16)
extern "C" u32 func_0010b7d4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_001182dc(a0, a1, a2, a3);
    return 0x0u;
}

// DECOMP_FUNC(0x0010b7e4, 16)
extern "C" u32 func_0010b7e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00117504(a0, a1, a2, a3);
    return 0x0u;
}

// DECOMP_FUNC(0x0010d224, 16)
extern "C" u32 func_0010d224(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00118848(a0, a1, a2, a3);
    return 0x0u;
}

// DECOMP_FUNC(0x00118838, 16)
extern "C" u32 engine_func_00118838(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_00124714(a0, a1, a2, a3);
    return 0x0u;
}

// DECOMP_FUNC(0x00126084, 16)
extern "C" u32 ui_func_00126084(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s8*>((t0 + 0x8cu)));
    return t1;
}

// DECOMP_FUNC(0x001260a8, 16)
extern "C" u32 ui_func_001260a8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return t1;
}

// DECOMP_FUNC(0x00126220, 16)
extern "C" u32 ui_func_00126220(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s8*>((t0 + 0x94u)));
    return t1;
}

// DECOMP_FUNC(0x00126628, 16)
extern "C" u32 ui_func_00126628(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x38u)));
    return t1;
}

// DECOMP_FUNC(0x00126638, 16)
extern "C" u32 ui_func_00126638(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x3cu)));
    return t1;
}

// DECOMP_FUNC(0x001eb70c, 16)
extern "C" __attribute__((naked)) void ui_func_001eb70c() {
    asm volatile(
        "push {r4, lr}\n"
        "bl ui_func_002c0ac8\n"
        "vldr s0, [r0, #0x3c]\n"
        "pop {r4, pc}\n"
    );
}

// DECOMP_FUNC(0x001ed510, 16)
extern "C" u32 func_001ed510(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002bc210(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0022ebbc, 16)
extern "C" u32 script_vm_func_0022ebbc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_002a8a08(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return t1;
}

// DECOMP_FUNC(0x0026fbc0, 16)
extern "C" u32 script_vm_func_0026fbc0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x20u)));
    return t1;
}

// DECOMP_FUNC(0x002857e4, 16)
extern "C" u32 script_vm_func_002857e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u8*>((t0 + 0x3u)));
    return t1;
}

// DECOMP_FUNC(0x0028d5b4, 16)
extern "C" u32 camp_func_0028d5b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x2au)));
    return t1;
}

// DECOMP_FUNC(0x002b74b4, 16)
extern "C" u32 ui_func_002b74b4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return t1;
}

// DECOMP_FUNC(0x002b755c, 16)
extern "C" u32 ui_func_002b755c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>(t0));
    return t1;
}

// DECOMP_FUNC(0x002bd3ec, 16)
extern "C" u32 script_vm_func_002bd3ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x4cu);
    return t1;
}

// DECOMP_FUNC(0x002c1de4, 16)
extern "C" u32 script_vm_func_002c1de4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002b96f0(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    return t1;
}

// DECOMP_FUNC(0x002f7684, 16)
extern "C" u32 func_002f7684(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_00252630(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x002faf3c, 16)
extern "C" u32 script_vm_func_002faf3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c2b1c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x18u)));
    return t1;
}

// DECOMP_FUNC(0x002fccd4, 16)
extern "C" u32 func_002fccd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002d7f0c(a0, a1, a2, a3);
    return 0x0u;
}

// DECOMP_FUNC(0x0030a868, 16)
extern "C" u32 script_vm_func_0030a868(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b8b70(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0030a97c, 16)
extern "C" u32 script_vm_func_0030a97c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_00256364(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b5d8, 16)
extern "C" u32 func_0030b5d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = camp_func_0028c13c(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0030b5e8, 16)
extern "C" u32 ui_func_0030b5e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = btlTalkBustUp_func_002959c4(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x003112a4, 16)
extern "C" u32 script_vm_func_003112a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002563d4(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x0031ec8c, 16)
extern "C" u32 func_0031ec8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002df484(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x00322ce0, 16)
extern "C" u32 engine_func_00322ce0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002fb1f8(a0, a1, a2, a3);
    return 0x1u;
}

// DECOMP_FUNC(0x003341e4, 16)
extern "C" u32 script_vm_func_003341e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x2cu)));
    return t1;
}

// DECOMP_FUNC(0x0033426c, 16)
extern "C" u32 script_vm_func_0033426c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x1cu)));
    return t1;
}

// DECOMP_FUNC(0x0033427c, 16)
extern "C" u32 script_vm_func_0033427c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002b66ec(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const s16*>((t0 + 0x1eu)));
    return t1;
}

// DECOMP_FUNC(0x00343c8c, 16)
extern "C" u32 func_00343c8c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x1au)));
    return t1;
}

// DECOMP_FUNC(0x00343c9c, 16)
extern "C" u32 func_00343c9c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x16u)));
    return t1;
}

// DECOMP_FUNC(0x00343cd4, 16)
extern "C" u32 func_00343cd4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x14u)));
    return t1;
}

// DECOMP_FUNC(0x00343e00, 16)
extern "C" u32 func_00343e00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_002bbd40(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((t0 + 0x18u)));
    return t1;
}

// DECOMP_FUNC(0x00351d38, 16)
extern "C" u32 func_00351d38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_0036072c(a0, a1, a2, a3);
    u32 t1 = (t0 ^ 0x1u);
    return t1;
}

// DECOMP_FUNC(0x003e5214, 16)
extern "C" u32 func_003e5214(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = func_0036a7b8(a1, a1, a2, a3);
    return t0;
}

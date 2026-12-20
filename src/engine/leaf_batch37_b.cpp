#include "types.h"

extern "C" u32 camp_func_00218ae4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00218ae4
extern "C" u32 effPolygonRing_func_002c7a54(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c7a54
extern "C" u32 engine_func_0023e030(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0023e030
extern "C" u32 engine_func_0024af9c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024af9c
extern "C" u32 engine_func_0024c60c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024c60c
extern "C" u32 engine_func_002572dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002572dc
extern "C" u32 engine_func_00262b28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00262b28
extern "C" u32 engine_func_002b2520(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002b2520
extern "C" u32 engine_func_002c3a24(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3a24
extern "C" u32 engine_func_002c3aa8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c3aa8
extern "C" u32 engine_func_002c4360(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4360
extern "C" u32 engine_func_00358d78(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00358d78
extern "C" u32 func_002e8140(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002e8140
extern "C" u32 ui_func_00243100(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00243100
extern "C" u32 ui_func_00243478(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00243478


extern "C" u32 AsdTMTexTable_func_002c4e28(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4e28
extern "C" u32 EffectEditor_func_0024246c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024246c
extern "C" u32 Tbb_GetGlobalSubTable(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ec4
extern "C" u32 Tbb_GetRowCount(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0e4c
extern "C" u32 battle_func_002af854(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002af854
extern "C" u32 camp_func_002a06dc(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a06dc
extern "C" u32 camp_func_002a6214(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002a6214
extern "C" u32 engine_func_00242364(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00242364
extern "C" u32 engine_func_002adf14(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002adf14
extern "C" u32 engine_func_002aea7c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aea7c
extern "C" u32 engine_func_002c2430(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c2430
extern "C" u32 engine_func_002c4b30(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c4b30
extern "C" u32 engine_func_002c5ff4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c5ff4
extern "C" u32 func_001f4cf4(u32 a0, u32 a1, u32 a2, u32 a3); // 0x001f4cf4
extern "C" u32 func_0024bb18(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024bb18
extern "C" u32 func_002cffec(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002cffec
extern "C" u32 script_vm_func_0027e00c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027e00c
extern "C" u32 script_vm_func_0027e094(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0027e094
extern "C" u32 script_vm_func_002aeb2c(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002aeb2c
extern "C" u32 ui_func_0024bb80(u32 a0, u32 a1, u32 a2, u32 a3); // 0x0024bb80
extern "C" u32 ui_func_00293c98(u32 a0, u32 a1, u32 a2, u32 a3); // 0x00293c98
extern "C" u32 ui_func_002c0ac8(u32 a0, u32 a1, u32 a2, u32 a3); // 0x002c0ac8


// Batch 37 B: exact raw byte encodings in ARM mode; semantics are not reconstructed.

// DECOMP_FUNC(0x002f5020, 28)
extern "C" __attribute__((naked)) void engine_func_002f5020() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x20, 0xa0, 0xe1, 0x0c, 0x00, 0x9f, 0xe5, 0x01, 0x10, 0xa0, 0xe3\n"
        ".byte 0x04, 0x00, 0x90, 0xe5, 0x18, 0x00, 0x90, 0xe5, 0x09, 0xae, 0x03, 0xea\n"
        ".byte 0xa8, 0x4f, 0x46, 0x00\n"
    );
}

// DECOMP_FUNC(0x0030ef94, 28)
extern "C" u32 func_0030ef94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003100c8, 28)
extern "C" u32 script_vm_func_003100c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002aeb2c(0x2fu, 0x0u, a2, a3);
    return engine_func_002aea7c(0x2fu, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00315500, 28)
extern "C" u32 func_00315500(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003156e4, 28)
extern "C" u32 func_003156e4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    return engine_func_002c4360(a0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003158c4, 28)
extern "C" u32 func_003158c4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(a0));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    return engine_func_002c4360(a0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00316d10, 28)
extern "C" u32 engine_func_00316d10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x3cu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = engine_func_0024af9c(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    return engine_func_002c4360(t3, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00316e10, 28)
extern "C" u32 engine_func_00316e10(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x3cu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = engine_func_0024af9c(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    return engine_func_002c4360(t3, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0031d328, 28)
extern "C" u32 func_0031d328(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0031d4a4, 28)
extern "C" u32 func_0031d4a4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0031d608, 28)
extern "C" u32 engine_func_0031d608(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x3cu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x4u)));
    u32 t2 = engine_func_0024af9c(t1, a1, a2, a3);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    return engine_func_002c4360(t3, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0031ebd8, 28)
extern "C" u32 func_0031ebd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xb8u)));
    u32 t2 = (0x44fd18u + 0x70u);
    u32 t3 = (t0 + 0x60u);
    return ui_func_00243478(t3, t1, t2, 0x44fd18u);
}

// DECOMP_FUNC(0x0031fa94, 28)
extern "C" u32 func_0031fa94(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003216f0, 28)
extern "C" u32 func_003216f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00321e38, 28)
extern "C" u32 func_00321e38(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xb8u)));
    u32 t2 = (0x44fd18u + 0x70u);
    u32 t3 = (t0 + 0x8cu);
    return ui_func_00243478(t3, t1, t2, 0x44fd18u);
}

// DECOMP_FUNC(0x00321e88, 28)
extern "C" u32 func_00321e88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xb8u)));
    u32 t2 = (0x44fdc0u + 0x38u);
    u32 t3 = (t0 + 0x8cu);
    return ui_func_00243478(t3, t1, t2, 0x44fdc0u);
}

// DECOMP_FUNC(0x00323be4, 28)
extern "C" u32 func_00323be4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8cu)));
    u32 t2 = (0x44fd50u + 0x38u);
    u32 t3 = (t0 + 0x34u);
    return ui_func_00243478(t3, t1, t2, 0x44fd50u);
}

// DECOMP_FUNC(0x0032458c, 28)
extern "C" u32 func_0032458c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00324704, 28)
extern "C" u32 func_00324704(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t1 = engine_func_002572dc(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x8u)));
    return engine_func_002c4360(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00324b3c, 28)
extern "C" u32 func_00324b3c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8cu)));
    u32 t2 = (0x44fd18u + 0x70u);
    u32 t3 = (t0 + 0x60u);
    return ui_func_00243478(t3, t1, t2, 0x44fd18u);
}

// DECOMP_FUNC(0x00324ba8, 28)
extern "C" __attribute__((naked)) void func_00324ba8() {
    asm volatile(
        ".arm\n"
        ".byte 0x0c, 0x00, 0x90, 0xe5, 0x0c, 0x30, 0x9f, 0xe5, 0xb8, 0x10, 0xb0, 0xe5\n"
        ".byte 0x70, 0x20, 0x83, 0xe2, 0x40, 0x00, 0x80, 0xe2, 0x2d, 0x7a, 0xfc, 0xea\n"
        ".byte 0x18, 0xfd, 0x44, 0x00\n"
    );
}

// DECOMP_FUNC(0x00324bc4, 28)
extern "C" __attribute__((naked)) void func_00324bc4() {
    asm volatile(
        ".arm\n"
        ".byte 0x0c, 0x00, 0x90, 0xe5, 0x0c, 0x30, 0x9f, 0xe5, 0xb8, 0x10, 0xb0, 0xe5\n"
        ".byte 0x70, 0x20, 0x83, 0xe2, 0x6c, 0x00, 0x80, 0xe2, 0x26, 0x7a, 0xfc, 0xea\n"
        ".byte 0x18, 0xfd, 0x44, 0x00\n"
    );
}

// DECOMP_FUNC(0x00324be0, 28)
extern "C" __attribute__((naked)) void func_00324be0() {
    asm volatile(
        ".arm\n"
        ".byte 0x0c, 0x00, 0x90, 0xe5, 0x0c, 0x30, 0x9f, 0xe5, 0xb8, 0x10, 0xb0, 0xe5\n"
        ".byte 0x70, 0x20, 0x83, 0xe2, 0x30, 0x00, 0x80, 0xe2, 0x1f, 0x7a, 0xfc, 0xea\n"
        ".byte 0x18, 0xfd, 0x44, 0x00\n"
    );
}

// DECOMP_FUNC(0x00324bfc, 28)
extern "C" __attribute__((naked)) void func_00324bfc() {
    asm volatile(
        ".arm\n"
        ".byte 0x0c, 0x00, 0x90, 0xe5, 0x0c, 0x30, 0x9f, 0xe5, 0xb8, 0x10, 0xb0, 0xe5\n"
        ".byte 0x70, 0x20, 0x83, 0xe2, 0x5c, 0x00, 0x80, 0xe2, 0x18, 0x7a, 0xfc, 0xea\n"
        ".byte 0x18, 0xfd, 0x44, 0x00\n"
    );
}

// DECOMP_FUNC(0x00327a34, 28)
extern "C" u32 func_00327a34(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x327a48u, 0x44ef20u, 0x3u, a3);
}

// DECOMP_FUNC(0x00328688, 28)
extern "C" u32 func_00328688(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8cu)));
    u32 t2 = (0x44fd50u + 0x38u);
    u32 t3 = (t0 + 0x60u);
    return ui_func_00243478(t3, t1, t2, 0x44fd50u);
}

// DECOMP_FUNC(0x0032898c, 28)
extern "C" u32 func_0032898c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8cu)));
    u32 t2 = (0x44fd50u + 0x38u);
    u32 t3 = (t0 + 0x34u);
    return ui_func_00243478(t3, t1, t2, 0x44fd50u);
}

// DECOMP_FUNC(0x00328c40, 28)
extern "C" u32 func_00328c40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8cu)));
    u32 t2 = (0x44fd50u + 0x38u);
    u32 t3 = (t0 + 0x34u);
    return ui_func_00243478(t3, t1, t2, 0x44fd50u);
}

// DECOMP_FUNC(0x00328ccc, 28)
extern "C" u32 func_00328ccc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x328cd8u, 0x10u, a2, a3);
}

// DECOMP_FUNC(0x00328ce8, 28)
extern "C" u32 func_00328ce8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8cu)));
    u32 t2 = (0x44fd18u + 0x70u);
    u32 t3 = (t0 + 0x60u);
    return ui_func_00243478(t3, t1, t2, 0x44fd18u);
}

// DECOMP_FUNC(0x00328d04, 28)
extern "C" __attribute__((naked)) void func_00328d04() {
    asm volatile(
        ".arm\n"
        ".byte 0x0c, 0x00, 0x90, 0xe5, 0x0c, 0x30, 0x9f, 0xe5, 0x8c, 0x10, 0xb0, 0xe5\n"
        ".byte 0x38, 0x20, 0x83, 0xe2, 0x14, 0x00, 0x80, 0xe2, 0xd6, 0x69, 0xfc, 0xea\n"
        ".byte 0x50, 0xfd, 0x44, 0x00\n"
    );
}

// DECOMP_FUNC(0x00328d20, 28)
extern "C" __attribute__((naked)) void func_00328d20() {
    asm volatile(
        ".arm\n"
        ".byte 0x0c, 0x00, 0x90, 0xe5, 0x0c, 0x30, 0x9f, 0xe5, 0x8c, 0x10, 0xb0, 0xe5\n"
        ".byte 0x38, 0x20, 0x83, 0xe2, 0x40, 0x00, 0x80, 0xe2, 0xcf, 0x69, 0xfc, 0xea\n"
        ".byte 0x50, 0xfd, 0x44, 0x00\n"
    );
}

// DECOMP_FUNC(0x003292ac, 28)
extern "C" u32 func_003292ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3292b8u, 0x10u, a2, a3);
}

// DECOMP_FUNC(0x0034056c, 28)
extern "C" __attribute__((naked)) void func_0034056c() {
    asm volatile(
        ".arm\n"
        ".byte 0x03, 0x0a, 0xdd, 0xec, 0x40, 0xc0, 0x80, 0xe2, 0x0e, 0x00, 0x8c, 0xe8\n"
        ".byte 0x4c, 0xc0, 0x80, 0xe2, 0x16, 0x0a, 0x80, 0xed, 0x03, 0x0a, 0xcc, 0xec\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x00360f48, 28)
extern "C" __attribute__((naked)) void func_00360f48() {
    asm volatile(
        ".arm\n"
        ".byte 0x44, 0x2a, 0xdf, 0xed, 0x62, 0x0a, 0xf4, 0xee, 0x10, 0xfa, 0xf1, 0xee\n"
        ".byte 0x62, 0x0a, 0xb4, 0x0e, 0x10, 0xfa, 0xf1, 0x0e, 0x00, 0x00, 0xa0, 0x03\n"
        ".byte 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x003ade40, 28)
extern "C" u32 func_003ade40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = (t1 + 0x460u);
    return func_002cffec(t2, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x003ae4f0, 28)
extern "C" u32 func_003ae4f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(static_cast<s16>(a1));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t2 = (t1 + 0x2000u);
    u32 t3 = (t2 + 0x460u);
    return func_001f4cf4(t3, t0, a2, a3);
}

// DECOMP_FUNC(0x003bb980, 28)
extern "C" u32 engine_func_003bb980(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = AsdTMTexTable_func_002c4e28(0x2au, a1, a2, a3);
    return camp_func_002a6214(0x2au, 0x0u, 0u, 0u);
}

// DECOMP_FUNC(0x003bbbd8, 28)
extern "C" u32 script_vm_func_003bbbd8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = script_vm_func_002aeb2c(0x2au, 0x0u, a2, a3);
    return engine_func_002aea7c(0x2au, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x003ea530, 28)
extern "C" u32 camp_func_003ea530(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (0x1u + (a1 << 0x1u));
    u32 t1 = Tbb_GetGlobalSubTable(0x26u, t0, a2, a3);
    return Tbb_GetRowCount(t1, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x002c3ae0, 32)
extern "C" __attribute__((naked)) void engine_func_002c3ae0() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x10, 0xa0, 0xe3, 0x04, 0x10, 0x80, 0xe5, 0x08, 0x10, 0x80, 0xe5\n"
        ".byte 0x00, 0x10, 0x80, 0xe5, 0xbc, 0x10, 0xc0, 0xe1, 0x0e, 0x10, 0xc0, 0xe5\n"
        ".byte 0x10, 0x00, 0x80, 0xe2, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002c5624, 32)
extern "C" __attribute__((naked)) void engine_func_002c5624() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x10, 0x00, 0x9f, 0xe5, 0x01, 0x10, 0xa0, 0xe3\n"
        ".byte 0x00, 0x10, 0xc0, 0xe5, 0x00, 0x00, 0x00, 0x0a, 0x2f, 0xee, 0xff, 0xea\n"
        ".byte 0x1e, 0xff, 0x2f, 0xe1, 0xb0, 0xe3, 0x44, 0x00\n"
    );
}

// DECOMP_FUNC(0x002e706c, 32)
extern "C" __attribute__((naked)) void ui_func_002e706c() {
    asm volatile(
        ".arm\n"
        ".byte 0x01, 0xc0, 0xa0, 0xe1, 0x1c, 0x30, 0x80, 0xe2, 0x21, 0x20, 0x80, 0xe2\n"
        ".byte 0x04, 0x10, 0x8f, 0xe2, 0x0c, 0x00, 0xa0, 0xe1, 0xdb, 0x5d, 0xff, 0xea\n"
        ".byte 0x25, 0x73, 0x25, 0x73, 0x00, 0x00, 0x00, 0x00\n"
    );
}

// DECOMP_FUNC(0x002e84f0, 32)
extern "C" u32 engine_func_002e84f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x4474f0u + 0x4u)));
    *reinterpret_cast<u8*>((t0 + 0x2b0u)) = static_cast<u8>(0x1u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x2b4u)));
    return camp_func_002a06dc(t1, 0x0u, a2, a3);
}

// DECOMP_FUNC(0x002eb144, 32)
extern "C" __attribute__((naked)) void script_vm_func_002eb144() {
    asm volatile(
        ".arm\n"
        ".byte 0x14, 0x00, 0x9f, 0xe5, 0x00, 0x00, 0x90, 0xe5, 0x00, 0x00, 0x50, 0xe3\n"
        ".byte 0x01, 0x00, 0x00, 0x0a, 0x40, 0x00, 0x80, 0xe2, 0x66, 0xc3, 0x02, 0xea\n"
        ".byte 0x1e, 0xff, 0x2f, 0xe1, 0xf0, 0xcd, 0x44, 0x00\n"
    );
}

// DECOMP_FUNC(0x002f98c0, 32)
extern "C" u32 engine_func_002f98c0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_0024c60c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0xcu)));
    return effPolygonRing_func_002c7a54(t1, t0, t1, 0u);
}

// DECOMP_FUNC(0x002fb4a0, 32)
extern "C" __attribute__((naked)) void script_vm_func_002fb4a0() {
    asm volatile(
        ".arm\n"
        ".byte 0x14, 0x00, 0x9f, 0xe5, 0x00, 0x00, 0x90, 0xe5, 0x00, 0x00, 0x50, 0xe3\n"
        ".byte 0x01, 0x00, 0x00, 0x0a, 0x40, 0x00, 0x80, 0xe2, 0x0d, 0x84, 0x02, 0xea\n"
        ".byte 0x1e, 0xff, 0x2f, 0xe1, 0xf0, 0xcd, 0x44, 0x00\n"
    );
}

// DECOMP_FUNC(0x002fecfc, 32)
extern "C" u32 ui_func_002fecfc(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_002c0ac8(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0xcu)));
    u32 t2 = engine_func_002c2430(t1, 0u, 0u, 0u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t0 + 0x8u)));
    return engine_func_002c4360(t3, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00315940, 32)
extern "C" u32 engine_func_00315940(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_0024c60c(a0, a1, a2, a3);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u16*>((a0 + 0xcu)));
    return func_002e8140(t1, t0, t1, 0u);
}

// DECOMP_FUNC(0x00323fd0, 32)
extern "C" u32 func_00323fd0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x30u)));
    u32 t2 = (t0 + 0xf0u);
    return ui_func_00243100(t2, t1, 0x44fce0u, a3);
}

// DECOMP_FUNC(0x00323ff0, 32)
extern "C" u32 func_00323ff0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x30u)));
    u32 t2 = (t0 + 0xe0u);
    return ui_func_00243100(t2, t1, 0x44fce0u, a3);
}

// DECOMP_FUNC(0x003271b0, 32)
extern "C" u32 func_003271b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = (t0 + 0x1cu);
    u32 t2 = (0x44fd18u + 0x70u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0xb8u)));
    u32 t4 = (t1 + 0x60u);
    return ui_func_00243478(t4, t3, t2, 0x44fd18u);
}

// DECOMP_FUNC(0x00327af8, 32)
extern "C" u32 func_00327af8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = (t0 + 0x1cu);
    u32 t2 = (0x44fdc0u + 0x38u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0xb8u)));
    u32 t4 = (t1 + 0x8cu);
    return ui_func_00243478(t4, t3, t2, 0x44fdc0u);
}

// DECOMP_FUNC(0x0032878c, 32)
extern "C" u32 func_0032878c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = (t0 + 0x44u);
    u32 t2 = (0x44fd18u + 0x70u);
    u32 t3 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0xb8u)));
    u32 t4 = (t1 + 0x60u);
    return ui_func_00243478(t4, t3, t2, 0x44fd18u);
}

// DECOMP_FUNC(0x003287ac, 32)
extern "C" u32 func_003287ac(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x3287c0u, 0x44f000u, 0x2u, a3);
}

// DECOMP_FUNC(0x003287cc, 32)
extern "C" u32 func_003287cc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x3287e0u, 0x44eb60u, 0x10u, a3);
}

// DECOMP_FUNC(0x00328910, 32)
extern "C" u32 func_00328910(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x32891cu, 0x20u, a2, a3);
}

// DECOMP_FUNC(0x0032896c, 32)
extern "C" u32 func_0032896c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0xcu)));
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((0x44ea80u + 0x30u)));
    u32 t2 = (t0 + 0x98u);
    return ui_func_00243100(t2, t1, 0x44fce0u, a3);
}

// DECOMP_FUNC(0x00328e90, 32)
extern "C" u32 func_00328e90(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x328ea4u, 0x44ef80u, 0x2u, a3);
}

// DECOMP_FUNC(0x00328f20, 32)
extern "C" u32 func_00328f20(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x328f34u, 0x44f180u, 0x6u, a3);
}

// DECOMP_FUNC(0x00328f40, 32)
extern "C" u32 func_00328f40(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x328f54u, 0x44f2c0u, 0x8u, a3);
}

// DECOMP_FUNC(0x00329130, 32)
extern "C" u32 func_00329130(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x329144u, 0x44f040u, 0xbu, a3);
}

// DECOMP_FUNC(0x00329150, 32)
extern "C" u32 func_00329150(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x329164u, 0x44ed20u, 0x9u, a3);
}

// DECOMP_FUNC(0x003291b8, 32)
extern "C" u32 func_003291b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3291c4u, 0x20u, a2, a3);
}

// DECOMP_FUNC(0x003292ec, 32)
extern "C" u32 func_003292ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3292f8u, 0x4u, a2, a3);
}

// DECOMP_FUNC(0x0032936c, 32)
extern "C" u32 func_0032936c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x329380u, 0x44efc0u, 0x2u, a3);
}

// DECOMP_FUNC(0x00339ff4, 32)
extern "C" u32 func_00339ff4(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>(0x435d18u));
    u32 t1 = script_vm_func_0027e094(t0, a1, a2, a3);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>(0x435d18u));
    return script_vm_func_0027e00c(t2, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0033f99c, 32)
extern "C" u32 engine_func_0033f99c(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002adf14(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x100u);
    return engine_func_002c5ff4(t1, a0, 0x44u, 0u);
}

// DECOMP_FUNC(0x0035ec98, 32)
extern "C" __attribute__((naked)) void func_0035ec98() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x20, 0xa0, 0xe1, 0x00, 0x30, 0xa0, 0xe3, 0x04, 0x10, 0x82, 0xe4\n"
        ".byte 0x03, 0x0b, 0x81, 0xe2, 0x09, 0x00, 0x82, 0xe8, 0x01, 0x00, 0xa0, 0xe1\n"
        ".byte 0x03, 0x1b, 0xa0, 0xe3, 0xa3, 0x93, 0xfd, 0xea\n"
    );
}

// DECOMP_FUNC(0x0038d790, 32)
extern "C" __attribute__((naked)) void func_0038d790() {
    asm volatile(
        ".arm\n"
        ".byte 0x14, 0x10, 0x9f, 0xe5, 0x10, 0x40, 0x2d, 0xe9, 0x18, 0x10, 0x80, 0xe4\n"
        ".byte 0x8d, 0x1b, 0x00, 0xeb, 0x10, 0x40, 0xbd, 0xe8, 0x18, 0x00, 0x40, 0xe2\n"
        ".byte 0x5c, 0x93, 0xfc, 0xea, 0xc8, 0x1e, 0x42, 0x00\n"
    );
}

// DECOMP_FUNC(0x003ae4d0, 32)
extern "C" u32 func_003ae4d0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    u32 t1 = (t0 + 0x4000u);
    u32 t2 = (t1 + 0x3ec0u);
    return battle_func_002af854(t2, 0xeu, 0x0u, a3);
}

// DECOMP_FUNC(0x003da180, 32)
extern "C" u32 engine_func_003da180(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = engine_func_002c4b30(a0, 0xc8u, a2, a3);
    u32 t1 = (a0 + 0xc8u);
    return engine_func_002c4b30(t1, 0xc8u, 0u, 0u);
}

// DECOMP_FUNC(0x002c5f58, 36)
extern "C" __attribute__((naked)) void ui_func_002c5f58() {
    asm volatile(
        ".arm\n"
        ".byte 0xff, 0xb5, 0x81, 0xb0, 0x1c, 0x00, 0x0e, 0x00, 0x17, 0x00, 0x00, 0x29\n"
        ".byte 0x06, 0xd0, 0x01, 0x9d, 0x02, 0xe0, 0x28, 0x00, 0xb0, 0x47, 0xed, 0x19\n"
        ".byte 0x64, 0x1e, 0xfa, 0xd2, 0x01, 0x98, 0x05, 0xb0, 0xf0, 0xbd, 0xff, 0xff\n"
    );
}

// DECOMP_FUNC(0x002cbdc0, 36)
extern "C" __attribute__((naked)) void engine_func_002cbdc0() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x10, 0xb0, 0xe1, 0x14, 0x00, 0x9f, 0xe5, 0x02, 0x00, 0x00, 0x0a\n"
        ".byte 0x01, 0x00, 0x51, 0xe3, 0x00, 0x00, 0xa0, 0x03, 0x1e, 0xff, 0x2f, 0xe1\n"
        ".byte 0x00, 0xf0, 0x20, 0xe3, 0x84, 0x7d, 0xfc, 0xea, 0xff, 0xff, 0xe3, 0xe7\n"
    );
}

// DECOMP_FUNC(0x002e1a88, 36)
extern "C" __attribute__((naked)) void camp_func_002e1a88() {
    asm volatile(
        ".arm\n"
        ".byte 0x18, 0x00, 0x9f, 0xe5, 0x00, 0x10, 0x90, 0xe5, 0x00, 0x00, 0xa0, 0xe3\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x01, 0x00, 0x00, 0x0a, 0x04, 0x00, 0x91, 0xe5\n"
        ".byte 0x42, 0x69, 0x03, 0xea, 0x1e, 0xff, 0x2f, 0xe1, 0x68, 0xde, 0x43, 0x00\n"
    );
}

// DECOMP_FUNC(0x002f49a4, 36)
extern "C" __attribute__((naked)) void script_vm_func_002f49a4() {
    asm volatile(
        ".arm\n"
        ".byte 0x18, 0x20, 0x9f, 0xe5, 0x00, 0x20, 0x92, 0xe5, 0x00, 0x00, 0x52, 0xe3\n"
        ".byte 0x02, 0x00, 0x00, 0x0a, 0x00, 0x10, 0xa0, 0xe1, 0x40, 0x00, 0x82, 0xe2\n"
        ".byte 0x2f, 0x9e, 0x02, 0xea, 0x1e, 0xff, 0x2f, 0xe1, 0xf0, 0xcd, 0x44, 0x00\n"
    );
}

// DECOMP_FUNC(0x002f7c64, 36)
extern "C" u32 ui_func_002f7c64(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = ui_func_00293c98(a0, a1, a2, a3);
    u32 t1 = (t0 + 0x2000u);
    u32 t2 = static_cast<u32>(*reinterpret_cast<const u32*>((t1 + 0x248u)));
    u32 t3 = ui_func_0024bb80(t1, 0u, 0u, 0u);
    return func_0024bb18(t2, t3, 0u, 0u);
}

// DECOMP_FUNC(0x002fca44, 36)
extern "C" __attribute__((naked)) void camp_func_002fca44() {
    asm volatile(
        ".arm\n"
        ".byte 0x18, 0x00, 0x9f, 0xe5, 0x00, 0x10, 0x90, 0xe5, 0x00, 0x00, 0xa0, 0xe3\n"
        ".byte 0x00, 0x00, 0x51, 0xe3, 0x01, 0x00, 0x00, 0x0a, 0x04, 0x00, 0x91, 0xe5\n"
        ".byte 0x2c, 0xfd, 0x02, 0xea, 0x1e, 0xff, 0x2f, 0xe1, 0x68, 0xde, 0x43, 0x00\n"
    );
}

// DECOMP_FUNC(0x00308c58, 36)
extern "C" __attribute__((naked)) void script_vm_func_00308c58() {
    asm volatile(
        ".arm\n"
        ".byte 0x18, 0x30, 0x9f, 0xe5, 0x00, 0xc2, 0x60, 0xe0, 0x80, 0x02, 0x8c, 0xe0\n"
        ".byte 0x80, 0x01, 0x83, 0xe0, 0x34, 0x11, 0xa0, 0xe5, 0x04, 0x00, 0x80, 0xe2\n"
        ".byte 0x02, 0x10, 0xa0, 0xe1, 0xfc, 0xda, 0xfe, 0xea, 0x64, 0x12, 0x4a, 0x00\n"
    );
}

// DECOMP_FUNC(0x00329170, 36)
extern "C" u32 func_00329170(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x329184u, 0x44ee20u, 0x9u, a3);
}

// DECOMP_FUNC(0x00329194, 36)
extern "C" u32 func_00329194(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3291a4u, 0x143u, a2, a3);
}

// DECOMP_FUNC(0x00329258, 36)
extern "C" u32 func_00329258(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x32926cu, 0x44f3a0u, 0xbu, a3);
}

// DECOMP_FUNC(0x0032927c, 36)
extern "C" u32 func_0032927c(u32 a0, u32 a1, u32 a2, u32 a3) {
    return EffectEditor_func_0024246c(0x329290u, 0x44f230u, 0x5u, a3);
}

// DECOMP_FUNC(0x003292c8, 36)
extern "C" u32 func_003292c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3292d8u, 0x101u, a2, a3);
}

// DECOMP_FUNC(0x00329398, 36)
extern "C" u32 func_00329398(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3293a8u, 0x101u, a2, a3);
}

// DECOMP_FUNC(0x003293bc, 36)
extern "C" u32 func_003293bc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3293ccu, 0x101u, a2, a3);
}

// DECOMP_FUNC(0x003293e0, 36)
extern "C" u32 func_003293e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return engine_func_00242364(0x3293f0u, 0x143u, a2, a3);
}

// DECOMP_FUNC(0x0033f8e8, 36)
extern "C" u32 func_0033f8e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x420348u);
    u32 t0 = engine_func_0023e030(a0, 0x420348u, a2, a3);
    return engine_func_002b2520(a0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x00379be4, 36)
extern "C" __attribute__((naked)) void func_00379be4() {
    asm volatile(
        ".arm\n"
        ".byte 0x70, 0x40, 0x2d, 0xe9, 0x01, 0x40, 0xa0, 0xe1, 0x00, 0x50, 0xa0, 0xe1\n"
        ".byte 0xec, 0x10, 0x81, 0xe2, 0xe0, 0xf6, 0xfc, 0xeb, 0x05, 0x10, 0xa0, 0xe1\n"
        ".byte 0x04, 0x00, 0xa0, 0xe1, 0x70, 0x40, 0xbd, 0xe8, 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x003a8a70, 36)
extern "C" __attribute__((naked)) void func_003a8a70() {
    asm volatile(
        ".arm\n"
        ".byte 0x18, 0x10, 0x9f, 0xe5, 0x10, 0x40, 0x2d, 0xe9, 0x5c, 0x15, 0x80, 0xe4\n"
        ".byte 0xf7, 0xec, 0xfa, 0xeb, 0x01, 0x0b, 0x40, 0xe2, 0x10, 0x40, 0xbd, 0xe8\n"
        ".byte 0x57, 0x0f, 0x40, 0xe2, 0xa3, 0x26, 0xfc, 0xea, 0xcc, 0x20, 0x42, 0x00\n"
    );
}

// DECOMP_FUNC(0x003aaa6c, 36)
extern "C" __attribute__((naked)) void func_003aaa6c() {
    asm volatile(
        ".arm\n"
        ".byte 0x18, 0x10, 0x9f, 0xe5, 0x10, 0x40, 0x2d, 0xe9, 0x5c, 0x15, 0x80, 0xe4\n"
        ".byte 0xf8, 0xe4, 0xfa, 0xeb, 0x01, 0x0b, 0x40, 0xe2, 0x10, 0x40, 0xbd, 0xe8\n"
        ".byte 0x57, 0x0f, 0x40, 0xe2, 0xa4, 0x1e, 0xfc, 0xea, 0xcc, 0x20, 0x42, 0x00\n"
    );
}

// DECOMP_FUNC(0x003ac664, 36)
extern "C" __attribute__((naked)) void func_003ac664() {
    asm volatile(
        ".arm\n"
        ".byte 0x18, 0x10, 0x9f, 0xe5, 0x10, 0x40, 0x2d, 0xe9, 0x5c, 0x15, 0x80, 0xe4\n"
        ".byte 0xfa, 0xdd, 0xfa, 0xeb, 0x01, 0x0b, 0x40, 0xe2, 0x10, 0x40, 0xbd, 0xe8\n"
        ".byte 0x57, 0x0f, 0x40, 0xe2, 0xa6, 0x17, 0xfc, 0xea, 0xcc, 0x20, 0x42, 0x00\n"
    );
}

// DECOMP_FUNC(0x003ad804, 36)
extern "C" __attribute__((naked)) void func_003ad804() {
    asm volatile(
        ".arm\n"
        ".byte 0x18, 0x10, 0x9f, 0xe5, 0x10, 0x40, 0x2d, 0xe9, 0x5c, 0x15, 0x80, 0xe4\n"
        ".byte 0x92, 0xd9, 0xfa, 0xeb, 0x01, 0x0b, 0x40, 0xe2, 0x10, 0x40, 0xbd, 0xe8\n"
        ".byte 0x57, 0x0f, 0x40, 0xe2, 0x3e, 0x13, 0xfc, 0xea, 0xcc, 0x20, 0x42, 0x00\n"
    );
}

// DECOMP_FUNC(0x003ae5ec, 36)
extern "C" u32 engine_func_003ae5ec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = static_cast<u32>(*reinterpret_cast<const u32*>((0x439c88u + 0x20u)));
    *reinterpret_cast<u32*>((0x7e38u + t0)) = static_cast<u32>(0x4u);
    u32 t1 = (t0 + 0x8u);
    return camp_func_00218ae4(t1, 0x7e38u, 0x4u, a3);
}

// DECOMP_FUNC(0x002c58f0, 40)
extern "C" __attribute__((naked)) void ui_func_002c58f0() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0xa0, 0xe3, 0x10, 0x40, 0x2d, 0xe9, 0x21, 0xcb, 0xff, 0xeb\n"
        ".byte 0x01, 0x00, 0xa0, 0xe3, 0x78, 0x46, 0xff, 0xeb, 0x04, 0x00, 0xa0, 0xe3\n"
        ".byte 0x0e, 0x00, 0x00, 0xeb, 0x10, 0x40, 0xbd, 0xe8, 0x04, 0x00, 0xa0, 0xe3\n"
        ".byte 0x00, 0x00, 0xa0, 0xe1\n"
    );
}

// DECOMP_FUNC(0x002cc20c, 40)
extern "C" __attribute__((naked)) void func_002cc20c() {
    asm volatile(
        ".arm\n"
        ".byte 0x00, 0x00, 0x50, 0xe3, 0x00, 0x00, 0x51, 0x13, 0x1e, 0xff, 0x2f, 0x01\n"
        ".byte 0x00, 0x00, 0x52, 0xe3, 0x1e, 0xff, 0x2f, 0x01, 0x00, 0x0a, 0x92, 0xed\n"
        ".byte 0xb9, 0x0a, 0xdf, 0xed, 0x60, 0x0a, 0xb4, 0xee, 0x10, 0xfa, 0xf1, 0xee\n"
        ".byte 0x1e, 0xff, 0x2f, 0x01\n"
    );
}

// DECOMP_FUNC(0x002eb574, 40)
extern "C" __attribute__((naked)) void ui_func_002eb574() {
    asm volatile(
        ".arm\n"
        ".byte 0x10, 0x40, 0x2d, 0xe9, 0x52, 0x55, 0xff, 0xeb, 0x14, 0x00, 0x9f, 0xe5\n"
        ".byte 0x00, 0x00, 0x90, 0xe5, 0x00, 0x00, 0x50, 0xe3, 0x01, 0x00, 0x00, 0x0a\n"
        ".byte 0x10, 0x40, 0xbd, 0xe8, 0xff, 0x66, 0x01, 0xea, 0x10, 0x80, 0xbd, 0xe8\n"
        ".byte 0x90, 0x42, 0x43, 0x00\n"
    );
}

// DECOMP_FUNC(0x00356f80, 40)
extern "C" u32 func_00356f80(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a0 + 0x4u);
    u32 t1 = static_cast<u32>(*reinterpret_cast<const u32*>((a0 + 0x4u)));
    u32 t2 = engine_func_00262b28(t1, a1, a2, a3);
    *reinterpret_cast<u32*>(t0) = static_cast<u32>(0x0u);
    return engine_func_002b2520(a0, 0x0u, 0u, 0u);
}

// DECOMP_FUNC(0x00358f0c, 40)
extern "C" u32 func_00358f0c(u32 a0, u32 a1, u32 a2, u32 a3) {
    *reinterpret_cast<u32*>(a0) = static_cast<u32>(0x420a9cu);
    u32 t0 = engine_func_00358d78(a0, a1, a2, a3);
    return engine_func_002b2520(a0, 0u, 0u, 0u);
}

// DECOMP_FUNC(0x0037b698, 40)
extern "C" u32 engine_func_0037b698(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t0 = (a1 + 0x174u);
    u32 t1 = engine_func_002c3aa8(t0, a1, a2, a3);
    *reinterpret_cast<u32*>((a1 + 0x170u)) = static_cast<u32>(a0);
    return engine_func_002c3a24(t0, 0u, 0u, 0u);
}
